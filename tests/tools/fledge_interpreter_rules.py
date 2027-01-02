"""Interpreter builds must not load Lua project sources, including legacy pinned ones."""
import argparse
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
LAB = ROOT / "tests/checksums/games/lua_lab"
META = "scripts/wizard/meta_config.json"
STEPS = "scripts/wizard/tutorial_steps.json"
DENIED = "headless: Lua scripts are not supported by the Fledge interpreter"
PROBE = "on('start', function() game.log('isolation-control') end)"


def write(project, path, value):
    target = project / path
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(value if isinstance(value, str) else json.dumps(value), encoding="utf-8")


def game(folder, name, rules=None, scene=None):
    project = folder / name
    write(project, "game.json", {"module": "game", "maps": [{"file": "map.json"}]})
    write(project, "rules.json", {
        "types": {"base": {"health": {"max": 500}, "structure": {"footprint": [1, 1]}}},
        "resources": {"gold": {"start": 7}}, **(rules or {})})
    write(project, "map.json", {
        "size": [16, 16], "players": [{"team": 1}, {"team": 2}],
        "entities": [{"type": "base", "owner": i, "pos": [x, x]} for i, x in [(1, 3), (2, 12)]],
        **(scene or {})})
    return project


def run(exe, project, *args, status=0):
    proc = subprocess.run([exe, "--project", project.name, "--seed", "1", "--workers", "0",
                           "--max-seconds", "2", *args], cwd=project.parent, capture_output=True,
                          text=True, timeout=90)
    assert proc.returncode == status, (project.name, status, proc.returncode, proc.stderr[-240:])
    if status:
        assert "isolation-control" not in proc.stdout and "Result:" not in proc.stdout
        return proc.stderr
    assert "script error" not in (proc.stdout + proc.stderr).lower(), project.name
    return proc.stdout


def refused(exe, project, *args):
    save, replay = (project.parent / (project.name + ext) for ext in (".bad.sav", ".bad.rpl"))
    message = run(exe, project, *args, "--record", replay.name, "--save", save.name, "--save-at", "1", status=2)
    assert DENIED in message and "script not found:" not in message, (project.name, message[:160])
    assert not replay.exists() and not save.exists(), project.name


def verify(exe, project, *args):
    save, replay = (project.parent / (project.name + ext) for ext in (".sav", ".rpl"))
    out = run(exe, project, *args, "--save", save.name, "--save-at", "1", "--record", replay.name,
              "--verify-restore-at", "1", "--verify-restore-ticks", "7")
    for mode in ("snapshot", "serialized", "fresh serialized"):
        assert f"Restore OK ({mode}): 7 per-tick checks, from tick 20" in out, project.name
    checksum, = re.findall(r"^Checksum: [a-f0-9]{16}$", out, re.M)
    assert checksum in run(exe, project, *args, "--load", save.name), project.name
    assert "Replay OK: 40 ticks" in run(exe, project, *args, "--replay", replay.name), project.name
    print(project.name, checksum, "restore, load and replay OK", flush=True)
    return out


