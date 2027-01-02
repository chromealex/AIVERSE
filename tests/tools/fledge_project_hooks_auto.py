"""Check headless AUTO with project Lua hooks and a pinned Fledge checkout."""
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile

from fledge_project_hooks import SCRIPTS, project

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.fledge.headless_data import inputs


def exercise(work, checkout):
    build = work / "build"
    sample = work / "project with spaces"
    sample.mkdir()
    game = project(sample, "scripts/direct.lua", SCRIPTS["scripts/direct.lua"])

    def configure(expected, mode="deterministic"):
        result = subprocess.run(["cmake", "-S", ROOT / "tests/tools/fledge_headless_targets",
                                 "-B", build, "-DEXPECT=TRACK", f"-DNEMI_CONTENT_DIR={game}",
                                 f"-DNEMI_FLEDGE_SOURCE={checkout}", f"-DNEMI_NUMERIC_MODE={mode}"],
                                capture_output=True, timeout=180)
        assert not result.returncode, "CMake configuration failed"
        actual = (build / "selection.txt").read_text()
        assert actual == expected, (mode, actual, expected)

    def verify(expect):
        result = subprocess.run(["cmake", "--build", build, "--target", "nemi_headless_data_check"],
                                capture_output=True, timeout=180)
        if expect:
            assert not result.returncode, "unchanged project failed validation"
        else:
            assert result.returncode and b"Project inputs changed" in result.stderr

    # Without a compiler no new simulation registration is allowed.
    try:
        inputs(game, bound=True, catalog=True)
    except ValueError:
        pass
    else:
        raise AssertionError("unverified hook accepted")

    configure("ON")
    verify(True)
    # The project script is a JSON input to the trusted factory. Even a
    # supported edit needs reconfiguration if its timestamp is preserved.
    direct = game / "scripts/direct.lua"
    stamp = direct.stat()
    original = direct.read_bytes()
    direct.write_bytes(original.replace(b"600", b"601"))
    os.utime(direct, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
    verify(False)
    direct.write_bytes(original)

    # The standard files are dispatched before the user callback even
    # when commands.lua is listed last. Reject an unknown slot at configure.
    from fledge_standard_overrides import prepare, PERIODS
    game = prepare(work / "standard", "standard", PERIODS)
    configure("ON")
    verify(True)
    commands = game / "scripts/std/commands.lua"
    commands.write_text(commands.read_text().replace("std.sell", "std.unknown"))
    configure("OFF")

    # Every old ScriptStd primitive must be eligible in project code,
    # including calls parsed inside a branch that does not run.
    from fledge_project_core_dispatch import fixture, surface
    game = fixture(work / "core", "dispatch")
    configure("ON")
    verify(True)
    surface(game)
    configure("ON", "float")
    verify(True)
    api = game / "scripts/hooks.lua"
    api.write_text(api.read_text().replace("core.wave_route()", "core.unknown_route()"))
    configure("OFF", "float")

    game = work / "multi"
    maps = game / "maps"
    maps.mkdir(parents=True)
    entries = []
    for i, (name, body) in enumerate(SCRIPTS.items()):
        script = game / name
        script.parent.mkdir(parents=True, exist_ok=True)
        script.write_bytes(body.encode())
        entry = f"maps/{i}.json"
        (game / entry).write_text(json.dumps({"scripts": [name]}))
        entries.append({"file": entry})
    # Transitive imports are simulation inputs even when no map names them.
    lib = game / "scripts/lib"
    lib.mkdir()
    leaf = lib / "value.lua"
    leaf.write_bytes(b"return 12")
    (lib / "outer.lua").write_bytes(b"local n=require('lib.value') return n")
    (game / "scripts/entry.lua").write_bytes(
        b"local n <const>, amount=require 'lib.outer', 3 on('start',function() state.n=n+amount end)")
    (maps / "modules.json").write_text(json.dumps({"scripts": ["scripts/entry.lua"]}))
    entries.append({"file": "maps/modules.json"})
    # Load original library files via the generic project path, with no
    # matching pinned Lua Lab sequence.
    from fledge_project_library import SCRIPTS as libraries
    from fledge_legacy_lab import legacy_bytes
    for module, script in (("grid", "cells"), ("util", "health")):
        name = f"scripts/{script}.lua"
        (game / name).write_bytes(libraries[name].encode())
        (lib / f"{module}.lua").write_bytes(legacy_bytes(f"scripts/lib/{module}.lua"))
        entry = f"maps/{script}.json"
        (game / entry).write_text(json.dumps({"scripts": [name]}))
        entries.append({"file": entry})
    # The same grid library also loads on demand from an event callback.
    from fledge_project_late_require import SCRIPTS as late
    (game / "scripts/deferred.lua").write_bytes(late["scripts/cells.lua"].encode())
    (maps / "late.json").write_text(json.dumps({"scripts": ["scripts/deferred.lua"]}))
    entries.append({"file": "maps/late.json"})
    (game / "game.json").write_text(json.dumps({"maps": entries}))
    (game / "rules.json").write_text("{}")
    configure("ON", "float")
    verify(True)

    stamp = leaf.stat()
    leaf.write_bytes(b"return 14")
    os.utime(leaf, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
    verify(False)
    leaf.write_bytes(b"return 12")
    os.utime(leaf, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))

    # A swapped pair preserves the complete set of sources and sequences.
    a, b = maps / "2.json", maps / "3.json"
    first, second = a.read_bytes(), b.read_bytes()
    for path, replacement in ((a, second), (b, first)):
        stamp = path.stat()
        path.write_bytes(replacement)
        os.utime(path, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
    verify(False)
    a.write_bytes(first)
    b.write_bytes(second)

    # Separate maps may choose the override or direct dispatch. One map
    # cannot bind both, since a direct call would bypass the override.
    mixed = maps / "1.json"
    initial = mixed.read_bytes()
    mixed.write_text(json.dumps({"scripts": ["scripts/std/triggers.lua", "scripts/direct.lua"]}))
    configure("OFF")
    mixed.write_bytes(initial)

    # One unsupported map forces the native runner for the entire project.
    handler = game / "scripts/every.lua"
    handler.write_text('every(1, function(tick)\n')
    configure("OFF")
    handler.write_bytes(SCRIPTS["scripts/every.lua"].encode())
    configure("ON")
    verify(True)
    # GLOB CONFIGURE_DEPENDS sees newly added files during configuration.
    (game / "scripts/extra.lua").write_text("return true")
    configure("OFF")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as work:
        exercise(Path(work), Path(sys.argv[1]).resolve())
    print("CMake validates project hooks with the runtime factory.")
