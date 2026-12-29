import subprocess
import sys

PATIENCE = 30.0

run = subprocess.Popen(sys.argv[1:], stdin=subprocess.PIPE)
run.stdin.write(b'metrics\nquit\n')
run.stdin.flush()
try:
  sys.exit(run.wait(PATIENCE))
except subprocess.TimeoutExpired:
  run.kill()
  sys.exit(1)
