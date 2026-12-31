"""Compare two Release nemi_headless binaries on the same host and workload.

Pass the native runner first. Use matching CMake Release builds on the same
host. Use the same commit for a runner switch, and a pre-migration native
build to distinguish bridge overhead. A slower case or changed match fails.
"""
import argparse
from dataclasses import dataclass
import json
import math
from pathlib import Path
import re
from statistics import median, mean
import subprocess
import tempfile


@dataclass(frozen=True)
class Sample:
    ticks: tuple
    loop_ms: int
    signature: tuple


def parse(stdout, timing, log):
    rows = [tuple(map(int, row.split())) for row in timing.splitlines()]
    result = re.search(r"^Result: (.+?) +sim=(\d+) ms ", stdout, re.M)
    final = re.search(r"^Checksum: ([a-f0-9]{16})$", stdout, re.M)
    if not result or not final or not rows or int(result[2]) <= 0:
        raise ValueError("missing or too short simulation")
    if any(len(row) != 2 or row[0] != i or row[1] < 0 for i, row in enumerate(rows, 1)):
        raise ValueError("missing or unordered tick times")
    if not log.startswith("# tickRate ") or log.splitlines()[-1] != f"{len(rows)} {final[1]}":
        raise ValueError("missing or inconsistent checkpoint log")
    # Keep every tick, including the first step, orders and periodic work.
    ticks = tuple(us for _, us in rows)
    if not sum(ticks):
        raise ValueError("timer resolution insufficient")
    return Sample(ticks, int(result[2]), (result[1], log))


def measure(runner, project, name, args):
    with tempfile.TemporaryDirectory() as tmp:
        cmd = [runner, "--project", project, "--quiet", "--seed", str(args.seed),
               "--workers", str(args.workers), "--max-seconds", str(args.seconds),
               "--checksum-log", "sums"]
        if name:
            cmd.extend(["--map", name])

        def invoke(*extra):
            p = subprocess.run([*cmd, *extra], cwd=tmp, capture_output=True, text=True, timeout=args.timeout)
            if p.returncode:
                raise RuntimeError(f"runner failed with status {p.returncode}")
            return p.stdout, (Path(tmp) / "sums").read_text()

        # Native formats tick samples after the loop. Fledge currently
        # formats them inside it. Time the regular loop without either probe.
        stdout, log = invoke()
        traced, sums = invoke("--tick-times", "ticks")
        timing = (Path(tmp) / "ticks").read_text()
        plain = parse(stdout, timing, log)
        if plain.signature != parse(traced, timing, sums).signature:
            raise ValueError("timing changed the match")
        return plain


def compare(pair, repeats):
    series = [[], []]
    reference = None
    for i in range(repeats + 1):
        for side in ((1, 0) if i % 2 == 0 else (0, 1)):
            sample = pair(side)
            if reference is None:
                reference = sample.signature
            if sample.signature != reference:
                raise ValueError("winner, commands or checkpoint log differs")
            if i:
                series[side].append(sample)

    def stats(runs):
        return dict(step_us=median(mean(s.ticks) for s in runs),
                    p95_us=median(sorted(s.ticks)[math.ceil(.95 * len(s.ticks)) - 1] for s in runs),
                    loop_ms=median(s.loop_ms for s in runs))

    old, new = map(stats, series)
    slower = [key for key in ("step_us", "loop_ms") if new[key] > old[key]]
    return dict(ticks=len(series[0][0].ticks), checksum=reference[1].split()[-1],
                native=old, fledge=new, slower=slower,
                speedup={k: round(old[k] / new[k], 3) for k in ("step_us", "loop_ms")})


def build_settings(cache):
    settings = {}
    for line in cache.splitlines():
        key, sep, value = line.partition("=")
        if sep and ":" in key and not key.startswith(("#", "//")):
            settings[key.split(":")[0]] = value
    if settings.get("CMAKE_BUILD_TYPE") != "Release":
        raise ValueError("use a CMake Release build for both runners")
    required = ("NEMI_NUMERIC_MODE", "CMAKE_C_COMPILER", "CMAKE_C_FLAGS_RELEASE")
    if any(not settings.get(k) for k in required):
        raise ValueError("missing numeric mode or C compiler configuration")
    # The C-only entry returns before enabling C++ or declaring the
    # desktop release-size option. Compare the effective driver flags.
    only = settings.get("NEMI_HEADLESS_ONLY", "").upper() in ("ON", "TRUE", "YES", "1")
    if only:
        settings.setdefault("NEMI_RELEASE_SIZE", "OFF")
        settings["CMAKE_CXX_FLAGS"] = settings.get("CMAKE_C_FLAGS", "")
    elif settings.get("CMAKE_CXX_FLAGS_RELEASE") != settings["CMAKE_C_FLAGS_RELEASE"]:
        raise ValueError("C and C++ Release flags differ")
    result = {k: settings.get(k, "") for k in (*required, "CMAKE_OSX_ARCHITECTURES",
              "CMAKE_C_FLAGS", "CMAKE_CXX_FLAGS", "NEMI_RELEASE_SIZE")}
    if not only:
        result["CMAKE_CXX_COMPILER"] = settings.get("CMAKE_CXX_COMPILER", "")
    return result


def differences(left, right):
    # A C++ compiler identity is comparable only between two desktop builds.
    keys = left.keys() | right.keys()
    if "CMAKE_CXX_COMPILER" not in left or "CMAKE_CXX_COMPILER" not in right:
        keys.discard("CMAKE_CXX_COMPILER")
    return sorted(k for k in keys if left.get(k) != right.get(k))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("native", type=Path)
    parser.add_argument("fledge", type=Path)
    parser.add_argument("project", type=Path)
    parser.add_argument("--map", action="append", dest="maps")
    parser.add_argument("--seconds", type=int, default=10)
    parser.add_argument("--workers", type=int, default=1)
    parser.add_argument("--seed", type=int, default=1)
    parser.add_argument("--repeats", type=int, default=6)
    parser.add_argument("--timeout", type=int, default=300)
    args = parser.parse_args()
    if args.repeats < 4 or args.repeats % 2 or args.seconds <= 0 or args.workers < 0:
        parser.error("use an even count of at least four runs, positive seconds and nonnegative workers")
    runners = [args.native.resolve(strict=True), args.fledge.resolve(strict=True)]
    if runners[0].samefile(runners[1]):
        parser.error("two distinct binaries required")
    configs = [build_settings((path.parent / "CMakeCache.txt").read_text()) for path in runners]
    mismatch = differences(*configs)
    if mismatch:
        parser.error("build settings differ: " + ", ".join(mismatch))
    project = args.project.resolve(strict=True)
    failed = False
    for name in args.maps or [None]:
        report = compare(lambda side: measure(runners[side], project, name, args), args.repeats)
        failed |= bool(report["slower"])
        print(json.dumps(dict(map=Path(name).name if name else "default", seed=args.seed,
                              workers=args.workers, repeats=args.repeats,
                              numeric=configs[0]["NEMI_NUMERIC_MODE"], **report)), flush=True)
    return int(failed)


if __name__ == "__main__":
    raise SystemExit(main())
