"""Compare the C++ headless hosts before and after the Fledge dispatch switch."""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
import statistics
import subprocess
import tempfile
import time

from fledge_headless_files import replay_payload


ROOT = Path(__file__).resolve().parents[2]


def compare(native, fledge, templates, work):
    env = {k: v for k, v in os.environ.items() if not k.startswith(("NEMI_", "FLEDGE"))}
    env["NEMI_TEMPLATES_DIR"] = str(templates)
    hosts = [(native, work / "old"), (fledge, work / "new")]
    for _, folder in hosts:
        folder.mkdir()
        shutil.copytree(ROOT / "examples/projectiles", folder / "game")
        (folder / "actor").symlink_to(templates / "fps_training", target_is_directory=True)
        (folder / "broken").mkdir()
        runs = folder / "case/runs"
        runs.mkdir(parents=True)
        (runs / "a.json").write_text(json.dumps(
            dict(map="a", seed=1, result=1, seconds=1, incidents=[])))
        (folder / "bad.rpl").write_bytes(b"garbage")

    def invoke(i, label, args, status):
        program, folder = hosts[i]
        start = time.perf_counter_ns()
        p = subprocess.run([program, *args], cwd=folder, env=env, capture_output=True, timeout=90)
        elapsed = time.perf_counter_ns() - start
        assert p.returncode == status, (label, i, p.returncode, status)
        # The two result formats print elapsed simulation time, RTS also prints speed.
        out = re.sub(rb"(?m)^(Result: [^\n]* sim=)\d+ ms( \(\d+x realtime\))?$",
                     lambda m: m[1] + b"<ms>" + (b" (<speed>)" if m[2] else b""), p.stdout)
        return (out, p.stderr), elapsed

    def check(label, args, status=0):
        before, after = [invoke(i, label, args, status)[0] for i in range(2)]
        for stream, a, b in zip(("stdout", "stderr"), before, after):
            assert a == b, (label, stream, len(a), len(b))
        return before

    def same_file(path, read=Path.read_bytes):
        a, b = [read(folder / path) for _, folder in hosts]
        assert a and a == b, path

    broken = ["--project", "broken"]
    report = ["--playtest-report", "case"]
    diff = ["--desync-diff", "bad.rpl", "missing"]
    replay = ["--replay", "missing.rpl"]
    twin = ["--lua-twin-parity", "--twin-ticks", "3", "--require-twins"]
    assert check("usage", report + ["--unknown"], 2)[0].startswith(b"usage:")
    assert check("missing value", ["--map"], 2) == (b"", b"")
    assert check("restore conflict", replay + ["--verify-restore-at", "1"], 2) == (
        b"", b"restore verification requires a normal match\n")
    failure = check("diff", diff, 2)
    assert any(failure) and check("diff first", broken + report + replay + twin + diff, 2) == failure
    assert all(not (d / "case/summary.json").exists() for _, d in hosts)
    check("report before project, replay and twin", broken + report + replay + twin)
    for name in ("summary.json", "report.md", "report.html"):
        same_file("case/" + name)

    assert check("replay before project", broken + replay, 2)[1] == b"replay: cannot open missing.rpl\n"
    assert check("invalid replay", broken + ["--replay", "bad.rpl"], 2)[1].startswith(b"replay:")
    missing = check("missing manifest", broken, 2)
    assert missing == (b"", b"error: cannot open broken/game.json\n")
    assert check("twin needs manifest even with replay", broken + replay + twin, 2) == missing
    for _, folder in hosts:
        (folder / "broken/game.json").mkdir()
    check("directory as manifest", broken, 2)
    for _, folder in hosts:
        (folder / "broken/game.json").rmdir()
    for i, raw in enumerate((b"", b"{", b'{"maps":[\n  }', b'{"name":"bad\\uXYZ0"}', b"{} extra")):
        for _, folder in hosts:
            (folder / "broken/game.json").write_bytes(raw)
        out, err = check(f"manifest syntax {i}", broken, 2)
        assert not out and err.startswith(b"error: broken/game.json: ")

    game = ["--project", "game", "--seed", "7", "--workers", "0", "--quiet", "--max-seconds", "4"]
    demo = ["--map", "maps/demo.json"]
    recorded = check("record", game + demo + ["--record", "demo.rpl", "--checksum-log", "demo.log",
                                              "--verify-restore-at", "1", "--verify-restore-ticks", "8"])
    same_file("demo.rpl", replay_payload)
    same_file("demo.log")
    baseline = check("first map", game)
    checksum, = re.findall(rb"^Checksum: ([a-f0-9]{16})$", baseline[0], re.M)
    assert b"Checksum: " + checksum in recorded[0]
    assert check("valid replay", broken + ["--replay", "demo.rpl"])[0].splitlines()[-1] == (
        b"Replay OK: 80 ticks, 0 commands, 4 checkpoints")
    parity = check("empty twin set", game + twin, 1)
    assert parity[0].startswith(b"LUA TWIN PARITY ") and b'"twinned":[]' in parity[0]
    assert check("twin before replay", game + replay + twin, 1) == parity

    actor = ["--project", "actor", "--seed", "7", "--max-seconds", "1"]
    fps = check("actor", actor)
    assert re.search(rb"ticks=[1-9]\d* sim=<ms>\nChecksum: \d+", fps[0])
    assert check("actor before twin", actor + twin) == fps
    assert b"FPS runner:" in check("actor record refusal", actor + ["--record", "fps.rpl"], 2)[1]
    assert all(not (d / "fps.rpl").exists() for _, d in hosts)

    # A non-default rules file and a different first map exercise both plan slots.
    for _, folder in hosts:
        (folder / "game/rules.json").rename(folder / "game/custom.json")
        (folder / "game/game.json").write_text(
            '// custom manifest\n{"rules":"custom.json","maps":[{"file":"maps/ballistic.json"}]}')
    other = check("custom manifest", game)
    alternate, = re.findall(rb"^Checksum: ([a-f0-9]{16})$", other[0], re.M)
    assert alternate != checksum and check("map override", game + demo) == baseline
    assert b"missing.json" in check("missing map", game + ["--map", "missing.json"], 2)[1]

    times = ([], [])
    for pair in range(12):
        for i in (pair % 2, 1 - pair % 2):
            streams, ns = invoke(i, "timed match", game + demo, 0)
            assert streams == baseline
            if pair:
                times[i].append(ns / 1e6)
    old, new = map(statistics.median, times)
    print(f"Dispatch parity passed. Median wall time over 11 pairs: native={old:.2f} ms fledge={new:.2f} ms")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("native", "fledge", "templates"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    try:
        with tempfile.TemporaryDirectory() as work:
            compare(args.native.resolve(), args.fledge.resolve(), args.templates.resolve(), Path(work))
    except (OSError, subprocess.TimeoutExpired) as exc:
        raise SystemExit("Dispatch test failed: " + type(exc).__name__) from None


if __name__ == "__main__":
    main()
