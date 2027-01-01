#!/usr/bin/env python3
"""Build a LivePatch Logic payload (docs/livepatch.md, Stage 33) for livepatch_propose.

Mirrors the device-side grammar of engine/game/LiveRules.h (target "rules") and the native module config owner
(target native:<id>). The device stays authoritative: it re-parses the rules with loadRules and refuses structure
changes.

  pack_logic.py rules --set mushroom:move.speed=3.5 --set tower:weapons.0.damage=3
  pack_logic.py native:my_module --config config.json
  pack_logic.py fledge:income --script income.twin.fdg
Fledge source is for interpreter-enabled headless only. The interpreter checks syntax, hooks
and host bindings. Exactly six bytes spelling static restore the compiled implementation.
Prints {"kind":"Logic","target":...,"payload_base64":...}. Gameplay Lua is never a Logic payload.
"""
import argparse
import base64
import json
import re
import sys

MAX_SCRIPT_BYTES = 262144
MAX_OPS = 64
MAX_RULES_BYTES = 64 * 1024
MAX_NATIVE_BYTES = 64 * 1024
NUMBER = re.compile(r"(0|[1-9][0-9]*)(\.[0-9]+)?")
FIELD = re.compile(r"health\.(max|armor|regen)|move\.speed|sight|cost\.[A-Za-z0-9_.\-]+|"
                   r"weapons\.(0|[1-9][0-9]?)\.(range|minRange|damage|cooldown)")
POSITIVE = re.compile(r"health\.max|move\.speed|cost\.time|weapons\.[0-9]+\.(range|cooldown)")
TARGET = re.compile(r"[A-Za-z0-9_.:\-]{1,64}")


class PackError(ValueError):
    pass


def parse_set(text):
    """TYPE:FIELD=VALUE (the type id may contain dots, so ':' separates it)."""
    head, eq, value = text.rpartition("=")
    type_id, colon, field = head.rpartition(":")
    if not eq or not colon or not type_id:
        raise PackError(f"expected TYPE:FIELD=VALUE, got {text!r}")
    return {"type": type_id, "field": field, "value": value}


def build_rules(ops):
    if not 1 <= len(ops) <= MAX_OPS:
        raise PackError(f"1..{MAX_OPS} ops")
    out = []
    for op in ops:
        field, value = op["field"], str(op["value"])
        if not FIELD.fullmatch(field):
            raise PackError(f"field {field!r} is not tunable live")
        if not NUMBER.fullmatch(value):
            raise PackError(f"not a plain non-negative decimal: {value!r}")
        if POSITIVE.fullmatch(field) and float(value) == 0:
            raise PackError(f"{field} must be > 0")
        out.append({"type": op["type"], "field": field, "value": json.loads(value)})
    data = json.dumps({"set": out}, separators=(",", ":")).encode()
    if len(data) > MAX_RULES_BYTES:
        raise PackError("payload too large")
    return data


def build_native(config_text):
    try:
        config = json.loads(config_text)
    except ValueError as e:
        raise PackError(f"config: {e}") from e
    if not isinstance(config, dict):
        raise PackError("config must be a JSON object")
    data = json.dumps(config, separators=(",", ":")).encode()
    if len(data) > MAX_NATIVE_BYTES:
        raise PackError("payload too large")
    return data


def check_script_args(target, ops, config, script):
    if __package__:
        from .store import fledge_twin_module
    else:
        from store import fledge_twin_module
    if not fledge_twin_module(target):
        raise PackError("expected fledge:<id> for --script")
    if ops or config is not None or script is None:
        raise PackError("fledge:<id> requires --script alone")


def build_script(source):
    # Preserve the exact bytes used for comparison against the saved project file.
    if not isinstance(source, bytes) or len(source) > MAX_SCRIPT_BYTES or b"\0" in source:
        raise PackError("expected up to 262144 bytes of Fledge source without NUL")
    try:
        text = source.decode("utf-8")
    except UnicodeDecodeError as error:
        raise PackError("expected UTF-8 Fledge source") from error
    if not text.strip() or (text.strip() == "static" and source != b"static"):
        raise PackError("expected Fledge source or exact static reset")
    return source


def build(target, ops=None, config_text=None, script=None):
    if script is not None or target.startswith("fledge:"):
        check_script_args(target, ops, config_text, script)
        return build_script(script)
    if target == "rules":
        return build_rules(ops or [])
    if target.startswith("native:") and TARGET.fullmatch(target) and len(target) > 7:
        return build_native(config_text or "")
    raise PackError(f"unknown Logic target {target!r}")


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("target")
    ap.add_argument("--set", action="append", default=[], help="TYPE:FIELD=VALUE (target rules)")
    ap.add_argument("--config", help="JSON file with the new module config (target native:<id>)")
    ap.add_argument("--script", help="Fledge source or exact static reset (fledge:<id>, interpreter-enabled headless)")
    a = ap.parse_args(argv)
    try:
        if a.script is not None or a.target.startswith("fledge:"):
            check_script_args(a.target, a.set, a.config, a.script)
            try:
                with open(a.script, "rb") as f:
                    data = build_script(f.read(MAX_SCRIPT_BYTES + 1))
            except OSError as error:
                raise PackError("cannot read --script file") from error
        else:
            text = None
            if a.config:
                with open(a.config, encoding="utf-8") as f:
                    text = f.read()
            data = build(a.target, [parse_set(s) for s in a.set], text)
    except (PackError, OSError) as e:
        print(f"pack_logic: {e}", file=sys.stderr)
        return 2
    print(json.dumps({"kind": "Logic", "target": a.target, "payload_base64": base64.b64encode(data).decode()}))
    return 0


if __name__ == "__main__":
    sys.exit(main())
