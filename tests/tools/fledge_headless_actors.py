"""Cross-load one second of each actor template with the native and Fledge runners."""
import argparse
import json
import sys
import re
import subprocess
import tempfile
from pathlib import Path


def shared_documents():
    # tests/shared_match_test.cpp content() overlays two actors on the grid.
    repo = Path(__file__).resolve().parents[2]
    sys.path.insert(0, str(repo))
    try:
        from tools.pkg.asset_packs import strip_comments
    finally:
        sys.path.pop(0)
    base = repo / "tests/checksums/games/triggerlab"

    def read(name):
        return json.loads(strip_comments((base / name).read_text(encoding="utf-8")))

    rules = read("rules.json")
    rules["actor"] = dict(tickRate=20, snapshotRate=20, maxPlayers=2, worldLimit=128,
                          roundTicks=7200, mode="deathmatch", weapon=dict(intervalTicks=3, reloadTicks=40))
    grid = read("maps/valley.json")
    grid["spawns"] = [[14, 0.01, 30], [14, 0.01, 36]]
    grid["colliders"] = [{"id": 1, "min": [0, -2, 0], "max": [64, 0, 48]}]
    return {"game.json": {"module": "actor", "maps": [{"file": "map.json"}]},
            "map.json": grid, "rules.json": rules}


def compare(native, fledge, templates, root, shared=False):
    def run(program, project, seconds, *args):
        process = subprocess.run(
            [program, "--project", project, "--seed", "7", "--max-seconds", str(seconds), *args],
            cwd=root, text=True, capture_output=True, timeout=120, check=True,
        )
        result = re.fullmatch(r"Result: winner=(-?\d+) ticks=(\d+) sim=\d+ ms\nChecksum: (\d+)\n", process.stdout)
        assert result, (project.name, process.stdout, process.stderr)
        return result.groups()

    projects = [templates / n for n in ("fps_training", "fps_arena", "fps_tactical", "fps_survival", "racing")]
    if shared:
        project = root / "shared_triggerlab"
        project.mkdir()
        for name, doc in shared_documents().items():
            (project / name).write_text(json.dumps(doc, ensure_ascii=False), encoding="utf-8")
        projects.append(project)
    for project in projects:
        name = project.name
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
    parser.add_argument("--shared", action="store_true", help="also check a grid with two actors")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        compare(args.native.resolve(), args.fledge.resolve(), args.templates.resolve(), Path(tmp), args.shared)
