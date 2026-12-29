#!/usr/bin/env python3
"""C++ that is not in Fledge yet, largest first: python3 tools/fledge/left.py [FOLDER, engine/render]

Leaves out folders named `fledge` and `generated`, and the files in the lists "Ready, waits for its callers" of docs/fledge/*.md.
Columns: lines, calls of Fledge, file. A file with calls is often a finished cover around Fledge that only lacks its line in such a list."""
import re
import subprocess
import sys

from progress import lines, ready_names

ready = set(ready_names("HEAD"))
rows = []
for f in subprocess.check_output(["git", "ls-files", sys.argv[1] if len(sys.argv) > 1 else "engine/render"], text=True).split():
    if f in ready or not re.search(r"\.(h|hpp|cpp|mm)$", f) or re.search(r"/(fledge|generated|third_party)/", f):
        continue
    text = open(f).read()
    rows.append((lines(text), text.count("nemi_fdg_"), f))
for n, calls, f in sorted(rows, reverse=True):
    print(f"{n:6} {calls:4} {f}")
print(f"{sum(r[0] for r in rows):6}      {len(rows)} files")
