import hashlib
import subprocess
import sys
import urllib.request

HOST = 'intermodulus.com'
ADDRESS = f'https://{HOST}/install.sh'
PATIENCE = 20


def main():
  done = subprocess.run(
    [sys.argv[1], f'https to {HOST}', ADDRESS], capture_output=True, text=True,
    check=False, timeout=PATIENCE)
  print(done.stdout.strip())
  with urllib.request.urlopen(ADDRESS, timeout=PATIENCE) as answer:
    whole = answer.read()
  wanted = f'200 {len(whole)} {hashlib.sha256(whole).hexdigest()}'
  sys.exit(done.returncode or not done.stdout.startswith(wanted))


if __name__ == '__main__':
  main()
