"""Differential save/load and replay checks on the two native headless hosts."""
import argparse
import json
from pathlib import Path
import re
from statistics import median
import subprocess
import tempfile
import time


def replay_payload(path):
    # A v3 recording ends in the compiler's build ID. Compare every preceding byte.
    blob = path.read_bytes()
    assert blob.startswith(b"RTRP\x03\0\0\0")
    start = blob.rindex(b"nemi-")
    assert int.from_bytes(blob[start - 4:start], "little") == len(blob) - start
    return blob[:start - 4]


def playtest(root, project, label, run):
    # The same relative names keep replay headers and reproduction commands comparable.
    folder = root / label
    folder.mkdir()
    (folder / "game").symlink_to(project, target_is_directory=True)
    out, err = run(label, "--playtest", "observed", cwd=folder)
    assert not err
    work = folder / "observed"
    report, = (work / "runs").glob("*.json")
    doc = json.loads(report.read_bytes())
    assert doc["schema"] == "aiverse.playtest.run/1" and doc["ticks"] == 60
    assert "Checksum: " + doc["checksum"] in out
    assert any(frame["label"] == "final" for frame in doc["frames"])
    pictures = {}
    for frame in doc["frames"]:
        image = (work / frame["path"]).read_bytes()
        assert image.startswith(b"\x89PNG\r\n\x1a\n")
        pictures[frame["path"]] = image
    assert not list((work / "replays").glob("*.partial.rpl"))
    replay = work / doc["replay"]
    lines, err = run(label, "--replay", replay.relative_to(folder), cwd=folder)
    assert not err and lines[-1].startswith("Replay OK: 60 ticks, ")
    return report.read_bytes(), pictures, replay_payload(replay), lines


def check_fps(root, project, run):
    (root / "actor").symlink_to(project, target_is_directory=True)

    def simulate(name, *flags):
        out, err = run(name, *flags, game="actor")
        assert not err and re.fullmatch(r"Checksum: [0-9]+", out[-1])
        result = re.fullmatch(r"Result: winner=(-?\d+) ticks=(\d+) sim=\d+ ms", out[-2])
        assert result and int(result[2]) > 0
        return result.groups(), out[-1]

    cases = (("original", "new"), ("new", "original"))
    reference = simulate("original", "--save", "original.fps", "--save-at", "1")
    assert simulate("new", "--save", "new.fps", "--save-at", "1") == reference
    saved = (root / "original.fps").read_bytes()
    assert saved and saved == (root / "new.fps").read_bytes()
    for name, peer in cases:
        assert simulate(name, "--load", peer + ".fps") == reference
        for flags, problem in ((["--load", "missing.fps"], "cannot read FPS save"),
                               (["--save", "absent/match.fps", "--save-at", "1"], "cannot write FPS save")):
            out, err = run(name, *flags, game="actor", status=2)
            assert "error: " + problem in err and not any(line.startswith("Checksum:") for line in out)
    print("FPS save, cross-load and unavailable paths passed", flush=True)


