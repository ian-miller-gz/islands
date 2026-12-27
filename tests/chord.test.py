import os
import sys
sys.path.insert(0, Test.TestDirectory)
import islands

Test.Summary = "Control goes by the letter a key bears, and AltGr's signs stay text"

fixture = os.path.join(
  islands.root(Test.TestDirectory), 'build', 'outputs', 'chord.out')

run = Test.AddTestRun('chord')
run.Processes.Default.Command = fixture
run.Processes.Default.ReturnCode = 0
