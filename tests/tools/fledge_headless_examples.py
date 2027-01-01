"""Check data projects against native results and exchange saves."""
import argparse
from pathlib import Path
import re
import subprocess
import tempfile


EXAMPLES = Path(__file__).resolve().parents[2] / "examples"
# macOS x86_64, native headless, seed 7 at four seconds.
CASES = (
    ("genres/rts/turn-based", "", "8aa4383e189b9af3", "3d8692b823dc9a36"),
    ("projectiles", "maps/demo.json", "a2c52014bccb568f", "66dde0bc71f6544b"),
    ("projectiles", "maps/ballistic.json", "f29a3d377c491b11", "60ed5b35f0af58ae"),
    ("projectiles", "maps/planet.json", "aae5869eb32b4577", "f92cd4decfad7f24"),
    ("world/picture-stones", "", "6401a6fe39bfa7e6", "f5c00ad7ed734e76"),
    ("world/streamed", "", "8632444312707093328", "7489125791456004704"),
    ("meta/forwardtest", "", "6fa4b5d1ece1c8fd", "a17aafa81ac06d75"),
)


def check(programs, project, level, digest, folder, *, root=EXAMPLES, seconds=4):
    args = ["--project", root / project, "--quiet", "--seed", "7", "--max-seconds", str(seconds)]
    if level:
        args.extend(["--map", level])

    def invoke(program, *extra):
        nonlocal digest
        result = subprocess.run([program, *args, *extra], cwd=folder, text=True,
                                capture_output=True, timeout=90)
        sums = re.findall(r"^Checksum: ([a-f0-9]+)$", result.stdout, re.M)
        # Float checks without a same-platform reference compare the
        # resumed simulation with the uninterrupted run on this machine.
        if digest is None and len(sums) == 1 and re.fullmatch(r"[a-f0-9]{16}", sums[0]):
            digest = sums[0]
        if result.returncode or digest is None or sums != [digest]:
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
    parser.add_argument("--numeric-mode", choices=("deterministic", "float"), default="deterministic")
    args = parser.parse_args()
    programs = [p.resolve(strict=True) for p in args.runner]
    for project, level, fixed, floating in CASES:
        with tempfile.TemporaryDirectory() as folder:
            check(programs, project, level, floating if args.numeric_mode == "float" else fixed, Path(folder))


if __name__ == "__main__":
    main()
