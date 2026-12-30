"""Both schedules must build both numeric modes with the same header and body."""
from pathlib import Path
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


if __name__ == "__main__":
    assert run(True) == run(False)
    print("Both generation schedules agree")
