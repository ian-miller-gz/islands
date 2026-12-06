import math
import os
import re
import sys

sys.path.insert(0, Test.TestDirectory)
import autest.testers as testers
import islands

Test.Summary = "The stroke kind: one run per shape, read back as its lines"

Test.SkipIf(Condition(
  lambda: islands.token(
    Test.TestDirectory, 'SR_GUI_BACKEND', 'SR_NATIVE') != 'SR_NATIVE',
  'the RmlUi backend draws no strokes (SR_GUI_BACKEND: SR_RMLUI)'))

config = islands.backend(Test.TestDirectory)
fixture = os.path.join(
  islands.root(Test.TestDirectory), 'build', 'outputs', 'gui.out')

EPSILON = 0.005
ROW = r'^  \d+ \S+ ([\d.]+)x\S+ \S+ \S+ \S+ (\S+) (\S+)$'
MITER = 2.0
CHECKS = ('hair', 'faint', 'limit')
PASSED = rf'^gui strokes ({"|".join(CHECKS)}): PASS$'
LIMIT = math.sqrt(MITER * MITER - 1.0)


def runs(data):
  found = {}
  for row in data.splitlines():
    if head := re.match(r'^strokes (\w+): at=', row):
      found[name := head.group(1)] = []
    elif line := re.match(ROW, row):
      found[name].append(tuple(float(cell) for cell in line.groups()))
  return found


def faults(data):
  found, wrong = runs(data), []
  for name, lines in found.items():
    drawn = [line for line in lines if line[0] > 0.0] or [(0.0, 0.0, 0.0)]
    pairs = zip(drawn, drawn[1:])
    if any(abs(left[2] - right[1]) > EPSILON for left, right in pairs):
      wrong.append(f'{name}: a far reads apart from the next near')
    if abs(drawn[0][1]) > EPSILON or abs(drawn[-1][2]) > EPSILON:
      wrong.append(f'{name}: an open end reads a cut')
  straight = [cut for line in found.get('line', []) for cut in line[1:]]
  if any(abs(cut) > EPSILON for cut in straight):
    wrong.append('line: a straight run reads a cut')
  corner = found.get('corner', [])
  steep = [line[2] for line in corner if abs(line[2]) > EPSILON]
  if len(steep) != 1 or not EPSILON < abs(steep[0]) < LIMIT:
    wrong.append('corner: the step reads no miter of its own')
  if len(re.findall(PASSED, data, re.M)) != len(CHECKS):
    wrong.append(f'not every one of {CHECKS} passed')
  return '; '.join(wrong) or None


run = Test.AddTestRun('strokes')
run.Processes.Default.Command = (
  f'{fixture} strokes > strokes.out; status=$$?; '
  'cat strokes.out; exit $$status')
run.Processes.Default.ReturnCode = 0
run.Processes.Default.Streams.stdout = islands.gold(
  Test.TestDirectory, islands.skin(Test.TestDirectory, config), 'strokes.gold')
Test.Disk.File('strokes.out').Content += testers.FileContentCallback(
  faults, 'each far meets the next near; the hair, faint and limit pass')
