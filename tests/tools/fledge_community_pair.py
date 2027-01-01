"""Verify a Darwin universal Gather distribution independently of the project runner."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import statistics
import subprocess
import sys
import tempfile
import time

from fledge_community_distribution import APP, FIXTURE, stage
import fledge_community_host as host
import fledge_community_universal as universal


def pin(path):
    value = hashlib.sha256((path / "manifest.json").read_bytes()).hexdigest()
    path.with_suffix(".sha256").write_text(value)
    return value


def rewrite(path, payload):
    times = path.stat()
    path.write_bytes(payload)
    os.utime(path, ns=(times.st_atime_ns, times.st_mtime_ns))


def compare(games, work, mode):
    # Compare replay bytes, not just output. The live test uses no external
    # provider. Benchmark playback alone so the 50 ms spool sleep is excluded.
    work.mkdir()
    host.check(games, work, mode)
    samples = {key: [] for key in games}
    for i in range(10):
        for key in (list(games) if i % 2 else list(reversed(games))):
            start = time.perf_counter_ns()
            response = subprocess.check_output(
                [games[key], "--replay", f"{key}-pending-180.rpl"], cwd=work, timeout=30)
            samples[key].append((time.perf_counter_ns()-start)/1e6)
            assert response.strip() == b"Replay OK: 180 ticks"
    print("180 ticks, median ms including launch", {k: statistics.median(v[1:]) for k, v in samples.items()})


def exercise(args, work):
    src = work / "test source"
    build = work / "one cache"
    stage(src)
    root = src / APP / "distribution"
    env = os.environ.copy()
    for key in ("FLEDGE", "FLEDGE_HOME", "NEMI_FLEDGE_SOURCE", "NEMI_FLEDGE_HEADLESS_KIT", "NEMI_FLEDGE_COMMUNITY_KIT"):
        env.pop(key, None)
    env["TMPDIR"] = str(work)

    def configure(expected, *options):
        subprocess.run(["cmake", "-S", src / FIXTURE, "-B", build,
                        "-DEXPECT=ON", f"-DEXPECT_COMMUNITY={expected}", "-DCMAKE_BUILD_TYPE=Release",
                        f"-DNEMI_NUMERIC_MODE={args.mode}", *options], env=env, check=True,
                       stdout=subprocess.DEVNULL, timeout=240)

    def verify(error=None):
        p = subprocess.run(["cmake", "--build", build, "--target", "nemi_community_kit_check"],
                           env=env, text=True, capture_output=True, timeout=240)
        if error is None and p.returncode or error and (not p.returncode or error not in p.stdout + p.stderr):
            raise AssertionError("Unexpected community pair verification result")

    arm, intel, gather_arm, gather_intel = [root / s.name for s in args.kits]
    for kit in args.kits:
        shutil.copytree(kit, root / kit.name, symlinks=True)
    for kit in (arm, intel, gather_arm):
        pin(kit)
    configure("OFF", "-DCMAKE_OSX_ARCHITECTURES=x86_64;arm64")
    pin(gather_intel)
    configure("ON")
    verify()
    if args.compile:
        subprocess.run(["cmake", "--build", build, "--target", "nemi_community_llm_host", "--parallel", "2"],
                       env=env, check=True, timeout=1200)
        binary = build / "nemi_community_llm_host"
        checks = work / "slices"
        checks.mkdir()
        universal.check(binary, args.mode, checks)
        if args.native:
            compare({"fledge": binary, "native": args.native.resolve(strict=True)}, work / "compare", args.mode)

    configure("OFF", "-DNEMI_FLEDGE_COMMUNITY_HOST=OFF")
    configure("OFF", "-UNEMI_FLEDGE_COMMUNITY_HOST", f"-DNEMI_FLEDGE_COMMUNITY_KIT={gather_arm}")
    configure("ON", "-DNEMI_FLEDGE_COMMUNITY_KIT=", "-DCMAKE_OSX_ARCHITECTURES=arm64;x86_64")
    for kit in (gather_arm, gather_intel):
        digest = kit.with_suffix(".sha256")
        saved = digest.read_bytes()
        rewrite(digest, b"0"*64)
        verify("distribution pin")
        rewrite(digest, saved)
        program = kit / "program.c"
        contents = program.read_bytes()
        rewrite(program, contents+b" ")
        verify("kit file mismatch")
        configure("OFF")
        rewrite(program, contents)
        configure("ON")

    # A renamed and re-pinned ordinary runner must never become Gather.
    gather_arm.rename(work / "saved")
    shutil.copytree(arm, gather_arm)
    pin(gather_arm)
    configure("OFF")
    gather_arm.rename(work / "rejected")
    (work / "saved").rename(gather_arm)
    pin(gather_arm)
    configure("ON")
    # A matching pin and valid per-file digests are insufficient when the
    # codecs would be substituted across two different runtimes.
    codec = gather_intel / "std/lib/jpeg.c"
    manifest = gather_intel / "manifest.json"
    changed = json.loads(manifest.read_text())
    codec.write_bytes(codec.read_bytes()+b" ")
    changed["files"]["std/lib/jpeg.c"] = hashlib.sha256(codec.read_bytes()).hexdigest()
    manifest.write_text(json.dumps(changed))
    pin(gather_intel)
    configure("OFF")
    print("Gather pair selection, incremental verification and fallback passed")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("kits", type=Path, nargs=4, help="game arm64, game x86_64, Gather arm64, Gather x86_64")
    parser.add_argument("--mode", choices=("deterministic", "float"), required=True)
    parser.add_argument("--compile", action="store_true")
    parser.add_argument("--native", type=Path, help="compare C++ live and replay after compilation")
    args = parser.parse_args()
    if sys.platform != "darwin" or args.native and not args.compile:
        parser.error("requires macOS and --compile when comparing with native")
    with tempfile.TemporaryDirectory() as work:
        exercise(args, Path(work))