def compare(original, new, project, repeats, fps=None, fixed_baseline=False):
    with tempfile.TemporaryDirectory() as work:
        root = Path(work)
        (root / "game").symlink_to(project, target_is_directory=True)
        programs = {"original": original, "new": new}

        def run(label, *flags, status=0, cwd=root, game="game"):
            p = subprocess.run([programs[label], "--project", game, "--seed", "7",
                                "--workers", "0", "--max-seconds", "3", *flags],
                               cwd=cwd, text=True, capture_output=True, timeout=120)
            assert p.returncode == status, (label, flags, p.returncode, p.stderr[-250:])
            return p.stdout.splitlines(), p.stderr

        def save(label, path, *flags):
            out, err = run(label, "--quiet", "--save", path, "--save-at", "1", *flags)
            assert not err and any(re.fullmatch(
                f"Saved {re.escape(path)}: t=1s, [1-9][0-9]* bytes, checksum [0-9a-f]{{16}}", s) for s in out)
            final, = [s for s in out if re.fullmatch(r"Checksum: [0-9a-f]{16}", s)]
            return final

        finals = [save(name, name + ".sav", "--record", name + ".rpl",
                       "--checksum-log", name + ".log") for name in programs]
        assert finals[0] == finals[1]
        # With no consumer, neither archive metadata nor periodic hashes are needed.
        for name in programs:
            for flags in ((), ("--checksum-log", name + ".only"), ("--record", name + ".only.rpl")):
                out, err = run(name, "--quiet", *flags)
                assert not err and finals[0] in out
            assert (root / (name + ".only")).read_bytes() == (root / (name + ".log")).read_bytes()
            assert replay_payload(root / (name + ".only.rpl")) == replay_payload(root / (name + ".rpl"))
        for ext in (".sav", ".sav.ai", ".log"):
            before, after = [(root / (name + ext)).read_bytes() for name in programs]
            assert before and before == after, ext
        assert replay_payload(root / "original.rpl") == replay_payload(root / "new.rpl")
        playback = [run(name, "--replay", name + ".rpl") for name in programs]
        assert playback[0] == playback[1]
        assert re.fullmatch(r"Replay OK: 60 ticks, \d+ commands, 3 checkpoints", playback[0][0][-1])
        for name, peer in (("original", "new"), ("new", "original")):
            out, err = run(name, "--load", peer + ".sav")
            assert not err and f"Loaded {peer}.sav: t=1s" in out and out[-1] == finals[0]

        saved = (root / "original.sav").read_bytes()
        (root / "bad.sav").write_bytes(saved)
        # Without the optional sidecar the host can restart with fresh controllers.
        resumed = [run(name, "--load", "bad.sav", "--quiet")[0][-1] for name in programs]
        assert resumed[0] == resumed[1] and resumed[0].startswith("Checksum:")

        def rejected(*flags):
            streams = [run(name, "--load", "bad.sav", "--record", "invalid.rpl",
                           *flags, status=2) for name in programs]
            assert streams[0] == streams[1], streams
            assert not (root / "invalid.rpl").exists()
            return streams[0]

        for raw, why in ((b"{", "JSON error"), (b"", "JSON error"),
                         (b'{"1":"f"}', "bot 1 encoding"), (b'{"1":"00"}', "bot 1 state")):
            (root / "bad.sav.ai").write_bytes(raw)
            out, err = rejected()
            assert out[0] == "Loaded bad.sav: t=1s"
            if why == "JSON error":
                assert len(out) == 1 and "error: JSON error" in err
            else:
                assert not err and out[1:] == ["Load failed: " + why]
        out, err = rejected("--quiet")
        assert out == ["Load failed: bot 1 state"] and not err
        for bad in (b"", saved[:7]):
            (root / "bad.sav").write_bytes(bad)
            out, err = rejected()
            assert len(out) == 1 and out[0].startswith("Load failed: ") and not err

        # The old std::ofstream path printed success even when no file was written.
        missing = "absent/match.sav"
        flags = ("--quiet", "--save", missing, "--save-at", "1")
        old, err = run("original", *flags, status=2 if fixed_baseline else 0)
        if fixed_baseline:
            assert "Save failed: cannot write " + missing in err
            assert not any(line.startswith(("Saved ", "Checksum:")) for line in old)
        else:
            assert any(line.startswith("Saved " + missing) for line in old)
        assert not (root / missing).exists()
        for path, failed in ((missing, missing), ("blocked.sav", "blocked.sav.ai")):
            if path != failed:
                (root / failed).mkdir()
            out, err = run("new", "--quiet", "--save", path, "--save-at", "1", status=2)
            assert "Save failed: cannot write " + failed in err, (out, err)
            assert not any(line.startswith(("Saved ", "Checksum:")) for line in out)
        print("save bytes, replay, cross-load, damaged archives and refused writes passed", flush=True)

        for label in programs:
            out, err = run(label, "--quiet", "--record", "absent/replay.rpl", status=2)
            assert not err and out[-1] == finals[0] and not any(line.startswith("Replay saved:") for line in out)
            assert not (root / "absent/replay.rpl").exists()
        before = playtest(root, project, "original", run)
        after = playtest(root, project, "new", run)
        for key, old_part, new_part in zip(("JSON", "frames", "replay", "output"), before, after):
            assert old_part == new_part, "playtest " + key
        print("unavailable recording, playtest report, PNG and replay passed", flush=True)
        if fps:
            check_fps(root, fps, run)
        if not repeats:
            return
        times = {key: [] for key in programs}
        for i in range(repeats + 1):
            order = ("new", "original") if i % 2 == 0 else ("original", "new")
            for label in order:
                path = label + ".time.sav"
                start = time.monotonic_ns()
                final = save(label, path)
                out, err = run(label, "--quiet", "--load", path)
                elapsed = (time.monotonic_ns() - start) / 1e6
                assert not err and out[-1] == final == finals[0]
                if i:
                    times[label].append(elapsed)
        print(repeats, "pairs with save + resume, median wall ms",
              {k: round(median(v), 3) for k, v in times.items()})


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("original", type=Path)
    parser.add_argument("new", type=Path)
    parser.add_argument("project", type=Path)
    parser.add_argument("--fps", type=Path, metavar="PROJECT")
    parser.add_argument("--repeats", type=int, default=11)
    parser.add_argument("--fixed-baseline", action="store_true", help="original already reports failed writes")
    args = parser.parse_args()
    if args.repeats < 0:
        parser.error("--repeats must be nonnegative")
    compare(args.original.resolve(), args.new.resolve(), args.project.resolve(), args.repeats,
            args.fps.resolve() if args.fps else None, args.fixed_baseline)
