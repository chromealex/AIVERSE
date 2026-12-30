"""Check data projects against deterministic native results and exchange saves."""
import argparse
from pathlib import Path
import re
import subprocess
import tempfile


EXAMPLES = Path(__file__).resolve().parents[2] / "examples"
# macOS x86_64, native headless, seed 7 at four seconds.
CASES = (
    ("projectiles", "maps/demo.json", "a2c52014bccb568f"),
    ("projectiles", "maps/ballistic.json", "f29a3d377c491b11"),
    ("projectiles", "maps/planet.json", "aae5869eb32b4577"),
    ("world/picture-stones", "", "6401a6fe39bfa7e6"),
    ("world/streamed", "", "8632444312707093328"),
    ("meta/forwardtest", "", "6fa4b5d1ece1c8fd"),
)


def check(programs, project, level, digest, folder):
    args = ["--project", EXAMPLES / project, "--quiet", "--seed", "7", "--max-seconds", "4"]
    if level:
        args.extend(["--map", level])

    def invoke(program, *extra):
        result = subprocess.run([program, *args, *extra], cwd=folder, text=True,
                                capture_output=True, timeout=90)
        sums = re.findall(r"^Checksum: ([a-f0-9]+)$", result.stdout, re.M)
        if result.returncode or sums != [digest]:
            raise AssertionError((project, level, extra, result.returncode, sums, result.stderr[-250:]))

    for i, program in enumerate(programs):
        invoke(program, "--save", f"{i}.sav", "--save-at", "2",
               "--verify-restore-at", "1", "--verify-restore-ticks", "8")
    for suffix in (".sav", ".sav.ai"):
        if suffix.endswith(".ai") and project == "world/streamed":
            continue
        saves = [(folder / f"{i}{suffix}").read_bytes() for i in range(len(programs))]
        if not saves[0] or any(blob != saves[0] for blob in saves):
            raise AssertionError((project, level, suffix))
    for i, program in enumerate(programs):
        invoke(program, "--load", f"{(i + 1) % len(programs)}.sav")
    print(project, level, digest, "OK", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runner", type=Path, nargs="+")
    programs = [p.resolve(strict=True) for p in parser.parse_args().runner]
    for case in CASES:
        with tempfile.TemporaryDirectory() as folder:
            check(programs, *case, Path(folder))


if __name__ == "__main__":
    main()
