"""Exercise both Darwin network slices, including mixed-CPU loopback rooms."""
import argparse
from pathlib import Path
import subprocess
import tempfile

import fledge_battle_test as battle
import fledge_server_netbot as session
import fledge_voxel_server as voxel


ARCHES = {"arm64": "arm64", "x86_64": "x64"}


def slices(path, root):
    cpus = subprocess.check_output(["lipo", "-archs", path], text=True).split()
    if sorted(cpus) != sorted(ARCHES):
        raise AssertionError(f"{path.name} requires arm64 and x86_64")
    programs = {}
    for arch in ARCHES:
        symbols = subprocess.check_output(["nm", "-arch", arch, "-u", path], text=True)
        imports = {s.split("$")[0] for s in symbols.split()}
        if not {"_socket", "_sendto", "_recvfrom"} <= imports:
            raise AssertionError(f"{path.name} {arch} missing Darwin UDP bindings")
        probe = subprocess.run(["/usr/bin/arch", "-" + arch, "/usr/bin/true"], capture_output=True)
        if probe.returncode:
            print(f"{arch} runtime unavailable, inspected {path.name} imports only")
            continue
        program = root / (path.name + "-" + arch)
        subprocess.run(["lipo", path, "-thin", arch, "-output", program], check=True)
        programs[arch] = program
    if not programs:
        raise AssertionError(f"No runnable {path.name} slice")
    return programs


def network(root, server, netbot, duel, headless):
    servers = slices(server, root)
    bots = slices(netbot, root)
    battles = slices(duel, root)
    readers = [headless] if headless else []
    for arch in servers:
        peer = next((other for other in bots if other != arch), arch)
        game = root / arch
        game.mkdir()
        session.project(game, tiled=True)
        # Request recordings even on a server-only build.
        session.check_match(game, servers[arch], bots[arch], bots[peer], readers=True)
        if readers:
            session.playback(game, readers)
        record, = (game / "records").glob("*.rpl")
        if not record.read_bytes().endswith(f"|apple-{ARCHES[arch]}|deterministic".encode()):
            raise AssertionError(f"Incorrect server replay identity for {arch}")
        battle.loopback(battles[arch])
        print(f"{arch} UDP, {peer} WebSocket, server replay identity and battle control OK")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--network", nargs=3, type=Path, metavar=("SERVER", "NETBOT", "BATTLE"))
    parser.add_argument("--voxel", type=Path)
    parser.add_argument("--headless", type=Path)
    args = parser.parse_args()
    if not args.network and not args.voxel:
        parser.error("supply --network or --voxel")
    with tempfile.TemporaryDirectory() as work:
        root = Path(work)
        if args.network:
            network(root, *(path.resolve() for path in args.network), args.headless and args.headless.resolve())
        if args.voxel:
            for arch, program in slices(args.voxel.resolve(), root).items():
                voxel.check(program, root / ("voxel-" + arch))
                print(f"{arch} voxel loopback, diagnostics and native checksums OK")
