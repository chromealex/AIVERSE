"""Dedicated voxel CLI, bounded loopback sessions and native checksum oracles."""
import argparse
import json
import os
from pathlib import Path
import socket
import subprocess
import sys
import tempfile


def fixture(root):
    project = root / "templates/voxel_sandbox"
    project.mkdir(parents=True)
    (project / "game.json").write_text(json.dumps({
        "module": "voxel", "maps": [{"file": "start.json"}, {"file": "missing.json"}]}))
    (project / "more.json").write_text('{"types":{"unit":{"extends":"base"}}}')
    (project / "start.json").write_text('{"players":[{}],"spawn":[1,1]}')
    rules = {
        "include": ["more.json"], "types": {"base": {"abstract": True, "hp": 8}},
        "blocks": [{"name": "stone"}],
        "voxelGen": {"stone": "stone", "baseHeight": 3, "heightAmplitude": 0, "octaves": 1,
                     "seaLevel": 0, "caves": False, "biomes": [{"surface": "stone", "filler": "stone"}]},
        "voxelGame": {"simRadius": 2, "keepRadius": 3, "viewRadius": 2, "snapshotRate": 1,
                      "world": {"minChunkY": 0, "maxChunkY": 0}},
    }
    (project / "rules.json").write_text(json.dumps(rules))
    return project, rules


def free_pair():
    for _ in range(32):
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as udp, socket.socket() as tcp:
            udp.bind(("127.0.0.1", 0))
            port = udp.getsockname()[1]
            if port >= 65535:
                continue
            try:
                tcp.bind(("127.0.0.1", port + 1))
            except OSError:
                continue
            return port
    raise RuntimeError("no loopback port pair")


def check(program, root):
    root.mkdir()
    project, rules = fixture(root)
    port = free_pair()

    def invoke(*args, error=None):
        p = subprocess.run([program, "--loopback", "--port", str(port), "--ticks", "1", *args],
                           cwd=root, env=dict(os.environ, NEMI_TEMPLATES_DIR="templates"),
                           capture_output=True, text=True, timeout=30)
        if error is not None:
            assert p.returncode == 1 and not p.stdout and p.stderr == error + "\n", (args, p.returncode)
        else:
            assert p.returncode == 0 and not p.stderr, (args, p.returncode)
        return p.stdout

    invoke("--project", "missing", error="voxel project: game.json not found")
    invoke("--ticks", error="usage: nemi_voxel_server [--project DIR] [--port 27200] [--ticks N] [--loopback]")
    if sys.platform == "darwin":  # libc++ conversion diagnostics
        invoke("--port", "x", error="stoi: no conversion")
        invoke("--ticks", "18446744073709551616", error="stoul: out of range")
    with socket.socket() as busy:
        busy.bind(("127.0.0.1", port + 1))
        busy.listen()
        invoke(error="cannot bind voxel listeners")
    for ticks, checksum in [(1, 16656928447242174231), (3, 9218548583861277888), (9, 7697005152441651765)]:
        args = [] if ticks == 1 else ["--project", "templates/voxel_sandbox", "--port", str(port + 65536) + "x",
                                     "--ticks", " +" + str(ticks + 4294967296) + "ticks"]
        assert invoke(*args) == (f"Voxel authority: UDP {port}, WebSocket {port + 1}; 20 Hz; 8 slots\n"
                                 f"ticks={ticks} checksum={checksum} sent=0\n")
    rules.pop("voxelGame")
    path = project / "rules.json"
    for bad in (rules, dict(rules, voxelGame=False)):
        path.write_text(json.dumps(bad))
        invoke(error="voxelgame::host: the simulation does not run a voxel world")
    path.write_text("{}")
    invoke(error="rules: no types defined")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("fixed_runner", nargs="+", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        for i, runner in enumerate(args.fixed_runner):
            check(runner.resolve(), Path(work) / str(i))
            print("voxel server loopback and diagnostics OK", i + 1)
