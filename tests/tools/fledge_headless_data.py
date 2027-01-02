"""CMake automatic selection for projects outside the engine repository."""
import argparse
import json
import os
import time
from pathlib import Path
import subprocess
import sys
import tempfile

from fledge_headless_actor_content import pack


def fixture(root):
    root.mkdir()
    (root / "maps").mkdir()
    (root / "game.json").write_text('// player project\n' + json.dumps({
        "rules": "my rules.json", "maps": [{"file": "maps/a.json"}, {"file": "maps/b.json"}]}))
    (root / "my rules.json").write_text(json.dumps({
        "types": {"hall": {"structure": {"footprint": [2, 2]}, "health": {"max": 500}}}}))
    for name in ("a", "b"):
        (root / f"maps/{name}.json").write_text(json.dumps({
            "size": [32, 32], "players": [{"team": 1}, {"team": 2}],
            "entities": [{"type": "hall", "pos": [3, 3], "owner": 1},
                         {"type": "hall", "pos": [20, 10], "owner": 2}]}))


def compose(root):
    rules = root / "my rules.json"
    fragments = root / "parts"
    fragments.mkdir()
    (fragments / "units.json").write_bytes(rules.read_bytes())
    (fragments / "base.json").write_text('// composed rules\n{"include":"units.json"}')
    (fragments / "victory.json").write_text('{"victory":{"mode":"survive","seconds":60}}')
    rules.write_text('{"include":["parts/base.json","parts/victory.json"]}')


def view_inputs(base, repo):
    # Exercise invalid edits on an isolated project, never the demo sources.
    sys.path.insert(0, str(repo))
    try:
        from tools.fledge import headless_data
    finally:
        sys.path.pop(0)
    demo = base.resolve() / "voce-speech"
    fixture(demo)
    scripts = demo / "scripts"
    (scripts / "view").mkdir(parents=True)
    view = "scripts/view/speech.fdg"
    (demo / view).write_text("// view")
    rules = demo / "rules.json"
    rules.write_text(json.dumps({"viewScripts": [view]}))
    manifest = demo / "game.json"
    manifest.write_text(json.dumps({"module": "game", "rules": "rules.json",
                                    "maps": [{"file": "maps/a.json"}, {"file": "maps/b.json"}]}))

    def rejected(**options):
        try:
            headless_data.inputs(demo, view_only=True, **options)
        except ValueError:
            return
        raise AssertionError("accepted an unapproved demo or extension")

    if view not in headless_data.inputs(demo, view_only=True):
        raise AssertionError("view script missing from dependencies")
    second = demo / "maps/b.json"
    second.write_text('{"scripts":["scripts/logic.lua"]}')
    rejected()
    second.write_text("{}")
    rules.write_text('{"viewScripts":["scripts/view/another.fdg"]}')
    rejected()
    rules.write_text(json.dumps({"viewScripts": [view]}))
    extra = "scripts/view/another.fdg"
    (demo / extra).write_text("// second")
    rejected()
    second.write_text(json.dumps({"viewScripts": [view, extra]}))
    if extra not in headless_data.inputs(demo, view_only=True):
        raise AssertionError("second map view missing from dependencies")
    (demo / extra).write_text('require("logic")')
    rejected()
    # A Fledge view may mention Lua syntax without requesting another file.
    (demo / extra).write_text('// require("missing")')
    assert extra in headless_data.inputs(demo, view_only=True, interpreter=True)
    (demo / extra).write_text("// restored")
    clean = rules.read_bytes()
    for doc in ('{"scripts":["other.lua"],"scripts":[]}', '{"scripts":false}',
                '{"viewScripts":null}', '{"viewScripts":[],"viewScripts":["scripts/view/speech.fdg"]}'):
        rules.write_text(doc)
        rejected(interpreter=True)
    rules.write_bytes(clean)
    unlisted = demo / "maps/hidden.json"
    unlisted.write_text('{"scripts":["scripts/logic.lua"]}')
    rejected()
    unlisted.write_text("{}")
    # Script.cpp embeds view sources, including transitive requires, but
    # never registers them as simulation hooks. Cycles must terminate.
    nested = scripts / "view/ui"
    nested.mkdir()
    entry = nested / "screen.lua"
    helper = nested / "helper.lua"
    entry.write_text("return require('view.ui.helper')")
    helper.write_text('return require "scripts/view/ui/screen.lua"')
    second.write_text(json.dumps({"viewScripts": [extra, "scripts/view/ui/screen.lua"]}))
    expected = {"scripts/view/ui/screen.lua", "scripts/view/ui/helper.lua"}
    if not expected.issubset(headless_data.inputs(demo, view_only=True)):
        raise AssertionError("missing nested view input")
    rejected(interpreter=True)
    for required in ("view.ui.missing", "scripts/view/../logic.lua", "outside"):
        helper.write_text(f'return require("{required}")')
        rejected()
    helper.write_text("return {}")
    (nested / "unused.lua").write_text("return {}")
    rejected()
    (nested / "unused.lua").rename(base / "unused.lua")
    (scripts / "extra.lua").write_text("-- unrelated")
    rejected()


