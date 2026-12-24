import contextlib
import re
import sys
import time

import driver

LIMIT = 30
STEP = 0.02
RESTING = 10
BARRED = 'barred'
STOPPED = 'walk stopped: '
TARGET, ROOT = 'target', 'root'
POINTER = ('click', 'doubleclick', 'press', 'hover', 'ask', 'wheel', 'drag',
           'hand', 'files')
AIMED = (TARGET, 'key', 'type', 'read', 'reach', 'find', *POINTER)
RECT = r'^read {} rect=(\S+) ([-\d.]+)x([-\d.]+) text=.*\n?'
ID = re.compile(r'[A-Za-z][\w.]*')
REFUSED = re.compile(rf'^(?:{"|".join(POINTER)}) refused: ', re.M)
NONE = re.compile(r'^no (?:target: |document matches: ).*\n?', re.M)

leave = [False]
stood = {}


@contextlib.contextmanager
def barred():
  leave[0] = True
  try:
    yield
  finally:
    leave[0] = False


def looked(link, ids):
  said, sized = driver.glanced(link, '\n'.join(f'read {id}' for id in ids)), []
  for id in ids:
    line = re.compile(RECT.format(re.escape(id)), re.M)
    found = line.search(said)
    if found and any(map(float, found.groups()[1:])):
      sized.append(id)
    stood[id] = found and found.groups()
    said = line.sub('', said, count=1)
  sys.stdout.write(NONE.sub('', said))
  return sized


def until(check):
  end = time.monotonic() + LIMIT
  while not check():
    if time.monotonic() > end:
      return False
    time.sleep(STEP)
  return True


def named(lines):
  found = [ROOT]
  for line in lines:
    word, *rest = line.split() or ['']
    if word in AIMED and word not in (TARGET, 'key', 'type') and rest:
      found.append(re.split(r'[>#*]', rest[0])[0].rstrip('.'))
  return [id for id in dict.fromkeys(found) if ID.fullmatch(id)]


def page(link, lines):
  if any(line.partition(' ')[0] in AIMED for line in lines):
    ids = named(lines)
    if not until(lambda: looked(link, ids)):
      failed(f'nothing on the page had a size after {LIMIT} s')


def document(link, line):
  if len(line.split()) > 1 and not leave[0]:
    if not until(lambda: not NONE.search(driver.glanced(link, line))):
      failed(f'`{line}` found no document after {LIMIT} s')


def targets(line):
  word, *rest = line.split()
  if word not in POINTER:
    return []
  return [id for id in rest[:1 + (word == 'drag')] if ID.fullmatch(id)]


def rested(link, id):
  for _ in range(RESTING):
    before = stood.get(id)
    if not looked(link, [id]):
      return False
    if stood[id] == before:
      break
  return True


def came(link, ids):
  if leave[0]:
    return ids
  return [id for id in ids if until(lambda: rested(link, id))]


def failed(what):
  sys.stdout.flush()
  sys.exit(f'{STOPPED}{what}')


def pressed(link, line, send):
  ids = targets(line)
  held = came(link, ids)
  answer = send(line)
  if ids and not leave[0] and REFUSED.search(answer):
    lost = [id for id in ids if id not in held]
    failed(f'`{line}` was refused: ' + (
      f'{lost[0]} had no size on the page after {LIMIT} s' if lost else
      f'{ids[0]} stands on the page and takes no press'))
  return answer
