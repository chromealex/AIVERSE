"""Shared game modules must resolve their engine imports inside the editor package."""
import re
from pathlib import Path

root = Path(__file__).resolve().parents[2]
engine = root / "engine/fledge"
editor = root / "apps/editor/fledge"
pending = list((editor / "game").glob("*.fdg"))
seen = set()
while pending:
    path = pending.pop()
    if path in seen:
        continue
    seen.add(path)
    if not path.is_file():
        raise SystemExit(f"Missing editor import {path.relative_to(editor)}")
    for name in re.findall(r"^use ([\w/]+)", path.read_text(), re.M):
        module = f"{name}.fdg"
        if (engine / module).is_file():
            pending.append(editor / module)
print(f"PASS {len(seen)} editor modules")
