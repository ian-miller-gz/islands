import os
import socket
import sys

sys.path.insert(0, Test.TestDirectory)
import fetched
import islands

PORT = 443
PATIENCE = 5


def reached():
  try:
    socket.create_connection((fetched.HOST, PORT), PATIENCE).close()
    return True
  except OSError:
    return False


Test.SkipIf(Condition(
  lambda: islands.token(Test.TestDirectory, 'SR_WEB_BACKEND') != 'SR_NATIVE',
  'the binary compiles no web backend (SR_WEB_BACKEND is not SR_NATIVE)'))
Test.SkipUnless(Condition(reached, f'{fetched.HOST} cannot be reached'))

Test.Summary = "A public file arrives whole over https (NETWORK::WEB, SR_NATIVE)"

fixture = os.path.join(
  islands.root(Test.TestDirectory), 'build', 'outputs', 'fetched.out')

run = Test.AddTestRun('fetched')
run.Processes.Default.Command = (
  f'python3 {os.path.join(Test.TestDirectory, "fetched.py")} {fixture}')
run.Processes.Default.ReturnCode = 0
