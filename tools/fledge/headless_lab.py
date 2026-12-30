"""Check the exact built-in registration before selecting standalone lua_lab."""
import hashlib
import json
from pathlib import Path
import re


def check_lab(root, names, sequences):
    # Read the two JSON-compatible literals from the compiled registration.
    # Fail closed if its format changes. Do not maintain a second digest list.
    source = Path(__file__).resolve().parents[2] / "engine/fledge/game/headless_rules.fdg"
    text = source.read_text(encoding="utf-8")
    if root.name == "bench":
        ordered = ["scripts/bench.lua"]
        match = re.search(r'if first=="scripts/bench[.]lua" [^\n]*hashes:\{first:"([^"]+)"\},register:lab_bench.register', text)
        if not match:
            raise ValueError("missing benchmark registration")
        hashes = {ordered[0]: match[1]}
    else:
        end = text.index("},register:lab_rules.register}")
        start = text.rindex("let ordered = ", 0, end) + len("let ordered = ")
        ordered = json.loads(text[start:end].splitlines()[0])
        hashes = json.loads(text[text.rindex("hashes:{", start, end) + len("hashes:"):end + 1])
    if not sequences or any(list(seq) != ordered for seq in sequences.values()):
        raise ValueError("lab registration changed")
    if set(hashes) != {name for name in names if name.endswith(".lua")}:
        raise ValueError("lab sources changed")
    for name, pins in hashes.items():
        if not re.fullmatch(r"[a-f0-9]{64}(?:[|][a-f0-9]{64})*", pins):
            raise ValueError("invalid lab pin")
        if hashlib.sha256((root / name).read_bytes()).hexdigest() not in pins.split("|"):
            raise ValueError("lab source changed")
