#!/usr/bin/env python3
"""Build a LivePatch Object payload (docs/livepatch.md, Stage 31) for livepatch_propose.

Mirrors the device-side checks of engine/livepatch/ObjectPatch.h: target entity:INDEX:GENERATION for set/remove,
world for spawn; at most 16 ops; plain decimal numbers (no exponent); nothing after a remove.

  pack_object.py --target entity:12:3 --set Transform.pos=1,0,2.5 --set Unit.hp=40
  pack_object.py --target world --spawn marine:1:4,0,2
  pack_object.py --target entity:12:3 --remove
Prints {"kind":"Object","target":...,"payload_base64":...}.
"""
import argparse
import base64
import json
import re
import sys

MAX_OPS = 16
MAX_BYTES = 16 * 1024
NAME = re.compile(r"[A-Za-z0-9_.:\-]{1,64}")
NUMBER = re.compile(r"-?(0|[1-9][0-9]*)(\.[0-9]+)?")
ENTITY = re.compile(r"entity:(0|[1-9][0-9]{0,9}):(0|[1-9][0-9]{0,9})")


class PackError(ValueError):
    pass


def number(text):
    if not NUMBER.fullmatch(text):
        raise PackError(f"not a plain decimal: {text!r}")
    return json.loads(text)


def entity_target(target):
    m = ENTITY.fullmatch(target or "")
    return bool(m) and int(m.group(1)) < 2**32 - 1 and int(m.group(2)) < 2**32


def build(target, ops):
    if target != "world" and not entity_target(target):
        raise PackError("target must be entity:INDEX:GENERATION or world")
    if not ops or len(ops) > MAX_OPS:
        raise PackError(f"1..{MAX_OPS} ops")
    removed = False
    for op in ops:
        if removed:
            raise PackError("no op after remove")
        kind = op.get("op")
        if kind == "set":
            if target == "world" or set(op) != {"op", "component", "field", "value"}:
                raise PackError("set needs an entity target and component, field, value")
            if not NAME.fullmatch(op["component"]) or not NAME.fullmatch(op["field"]):
                raise PackError("component/field names")
        elif kind == "remove":
            if target == "world" or set(op) != {"op"}:
                raise PackError("remove needs an entity target")
            removed = True
        elif kind == "spawn":
            if target != "world" or set(op) != {"op", "type", "owner", "point"}:
                raise PackError("spawn needs the world target and type, owner, point")
            if not NAME.fullmatch(op["type"]) or not isinstance(op["owner"], int) or op["owner"] < 0:
                raise PackError("spawn type/owner")
            if not isinstance(op["point"], list) or len(op["point"]) != 3:
                raise PackError("spawn point")
        else:
            raise PackError(f"unknown op {kind!r}")
    data = json.dumps({"ops": ops}, separators=(",", ":")).encode()
    if len(data) > MAX_BYTES:
        raise PackError("payload over 16 KiB")
    return data


def parse_set(text):
    name, _, value = text.partition("=")
    component, _, field = name.partition(".")
    values = [number(v) for v in value.split(",")] if value else []
    if not values:
        raise PackError(f"--set {text!r}: missing value")
    return {"op": "set", "component": component, "field": field,
            "value": values[0] if len(values) == 1 else values}


def parse_spawn(text):
    parts = text.split(":")
    if len(parts) != 3:
        raise PackError("--spawn TYPE:OWNER:X,Y,Z")
    point = [number(v) for v in parts[2].split(",")]
    return {"op": "spawn", "type": parts[0], "owner": int(parts[1]), "point": point}


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--target", required=True)
    ap.add_argument("--set", action="append", default=[])
    ap.add_argument("--spawn", action="append", default=[])
    ap.add_argument("--remove", action="store_true")
    a = ap.parse_args(argv)
    try:
        ops = [parse_set(s) for s in a.set] + [parse_spawn(s) for s in a.spawn]
        if a.remove:
            ops.append({"op": "remove"})
        data = build(a.target, ops)
    except (PackError, ValueError) as e:
        print(f"pack_object: {e}", file=sys.stderr)
        return 2
    print(json.dumps({"kind": "Object", "target": a.target, "payload_base64": base64.b64encode(data).decode()}))
    return 0


if __name__ == "__main__":
    sys.exit(main())
