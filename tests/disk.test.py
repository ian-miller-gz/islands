import os
import sys

sys.path.insert(0, Test.TestDirectory)
import islands

Test.Summary = "files replaced whole, held, refused, and the user's folders (IO::DISK)"

root = islands.root(Test.TestDirectory)
fixture = os.path.join(root, 'build', 'outputs', 'disk.out')

run = Test.AddTestRun('disk')
run.Processes.Default.Command = fixture
run.Processes.Default.ReturnCode = 0
