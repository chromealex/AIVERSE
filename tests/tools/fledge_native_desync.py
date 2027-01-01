"""Compare native headless replay diagnostics across a host change."""
import argparse
from pathlib import Path
from statistics import median
import struct
import subprocess
import tempfile
import time


def string(raw, offset):
    size, = struct.unpack_from("<I", raw, offset)
    end = offset + 4 + size
    assert end <= len(raw)
    return raw[offset + 4:end], end


def recording(raw):
    assert raw.startswith(b"RTRP\x03\0\0\0")
    offset = 8
    for _ in range(3):
        _, offset = string(raw, offset)
    data_hash, seed, rate, delay, end = struct.unpack_from("<QQIII", raw, offset)
    assert seed == 7 and rate == 20 and end == 60
    at = raw.rindex(b"nemi-") - 4
    build, limit = string(raw, at)
    assert limit == len(raw) and build.endswith((b"|deterministic", b"|float"))
    return raw[:at], build, data_hash


def checked(raw, tick, detail, keep, build, data_hash, lines):
    magic, version, got, checksum, content, seed = struct.unpack_from("<4sIIQQQ", raw)
    assert (magic, version, got, content, seed) == (b"DYSC", 2, tick, data_hash, 7)
    writer, offset = string(raw, 36)
    assert writer == build, "report must name the capturing build, not the recording build"
    label, pos = string(raw, offset)
    assert label == b"match.rpl"
    level, count = struct.unpack_from("<II", raw, pos)
    assert level == detail and count > 0
    pos += 8
    for _ in range(count):
        _, pos = string(raw, pos)
        pos += 16  # section id and hash
    state, pos = string(raw, pos)
    assert bool(state) == keep
    assert struct.unpack_from("<I", raw, pos) == (count,)
    assert raw[pos + 4 + count:] == bytes(4)  # no optional primitive values
    assert lines == [f"Desync report: tick {tick}, checksum {checksum:016x}, {count} sections -> report.bin"]
    return raw[:36] + raw[offset:]


def compare(original, new, project, repeats):
    programs = {"original": original, "new": new}
    with tempfile.TemporaryDirectory() as work:
        root = Path(work)
        for label in programs:
            folder = root / label
            folder.mkdir()
            (folder / "game").symlink_to(project, target_is_directory=True)
            (folder / "input").mkdir()

        def run(label, *args, status=0):
            start = time.monotonic_ns()
            p = subprocess.run([programs[label], "--project", "game", "--quiet", *args],
                               cwd=root / label, timeout=120, text=True, capture_output=True)
            elapsed = (time.monotonic_ns() - start) / 1e6
            assert p.returncode == status, (label, args, p.returncode, p.stderr[-250:])
            return p.stdout.splitlines(), p.stderr, elapsed

        def file(label, name):
            return root / label / name

        replay = "input/match.rpl"
        builds = {}
        payloads = {}
        for label in programs:
            run(label, "--seed", "7", "--workers", "0", "--max-seconds", "3", "--record", replay)
            raw = file(label, replay).read_bytes()
            payloads[label], builds[label], data_hash = recording(raw)
            file(label, "short.rpl").write_bytes(raw[:9])
            # The same rule text under a new include wrapper changes the file set.
            _, rules_at = string(raw, 8)
            rules, end = string(raw, rules_at)
            wrapper = b"nested.json"
            file(label, "nested.json").write_bytes(b'{"include":"included.json"}')
            file(label, "included.json").write_bytes(file(label, rules.decode()).read_bytes())
            altered = raw[:rules_at] + struct.pack("<I", len(wrapper)) + wrapper + raw[end:]
            file(label, "changed.rpl").write_bytes(altered)
            # A different recording build must never become the report's local build.
            alternate = bytearray(raw)
            alternate[-len(builds[label]) + 5] ^= 1
            file(label, "match.rpl").write_bytes(alternate)
        assert payloads["original"] == payloads["new"]
        same = builds["original"] == builds["new"]

        def capture(label, at, detail, keep, source=replay):
            flags = ["--replay", source, "--desync-report", "report.bin", "--at", str(at),
                     "--detail", str(detail)]
            if keep:
                flags.append("--with-state")
            path = file(label, "report.bin")
            path.write_bytes(b"stale")
            out, err, ms = run(label, *flags)
            assert not err
            raw = path.read_bytes()
            normalized = checked(raw, min(at, 60), detail, keep, builds[label], data_hash, out)
            return (raw if same else normalized), ms

        for at in (0, 20, 999):
            for detail in (1, 2):
                for keep in (False, True):
                    before, _ = capture("original", at, detail, keep)
                    after, _ = capture("new", at, detail, keep)
                    assert before == after, (at, detail, keep)
                    if (at, detail, keep) == (20, 2, True):
                        oracle = before

        for label in programs:
            if builds[label].endswith(b"|float"):
                out, err, _ = run(label, "--replay", "match.rpl", "--desync-report", "rejected", status=2)
                assert not out and "float replay from another build (" in err and not file(label, "rejected").exists()
            else:
                assert capture(label, 20, 2, True, "match.rpl")[0] == oracle

        for source, output, error in (("absent.rpl", "refused", "replay: cannot open absent.rpl"),
                                      ("short.rpl", "refused", "replay: truncated replay"),
                                      ("changed.rpl", "refused", "replay: data files changed"),
                                      (replay, "absent/out", "desync report: cannot write absent/out")):
            for label in programs:
                out, err, _ = run(label, "--replay", source, "--desync-report", output, status=2)
                assert not out and err.strip() == error and not file(label, output).exists(), (label, out, err)
        print("12 DYSC cases and negative checks passed, build IDs", "equal" if same else "validated separately",
              flush=True)
        if not repeats:
            return
        times = {key: [] for key in programs}
        for i in range(repeats + 1):
            order = ("new", "original") if i % 2 == 0 else ("original", "new")
            for label in order:
                blob, ms = capture(label, 20, 2, True)
                assert blob == oracle
                if i:
                    times[label].append(ms)
        print(repeats, "pairs with state, median wall ms",
              {k: round(median(v), 3) for k, v in times.items()})


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("original", type=Path)
    parser.add_argument("new", type=Path)
    parser.add_argument("project", type=Path)
    parser.add_argument("--repeats", type=int, default=21)
    args = parser.parse_args()
    if args.repeats < 0:
        parser.error("--repeats must be nonnegative")
    compare(args.original.resolve(), args.new.resolve(), args.project.resolve(), args.repeats)
