import os
import sys
sys.path.insert(0, Test.TestDirectory)
import islands

islands.dynamic(Test, Condition)

Test.Summary = "Two commands that arrive together are both obeyed"

run = Test.AddTestRun('together')
run.Processes.Default.Command = (
  f'python3 {os.path.join(Test.TestDirectory, "together.py")} '
  f'{islands.binary(Test.TestDirectory)} {islands.flags(frames=0)}')
run.Processes.Default.ReturnCode = 0
