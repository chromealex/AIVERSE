"""Compare standard and overridden trigger dispatch against the Lua build."""
from pathlib import Path
import argparse
import re
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
PROJECT = ROOT / "tests/checksums/games/triggerlab"


def run(runner, project, seed, duration, directory):
    output_dir = Path(tempfile.mkdtemp(dir=directory))
    log = output_dir / "checkpoints"
    save = output_dir / "state"
    args = [runner, "--project", project, "--workers", "0", "--seed", str(seed),
            "--max-seconds", str(duration), "--checksum-log", log,
            "--save", save, "--save-at", "1"]
    p = subprocess.run(args, text=True, capture_output=True, timeout=120)
    assert p.returncode == 0, (runner.name, p.returncode, p.stderr[-300:])
    output = p.stdout + p.stderr
    assert "script error" not in output.lower(), output[-400:]
    checksums = re.findall(r"^Checksum: ([a-f0-9]{16})$", output, re.M)
    assert len(checksums) == 1
    return checksums[0], log.read_bytes(), save.read_bytes(), re.findall(r"dispatch=[0-9]+", output)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("before", type=Path)
    parser.add_argument("after", type=Path)
    parser.add_argument("--standalone", type=Path)
    args = parser.parse_args()
    for name in ("triggers.lua", "embed.cmake"):
        assert not (ROOT / "engine/game/lua" / name).exists(), name
    with tempfile.TemporaryDirectory() as work:
        d = Path(work)
        for seed in range(1, 4):
            expected = run(args.before, PROJECT, seed, 205, d)
            for binary in (args.after, args.standalone):
                if binary:
                    assert run(binary, PROJECT, seed, 205, d) == expected, (seed, binary.name)
            print("triggerlab", seed, expected[0], flush=True)

        project = d / "custom"
        shutil.copytree(PROJECT, project)
        (project / "scripts/std").mkdir(parents=True, exist_ok=True)
        for filename, code, count in [
            ("scripts/std/triggers.lua", """
std.period.triggers = 5
function std.triggers(tick)
  game.log("dispatch=" .. tick)
end
""", 8),
            ("scripts/direct.lua", """
on("start", function()
  assert(type(std.triggers) == "function" and std.period.triggers == 1)
  std.triggers(600)
  assert(core.trig_started())
  game.log("dispatch=600")
end)
""", 1),
        ]:
            rules = (PROJECT / "rules.json").read_text()
            (project / "rules.json").write_text(rules.replace('"victory":', f'"scripts":["{filename}"],"victory":', 1))
            (project / filename).write_text(code)
            expected = run(args.before, project, 1, 2, d)
            assert len(expected[-1]) == count, (filename, expected[-1])
            actual = run(args.after, project, 1, 2, d)
            assert actual == expected, (filename, actual[0], expected[0], actual[-1])
            print(filename, expected[0], count)


if __name__ == "__main__":
    main()
