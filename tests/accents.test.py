import os
import sys

sys.path.insert(0, Test.TestDirectory)
import islands

Test.Summary = "A field over accented letters: whole letters under keys, clipboard and pointer"

Test.SkipIf(Condition(
  lambda: islands.token(
    Test.TestDirectory, 'SR_GUI_BACKEND', 'SR_NATIVE') != 'SR_NATIVE',
  'the RmlUi backend draws no caret (SR_GUI_BACKEND: SR_RMLUI)'))

config = islands.backend(Test.TestDirectory)
fixture = os.path.join(
  islands.root(Test.TestDirectory), 'build', 'outputs', 'gui.out')

run = Test.AddTestRun('accents')
run.Processes.Default.Command = f'{fixture} accents'
run.Processes.Default.ReturnCode = 0
run.Processes.Default.Streams.stdout = islands.gold(
  Test.TestDirectory, islands.skin(Test.TestDirectory, config), 'accents.gold')
