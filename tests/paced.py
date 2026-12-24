import os
import sys
import time

import driver
import hand
import laid

FRAME = float(os.environ.get('PACED_FRAME', '0.1'))
WINDOW = 0.5
ARCS = ('click', 'doubleclick', 'drive')
HOLD = 'hold'
JOINED = '_'
CAP = 120
PATIENCE = 90
TIP = 'read tip.label'
REST = 32


def pause(line):
  word = line.split(maxsplit=1)[0] if line.split() else ''
  return max(FRAME, WINDOW) if word in ARCS else FRAME


def held(link, line):
  _, marks, command = line.split(maxsplit=2)
  marks = marks.replace(JOINED, ' ')
  answer, asked, end = '', 0, time.monotonic() + PATIENCE
  while asked < CAP or time.monotonic() < end:
    answer, asked = driver.asked(link, command, FRAME), asked + 1
    if any(mark in answer for mark in marks.split('|')):
      break
  sys.stdout.write(answer)
  sys.stdout.flush()


def said(link, line):
  answer = driver.asked(link, line, pause(line))
  sys.stdout.write(answer)
  sys.stdout.flush()
  return answer


def rested(link):
  for _ in range(REST):
    driver.glanced(link, 'echo rest')


def walked(link, lines, words, bound=str):
  stood = False
  for line in map(bound, lines):
    word, _, rest = line.partition(' ')
    if not stood and word != laid.TARGET:
      laid.page(link, lines)
      stood = True
    if word == laid.BARRED:
      with laid.barred():
        spoken(link, rest, words)
    else:
      spoken(link, line, words)


def spoken(link, line, words):
  word = line.partition(' ')[0]
  if told := words.get(word):
    return told(link, line)
  if word == laid.TARGET:
    laid.document(link, line)
  if line == TIP:
    rested(link)
  laid.pressed(link, line, lambda line: said(link, line))


def main(**more):
  path, lines = sys.argv[1], sys.argv[2:]
  link = driver.connect(path)
  walked(link, lines, {HOLD: held, hand.REACH: hand.reach, **more})
  link.close()


if __name__ == '__main__':
  main()
