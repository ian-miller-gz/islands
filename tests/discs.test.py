import os
import sys

sys.path.insert(0, Test.TestDirectory)
import islands

Test.Summary = "The round point: a boxed kind drawn as a disc in its rect"

Test.SkipIf(Condition(
  lambda: islands.token(
    Test.TestDirectory, 'SR_GUI_BACKEND', 'SR_NATIVE') != 'SR_NATIVE',
  'the native backend draws the discs (SR_GUI_BACKEND: SR_RMLUI)'))

config = islands.backend(Test.TestDirectory)
fixture = os.path.join(
  islands.root(Test.TestDirectory), 'build', 'outputs', 'gui.out')

run = Test.AddTestRun('discs')
run.Processes.Default.Command = (
  f'{fixture} discs > discs.out; status=$$?; cat discs.out; exit $$status')
run.Processes.Default.ReturnCode = 0
run.Processes.Default.Streams.stdout = islands.gold(
  Test.TestDirectory, islands.skin(Test.TestDirectory, config), 'discs.gold')
islands.counted(Test, r'^  [01] \S+ \S+ caps=7\.00 ', 4, 'discs.out')
islands.counted(
  Test, r'^  1 10\.00,10\.00 8\.00x8\.00 caps=7\.00 ', 1, 'discs.out')
islands.counted(
  Test, r'^  [234] 0\.00,0\.00 0\.00x0\.00 caps=0\.00 ', 6, 'discs.out')
islands.counted(Test, r'^discs emit dot: round=true$', 1, 'discs.out')
islands.counted(Test, r'^discs emit \w+: square$', 2, 'discs.out')
