import sys
sys.path.insert(0, Test.TestDirectory)
import islands

islands.debug(Test, Condition)

Test.Summary = "An unmapped run draws without waiting for a display"

FRAMES, ALLOWED = 600, 5000
run = Test.AddTestRun('unmapped')
run.Processes.Default.Command = (
  f'began=$$(date +%s%N); '
  f'{islands.binary(Test.TestDirectory)} {islands.flags(frames=FRAMES)} '
  f'> unmapped.out 2>&1; '
  f'took=$$(( ($$(date +%s%N) - began) / 1000000 )); '
  f'[ $$took -lt {ALLOWED} ] && echo unthrottled || echo throttled $$took')
run.Processes.Default.ReturnCode = 0
run.Processes.Default.TimeOut = 120
run.Processes.Default.Streams.stdout = islands.gold(
  Test.TestDirectory, islands.skin(Test.TestDirectory,
                                   islands.backend(Test.TestDirectory)),
  'unmapped.gold')
