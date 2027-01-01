"""Automatic fixed and float lab selection and stale-input rejection."""
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

from fledge_headless_binding import LAB
from fledge_legacy_lab import materialize

sys.path.insert(0, str(LAB.parents[3]))
from tools.fledge.build_battle import _document


def test_auto(base, compiler):
    repo = LAB.parents[3]
    build = base / "selection"

    def select(project, mode, expected="ON"):
        subprocess.run(["cmake", "-S", repo / "tests/tools/fledge_headless_targets",
                        "-B", build, f"-DNEMI_CONTENT_DIR={project}", "-DEXPECT=TRACK",
                        f"-DNEMI_FLEDGE_SOURCE={compiler}", f"-DNEMI_NUMERIC_MODE={mode}"],
                       check=True, stdout=subprocess.DEVNULL)
        assert (build / "selection.txt").read_text() == expected, (project.name, mode)

    def check(project, expected, *flags):
        p = subprocess.run([sys.executable, "-B", "-m", "tools.fledge.headless_data", project,
                            *flags, "--check"], cwd=repo, capture_output=True)
        assert p.returncode == expected, p.stderr
        if expected:
            assert b"Project inputs changed" in p.stderr

    from fledge_headless_actors import shared_documents
    actor = base / "actor"
    actor.mkdir()
    docs = shared_documents()
    for name in ("rules.json", "map.json"):
        docs[name].pop("scripts", None)
    for name, doc in docs.items():
        (actor / name).write_text(json.dumps(doc), encoding="utf-8")
    for module in ("actor", "game"):
        manifest = {**docs["game.json"], "module": module}
        (actor / "game.json").write_text(json.dumps(manifest), encoding="utf-8")
        # A game without world-space data is an ordinary grid match.
        missing_fields = ("size", "spawns", "colliders") if module == "actor" else ("size",)
        for owner in ("rules.json", "map.json"):
            (actor / owner).write_text(json.dumps({**docs[owner], "fledgeRules": ["bench"]}), encoding="utf-8")
            check(actor, 0)
            for mode in ("deterministic", "float"):
                select(actor, mode)
            active = json.loads((actor / "map.json").read_text())
            for missing in missing_fields:
                (actor / "map.json").write_text(json.dumps({k:v for k,v in active.items() if k != missing}))
                check(actor, 1)
            select(actor, "deterministic", "OFF")
            (actor / "map.json").write_text(json.dumps(active))
            rules = json.loads((actor / "rules.json").read_text())
            (actor / "rules.json").write_text(json.dumps({**rules, "voxelGame": {}}))
            check(actor, 1)
            del rules["types"]
            (actor / "rules.json").write_text(json.dumps(rules))
            check(actor, 1)
            for name in ("rules.json", "map.json"):
                (actor / name).write_text(json.dumps(docs[name]), encoding="utf-8")

    (actor / "game.json").write_text(json.dumps({**docs["game.json"], "module": "voxel"}))
    (actor / "rules.json").write_text(json.dumps({**docs["rules.json"], "fledgeRules": ["bench"]}))
    check(actor, 1)
    select(actor, "deterministic", "OFF")

    direct = base / "direct"
    shutil.copytree(LAB, direct)
    root = materialize(base / "legacy_lab")
    for suffix, name in (("", "lab"), ("bench", "bench")):
        project = direct / suffix
        rules = project / "rules.json"
        original = rules.read_bytes()
        doc = _document(rules)
        assert doc["fledgeRules"] == [name] and not doc.get("scripts")
        assert not list(project.rglob("*.lua"))
        flags = ["--view-only"] if (project / "scripts").is_dir() else []
        check(project, 0, *flags)
        for mode in ("deterministic", "float"):
            select(LAB / suffix, mode)
            select(root / suffix, mode)
            select(project, mode)
            # Changing just the registration must invalidate this build.
            rules.write_text(json.dumps({**doc, "fledgeRules": [name, name]}), encoding="utf-8")
            check(project, 1, *flags)
            select(project, mode, "OFF")
            rules.write_bytes(original)
            select(project, mode)

    def verify(expected):
        check(root, expected, "--bound", "--lab")

    verify(0)
    for name in ("scripts/fire.lua", "scripts/lib/grid.lua", "rules.json"):
        path = root / name
        original = path.read_bytes()
        if name == "rules.json":
            path.write_bytes(original.replace(b"scripts/fire.lua", b"scripts/bounty.lua"))
        else:
            path.write_bytes(original + b"\n-- changed")
        verify(1)
        path.write_bytes(original)
    for eol in (b"\n", b"\r\n"):
        for path in (root / "scripts").rglob("*.lua"):
            path.write_bytes(path.read_bytes().replace(b"\r\n", b"\n").replace(b"\n", eol))
        verify(0)
    root = root / "bench"
    verify(0)
    # The manifest lists only n1000_read. The CLI accepts all benchmark maps.
    for name in ("scripts/bench.lua", "maps/n100_order.json"):
        path = root / name
        original = path.read_bytes()
        path.write_bytes(original + b"\n-- changed" if name.endswith(".lua")
                         else b'{"scripts":["scripts/bench.lua"]}')
        verify(1)
        path.write_bytes(original)
    verify(0)
    root = root.parent
    (root / "scripts/extra.lua").write_text("-- extra")
    verify(1)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as temp:
        test_auto(Path(temp).resolve(), sys.argv[1])
    print("lua_lab AUTO selection and stale inputs OK")
