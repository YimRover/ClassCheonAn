"""서버 실행 파일의 TCP 프레이밍/2인 중계 자동 테스트. Python 표준 라이브러리만 사용."""
import os
import queue
import signal
import socket
import struct
import subprocess
import sys
import threading
import time
from pathlib import Path

MAX_SIZE = 1024 * 1024
HOST = "127.0.0.1"

def recv_exact(sock, size):
    result = bytearray()
    while len(result) < size:
        chunk = sock.recv(size - len(result))
        if not chunk:
            raise ConnectionError("Connection closed")
        result.extend(chunk)
    return bytes(result)

def frame(payload):
    return struct.pack("!I", len(payload)) + payload

def receive(sock):
    length = struct.unpack("!I", recv_exact(sock, 4))[0]
    if length > MAX_SIZE:
        raise ValueError("Too large")
    return recv_exact(sock, length)

def no_data(sock):
    previous = sock.gettimeout()
    sock.settimeout(0.25)
    try:
        data = sock.recv(1)
        raise AssertionError(f"Unexpected data or disconnect: {data!r}")
    except socket.timeout:
        pass
    finally:
        sock.settimeout(previous)

def closed(sock):
    try:
        assert sock.recv(1) == b"", "Rejected connection sent data"
    except ConnectionResetError:
        pass

def main():
    default = "server.exe" if os.name == "nt" else "server"
    exe = str(Path(sys.argv[1] if len(sys.argv) > 1 else default).resolve())
    with socket.socket() as probe:
        probe.bind((HOST, 0))
        port = probe.getsockname()[1]

    invalid = subprocess.run([exe, "65536"], capture_output=True, timeout=3)
    assert invalid.returncode != 0
    print("PASS: invalid port rejected")

    proc = subprocess.Popen([exe, str(port)], stdout=subprocess.PIPE,
                            stderr=subprocess.STDOUT, text=True, errors="replace")
    messages = queue.Queue()
    def read_logs():
        for line in proc.stdout:
            messages.put(line.strip())
    threading.Thread(target=read_logs, daemon=True).start()

    def wait_log(fragment):
        deadline = time.monotonic() + 5
        while True:
            remaining = deadline - time.monotonic()
            if remaining <= 0:
                raise TimeoutError(fragment)
            line = messages.get(timeout=remaining)
            print("SERVER:", line)
            if fragment in line:
                return

    def connect():
        sock = socket.create_connection((HOST, port), timeout=3)
        sock.settimeout(3)
        return sock

    try:
        wait_log("Listening")
        with connect() as a:
            wait_log("connected: 1")
            with connect() as b:
                wait_log("connected: 2")
                with connect() as c:
                    wait_log("Full")
                    closed(c)
                print("PASS: third client rejected")

                payload = b'{"type":"MOVE","x":120,"y":300}'
                wire = frame(payload)
                for chunk in (wire[:2], wire[2:6], wire[6:]):
                    a.sendall(chunk)
                assert receive(b) == payload
                no_data(a)
                print("PASS: fragmented frame, no sender echo")

                b.sendall(frame(b"\x00\xff\x80") + frame(b""))
                assert receive(a) == b"\x00\xff\x80"
                assert receive(a) == b""
                print("PASS: reverse direction, binary, empty, combined frames")

                large = bytes(range(256)) * (MAX_SIZE // 256)
                sender = threading.Thread(target=a.sendall, args=(frame(large),))
                sender.start()
                assert receive(b) == large
                sender.join(3)
                assert not sender.is_alive()
                print("PASS: 1 MiB payload")

                b.sendall(struct.pack("!I", MAX_SIZE + 1))
                closed(b)
                wait_log("connected: 1")
                print("PASS: oversized frame rejected")

            with connect() as b:
                wait_log("connected: 2")
                b.sendall(frame(b"reconnected"))
                assert receive(a) == b"reconnected"
                print("PASS: reconnect and relay")

                if os.name != "nt":
                    proc.send_signal(signal.SIGINT)
                    closed(a)
                    closed(b)
                    assert proc.wait(timeout=5) == 0
                    print("PASS: Ctrl+C shutdown with connected clients")
    finally:
        if proc.poll() is None:
            proc.terminate()
            try:
                proc.wait(timeout=5)
            except subprocess.TimeoutExpired:
                proc.kill()
                proc.wait()
    print("ALL CHECKS PASSED")

if __name__ == "__main__":
    main()
