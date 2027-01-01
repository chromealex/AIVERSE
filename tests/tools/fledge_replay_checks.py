"""Check playback with a C++ v3 recording, including the first bad checkpoint."""
import struct
import subprocess
import sys
import tempfile
from pathlib import Path


def check(root, project, programs):
    def invoke(exe, *args):
        p = subprocess.run([exe, *args], cwd=root, capture_output=True, timeout=120)
        return p.returncode, p.stdout, p.stderr

    reference = None
    for i, program in enumerate(programs):
        rc, _, _ = invoke(program, "--project", project, "--workers", "0", "--seed", "7",
                          "--max-seconds", "3", "--checksum-log", "sums", "--record", f"{i}.rpl")
        assert rc == 0
        data = (root / "sums").read_bytes()
        if reference is None:
            reference = data
        assert data == reference
    rows = reference.splitlines()[1:]
    assert len(rows) == 4 and rows[-2] == rows[-1]
    raw = (root / "0.rpl").read_bytes()
    assert struct.unpack_from("<II", raw) == (0x50525452, 3)
    at = 8
    for _ in range(3):
        at += 4 + struct.unpack_from("<I", raw, at)[0]
    final = at + 28
    marks = b"".join(struct.pack("<IQ", int(t), int(h, 16)) for t, h in (s.split() for s in rows[:-1]))
    assert raw.count(marks) == 1
    first = raw.index(marks)
    for name, changes, status, expected in [
        ("ok", [], 0, b"3 checkpoints"),
        ("first", [first + 4, first + 16], 1, b"DESYNC at tick 20"),
        ("second", [first + 16], 1, b"DESYNC at tick 40"),
        ("last", [final], 1, b"Replay MISMATCH"),
        ("duplicate", [], 0, b"1 checkpoints"),
        ("past", [], 0, b"0 checkpoints"),
        ("future", [], 0, b"0 checkpoints"),
    ]:
        blob = bytearray(raw)
        for offset in changes:
            blob[offset] ^= 1
        if name == "duplicate":
            struct.pack_into("<I", blob, first + 12, 20)
        if name in ("past", "future"):
            struct.pack_into("<I", blob, first, 0 if name == "past" else 61)
        (root / "input.rpl").write_bytes(blob)
        results = [invoke(exe, "--replay", "input.rpl") for exe in programs]
        assert len(set(results)) == 1, name
        code, out, error = results[0]
        assert code == status and expected in out and not error, name
    print("C++ v3, terminal log and seven playback cases passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as work:
        check(Path(work), Path(sys.argv[1]).resolve(), [Path(p).resolve() for p in sys.argv[2:]])
