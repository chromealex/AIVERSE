"""An interpreter build stages the engine without the readers of Lua projects, and the checkout stays as it is.

Usage: fledge_interpreter_sources.py [RUNNER_C]    RUNNER_C: the C that build_battle.py --interpreter --emit-c-only wrote
"""
import hashlib
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.fledge import build_battle as builder
from tools.fledge.build_battle import ENGINE, IMPORT, LEGACY, LEGACY_USERS, interpreter_sources, stage, stage_host, stage_sources

READERS = {"lua_tokens", "project_hooks", "headless_twins", "twin_syntax", "twin_tick", "wizard_data", "income_twin"}


def sums():
    return {path: hashlib.sha256(path.read_bytes()).digest()
            for path in [*ENGINE.glob("*.fdg"), *(ENGINE / "game").glob("*.fdg")]}


def staged_names(folder):
    return {path.relative_to(folder).with_suffix("").as_posix()
            for path in [*folder.glob("*.fdg"), *(folder / "game").glob("*.fdg")]}


def check_stage(folder):
    names = staged_names(folder)
    assert not names & set(LEGACY) and not {"game/" + name for name in READERS} & names
    for name in names:
        text = (folder / (name + ".fdg")).read_text(encoding="utf-8")
        missing = {x for x in IMPORT.findall(text) if (ENGINE / (x + ".fdg")).exists() and not x.startswith("exports/")} - names
        assert not missing, (name, missing)
    for name in LEGACY_USERS:
        path = folder / (name + ".fdg")
        assert not path.is_symlink() and path.read_bytes() != (ENGINE / (name + ".fdg")).read_bytes()
    assert not (folder / "game").is_symlink()


def no_links(*args, **options):
    raise OSError("no symbolic links here")


def main():
    before = sums()
    with tempfile.TemporaryDirectory() as temp:
        folder = Path(temp)
        stage_sources(folder, interpreter=True)
        check_stage(folder)
        stage_host(folder, "headless")
        (folder / "standalone_build.fdg").write_text('const PREFIX = "check|"\n', encoding="utf-8")
        for path in (ENGINE / "fledge.toml", ENGINE / "fledge.lock"):
            stage(path, folder)
        for mode in ([], ["--feature", "float"]):
            run = subprocess.run([os.environ.get("FLEDGE", "fledge"), "check", "--feature", "interpreter", *mode, "main.fdg"],
                                 cwd=folder, capture_output=True, text=True)
            assert run.returncode == 0, run.stdout[-900:] + run.stderr[-900:]
    # Windows without the right to make links copies the files.
    with tempfile.TemporaryDirectory() as temp, patch.object(Path, "symlink_to", no_links):
        stage_sources(Path(temp), interpreter=True)
        check_stage(Path(temp))
    # Every other build gets all of them, as they are.
    with tempfile.TemporaryDirectory() as temp:
        folder = Path(temp)
        stage_sources(folder)
        for name in LEGACY + LEGACY_USERS:
            assert (folder / (name + ".fdg")).samefile(ENGINE / (name + ".fdg"))
    # A list that does not fit the sources any more is an error, not a build with Lua in it.
    for name, value in (("LEGACY", LEGACY + ("game/no_such_module",)), ("LEGACY_USERS", LEGACY_USERS + ("game/num",))):
        with patch.object(builder, name, value):
            try:
                interpreter_sources()
            except ValueError:
                continue
        raise AssertionError(name)
    assert sums() == before, "staging changed the checkout"
    if len(sys.argv) > 1:
        text = Path(sys.argv[1]).read_text(encoding="utf-8", errors="replace")
        found = {name for name in READERS if re.search(rf"\b\w*{name}_\w+\(", text)}
        assert not found, f"the generated C still has {sorted(found)}"
    print("The interpreter build has no reader of Lua projects.")


if __name__ == "__main__":
    main()
