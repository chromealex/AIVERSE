"""Check the dedicated server against the native client and optional native server."""
import argparse
from pathlib import Path
import re
import selectors
import socket
import subprocess
import time


def available_port():
    for _ in range(32):
        with socket.socket(type=socket.SOCK_DGRAM) as udp, socket.socket() as web:
            udp.bind(("127.0.0.1", 0))
            port = udp.getsockname()[1]
            if port < 65535:
                try:
                    web.bind(("127.0.0.1", port + 1))
                except OSError:
                    continue
                return port
    raise RuntimeError("no loopback port pair")


def exercise(server, project, ticks, client=None, transport=None):
    port = available_port()
    cmd = [server, "--project", project, "--port", str(port), "--ticks", str(ticks), "--loopback"]
    start = time.monotonic()
    with subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True) as host:
        try:
            with selectors.DefaultSelector() as selector:
                selector.register(host.stdout, selectors.EVENT_READ)
                if not selector.select(30):
                    raise TimeoutError("server startup")
                line = host.stdout.readline().strip()
            if not line:
                raise RuntimeError(host.communicate(timeout=5)[1])
            prefix = f"Voxel authority: UDP {port}, WebSocket {port+1}; "
            assert line.startswith(prefix), line
            banner = line[len(prefix):]
            assert re.fullmatch(r"[1-9]\d* Hz; [1-9]\d* slots", banner), banner
            if transport:
                peer = subprocess.run([client, project, transport, str(port + int(transport == "ws"))],
                                      capture_output=True, timeout=20, text=True)
                assert peer.returncode == 0, (transport, peer.stderr, peer.stdout)
                assert re.fullmatch(r"slot=1 ack=1 chunks=\d+\n", peer.stdout), peer.stdout
                print(transport, peer.stdout.strip(), flush=True)
            out, err = host.communicate(timeout=30)
            assert host.returncode == 0 and not err, (host.returncode, out, err)
            stats = re.fullmatch(rf"ticks={ticks} checksum=(\d+) sent=(\d+)\n", out)
            assert stats and (int(stats[2]) > 0) == bool(transport), out
            print(banner, out.strip(), round(time.monotonic() - start, 3), flush=True)
            return banner, stats[1]
        finally:
            if host.poll() is None:
                host.kill()
                host.wait()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("server", type=Path)
    parser.add_argument("project", type=Path)
    parser.add_argument("client", type=Path)
    parser.add_argument("--native", type=Path)
    args = parser.parse_args()
    for ticks in (1, 100):
        result = exercise(args.server, args.project, ticks)
        if args.native:
            old = exercise(args.native, args.project, ticks)
            assert result == old, (ticks, result, old)
    for protocol in ("udp", "ws"):
        exercise(args.server, args.project, 200, args.client, protocol)
