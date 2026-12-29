import os
import sys

sys.path.insert(0, Test.TestDirectory)
import islands

Test.Summary = "Sums are right and only genuine texts pass (NETWORK::SEAL::)"

arm = ('sealed' if islands.token(Test.TestDirectory, 'SR_WEB_BACKEND')
       == 'SR_NATIVE' else 'dark')
fixture = os.path.join(
  islands.root(Test.TestDirectory), 'build', 'outputs', 'seal.out')
folder = os.path.join(Test.TestDirectory, 'fixtures', 'seal')

run = Test.AddTestRun(arm)
run.Processes.Default.Command = f'{fixture} {arm} {folder}'
run.Processes.Default.ReturnCode = 0
