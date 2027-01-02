"""Compare the original headless vault verdicts with a rebuilt host."""
import argparse
import json
from pathlib import Path
import statistics
import subprocess
import sys
import tempfile
import time

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from softlock_fixtures import MAPS, RULES
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools" / "importers"))
from unity_vfx.images import read_png


def project(root):
    (root / "maps").mkdir(parents=True)
    (root / "game.json").write_text(json.dumps({
        "name": "Vault", "id": "com.aiverse.test.vault", "version": "0.1.0", "module": "game",
        "rules": "rules.json", "maps": [{"file": f"maps/{key}.json", "title": key} for key in MAPS]}))
    (root / "rules.json").write_text(json.dumps(RULES))
    for key, value in MAPS.items():
        (root / "maps" / (key + ".json")).write_text(json.dumps(value))


def files(root):
    return {f.relative_to(root).as_posix(): f.read_bytes() for f in root.rglob("*") if f.is_file()}


def check(host, root, name, frames, dest):
    command = [host, "--project", "game", "--map", f"maps/{name}.json", "--quiet",
               "--workers", "0", "--softlock", dest]
    if not frames:
        command.append("--no-frames")
    start = time.perf_counter_ns()
    run = subprocess.run(command, cwd=root, capture_output=True, timeout=90)
    elapsed = (time.perf_counter_ns() - start) / 1e6
    expected = {"stuck": 1, "fixed": 0, "solvable": 0, "unsolvable": 1, "wrong": 2}
    assert run.returncode == expected[name], (name, run.returncode, run.stdout, run.stderr)
    output = files(root / dest)
    if name == "wrong":
        assert b"unknown area" in run.stderr and not output
    else:
        doc = json.loads(output.pop("softlock.json"))
        assert doc["ok"] == (run.returncode == 0)
        links = {f["frame"] for f in doc["findings"] if "frame" in f}
        assert set(output) == links and bool(links) == (frames and bool(doc["findings"]))
        for path, png in output.items():
            assert png.startswith(b"\x89PNG\r\n\x1a\n")
            image = read_png(png)
            output[path] = image.w, image.h, image.rgba
        output["softlock.json"] = doc
    return (run.stdout.replace(dest.encode(), b"OUT"), run.stderr, output), elapsed


def compare(hosts, repeats):
    with tempfile.TemporaryDirectory() as work:
        root = Path(work)
        project(root / "game")
        before = files(root / "game")
        for frames in (False, True):
            times = [[], []]
            for i in range(repeats + 1):
                # Check every map once, then time only the same stuck case.
                for name in (("stuck",) if i else MAPS):
                    outputs = [None, None]
                    for j in (i % 2, 1 - i % 2):
                        dest = f"result-{int(frames)}-{i}-{name}-{j}"
                        outputs[j], cost = check(hosts[j], root, name, frames, dest)
                        if i and name == "stuck":
                            times[j].append(cost)
                    for index, key in enumerate(("stdout", "stderr", "reports and PNGs")):
                        assert outputs[0][index] == outputs[1][index], (name, frames, key)
            print("frames", frames, "matched", len(MAPS), "vaults", flush=True)
            if repeats:
                print("median stuck ms", [round(statistics.median(t), 2) for t in times])
        assert before == files(root / "game")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("hosts", type=Path, nargs=2)
    parser.add_argument("--repeats", type=int, default=0)
    args = parser.parse_args()
    compare([f.resolve() for f in args.hosts], args.repeats)
