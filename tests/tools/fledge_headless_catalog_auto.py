"""AUTO must recognize copied simulations, including their imported helpers."""
from pathlib import Path
import json
import os
import shutil
import subprocess
import sys
import tempfile


def shared_actor(project, configure, verify):
    from fledge_headless_actors import shared_documents

    docs = shared_documents()
    docs["game.json"]["maps"].append({"file": "second.json"})
    docs["second.json"] = dict(docs["map.json"])
    script = project / "scripts/tick.lua"
    script.parent.mkdir(parents=True)
    original = "error('loose file must not run')"
    script.write_text(original)

    def replace(path, text):
        stamp = path.stat()
        path.write_text(text)
        os.utime(path, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))

    # ActorRunner never embeds loose scripts. Both declarations refer to
    # the same file and neither its original nor its new body is supported
    # by the ordinary catalog.
    maps = ("map.json", "second.json")
    all_owners = ("rules.json", *maps)
    for owners in (("rules.json",), maps, all_owners):
        for path, doc in docs.items():
            if path in owners:
                doc["scripts"] = ["scripts/tick.lua"]
            else:
                doc.pop("scripts", None)
            (project / path).write_text(json.dumps(doc))
        for mode in ("deterministic", "float"):
            configure("ON", mode)
            verify(True)
            replace(script, "unsupported_registration()")
            verify(True)
            replace(script, original)

    # A cached binding or a catalog kit must never switch to the generic
    # actor path after losing its exact source registration.
    repo = Path(__file__).resolve().parents[2]
    for option in ("--wizard-digest", "--kit-catalog-digest"):
        result = subprocess.run([sys.executable, "-B", "-m", "tools.fledge.headless_data", project,
                                 "--check", "--bound", "--catalog", option, "0" * 64],
                                cwd=repo, capture_output=True)
        assert result.returncode == 1 and b"Project inputs changed" in result.stderr

    # Only the text is irrelevant. Recheck the structural preconditions
    # of the cached selection even if CMake sees no newer dependencies.
    def refused(path, doc):
        file = project / path
        replace(file, json.dumps(doc))
        verify(False)
        replace(file, json.dumps(docs[path]))

    for module in ("game", "voxel"):
        refused("game.json", dict(docs["game.json"], module=module))
    for key in ("size", "spawns", "colliders"):
        refused("second.json", {k: v for k, v in docs["second.json"].items() if k != key})
    rules = docs["rules.json"]
    refused("rules.json", {k: v for k, v in rules.items() if k != "types"})
    refused("rules.json", {**rules, "$scriptSources": {"scripts/tick.lua": original}})
    refused("rules.json", dict(rules, nativeModules=[{"id": "pulse"}]))
    refused("rules.json", dict(rules, voxelGame={}))
    refused("rules.json", {**rules, "$scriptSources": {}})
    refused("second.json", dict(docs["second.json"], fledgeRules=["bench"]))
    manifest = project / "game.json"
    replace(manifest, '{"module":"game",' + json.dumps(docs["game.json"])[1:])
    verify(False)
    replace(manifest, json.dumps(docs["game.json"]))
    verify(True)

    for module in ("game", "voxel"):
        (project / "game.json").write_text(json.dumps(dict(docs["game.json"], module=module)))
        configure("OFF")
    (project / "game.json").write_text(json.dumps(docs["game.json"]))
    wizard = project / "scripts/wizard/meta_config.json"
    wizard.parent.mkdir()
    wizard.write_text("{}")
    (project / "rules.json").write_text(json.dumps(dict(rules, wizardData=["scripts/wizard/meta_config.json"])))
    configure("OFF")
    (project / "rules.json").write_text(json.dumps(rules))
    wizard.parent.rename(project / "wizard")
    configure("ON")
    (project / "scripts/extra.lua").write_text(original)
    configure("OFF")
    (project / "scripts/extra.lua").rename(project / "extra.lua")
    # Isolate the reserved namespace from the extra-file case.
    (project / "scripts/std").mkdir()
    script.rename(project / "scripts/std/tick.lua")
    for path in all_owners:
        (project / path).write_text(json.dumps(dict(docs[path], scripts=["scripts/std/tick.lua"])))
    configure("OFF")


