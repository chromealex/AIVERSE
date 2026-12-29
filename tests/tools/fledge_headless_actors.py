"""Cross-load one second of each actor template with the native and Fledge runners."""
import argparse
import re
import subprocess
import tempfile
from pathlib import Path


def compare(native, fledge, templates, root):
    def run(program, project, seconds, *args):
        process = subprocess.run(
            [program, "--project", project, "--seed", "7", "--max-seconds", str(seconds), *args],
            cwd=root, text=True, capture_output=True, timeout=120, check=True,
        )
        result = re.fullmatch(r"Result: winner=(-?\d+) ticks=(\d+) sim=\d+ ms\nChecksum: (\d+)\n", process.stdout)
        assert result, (project.name, process.stdout, process.stderr)
        return result.groups()

    for name in ("fps_training", "fps_arena", "fps_tactical", "fps_survival", "racing"):
        project = templates / name
        saves = [root / (name + ext) for ext in (".native", ".fledge")]
        before = [run(exe, project, 1, "--verify-restore-at", "0", "--verify-restore-ticks", "3",
                      "--save", save, "--save-at", "1")
                  for exe, save in zip((native, fledge), saves)]
        assert before[0] == before[1], (name, before)
        assert saves[0].stat().st_size and saves[0].read_bytes() == saves[1].read_bytes(), name
        after = [run(exe, project, 2, "--load", save)
                 for exe, save in zip((native, fledge), reversed(saves))]
        assert after[0] == after[1] and int(after[0][1]) == 2 * int(before[0][1]), (name, after)
        print(name, before[0][2], after[0][2])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ("native", "fledge", "templates"):
        parser.add_argument(key, type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        compare(args.native.resolve(), args.fledge.resolve(), args.templates.resolve(), Path(tmp))
