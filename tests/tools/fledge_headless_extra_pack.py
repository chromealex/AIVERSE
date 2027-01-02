"""Loose game and voxel JSON stays authoritative with extra client packs."""
import argparse
import json
from pathlib import Path
import shutil
import statistics
import subprocess
import sys
import tempfile
import time
from unittest.mock import patch

import fledge_headless_actor_content as content

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from tools.fledge.headless_data import inputs
from tools.fledge.build_battle import _document


def compare(programs, templates, root, views=False):
    for name in ("skirmish", "voxel_sandbox"):
        source = templates / name
        project = root / name
        # Copy exactly the loose inputs, retaining the original bytes.
        names = inputs(source)
        for file in names:
            dest = project / file
            dest.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(source / file, dest)
        if views:
            rules = project / "rules.json"
            doc = _document(rules)
            doc["viewScripts"] = ["scripts/view/main.lua"]
            rules.write_text(json.dumps(doc))
            view = project / "scripts/view"
            view.mkdir(parents=True)
            (view / "main.lua").write_text('return require("view.hud")')
            (view / "hud.lua").write_text("return {}")
            names = inputs(project, view_only=True)
            assert "scripts/view/hud.lua" in names
        baseline = None
        for layout in ("loose", "stored", "split"):
            if layout != "loose":
                # Valid archive with deliberately invalid rules. Reading the
                # bundled rules instead of the loose document must fail.
                with patch.object(content, "CELL", b"rules.json"), patch.object(content, "BODY", b"{"):
                    content.pack(project, layout == "split")
                assert set(inputs(project, view_only=views)) == set(names) | {"content.rpak"}
            samples = []
            for _ in range(15):
                start = time.perf_counter_ns()
                inputs(project, view_only=views)
                samples.append(time.perf_counter_ns() - start)
            for i, program in enumerate(programs):
                log = root / f"{name}-{layout}-{i}.log"
                save = log.with_suffix(".sav")
                result = subprocess.run([program, "--project", name, "--seed", "1",
                                         "--max-seconds", "1", "--checksum-log", log.name,
                                         "--save", save.name, "--save-at", "1"],
                                        cwd=root, text=True, capture_output=True, timeout=90)
                assert result.returncode == 0, (name, layout, i, result.stderr[-250:])
                checksum, = [line for line in result.stdout.splitlines() if line.startswith("Checksum:")]
                current = (checksum, log.read_bytes(), save.read_bytes())
                assert all(current), (name, layout, i)
                if baseline is None:
                    baseline = current
                assert baseline == current, (name, layout, i, checksum)
            print(name, layout, checksum, "median input check us", statistics.median(samples) // 1000)
        archive = project / "content.rpak"
        body = archive.read_bytes()
        archive.write_bytes(body[:56] + len(body).to_bytes(8, "little") + body[64:])
        try:
            inputs(project, view_only=views)
        except ValueError:
            pass
        else:
            raise AssertionError("accepted an invalid split table offset")
        archive.write_bytes(body)
        # A pack cannot substitute for an absent loose document.
        (project / "rules.json").rename(project / "moved.json")
        try:
            inputs(project, view_only=views)
        except ValueError:
            continue
        raise AssertionError("a client pack replaced missing loose rules")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ("native", "fledge", "templates"):
        parser.add_argument(key, type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        for views in (False, True):
            compare((args.native.resolve(), args.fledge.resolve()), args.templates.resolve(),
                    Path(temp) / ("views" if views else "plain"), views)
