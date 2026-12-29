import http.server
import resource
import socket
import subprocess
import sys
import threading
import time

PIECE = b'islands!' * 4096
PIECES = 8
PAUSE = 0.03
RECORD = b'\x16\x03\x03\x3f\xff\x02'
HELD = 200
CHUNK = b'8\r\nislands!\r\n'
CHUNKED = {'/chunked': CHUNK * 2 + b'0\r\n\r\n', '/wrapped': CHUNK + b'FFFFFFFFFFFFFFEC\r\nhello'}
MEMORY = 1 << 30
LONGEST = 20


class Origin(http.server.BaseHTTPRequestHandler):

  def do_GET(self):
    if self.path in CHUNKED:
      self.send_response(200)
      self.send_header('Transfer-Encoding', 'chunked')
      self.end_headers()
      self.wfile.write(CHUNKED[self.path])
      return
    cut = self.path == '/short'
    self.send_response(200)
    self.send_header('Content-Length', str(len(PIECE) * PIECES))
    self.end_headers()
    try:
      for _ in range(PIECES // 2 if cut else PIECES):
        self.wfile.write(PIECE)
        self.wfile.flush()
        time.sleep(PAUSE)
    except OSError:
      pass

  def log_message(self, *arguments):
    pass


def handshake(listener):
  link, _ = listener.accept()
  with link:
    try:
      link.sendall(RECORD)
      for _ in range(HELD):
        link.sendall(bytes(1))
        time.sleep(PAUSE)
    except OSError:
      pass


def main():
  server = http.server.ThreadingHTTPServer(('127.0.0.1', 0), Origin)
  threading.Thread(target=server.serve_forever, daemon=True).start()
  listener = socket.create_server(('127.0.0.1', 0))
  threading.Thread(target=handshake, args=(listener,), daemon=True).start()
  done = subprocess.run(
    [sys.argv[1], f'http://127.0.0.1:{server.server_address[1]}',
     f'https://127.0.0.1:{listener.getsockname()[1]}'], check=False, timeout=LONGEST,
    preexec_fn=lambda: resource.setrlimit(resource.RLIMIT_AS, (MEMORY, MEMORY)))
  server.shutdown()
  sys.exit(done.returncode)


if __name__ == '__main__':
  main()