def exercise(base, compiler, templates):
    repo = Path(__file__).resolve().parents[2]
    build = base / "selection"

    def configure(expected, mode="deterministic"):
        subprocess.run(["cmake", "-S", repo / "tests/tools/fledge_headless_targets",
                        "-B", build, "-DEXPECT=TRACK", f"-DNEMI_CONTENT_DIR={project}",
                        f"-DNEMI_FLEDGE_SOURCE={compiler}", f"-DNEMI_NUMERIC_MODE={mode}"],
                       check=True, stdout=subprocess.DEVNULL)
        assert (build / "selection.txt").read_text() == expected, (name, mode, expected)

    def verify(ok):
        result = subprocess.run(["cmake", "--build", build, "--target", "nemi_headless_data_check"],
                                capture_output=True)
        assert (result.returncode == 0) == ok, name
        if not ok:
            assert b"Project inputs changed" in result.stderr

    name = "shared actor"
    project = base / name
    shared_actor(project, configure, verify)

    for name in ("actor", "voxel"):
        project = base / name
        (project / "scripts").mkdir(parents=True)
        (project / "game.json").write_text(json.dumps({"module": name, "maps": [{"file": "map.json"}]}))
        (project / "map.json").write_text("{}")
        (project / "rules.json").write_text('{"scripts":["scripts/custom.lua"]}')
        script = project / "scripts/custom.lua"
        script.write_text('on("start",function() game.log("host") end)')
        configure("ON")
        configure("ON", "float")
        verify(True)
        stamp = script.stat()
        script.write_text("unsupported_registration()")
        os.utime(script, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
        verify(False)
        configure("OFF")
        script.write_text('on("start",function() game.log("host") end)')
        (project / "native").mkdir()
        (project / "native/CMakeLists.txt").write_text("# unrelated host")
        configure("OFF")

    name = "mixed"
    project = base / name
    (project / "scripts").mkdir(parents=True)
    (project / "maps").mkdir()
    (project / "rules.json").write_text("{}")
    maps = []
    for template, script in (("boss_arena", "boss.lua"), ("extraction", "raid.lua")):
        shutil.copyfile(templates / template / "scripts" / script, project / "scripts" / script)
        path = f"maps/{template}.json"
        maps.append({"file": path})
        (project / path).write_text(json.dumps({"scripts": ["scripts/" + script]}))
    (project / "game.json").write_text(json.dumps({"maps": maps}))
    configure("ON")
    configure("ON", "float")
    verify(True)
    # A cached build must still validate the second map independently.
    raid = project / "scripts/raid.lua"
    original = raid.read_bytes()
    stamp = raid.stat()
    raid.write_bytes(original + b" -- modified")
    os.utime(raid, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
    verify(False)
    configure("OFF")
    raid.write_bytes(original)
    configure("ON")
    combined = project / "maps/extraction.json"
    combined.write_text('{"scripts":["scripts/raid.lua","scripts/boss.lua"]}')
    configure("ON")
    # A third map with no simulation must not receive the other maps' hooks.
    (project / "maps/empty.json").write_text("{}")
    (project / "game.json").write_text(json.dumps({"maps": maps + [{"file": "maps/empty.json"}]}))
    configure("ON")
    combined.write_text('{"scripts":["scripts/raid.lua","scripts/missing.lua"]}')
    configure("OFF")
    combined.write_text('{"scripts":["scripts/raid.lua","scripts/boss.lua"]}')
    shutil.copyfile(templates / "perk_arena/scripts/perks.lua", project / "scripts/perks.lua")
    combined.write_text('{"scripts":["scripts/raid.lua","scripts/boss.lua","scripts/perks.lua"]}')
    for path in (project / "scripts").glob("*.lua"):
        path.write_bytes(path.read_bytes().replace(b"\r\n", b"\n").replace(b"\n", b"\r\n"))
    configure("ON")
    verify(True)
    for file in ("rules.lua", "abilities.lua", "lib/util.lua"):
        target = project / "scripts" / file
        target.parent.mkdir(exist_ok=True)
        shutil.copyfile(templates / "scripted/scripts" / file, target)
    combined.write_text('{"scripts":["scripts/raid.lua","scripts/rules.lua","scripts/abilities.lua","scripts/perks.lua"]}')
    # The static catalog cannot compose two on_start handlers. The project
    # VM now supports all four scripts and keeps the last named handler.
    configure("ON")
    verify(True)
    perks = project / "scripts/perks.lua"
    original_perks = perks.read_bytes()
    # Exercise the cached target even if the build crosses a timestamp
    # boundary. A newer input lets CMake replace the target before it runs.
    stamp = perks.stat()
    perks.write_bytes(original_perks + b"\nunsupported_registration()\n")
    os.utime(perks, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
    verify(False)
    configure("OFF")
    perks.write_bytes(original_perks)
    (project / "maps/boss_arena.json").write_text('{"scripts":["scripts/raid.lua"]}')
    combined.write_text('{"scripts":["scripts/perks.lua","scripts/rules.lua","scripts/abilities.lua","scripts/boss.lua"]}')
    configure("ON", "float")
    verify(True)

    for name in ("boss_arena", "extraction", "perk_arena", "scripted"):
        project = base / ("custom " + name)
        src = templates / name
        project.mkdir()
        for item in ("game.json", "rules.json"):
            shutil.copyfile(src / item, project / item)
        for folder in ("scripts", "maps"):
            shutil.copytree(src / folder, project / folder)
        configure("ON")
        configure("ON", "float")
        verify(True)

    helper = project / "scripts/lib/util.lua"
    original = helper.read_bytes()
    stamp = helper.stat()
    helper.write_bytes(original + b"\n-- edit")
    os.utime(helper, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
    verify(False)
    configure("OFF")
    helper.write_bytes(original)
    configure("ON")
    # Views never enter Script.cpp's simulation list.
    (project / "scripts/view/notices.lua").write_text("-- changed view")
    configure("ON")
    extra = project / "maps/other.json"
    extra.write_text('{"scripts":["scripts/view/notices.lua"]}')
    configure("OFF")
    extra.write_text("{}")
    rules = project / "rules.json"
    raw = rules.read_bytes()
    rules.write_bytes(raw.replace(b"scripts/rules.lua", b"scripts/abilities.lua"))
    configure("OFF")
    rules.write_bytes(raw)
    configure("ON")
    (project / "native").mkdir()
    installer = project / "native/project_native.fdg"
    policy = project / "native/project_ai.fdg"
    shutil.copyfile(repo / "tests/fledge/pulse/native/project_native.fdg", installer)
    configure("ON")
    verify(True)
    shutil.copyfile(repo / "engine/fledge/project_ai.fdg", policy)
    configure("ON", "float")
    verify(True)
    # Catalog pins still apply when both optional modules are present.
    helper.write_bytes(original + b" -- modified")
    os.utime(helper, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
    verify(False)
    helper.write_bytes(original)
    installer.unlink()
    configure("ON")
    verify(True)
    # A declared native module requires the installer, even with AI.
    (project / "maps/other.json").write_text('{"nativeModules":[{"id":"pulse"}]}')
    configure("OFF")
    shutil.copyfile(repo / "tests/fledge/pulse/native/project_native.fdg", installer)
    configure("ON")
    verify(True)
    (project / "native/CMakeLists.txt").write_text("# custom factory")
    configure("OFF")


def match(base, templates):
    repo = Path(__file__).resolve().parents[2]
    sys.path.insert(0, str(repo))
    from tools.fledge.build_battle import ENGINE, stage, stage_sources
    from tools.fledge.headless_data import inputs

    pulse = repo / "tests/fledge/pulse"
    project = base / "mixed"
    (project / "native").mkdir(parents=True)
    (project / "scripts").mkdir()
    for name in ("game.json", "map.json", "native/project_native.fdg"):
        shutil.copyfile(pulse / name, project / name)
    shutil.copyfile(ENGINE / "project_ai.fdg", project / "native/project_ai.fdg")
    shutil.copyfile(templates / "boss_arena/scripts/boss.lua", project / "scripts/boss.lua")
    rules = json.loads((pulse / "rules.json").read_text())
    rules["scripts"] = ["scripts/boss.lua"]
    (project / "rules.json").write_text(json.dumps(rules))
    assert "scripts/boss.lua" in inputs(project, bound=True, catalog=True)
    stage_sources(base, native=project / "native/project_native.fdg", ai=project / "native/project_ai.fdg")
    for name in ("fledge.toml", "fledge.lock"):
        stage(ENGINE / name, base)
    case = base / "mixed_test.fdg"
    case.write_text("""
use game/headless_project as projects
use game/match_run as run
use game/rule_scripts
use headless_options as options
use map_info

test "mixed catalog and project installer survive a save" {
    let a = options.usual("mixed")
    a.seed = 5
    let r = projects.open(a,map_info._read)?.run
    if let scripts = rule_scripts.of(r.g) { assert len(scripts.handlers)==9 } else { assert false }
    for _ in 0..22 { assert run.step(r) }
    assert r.g.core.native.entries[0].fields["pulse"]==4*98304
    let other = projects.open(a,map_info._read)?.run
    assert run.read(other,run.write(r))==""
    for _ in 0..8 {
        assert run.step(r)&&run.step(other)
        assert run.checksum(r)==run.checksum(other)
    }
}
""")
    for flags in ([], ["--feature", "float"]):
        subprocess.run([os.environ.get("FLEDGE", "fledge"), "test", "--filter", "mixed catalog",
                        *flags, case.name], cwd=base, check=True)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as temp:
        if sys.argv[1] == "--match":
            match(Path(temp), Path(sys.argv[2]))
        else:
            exercise(Path(temp), sys.argv[1], Path(sys.argv[2]))
    print("Copied catalog registrations, map dependencies and build recheck OK")
