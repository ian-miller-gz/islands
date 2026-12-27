import os
import sys
sys.path.insert(0, Test.TestDirectory)
import islands

Test.Summary = "The backend reads the layout, AltGr and the modifier keys"

fixture = os.path.join(
  islands.root(Test.TestDirectory), 'build', 'outputs', 'keyboard.out')

run = Test.AddTestRun('keyboard')
run.Processes.Default.Command = fixture
run.Processes.Default.ReturnCode = 0