def legacy(exe, before, folder):
    name = "scripts/direct.lua"
    for where in ("rules", "map"):
        doc = {"scripts": [name]}
        project = game(folder, where, doc if where == "rules" else {}, doc if where == "map" else {})
        write(project, name, PROBE)
        if before:
            saved, recorded = where + ".sav", where + ".rpl"
            assert "[script t=0] isolation-control" in run(
                before, project, "--save", saved, "--save-at", "1", "--record", recorded)
            for option, path in (("--load", saved), ("--replay", recorded)):
                assert (folder / path).stat().st_size
                assert DENIED in run(exe, project, option, path, status=2)
        refused(exe, project)
    override = "scripts/std/triggers.lua"
    standard = game(folder, "standard", {"scripts": [override]})
    write(standard, override, 'std.period.triggers = 5\nfunction std.triggers(tick) game.log("isolation-control") end')
    if before:
        assert "Checksum:" in run(before, standard)
    refused(exe, standard)
    # A missing legacy source used to fail during embedding. Reject its declaration first.
    for field in ("scripts", "viewScripts"):
        for where in ("rules", "map"):
            doc = {field: ["scripts/missing.lua"]}
            project = game(folder, field + where, doc if where == "rules" else {}, doc if where == "map" else {})
            if before:
                assert "script not found" in run(before, project, status=2)
            refused(exe, project)
    view = game(folder, "view", {"viewScripts": ["scripts/view/panel.lua"]})
    write(view, "scripts/view/panel.lua", "view.on_frame(function() end)")
    if before:
        assert "Checksum:" in run(before, view)
    refused(exe, view)
    for i, path in enumerate((name, override, "scripts/view/a.lua")):
        refused(exe, game(folder, "embedded" + str(i), {"$scriptSources": {path: PROBE}}))
    for i, bad in enumerate(({"scripts": name}, {"viewScripts": [123]}, {"scripts": [False]},
                             {"$scriptSources": [name]}, {"viewScripts": {"path": "a.fdg"}})):
        project = game(folder, f"malformed{i}", bad)
        refused(exe, project)
    # A map override is also a possible source even if the default map was clean.
    extra = game(folder, "override")
    write(extra, "alternate.json", {"scripts": [name]})
    refused(exe, extra, "--map", "alternate.json")
    wizard = game(folder, "wizard-old", {"scripts": ["scripts/wizard/meta_bonus.lua"]},
                  {"scripts": ["scripts/wizard/tutorial.lua"], "initialVars": {"wiz_up_start": 2}})
    for file in ("meta_bonus.lua", "tutorial.lua"):
        path = "scripts/wizard/" + file
        write(wizard, path, (ROOT / "tools/wizard/kit" / path).read_text(encoding="utf-8"))
    write(wizard, "scripts/wizard/meta_config.lua",
          'return {player=1,upgrades={{id="start",resource="gold",amount=50}}}')
    write(wizard, "scripts/wizard/tutorial_steps.lua", 'return {player=1,steps={{text="hi",done={next=true}}}}')
    if before:
        assert "gold=107" in run(before, wizard)
    refused(exe, wizard)


def current(exe, before, folder):
    wizard = game(folder, "wizard-json", {"wizardData": [META]},
                  {"wizardData": [STEPS], "initialVars": {"wiz_up_start": 2}})
    write(wizard, META, {"player": 1, "upgrades": [{"id": "start", "resource": "gold", "amount": 50}]})
    write(wizard, STEPS, {"player": 1, "steps": [{"text": "require('ignored')", "done": {"next": True}}]})
    assert re.findall(r" gold=(\d+)", verify(exe, wizard)) == ["107", "7"]
    saved = (folder / "wizard-json.sav").read_bytes()
    assert b"s" + (7).to_bytes(8, "little") + b"wiz_tut{" in saved
    # Keep outputs off the source tree. With direct rules an accidental Lua require
    # scan would embed std.commands, triggering the simulation override guard.
    lab = shutil.copytree(LAB, folder / "lab")
    verify(exe, lab, "--map", "maps/valley.json")
    view = lab / "scripts/view/lab.fdg"
    view.write_bytes(view.read_bytes() + b"\n// require('std.commands')\n")
    write(lab, "scripts/std/commands.lua", PROBE)
    if before:
        assert "cannot mix fledgeRules with simulation script overrides" in run(
            before, lab, "--map", "maps/valley.json", status=2)
    verify(exe, lab, "--map", "maps/valley.json")


def installed(exe, before, folder, templates):
    sys.path.insert(0, str(ROOT))
    from tools.fledge.migrate_rules import migrate
    for name in ("boss_arena", "perk_arena", "scripted", "extraction"):
        original = shutil.copytree(templates / name, folder / (name + "-legacy"))
        direct = folder / name
        migrate(original, direct)
        assert not list(direct.rglob("*.lua")), name
        if before:
            assert "Checksum:" in run(before, original)
        refused(exe, original)
        verify(exe, direct)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runner", type=Path)
    parser.add_argument("--before", type=Path)
    parser.add_argument("--templates", type=Path)
    options = parser.parse_args()
    runner = options.runner.resolve()
    previous = options.before.resolve() if options.before else None
    with tempfile.TemporaryDirectory(prefix="interpreter-rules-") as directory:
        root = Path(directory)
        legacy(runner, previous, root)
        current(runner, previous, root)
        if options.templates:
            installed(runner, previous, root, options.templates.resolve())
    print("interpreter rule isolation passed")
