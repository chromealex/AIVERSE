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

from fledge_community_distribution import APP, FIXTURE, build_host, independent, stage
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
    # host.check leaves the combined dialogue/strategy configuration and
    # one compatible replay per producer. Live ends before the first wait
    # for a provider at tick 162. Count startup and I/O in both measurements.
    work.mkdir()
    host.check(games, work, mode)
    for live in (False, True):
        samples = {key: [] for key in games}
        for pair in range(12):
            order = list(games) if pair % 2 else list(reversed(games))
            reference = None
            for key in order:
                path = f"{key}-live-{pair}.rpl"
                args = (["--live", "rules.json", "map.json", "jobs", path, "150"] if live else
                        ["--replay", f"{key}-pending-180.rpl"])
                start = time.perf_counter_ns()
                response = subprocess.check_output([games[key], *args], cwd=work, timeout=30)
                elapsed = (time.perf_counter_ns()-start)/1e6
                if pair:
                    samples[key].append(elapsed)
                if live:
                    assert response.splitlines() == [b'Spool ready: "jobs"',
                        f"Recorded 0 commands, submitted 0; replay: {path}".encode()]
                    assert not (work / "jobs").exists()
                    payload = host.inspect_record((work / path).read_bytes(), 150)[0]
                    if reference is None:
                        reference = payload
                    assert payload == reference, "live replay data differ"
                else:
                    assert response.strip() == b"Replay OK: 180 ticks"
        print("live 150" if live else "replay 180", "ticks, median ms including launch",
              {k: statistics.median(v) for k, v in samples.items()})


def exercise(args, work):
    src = work / "test source"
    build = work / "one cache"
    stage(src)
    root = src / APP / "distribution"
    env = os.environ.copy()
    for key in ("FLEDGE", "FLEDGE_HOME", "NEMI_FLEDGE_SOURCE", "NEMI_FLEDGE_HEADLESS_KIT", "NEMI_FLEDGE_COMMUNITY_KIT"):
        env.pop(key, None)
    env["TMPDIR"] = str(work)

    def configure(expected, *options, headless="ON"):
        subprocess.run(["cmake", "-S", src / FIXTURE, "-B", build,
                        f"-DEXPECT={headless}", f"-DEXPECT_COMMUNITY={expected}", "-DCMAKE_BUILD_TYPE=Release",
                        f"-DNEMI_NUMERIC_MODE={args.mode}", *options], env=env, check=True,
                       stdout=subprocess.DEVNULL, timeout=240)

    def verify(error=None):
        p = subprocess.run(["cmake", "--build", build, "--target", "nemi_community_kit_check"],
                           env=env, text=True, capture_output=True, timeout=240)
        if error is None and p.returncode or error and (not p.returncode or error not in p.stdout + p.stderr):
            raise AssertionError("Unexpected community pair verification result")

    arm, intel, gather_arm, gather_intel = [root / s.name for s in args.kits]

    def standalone(*options):
        configure(*options, headless="OFF")

    # A universal host must have both of its own verified slices before
    # either game slice exists. A single explicit kit cannot fill the gap.
    shutil.copytree(args.kits[2], gather_arm, symlinks=True)
    pin(gather_arm)
    standalone("OFF", "-DCMAKE_OSX_ARCHITECTURES=x86_64;arm64", "-DNEMI_FLEDGE_HEADLESS=AUTO",
               f"-DNEMI_NATIVE_DIR:PATH={work / 'custom'}")
    standalone("OFF", f"-DNEMI_FLEDGE_COMMUNITY_KIT:PATH={gather_arm}")
    shutil.copytree(args.kits[3], gather_intel, symlinks=True)
    standalone("OFF", "-DNEMI_FLEDGE_COMMUNITY_KIT=")
    pin(gather_intel)
    independent(standalone, verify, (gather_arm, gather_intel), args.kits[0])
    standalone("OFF", f"-DNEMI_FLEDGE_COMMUNITY_KIT:PATH={gather_intel}")
    standalone("ON", "-DNEMI_FLEDGE_COMMUNITY_KIT=", "-DCMAKE_OSX_ARCHITECTURES=arm64;x86_64")
    if args.compile:
        binary = build_host(build, env)
        if args.native:
            compare({"fledge": binary, "native": args.native.resolve(strict=True)}, work / "compare", args.mode)

    gather_intel.with_suffix(".sha256").rename(work / "independent pin")
    for kit in args.kits[:2]:
        shutil.copytree(kit, root / kit.name, symlinks=True)
        pin(root / kit.name)
    configure("OFF", "-DCMAKE_OSX_ARCHITECTURES=x86_64;arm64", "-UNEMI_NATIVE_DIR")
    pin(gather_intel)
    configure("ON")
    verify()
    if args.compile:
        binary = build_host(build, env)
        checks = work / "slices"
        checks.mkdir()
        universal.check(binary, args.mode, checks)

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
