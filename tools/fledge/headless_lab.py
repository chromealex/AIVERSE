"""Check the exact built-in registration before selecting standalone headless."""
import hashlib
import json
from pathlib import Path
import re


def check_lab(root, names, sequences):
    # Read the two JSON-compatible literals from the compiled registration.
    # Fail closed if its format changes. Do not maintain a second digest list.
    source = Path(__file__).resolve().parents[2] / "engine/fledge/game/headless_rules.fdg"
    text = source.read_text(encoding="utf-8")
    if set(sequences.values()) == {("scripts/bench.lua",)}:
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
    _check_sources(root, names, hashes)


def check_catalog(root, names, sequences, views):
    """Match the built-in simulation, never the project directory name."""
    source = Path(__file__).resolve().parents[2] / "engine/fledge/game/headless_rules.fdg"
    text = source.read_text(encoding="utf-8")
    entries = set(sequences.values())
    if len(entries) != 1:
        raise ValueError("maps need different registrations")
    ordered = entries.pop()
    # Read the same pins as headless_rules.select_binding. A format change
    # disables AUTO until both sides agree on the new registration.
    if ordered == ("scripts/bench.lua",) or ordered[:1] == ("scripts/abilities.lua",):
        return check_lab(root, names, sequences)
    if ordered == ("scripts/rules.lua", "scripts/abilities.lua"):
        start = text.index('if len(names)==2&&first=="scripts/rules.lua"&&names[1]=="scripts/abilities.lua"')
        end = text.index("}, register:standard.scripted", start)
        hashes = json.loads(text[text.index("hashes:{", start, end) + len("hashes:"):end + 1])
    elif len(ordered) == 1:
        pins = dict(re.findall(
            r'if first=="(scripts/[a-z_]+[.]lua)" \{ return Binding \{alternatives:\[\], names, '
            r'hashes:\{first:"([^"]+)"\}, register:standard[.][a-z_]+ \} \}', text))
        if ordered[0] not in pins:
            raise ValueError("unknown simulation")
        hashes = {ordered[0]: pins[ordered[0]]}
    else:
        raise ValueError("unknown script sequence")
    # Only view-only sources are outside the simulation registration.
    _check_sources(root, set(names) - (views - set(hashes)), hashes)


def _check_sources(root, names, hashes):
    if set(hashes) != {name for name in names if name.endswith(".lua")}:
        raise ValueError("simulation sources changed")
    for name, pins in hashes.items():
        if not re.fullmatch(r"[a-f0-9]{64}(?:[|][a-f0-9]{64})*", pins):
            raise ValueError("invalid simulation pin")
        if hashlib.sha256((root / name).read_bytes()).hexdigest() not in pins.split("|"):
            raise ValueError("simulation source changed")