def exercise(base, source):
    project, build = base / "custom game", base / "build"
    fixture(project)

    def verify(expected, *args):
        p = subprocess.run(["cmake", *args], text=True, capture_output=True, timeout=90)
        if p.returncode:
            raise AssertionError(p.stderr[-500:])
        actual = (build / "selection.txt").read_text()
        if actual != expected:
            raise AssertionError((expected, actual))

    def configure(expected, *extra):
        verify(expected, "-S", Path(__file__).with_name("fledge_headless_targets"), "-B", build,
               "-DEXPECT=TRACK", f"-DNEMI_CONTENT_DIR={project}", f"-DNEMI_FLEDGE_SOURCE={source}", *extra)

    # Check local view dependencies independently of project names. Configure
    # their real manifests and exercise the same-time build guard too.
    repo = Path(__file__).resolve().parents[2]
    view_inputs(base, repo)
    external = base / "external game"
    fixture(external)
    views = external / "scripts/view"
    views.mkdir(parents=True)
    (views / "scene.fdg").write_text("// local view")
    (external / "maps/b.json").write_text('{"viewScripts":["scripts/view/scene.fdg"]}')
    pack(external, False)
    configure("ON", f"-DNEMI_CONTENT_DIR={external}", "-DNEMI_NATIVE_DIR=")
    verify("ON", "--build", build, "--target", "nemi_headless_data_check")
    (views / "scene.fdg").write_text('require("view.hud")')
    (views / "hud.lua").write_text("return {}")
    pack(external, True)
    manifest = external / "game.json"
    original_game = manifest.read_bytes()
    actor = json.loads(original_game.split(b"\n", 1)[1])
    actor["module"] = "actor"
    manifest.write_text(json.dumps(actor))
    actor_map = external / "maps/b.json"
    view_map = actor_map.read_bytes()
    for mode in ("deterministic", "float"):
        configure("ON", f"-DNEMI_CONTENT_DIR={external}", f"-DNEMI_NUMERIC_MODE={mode}")
        verify("ON", "--build", build, "--target", "nemi_headless_data_check")
        stamp = actor_map.stat().st_mtime_ns
        actor_map.write_text('{"scripts":["scripts/view/scene.fdg"]}')
        os.utime(actor_map, ns=(stamp, stamp))
        stale = subprocess.run(["cmake", "--build", build, "--target", "nemi_headless_data_check"],
                               capture_output=True, timeout=90)
        if not stale.returncode or b"Project inputs changed" not in stale.stderr:
            raise AssertionError("actor view admission ignored a simulation script")
        configure("OFF", f"-DNEMI_CONTENT_DIR={external}")
        actor_map.write_bytes(view_map)
    manifest.write_bytes(original_game)
    native = external / "native"
    native.mkdir()
    (native / "project_native.fdg").write_bytes((repo / "tests/fledge/pulse/native/project_native.fdg").read_bytes())
    configure("ON", f"-DNEMI_CONTENT_DIR={external}")
    verify("ON", "--build", build, "--target", "nemi_headless_data_check")
    (native / "CMakeLists.txt").write_text("# custom native factory")
    configure("OFF", f"-DNEMI_CONTENT_DIR={external}")
    native.rename(base / "external-native")
    (views / "unexpected.lua").write_text("-- unexpected")
    configure("OFF", f"-DNEMI_CONTENT_DIR={external}")
    for name in ("client-command-controls", "material-techniques", "model-triplanar", "voce-speech"):
        actual = repo / "demos" / name
        for mode in ("deterministic", "float"):
            configure("ON", f"-DNEMI_CONTENT_DIR={actual}", "-DNEMI_NATIVE_DIR=", f"-DNEMI_NUMERIC_MODE={mode}")
        verify("ON", "--build", build, "--target", "nemi_headless_data_check")
        configure("OFF", f"-DNEMI_CONTENT_DIR={actual}", "-DNEMI_NATIVE_DIR=custom")
    configure("ON", "-DNEMI_NATIVE_DIR=", "-DNEMI_NUMERIC_MODE=deterministic")

    configure("ON", "-DNEMI_NUMERIC_MODE=float")
    configure("OFF", "-DNEMI_NATIVE_DIR=custom")
    configure("ON", "-DNEMI_NATIVE_DIR=", "-DNEMI_NUMERIC_MODE=deterministic")
    # The second map changes after configuration. Even a normal build must
    # reconsider the target before the first run with the new Lua rules.
    second = project / "maps/b.json"
    original = second.read_text()
    # Generation on a non-default map must keep the original template
    # tracked. An unchanged mtime must not hide a new unbound script.
    template = project / "layout.json"
    template.write_text(original)
    request = {"preset": "field", "seed": "match", "players": 2, "params": {"size": [36, 24]}}
    second.write_text(json.dumps({"generate": request}))
    configure("ON")
    for bad in ("../layout.json", "absent.json", "maps/b.json"):
        second.write_text(json.dumps({"generate": dict(request, template=bad)}))
        configure("OFF")
    second.write_text(json.dumps({"generate": dict(request, template="layout.json")}))
    configure("ON")
    verify("ON", "--build", build, "--target", "nemi_headless_data_check")
    time_before = template.stat().st_mtime_ns
    template.write_text('{"scripts":["logic.lua"]}')
    os.utime(template, ns=(time_before, time_before))
    stale = subprocess.run(["cmake", "--build", build, "--target", "nemi_headless_data_check"],
                           capture_output=True, text=True, timeout=90)
    if stale.returncode == 0 or "Project inputs changed" not in stale.stderr:
        raise AssertionError("same-time template edit escaped the build check")
    configure("OFF")
    template.write_text(original)
    second.write_text(original)
    configure("ON")
    stamp = second.stat().st_mtime_ns
    second.write_text('{"scripts":["logic.lua"]}')
    os.utime(second, ns=(stamp, stamp))
    stale = subprocess.run(["cmake", "--build", build, "--target", "nemi_headless_data_check"],
                           capture_output=True, text=True, timeout=90)
    if stale.returncode == 0 or "Project inputs changed" not in stale.stderr:
        raise AssertionError("same-time Lua edit escaped the build check")
    # Give a normal edit a distinct modification time even on two-second filesystems.
    time.sleep(2.1)
    second.touch()
    verify("OFF", "--build", build, "--target", "selection_check")
    second.write_text(original)
    configure("ON")
    rules = project / "my rules.json"
    original_rules = rules.read_bytes()
    for text in ('{"include":"more.json"}', '{"nativeModules":[{"id":"extra"}]}',
                 '{"viewScripts":["logic.lua"]}', '{'):
        rules.write_text(text)
        configure("OFF")
    rules.write_bytes(original_rules)
    compose(project)
    configure("ON")
    unit = project / "parts/units.json"
    original_unit = unit.read_bytes()
    stamp = unit.stat().st_mtime_ns
    unit.write_text('{"scripts":["missing.lua"]}')
    os.utime(unit, ns=(stamp, stamp))
    # Exercise the build-time guard without relying on timestamp resolution.
    check = [sys.executable, "-B", "-m", "tools.fledge.headless_data", project, "--check"]
    if not subprocess.run(check, cwd=repo, capture_output=True).returncode:
        raise AssertionError("untracked script in included rules was accepted")
    time.sleep(2.1)
    unit.touch()
    verify("OFF", "--build", build, "--target", "selection_check")
    for value in ("base.json", "../maps/a.json", "absent.json", [42], {"file": "units.json"}):
        unit.write_text(json.dumps({"include": value}))
        if not subprocess.run(check, cwd=repo, capture_output=True).returncode:
            raise AssertionError("invalid dependency accepted")
    unit.write_bytes(original_unit)
    configure("ON")
    rules.write_text("{}")
    manifest = project / "game.json"
    original = manifest.read_text()
    for entry in ("../outside.json", "maps/missing.json", "x;y.json"):
        manifest.write_text(json.dumps({"rules": "my rules.json", "maps": [{"file": entry}]}))
        configure("OFF")
    manifest.write_text(original)
    configure("ON")
    # Explicit project rules are shared by every map. Reject an unbound
    # script, a new map entry point or a missing imported source file.
    scripts = project / "scripts"
    scripts.mkdir()
    (scripts / "logic.lua").write_text("-- test")
    rules.write_text('{"scripts":["scripts/logic.lua"]}')
    pack(project, True)
    binding = repo / "tests/fledge/rules/lab_rules.fdg"
    configure("OFF")
    configure("ON", f"-DNEMI_FLEDGE_RULES={binding}")
    verify("ON", "--build", build, "--target", "nemi_headless_data_check")
    rules.write_text('{"include":"parts/base.json"}')
    unit.write_text('{"scripts":["scripts/logic.lua"]}')
    configure("ON")
    verify("ON", "--build", build, "--target", "nemi_headless_data_check")
    unit.write_text('{"scripts":["scripts/missing.lua"]}')
    configure("OFF")
    unit.write_text('{"scripts":["scripts/logic.lua"]}')
    second.write_text('{"scripts":["scripts/logic.lua"]}')
    configure("OFF")
    configure("OFF", "-DNEMI_FLEDGE_RULES_MAP=maps/not-listed.json")
    configure("ON", "-DNEMI_FLEDGE_RULES_MAP=maps/b.json")
    verify("ON", "--build", build, "--target", "nemi_headless_data_check")
    rules.write_text("{}")
    configure("OFF")
    first = project / "maps/a.json"
    old_first = first.read_bytes()
    first.write_bytes(second.read_bytes())
    configure("ON")
    (scripts / "extra.lua").write_text("-- extra")
    first.write_text('{"scripts":["scripts/extra.lua","scripts/logic.lua"]}')
    second.write_text('{"scripts":["scripts/logic.lua","scripts/extra.lua"]}')
    configure("OFF")
    index = base / "ports.json"
    (base / "one.fdg").write_bytes(binding.read_bytes())
    (base / "two.fdg").write_bytes(binding.read_bytes())
    index.write_text('{"maps/a.json":"one.fdg","maps/b.json":"two.fdg"}')
    configure("OFF", f"-DNEMI_FLEDGE_RULES={index}")
    configure("ON", "-DNEMI_FLEDGE_RULES_MAP=")
    verify("ON", "--build", build, "--target", "nemi_headless_data_check")
    stamp = index.stat().st_mtime_ns
    index.write_text('{"maps/a.json":"two.fdg","maps/b.json":"one.fdg"}')
    os.utime(index, ns=(stamp, stamp))
    stale = subprocess.run(["cmake", "--build", build, "--target", "nemi_headless_data_check"],
                           capture_output=True, text=True, timeout=90)
    if stale.returncode == 0 or "Project inputs changed" not in stale.stderr:
        raise AssertionError("same-time registration change escaped the build check")
    configure("ON")
    verify("ON", "--build", build, "--target", "nemi_headless_data_check")
    configure("OFF", f"-DNEMI_FLEDGE_RULES={binding}")
    first.write_bytes(old_first)
    second.write_text(original)
    configure("OFF", "-DNEMI_FLEDGE_RULES_MAP=")
    rules.write_text('{"scripts":["scripts/missing.lua"]}')
    configure("OFF")
    (project / "content.rpak").rename(base / "bound.rpak")
    scripts.rename(base / "scripts")
    rules.write_text("{}")
    configure("ON", "-DNEMI_FLEDGE_RULES=")
    pack(project, False)
    configure("ON")
    archive = project / "content.rpak"
    for module in ("game", "voxel"):
        manifest.write_text(json.dumps({**json.loads(original.split("\n", 1)[1]), "module": module}))
        for split in (False, True):
            pack(project, split)
            configure("ON")
            verify("ON", "--build", build, "--target", "nemi_headless_data_check")
        content = archive.read_bytes()
        stamp = archive.stat().st_mtime_ns
        for offset, value in ((0, 0), (4, 3), (8, 2), (8, 4), (8, 8), (8, 12), (8, 16),
                              (12, 0xffffffff), (16, len(content)), (24, 0), (32, 0)):
            archive.write_bytes(content[:offset] + value.to_bytes(4, "little") + content[offset + 4:])
            os.utime(archive, ns=(stamp, stamp))
            if not subprocess.run(check, cwd=repo, capture_output=True).returncode:
                raise AssertionError((module, "accepted invalid pack header", offset, value))
        archive.write_bytes(content)
        other = base / (module + ".rpak")
        archive.rename(other)
        if os.name == "posix":  # Windows symlinks may require elevated privileges.
            archive.symlink_to(other)
            configure("OFF")
            archive.rename(base / (module + "-link.rpak"))
    pack(project, False)
    manifest.write_text(json.dumps({**json.loads(original.split("\n", 1)[1]), "module": "actor"}))
    configure("ON")
    pack(project, True)
    configure("ON")
    verify("ON", "--build", build, "--target", "nemi_headless_data_check")
    archive = project / "content.rpak"
    content = archive.read_bytes()
    stamp = archive.stat().st_mtime_ns
    for flags in (4, 8, 12, 16):
        archive.write_bytes(content[:8] + flags.to_bytes(4, "little") + content[12:])
        os.utime(archive, ns=(stamp, stamp))
        if not subprocess.run(check, cwd=repo, capture_output=True).returncode:
            raise AssertionError("unsupported actor pack was accepted")
    configure("OFF")
    archive.write_bytes(b"RPAK")
    configure("OFF")
    archive.rename(base / "short.rpak")
    manifest.write_text(original)
    configure("ON")
    time.sleep(2.1)
    (project / "native").mkdir()
    ai = project / "native/project_ai.fdg"
    ai.write_bytes((repo / "engine/fledge/project_ai.fdg").read_bytes())
    configure("ON")
    verify("ON", "--build", build, "--target", "nemi_headless_data_check")
    if not subprocess.run([*check, "--installer"], cwd=repo, capture_output=True).returncode:
        raise AssertionError("AI was mistaken for a native installer")
    # Make must see a newer VerifyGlobs stamp for the automatic rebuild.
    # The direct --check probes below separately exercise stale bindings.
    time.sleep(2.1)
    installer = project / "native/project_native.fdg"
    pulse = Path(__file__).resolve().parents[1] / "fledge/pulse"
    installer.write_bytes((pulse / "native/project_native.fdg").read_bytes())
    rules.write_bytes((pulse / "rules.json").read_bytes())
    if not subprocess.run([*check, "--ai"], cwd=repo, capture_output=True).returncode:
        raise AssertionError("AI-only build accepted a new installer")
    if not subprocess.run([*check, "--installer"], cwd=repo, capture_output=True).returncode:
        raise AssertionError("installer-only build accepted an additional AI")
    # Even when CMake misses the directory change, an old unbound build
    # must refuse the new project.
    stale = subprocess.run([sys.executable, "-B", "-m", "tools.fledge.headless_data", project, "--check"],
                           cwd=pulse.parents[2], capture_output=True, text=True, timeout=30)
    if stale.returncode == 0 or "Project inputs changed" not in stale.stderr:
        raise AssertionError("unbound build accepted a project installer")
    verify("ON", "--build", build, "--target", "nemi_headless_data_check")
    configure("ON", "-DNEMI_NUMERIC_MODE=float")
    configure("OFF", "-DNEMI_NATIVE_HOT_RELOAD=ON")
    configure("ON", "-DNEMI_NATIVE_HOT_RELOAD=OFF")
    ai.rename(base / "ai.fdg")
    configure("ON")
    verify("ON", "--build", build, "--target", "nemi_headless_data_check")
    time.sleep(2.1)
    (project / "native/CMakeLists.txt").write_text("# custom factory\n")
    verify("OFF", "--build", build, "--target", "selection_check")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        exercise(Path(temp), args.source)
    print("custom project AUTO and input changes OK")
