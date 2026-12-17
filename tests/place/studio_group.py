"""Launch real isolated loopback Place groups. Use --windows for graphical clients."""
import argparse
import contextlib
import pathlib
import socket
import sys
import subprocess
import tempfile
import time

def wait_for(process, predicate, label, timeout=40):
    until = time.monotonic() + timeout
    while time.monotonic() < until:
        if process.poll() is not None:
            raise RuntimeError(f"{label} exited with code {process.returncode}")
        if predicate():
            return
        time.sleep(0.05)
    raise RuntimeError(f"timeout waiting for {label}")

@contextlib.contextmanager
def group(args):
    with tempfile.TemporaryDirectory(prefix="place group ") as root:
        path = pathlib.Path(root)
        command = [args.binary, "studio", "--scene", args.scene, "--control", root]
        if not args.windows:
            command.append("--headless")
        process = subprocess.Popen(command, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        try:
            wait_for(process, (path / "ready").exists, "two authenticated peers")
            port = int((path / "ready").read_text())
            assert 0 < port <= 65535
            assert not list(path.glob("ticket*"))
            ids = [(path / f"joined{i}").read_text() for i in [1, 2]]
            assert ids[0] != ids[1] and all(int(x) > 0 for x in ids)
            if args.windows:
                time.sleep(2)
                assert process.poll() is None
            yield process, path, port, ids
        finally:
            (path / "stop").touch()
            try:
                code = process.wait(10)
            except subprocess.TimeoutExpired:
                process.terminate()
                process.wait(5)
                raise
            if sys.exc_info()[0] is None:
                assert code == 0 and not (path / "error").exists()
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as probe:
            probe.bind(("127.0.0.1", port))

def reconnect(session):
    process, path, port, ids = session
    first = (path / "joined1").stat().st_mtime_ns
    (path / "reconnect").touch()
    wait_for(process, lambda: not (path / "reconnect").exists() and (path / "ready").exists(), "resume")
    assert int((path / "ready").read_text()) == port
    assert (path / "joined1").stat().st_mtime_ns == first
    assert [(path / f"joined{i}").read_text() for i in [1, 2]] == ids

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("binary")
    parser.add_argument("scene")
    parser.add_argument("--windows", action="store_true")
    args = parser.parse_args()
    with group(args) as primary:
        if not args.windows:
            with group(args) as second:
                assert second[2] != primary[2]
                reconnect(second)
            print("PASS concurrent Place groups on separate ports, independent stop")
        reconnect(primary)
    print("PASS two clients, same character after reconnect, server port released")

if __name__ == "__main__":
    main()
