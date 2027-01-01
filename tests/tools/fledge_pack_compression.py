"""Compare complete open packs across assetpipe builds and worker counts."""
import argparse
from pathlib import Path
import random
import subprocess
import tempfile


def run(program, work, *args):
    result = subprocess.run([program, *args], cwd=work, capture_output=True, timeout=90)
    if result.returncode:
        raise AssertionError((args, result.returncode, result.stderr[:160]))


def check(root, programs):
    data = root / "game"
    data.mkdir()
    random_bytes = random.Random(44)
    for i in range(90):
        body = random_bytes.randbytes(1024) * (i + 1) if i % 3 else random_bytes.randbytes(4096)
        (data / f"data{i}.bin").write_bytes(body)
    (data / "more.bin").write_bytes((data / "data1.bin").read_bytes())
    (data / "empty").touch()
    cases = {"compressed": [], "stored": ["--store"],
             "split": ["--chunk-size", "64KB", "--base", "data1.bin", "--chunks-dir", "chunks"]}
    for case, options in cases.items():
        baseline = None
        for index, program in enumerate(programs):
            for width in (1, 3, 0):
                work = root / f"{case}-{index}-{width}"
                work.mkdir()
                flags = ["--threads", str(width)] if width else []
                run(program, work, "pack", "-o", "content.rpak", *options, *flags, "../game")
                files = {p.relative_to(work).as_posix(): p.read_bytes()
                         for p in work.rglob("*") if p.is_file() and p.name != ".DS_Store"}
                if baseline is None:
                    baseline = files
                assert files == baseline and "content.rpak" in files, (case, index, width)
                assert (len(files) > 1) == (case == "split")
                for reader in programs:
                    run(reader, work, "verify", "content.rpak")
        print(case, len(baseline), sum(map(len, baseline.values())), flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reference", type=Path)
    parser.add_argument("current", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        check(Path(work), [args.reference.resolve(strict=True), args.current.resolve(strict=True)])
