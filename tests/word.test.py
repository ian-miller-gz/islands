import os
import sys

sys.path.insert(0, Test.TestDirectory)
import islands

Test.Summary = "A double click in a field selects a word, and Ctrl moves by words"

Test.SkipIf(Condition(
  lambda: islands.token(
    Test.TestDirectory, 'SR_GUI_BACKEND', 'SR_NATIVE') != 'SR_NATIVE',
  'the RmlUi backend draws no caret (SR_GUI_BACKEND: SR_RMLUI)'))

config = islands.backend(Test.TestDirectory)
fixture = os.path.join(
  islands.root(Test.TestDirectory), 'build', 'outputs', 'gui.out')

run = Test.AddTestRun('word')
run.Processes.Default.Command = f'{fixture} word'
run.Processes.Default.ReturnCode = 0
run.Processes.Default.Streams.stdout = islands.gold(
  Test.TestDirectory, islands.skin(Test.TestDirectory, config), 'word.gold')
