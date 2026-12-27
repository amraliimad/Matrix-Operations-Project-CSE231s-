"""Local interface for the matrix program.

It only passes text to the compiled C++ program and returns what the program
prints. Every calculation is done by the C++ code.

Run from the project folder:   python gui/server.py
"""
import json
import subprocess
import sys
import threading
import webbrowser
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

GUI = Path(__file__).resolve().parent
PROJECT = GUI.parent
PROGRAM_NAMES = ("matrix.exe", "matrix")
FIRST_PORT = 8000
TIME_LIMIT = 15               # seconds
MAX_INPUT = 2 * 1024 * 1024   # bytes


def find_program():
    for name in PROGRAM_NAMES:
        path = PROJECT / name
        if path.is_file():
            return path
    return None


def run_program(text):
    program = find_program()
    if program is None:
        return {"problem": "missing"}
    try:
        done = subprocess.run(
            [str(program)], input=text.encode("utf-8"), capture_output=True,
            timeout=TIME_LIMIT, cwd=PROJECT,
            creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    except subprocess.TimeoutExpired:
        return {"problem": "timeout"}
    except OSError as error:
        return {"problem": "failed", "detail": str(error)}
    if done.returncode != 0:
        return {"problem": "failed", "detail": f"Exit code {done.returncode}"}
    return {"output": done.stdout.decode("utf-8", "replace").strip()}


class Handler(BaseHTTPRequestHandler):
    def reply(self, status, body, kind="application/json"):
        data = body if isinstance(body, bytes) else json.dumps(body).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", kind + "; charset=utf-8")
        self.send_header("Content-Length", str(len(data)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(data)

    def is_local(self):
        host = (self.headers.get("Host") or "").rsplit(":", 1)[0]
        return host in ("127.0.0.1", "localhost")

    def do_GET(self):
        if not self.is_local():
            return self.reply(403, {"problem": "forbidden"})
        if self.path in ("/", "/index.html"):
            return self.reply(200, (GUI / "index.html").read_bytes(), "text/html")
        if self.path == "/status":
            program = find_program()
            return self.reply(200, {"program": program.name if program else None})
        self.reply(404, {"problem": "not found"})

    def do_POST(self):
        kind = (self.headers.get("Content-Type") or "").split(";")[0]
        if not self.is_local() or kind != "application/json":
            return self.reply(403, {"problem": "forbidden"})
        if self.path != "/run":
            return self.reply(404, {"problem": "not found"})
        try:
            size = int(self.headers.get("Content-Length", 0))
            if not 0 < size <= MAX_INPUT:
                raise ValueError
            text = json.loads(self.rfile.read(size))["input"]
            if not isinstance(text, str):
                raise ValueError
        except (ValueError, KeyError, TypeError):
            return self.reply(400, {"problem": "bad request"})
        self.reply(200, run_program(text))

    def log_message(self, *args):
        pass


class Server(ThreadingHTTPServer):
    daemon_threads = True
    # On Windows this option would let two copies share one port
    allow_reuse_address = sys.platform != "win32"


def main():
    for port in range(FIRST_PORT, FIRST_PORT + 20):
        try:
            server = Server(("127.0.0.1", port), Handler)
            break
        except OSError:
            continue
    else:
        sys.exit("No free port was found. Close other servers and try again.")
    address = f"http://127.0.0.1:{port}"
    print(f"Matrix calculator is open at {address}")
    if find_program() is None:
        print("matrix.exe was not found in the project folder. Build it first.")
    print("Press Ctrl+C to stop.")
    if "--no-browser" not in sys.argv:
        threading.Timer(0.4, webbrowser.open, [address]).start()
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nStopped.")


if __name__ == "__main__":
    main()
