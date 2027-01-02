"""Both schedules must build both numeric modes with the same header and body."""
from pathlib import Path
import errno
import os
import sys
import tempfile
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools/fledge"))
import generate


def run(serial):
    calls = []

    def make_one(name, compiler, folder, made_by, features):
        assert folder.is_dir()
        if serial:
            assert all(not old.exists() for old, _ in calls)
        calls.append((folder, tuple(features)))
        body = "floating" if features else "fixed"
        return {name + ".c": body, name + ".h": "shared", "VERSION": "pinned"}

    with tempfile.TemporaryDirectory() as work, patch.dict(os.environ, FLEDGE_GENERATE_SERIAL=str(int(serial))):
        with patch.object(generate, "make_one", make_one):
            result = generate.make("nemi_game_fdg", "compiler", Path(work))
        assert not any(Path(work).iterdir())
        assert sorted(args for _, args in calls) == [(), ("--feature", "float")]
        assert generate.ordered(2, lambda i: i * i, range(3)) == [0, 1, 4]
        return result


def retry(serial, reason, failures, expected, attempts=1):
    calls = []

    def build(source, compiler, *args, **env):
        if args[0] == "fetch":
            return
        assert args[0] == "build"
        calls.append((args, env))
        if len(calls) <= failures:
            raise SystemExit(reason)
        # Stop just before reading the output. Only the retry path is under test.
        raise SystemExit("complete")

    with tempfile.TemporaryDirectory() as work, patch.dict(os.environ, FLEDGE_GENERATE_SERIAL=str(int(serial))):
        with patch.object(generate, "fledge", build):
            try:
                generate.make_one("nemi_gfx_fdg", "compiler", Path(work), "test", [])
            except SystemExit as error:
                assert str(error) == expected
            else:
                raise AssertionError("compiler failure swallowed")
        assert len(calls) == attempts
        assert calls[0] == calls[-1]
        assert calls[0][1]["FLEDGE_CACHE"] == Path(work) / "objects"


def metadata_race(extra):
    with tempfile.TemporaryDirectory() as root:
        error = OSError(errno.ENOTEMPTY, "race")
        with patch.object(tempfile.TemporaryDirectory, "cleanup", side_effect=error):
            try:
                with generate.scratch(root) as folder:
                    (folder / ".DS_Store").touch()
                    if extra:
                        (folder / "program.c").touch()
                    raise ValueError("compiler failure")
            except ValueError as exc:
                assert not extra and str(exc) == "compiler failure"
            except OSError as exc:
                assert extra and exc is error
            else:
                raise AssertionError("lost compiler failure")


if __name__ == "__main__":
    metadata_race(False)
    metadata_race(True)
    assert run(True) == run(False)
    full = "No space left on device (os error 28)"
    retry(True, full, 1, "complete", 2)
    retry(True, full, 2, full, 2)
    stub = "clang failed: clang: line 3: object.tmp: No space left on device"
    retry(True, stub, 1, "complete", 2)
    retry(True, stub, 2, stub, 2)
    retry(False, stub, 1, stub)
    retry(True, "No space left on device", 1, "No space left on device")
    retry(False, full, 1, full)
    retry(True, "compiler error", 1, "compiler error")
    print("Both generation schedules agree and retries are bounded")
