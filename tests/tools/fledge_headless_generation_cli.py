"""Compare the C++ and standalone headless generation paths on a tiny project."""
import argparse
import json
import os
from pathlib import Path
import subprocess
import tempfile


def exercise(program, work):
    work.mkdir()
    maps = work / "game/maps"
    maps.mkdir(parents=True)
    (work / "game/game.json").write_text('{"maps":[{"file":"maps/base.json"}]}')
    (work / "game/rules.json").write_text(
        '{"types":{"hall":{"structure":{"footprint":[2,2]},"health":{"max":500}}}}')
    (maps / "base.json").write_text(
        '{"players":[{"team":1},{"team":2}],"entities":['
        '{"type":"hall","pos":[3,3],"owner":1},{"type":"hall","pos":[20,10],"owner":2}]}')

    scratch = work / "temporary maps"
    scratch.mkdir()
    env = dict(os.environ, TMPDIR=str(scratch), TEMP=str(scratch), TMP=str(scratch))

    def run(*args, expected=0):
        proc = subprocess.run([program, *args], cwd=work, env=env, capture_output=True, text=True, timeout=60)
        assert proc.returncode == expected, (proc.returncode, proc.stdout, proc.stderr)
        return proc.stdout.splitlines(), proc.stderr

    options = ["--project", "game", "--generate", "field", "--seed", "7", "--workers", "0"]
    params = ["--gen-params", '{"size":[36,24]}']
    lines, _ = run(*options, *params, "--record", "copy.rpl", "--gen-out", "out.json", "--max-seconds", "1")
    report = [line for line in lines if line.startswith(("Generated", "  paths ", "  warning:", "Checksum:"))]
    assert len(report) == 4 and report[2] == "Generated map written: out.json", report
    request = (work / "copy.rpl.map.json").read_bytes()
    exported = (work / "out.json").read_bytes()
    assert b'"maps/base.json"' in request and b'"generate"' in request and b'"generated"' in exported
    assert report[:2] == [
        "Generated: preset=field seed=7 players=2 symmetry=point size=36x24 objects=2 hash=5c60962bee7424b2",
        "  paths [[1,2,26.43909]]  connected=1",
    ], report
    source = json.loads((maps / "base.json").read_bytes())
    source["generate"] = {"preset": "field", "seed": "match", "players": 2, "symmetry": "auto",
                          "params": {"size": [36, 24]}, "template": "maps/base.json"}
    assert json.loads(request) == source
    playback, _ = run("--replay", "copy.rpl")
    quiet, _ = run(*options, *params, "--quiet", "--max-seconds", "0",
                   "--record", "second.rpl", "--gen-out", "second.json")
    assert not quiet and (work / "second.json").read_bytes() == exported
    assert (work / "second.rpl.map.json").read_bytes() == request
    _, error = run(*options, "--gen-params", "[", "--record", "invalid.rpl", expected=2)
    assert "JSON error" in error and not (work / "invalid.rpl.map.json").exists(), error
    # Without a replay the request lives in a unique scratch file. Its name
    # changes between processes, but its bytes must match the recorded input.
    setup = [*options, *params, "--max-seconds", "0"]
    for silent in (False, True):
        previous = set(scratch.rglob("*.json"))
        output, stderr = run(*setup, "--gen-out", "scratch.json", *(["--quiet"] if silent else []))
        assert not stderr and output == ([] if silent else [*report[:2], "Generated map written: scratch.json"]), (output, stderr)
        assert (work / "scratch.json").read_bytes() == exported
        created = set(scratch.rglob("*.json")) - previous
        assert len(created) == 1, created
        generated = created.pop()
        assert generated.name.startswith("nemi_gen_field_7_") and generated.read_bytes() == request

    for silent in (False, True):
        output, stderr = run(*setup, "--record", "refused.rpl", "--gen-out", "absent/out.json",
                             *(["--quiet"] if silent else []), expected=2)
        assert stderr == "error: cannot write absent/out.json\n", stderr
        assert output == ([] if silent else report[:2]), output
        assert (work / "refused.rpl.map.json").read_bytes() == request
        assert not (work / "refused.rpl").exists() and not (work / "absent").exists()
    output, stderr = run(*setup, "--record", "absent/copy.rpl", "--gen-out", "never.json", expected=2)
    assert not output and stderr == "error: cannot write absent/copy.rpl.map.json\n", (output, stderr)
    assert not (work / "never.json").exists()
    return report, request, exported, playback, error


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("native", type=Path)
    parser.add_argument("standalone", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        reference = exercise(args.native.resolve(), Path(temp) / "native")
        candidate = exercise(args.standalone.resolve(), Path(temp) / "standalone")
        for key, old, new in zip(("report", "request", "export", "replay", "error"), reference, candidate):
            assert old == new, (key, old[:300], new[:300])
        print(*reference[0], sep="\n")
