import os
import sys
sys.path.insert(0, Test.TestDirectory)
import islands

Test.SkipIf(Condition(
  lambda: islands.token(Test.TestDirectory, 'SR_WEB_BACKEND') != 'SR_NATIVE',
  'the binary compiles no web backend (SR_WEB_BACKEND is not SR_NATIVE)'))

Test.Summary = "A web transfer is counted, stopped, and refused when cut short"

fixture = os.path.join(
  islands.root(Test.TestDirectory), 'build', 'outputs', 'watched.out')

run = Test.AddTestRun('watched')
run.Processes.Default.Command = (
  f'python3 {os.path.join(Test.TestDirectory, "watched.py")} {fixture}')
run.Processes.Default.ReturnCode = 0
