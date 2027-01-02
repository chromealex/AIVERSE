"""Check both Darwin ABIs of the compiler-built Gather host without a provider."""
import argparse
from pathlib import Path
import subprocess
import tempfile

import fledge_community_host as host


ARCHES = {"arm64": "arm64", "x86_64": "x64"}


def check(binary, mode, root):
    archs = subprocess.check_output(["lipo", "-archs", binary], text=True).split()
    if sorted(archs) != sorted(ARCHES):
        raise AssertionError("Expected arm64 and x86_64 slices")
    games = {}
    for arch in ARCHES:
        # Even without Rosetta or on Intel, check the non-runnable slice's
        # directory-relative stat ABI from game/ai_llm_spool.fdg.
        symbols = subprocess.check_output(["nm", "-arch", arch, "-u", binary], text=True).split()
        symbol = "_fstatat64" if arch == "x86_64" else "_fstatat"
        if symbol not in symbols:
            raise AssertionError(f"Missing Darwin spool ABI for {arch}")
        probe = subprocess.run(["/usr/bin/arch", "-" + arch, "/usr/bin/true"], capture_output=True)
        if probe.returncode:
            print(f"{arch} runtime unavailable, verified its spool ABI only")
            continue
        game = root / ("host-" + arch)
        subprocess.run(["lipo", binary, "-thin", arch, "-output", game], check=True)
        games[arch] = game
    if not games:
        raise AssertionError("No runnable Gather slice")
    # This exercises local spool leases and cross-playback. A deterministic
    # recording travels both ways. Float rejects the other build identity.
    host.check(games, root, mode)
    for arch in games:
        record = (root / f"{arch}-pending-180.rpl").read_bytes()
        _, build, _, _, _ = host.inspect_record(record, 180)
        if not build.endswith(f"|apple-{ARCHES[arch]}|{mode}".encode()):
            raise AssertionError(f"Unexpected replay platform for {arch}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("binary", type=Path)
    parser.add_argument("--numeric-mode", required=True, choices=("deterministic", "float"))
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        check(args.binary.resolve(strict=True), args.numeric_mode, Path(work))
