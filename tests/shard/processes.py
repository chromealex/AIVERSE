"""Three world servers as real processes over UDP; one is killed (SIGKILL) again and again. Their world must equal one server's."""
import random
import socket
import subprocess
import sys
import tempfile
import threading
import time
from pathlib import Path

TICKS = 500


class Node:
    def __init__(self, binary, folder, index, servers, port):
        self.args = [binary, "--index", str(index), "--servers", str(servers), "--port", str(port), "--journal", str(folder / f"{servers}-{index}"), "--ticks", str(TICKS)]
        self.start()

    def start(self):
        self.done, self.opened = None, None
        self.process = subprocess.Popen(self.args, stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True)
        self.reader = threading.Thread(target=self.read, args=(self.process,), daemon=True)
        self.reader.start()

    def read(self, process):
        for line in process.stdout:
            word, *rest = line.split()
            if word == "open":
                self.opened = [int(v) for v in rest]
            elif word == "done":
                self.done = (int(rest[0]), int(rest[1], 16), int(rest[2]))

    def kill(self):
        self.process.kill()
        self.process.wait()
        self.reader.join()


def free_port(count):
    for _ in range(100):
        port = random.randrange(30000, 60000)
        try:
            for i in range(count):
                with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as s:
                    s.bind(("127.0.0.1", port + i))
            return port
        except OSError:
            continue
    raise SystemExit("no free ports")


def world(binary, folder, servers, kills):
    port = free_port(servers)
    nodes = [Node(binary, folder, i, servers, port) for i in range(servers)]
    random.seed(5)
    try:
        for k in range(kills):
            time.sleep(0.3)
            node = nodes[k % servers]
            node.kill()
            node.start()
        end = time.monotonic() + 90
        while not all(n.done for n in nodes):
            assert time.monotonic() < end, [(n.opened, n.done, n.process.poll()) for n in nodes]
            assert all(n.process.poll() is None for n in nodes), "a server stopped by itself"
            time.sleep(0.05)
        assert all(n.done[0] == TICKS for n in nodes)
        if kills:
            assert max(n.opened[1] for n in nodes) > 1, "nobody continued from a journal"
        return sum(n.done[1] for n in nodes) % 2**64, sum(n.done[2] for n in nodes)
    finally:
        for n in nodes:
            n.kill()


with tempfile.TemporaryDirectory() as tmp:
    one = world(sys.argv[1], Path(tmp), 1, 0)
    three = world(sys.argv[1], Path(tmp), 3, 7)
    assert one == three, (one, three)
    print(f"world shard processes: OK, 7 kills, {one[1]} people, checksum {one[0]:016x}")
