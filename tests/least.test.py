import os
import sys

sys.path.insert(0, Test.TestDirectory)
import islands

Test.Summary = "A window smaller than its least size grows (WINDOW::least)"

fixture = os.path.join(
  islands.root(Test.TestDirectory), 'build', 'outputs', 'least.out')

run = Test.AddTestRun('least')
run.Processes.Default.Command = fixture
run.Processes.Default.ReturnCode = 0
