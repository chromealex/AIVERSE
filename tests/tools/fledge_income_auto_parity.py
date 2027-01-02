"""Compare the stock Income C++ registration with a generic AUTO headless."""
import argparse
import json
from pathlib import Path
import re
import shutil
import statistics
import subprocess
import tempfile
import time

from fledge_headless_examples import check

ROOT = Path(__file__).resolve().parents[2]


def exercise(native, standalone, folder, repeats):
    project = folder / "Income"
    registry = project / "native"
    registry.mkdir(parents=True)
    pulse = ROOT / "tests/fledge/pulse"
    for name in ("game.json", "map.json"):
        shutil.copyfile(pulse / name, project / name)
    rules = json.loads((pulse / "rules.json").read_text())
    rules["nativeModules"] = [{"id": "income", "config": {"amount": 9}}]
    rules["resources"] = {"gold": {"kind": "stock", "start": 0}}
    (project / "rules.json").write_text(json.dumps(rules))
    sample = ROOT / "examples/native/income"
    for source in (sample / "CMakeLists.txt", sample / "Income.cpp", sample / "income.twin.fdg"):
        shutil.copyfile(source, registry / source.name)

    for legacy in (False, True):
        if legacy:
            shutil.copyfile(ROOT / "tests/livepatch/twins/income.twin.lua", registry / "income.twin.lua")
        output = folder / ("both" if legacy else "fdg")
        output.mkdir()
        check([native, standalone], project.name, "", None, output, root=folder, seconds=60)
        # Compare every sampled checksum before measuring the uninstrumented run.
        args = ["--project", project, "--quiet", "--seed", "7", "--max-seconds", "60"]
        samples = [[], []]
        for i in range(repeats + 1):
            for j in (i % 2, 1 - i % 2):
                extra = [] if i else ["--checksum-log", f"{j}.log"]
                start = time.perf_counter_ns()
                run = subprocess.run([(native, standalone)[j], *args, *extra], cwd=output,
                                     capture_output=True, text=True, timeout=60, check=True)
                elapsed = (time.perf_counter_ns() - start) / 1e6
                sums = re.findall(r"^Checksum: ([a-f0-9]{16})$", run.stdout, re.M)
                if i == 0 and j == 0:
                    expected = sums
                assert len(sums) == 1 and sums == expected, sums
                if i:
                    samples[j].append(elapsed)
            if not i:
                original = (output / "0.log").read_text().splitlines()
                other = (output / "1.log").read_text().splitlines()
                assert original[1:] == other[1:] and original[-1] == "1200 " + expected[0]
        if repeats:
            old, new = map(statistics.median, samples)
            print(f"Lua file {legacy}, {repeats} paired medians, native {old:.3f} ms, AUTO {new:.3f} ms")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("original", type=Path)
    parser.add_argument("standalone", type=Path)
    parser.add_argument("--repeat", type=int, default=11)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        exercise(args.original.resolve(strict=True), args.standalone.resolve(strict=True),
                 Path(work), args.repeat)
