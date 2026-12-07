#!/usr/bin/env python3
"""Compare two actual WASM release artifacts, not expanded shader literals."""
import gzip
import pathlib
import subprocess
import sys


def measure(directory):
    directory = pathlib.Path(directory)
    wasm = directory / "index.wasm"
    data = wasm.read_bytes()
    if not data.startswith(b"\x00asm\x01\x00\x00\x00"):
        raise ValueError(f"{wasm}: expected WebAssembly v1 binary")
    revision = (directory / "revision.txt").read_text().strip()
    if not revision:
        raise ValueError(f"{directory}: missing revision")
    compressed = subprocess.check_output(["brotli", "-q", "11", "-c", str(wasm)])
    return revision, [len(data), len(gzip.compress(data, compresslevel=9, mtime=0)), len(compressed)]


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("Usage: wasm-payload-report.py BASELINE_DIR CANDIDATE_DIR")
    before_ref, before = measure(sys.argv[1])
    after_ref, after = measure(sys.argv[2])
    print("# WASM payload comparison")
    print()
    print(f"Baseline: `{before_ref}`")
    print(f"Candidate: `{after_ref}`")
    print()
    print("| Encoding | Baseline bytes | Candidate bytes | Saved bytes | Saved % |")
    print("|---|---:|---:|---:|---:|")
    for label, a, b in zip(("Raw", "gzip -9", "Brotli -11"), before, after):
        print(f"| {label} | {a:,} | {b:,} | {a-b:,} | {(a-b)/a*100:.3f}% |")
    print()
    print("Signed savings; compares actual linked release artifacts, not runtime heap or GPU memory.")
