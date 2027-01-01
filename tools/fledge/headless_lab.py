"""Check the exact built-in registration before selecting standalone headless."""
import hashlib
import json
from pathlib import Path
import re
import subprocess
import tempfile


def _registrations():
    source = Path(__file__).resolve().parents[2] / "engine/fledge/game/headless_rules.fdg"
    return source.read_text(encoding="utf-8")


def check_lab(root, names, sequences):
    sequence = next(iter(sequences.values()), ())
    hashes = _lab_pins(_registrations(), sequence)
    if any(entry != sequence for entry in sequences.values()):
        raise ValueError("lab registration changed")
    _check_sources(root, names, hashes)


def _lab_pins(text, sequence):
    if sequence == ("scripts/bench.lua",):
        ordered = ["scripts/bench.lua"]
        match = re.search(r'if len[(]names[)]==1&&first=="scripts/bench[.]lua" [^\n]*hashes:\{first:"([^"]+)"\},register:lab_bench.register', text)
        if not match:
            raise ValueError("missing benchmark registration")
        hashes = {ordered[0]: match[1]}
    else:
        end = text.index("},register:lab_rules.register}")
        start = text.rindex("let ordered = lab_rules.files()", 0, end)
        source = Path(__file__).resolve().parents[2] / "engine/fledge/game/lab_rules.fdg"
        definition = source.read_text(encoding="utf-8")
        marker = "fn files() -> [str] = "
        ordered = json.loads(definition[definition.index(marker) + len(marker):].splitlines()[0])
        hashes = json.loads(text[text.rindex("hashes:{", start, end) + len("hashes:"):end + 1])
    if list(sequence) != ordered:
        raise ValueError("lab registration changed")
    return hashes


def _factory(root, names, sequences, wizard):
    # All maps share one interpreter launch. Pass only data to a fixed entry
    # point in the engine package. Never compile or run project files.
    # Include the bytes of explicitly listed wizard JSON in the offline
    # digest. Neither the map documents nor adjacent data grant a binding.
    layers = {name for row in sequences.values() for name in row if name.endswith(".json")}
    sources = {name: (root / name).read_bytes().decode("utf-8")
               for name in sorted(names) if name.endswith(".lua") or name in layers}
    payload = json.dumps({"sources": sources, "sequences": sorted(set(sequences.values()))},
                         ensure_ascii=False).encode("utf-8")
    # CMake carries the digest of the accepted input in the generated build
    # rule. Rebuilding unchanged data does not require compiling the checker.
    # Swapping two maps' registrations preserves the set passed to the
    # parser. Bind the build guard to their individual ordered lists too.
    assignments = json.dumps(sequences, sort_keys=True).encode("utf-8")
    digest = hashlib.sha256(payload + b"\0" + assignments).hexdigest()
    if wizard.check:
        if digest != wizard.wizard_digest:
            raise ValueError("scripts or map registrations changed")
        return
    engine = Path(__file__).resolve().parents[2] / "engine/fledge"
    command = [wizard.wizard_compiler, "run", "--interpret"]
    if wizard.wizard_float:
        command.extend(["--feature", "float"])
    with tempfile.TemporaryDirectory(dir=wizard.wizard_work) as folder:
        path = Path(folder).absolute() / "catalog.json"
        path.write_bytes(payload)
        try:
            result = subprocess.run([*command, "tools/wizard_catalog.fdg", path], cwd=engine,
                                    stdin=subprocess.DEVNULL, capture_output=True, timeout=60)
        except subprocess.TimeoutExpired as exc:
            raise ValueError("script validation timed out") from exc
    if result.returncode or result.stdout.strip() != b"ok":
        raise ValueError("invalid script registration")
    wizard.wizard_digest = digest


def check_catalog(root, names, sequences, views, wizard=None):
    """Match the built-in simulation, never the project directory name."""
    if not any(sequences.values()):
        raise ValueError("missing catalog entries")
    if wizard and wizard.wizard_digest:
        return _factory(root, set(names) - views, sequences, wizard)
    text = _registrations()
    # Match the binding for each map independently. A helper shared by
    # multiple registrations must satisfy every pin, even across CRLF variants.
    try:
        registrations = [_catalog_pins(text, ordered) for ordered in set(sequences.values())]
    except ValueError:
        # Only the pinned checkout can inspect unknown hook sequences or
        # wizard data. Never upgrade a static build to a new registration.
        if not wizard or wizard.check:
            raise
        return _factory(root, set(names) - views, sequences, wizard)
    hashes = {}
    for registration in registrations:
        for name, pins in registration.items():
            allowed = set(pins.split("|")) & set(hashes.get(name, pins).split("|"))
            hashes[name] = "|".join(sorted(allowed))
    _check_sources(root, set(names) - (views - set(hashes)), hashes)


def _catalog_pins(text, ordered):
    # Read the same pins as headless_rules.select_binding. A format change
    # disables AUTO until both sides agree on the new registration.
    if ordered == ("scripts/bench.lua",) or ordered[:1] == ("scripts/abilities.lua",):
        return _lab_pins(text, ordered)
    # As in select_binding, keep the scripted pair contiguous. Both
    # scripted and raid define the global on_start, so they cannot coexist.
    if len(ordered) > 4 or ("scripts/raid.lua" in ordered and "scripts/rules.lua" in ordered):
        raise ValueError("conflicting script registrations")
    hashes = {}
    while ordered:
        size = 2 if ordered[0] == "scripts/rules.lua" else 1
        part = _standard_pins(text, ordered[:size])
        if hashes.keys() & part.keys():
            raise ValueError("duplicate script registration")
        hashes.update(part)
        ordered = ordered[size:]
    return hashes


def _standard_pins(text, ordered):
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
    return hashes


def _check_sources(root, names, hashes):
    if set(hashes) != {name for name in names if name.endswith(".lua")}:
        raise ValueError("simulation sources changed")
    for name, pins in hashes.items():
        if not re.fullmatch(r"[a-f0-9]{64}(?:[|][a-f0-9]{64})*", pins):
            raise ValueError("invalid simulation pin")
        if hashlib.sha256((root / name).read_bytes()).hexdigest() not in pins.split("|"):
            raise ValueError("simulation source changed")
