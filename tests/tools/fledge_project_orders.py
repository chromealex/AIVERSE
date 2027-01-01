"""Replay actual kCmdScript inputs in a native and a standalone fixed-point match."""
import argparse
import json
from pathlib import Path
import re
import statistics
import struct
import tempfile

import fledge_project_hooks as hooks


# ScriptCommands.cpp assigns slots by sorted id, while args keep authored order.
RULES = {"commands": {
    "zap": {"fn": "beam", "cost": {"gold": 20}, "cooldown": 1,
            "targets": "peasant", "args": [
                {"name": "where", "type": "point"},
                {"name": "whom", "type": "unit", "own": True},
                {"name": "how", "type": "enum", "values": ["low", "high"]}]},
    "add": {"cost": {"gold": 200}, "cooldown": 1,
            "args": {"n": {"type": "int", "min": -3, "max": 7}, "ok": {"type": "bool"}}}
}}
HANDLERS = """
on("start", function()
  local mine = game.units({owner=1, type="peasant"})
  local theirs = game.units({owner=2, type="peasant"})
  game.log("orders",mine[1],mine[2],theirs[1])
  state.trace = "orders:"
end)
function on_command(player, id, args)
  state.trace = state.trace .. player .. id .. args.n
  return args.ok
end
function beam(player, id, args)
  if args.whom == args.units[1] and #args.units == 2 and
      args.where.x == fx(25,2) and args.where.z == fx(9) then
    state.trace = state.trace .. player .. id .. args.how
  end
end
"""
LIMITS = {"commandBudget": 1000, "commands": {"burn": {"args": {"count": {"type": "int"}}}}}
BUDGET = """
on("start", function()
  state.trace = "orders:"
end)
function on_command(player, id, args)
  state.trace = state.trace .. "in" .. player
  local total = 0
  for i=1,args.count do total = total + i end
  state.trace = state.trace .. "out" .. player .. total
end
"""


def order(tick, player, slot, seq, args, units=()):
    # Replay v3 command_io: HAS_ARGS, kCmdScript, selection, no target,
    # zero point, definition slot and signed 64-bit argument words.
    return (struct.pack("<IBBHII", tick, player, 2, 57, seq, len(units))
            + struct.pack(f"<{len(units)}Q", *units)
            + struct.pack("<II3qqI", 0xffffffff, 0, 0, 0, 0, slot, len(args))
            + struct.pack(f"<{len(args)}q", *args))


def commands(text, budget):
    if budget:
        return [order(3, 1, 0, 1, [5000]), order(3, 1, 0, 2, [1]),
                order(3, 2, 0, 1, [2]), order(4, 1, 0, 3, [3])]
    a, b, foreign = map(int, re.findall(r"orders (\d+) (\d+) (\d+)", text)[0])
    assert len({a, b, foreign}) == 3
    units = [b, foreign, a, b]
    point = [25 << 15, 9 << 16]
    return [
        order(2, 1, 0, 1, [8, 1]),  # invalid integer
        order(3, 1, 0, 2, [1, 2]),  # invalid bool
        order(4, 1, 0, 3, [-2, 0]),  # refuses, no cooldown
        order(5, 1, 0, 4, [3, 1]),
        order(6, 1, 0, 5, [4, 1]),  # cooldown
        order(7, 1, 1, 6, [*point, foreign, 1], units),
        order(8, 1, 1, 7, [*point, a, 2], units),
        order(9, 1, 1, 8, [*point, a, 1], units),
        order(24, 1, 0, 9, [5, 1]),  # last blocked tick
        order(25, 1, 0, 10, [6, 1]),
        order(45, 1, 0, 11, [7, 1]),  # cooldown expired but only 80 gold left
    ]


def recording(raw, orders, marks):
    # Keep real rules and map paths/hash, seed, rate and delay from --record.
    assert raw.startswith(b"RTRP\x03\0\0\0")
    offset = 8
    for _ in range(3):
        offset += 4 + struct.unpack_from("<I", raw, offset)[0]
    offset += 24
    assert struct.unpack_from("<I", raw, offset)[0] == 60
    # Walk the original bot orders and sums to preserve the exact mode and build.
    count = struct.unpack_from("<I", raw, offset + 16)[0]
    pos = offset + 20
    for _ in range(count):
        flags = raw[pos + 5]
        pos += 56 + 8 * struct.unpack_from("<I", raw, pos + 12)[0]
        if flags & 2:
            pos += 4 + 8 * struct.unpack_from("<I", raw, pos)[0]
    pos += 4 + 12 * struct.unpack_from("<I", raw, pos)[0]
    assert raw[pos] == 0 and struct.unpack_from("<I", raw, pos + 1)[0] == len(raw) - pos - 5
    return (raw[:offset] + struct.pack("<IQII", 60, marks.get(60, 0), 20, len(orders))
            + b"".join(orders) + struct.pack("<I", len(marks))
            + b"".join(struct.pack("<IQ", tick, value) for tick, value in marks.items())
            + raw[pos:])


def capture(exe, game, tick, trace):
    text, _ = hooks.run(exe, game, "--replay", "orders.rpl", "--at", str(tick), "--detail", "2",
                        "--desync-report", "orders.bin", "--with-state")
    report = (game.parent / "orders.bin").read_bytes()
    at, value = struct.unpack_from("<IQ", report, 8)
    assert at == tick and f"tick {tick}, checksum {value:016x}" in text
    assert trace.encode() + b"!" in report, (tick, re.findall(rb"orders:[\w-]*", report))
    return value


def check(programs, game, budget, repeat):
    text, _ = hooks.run(programs[0], game, "--record", "base.rpl")
    raw = (game.parent / "base.rpl").read_bytes()
    rows = commands(text, budget)
    path = game.parent / "orders.rpl"
    path.write_bytes(recording(raw, rows, {}))
    trace = "orders:1add-21add31zaphigh"
    traces = ["orders:in1in2out23in1out16"]*3 if budget else [trace, trace+"1add6", trace+"1add6"]
    marks = {tick: capture(programs[0], game, tick, want) for tick, want in zip((20,40,60),traces)}
    path.write_bytes(recording(raw, rows, marks))
    for tick, want in zip(marks, traces):
        assert capture(programs[1], game, tick, want) == marks[tick]
    print("budget" if budget else "orders", *(f"{v:016x}" for v in marks.values()), flush=True)
    wall = [[], []]
    for pair in range(repeat + 1):
        for i in (pair % 2, 1 - pair % 2):
            text, elapsed = hooks.run(programs[i], game, "--replay", "orders.rpl")
            assert f"Replay OK: 60 ticks, {len(rows)} commands, 3 checkpoints" in text
            if pair:
                wall[i].append(elapsed)
    if repeat:
        print("median replay ms", *(round(statistics.median(times), 2) for times in wall))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("native", type=Path)
    parser.add_argument("fledge", type=Path)
    parser.add_argument("--repeat", type=int, default=0)
    args = parser.parse_args()
    if args.repeat < 0:
        parser.error("--repeat must be nonnegative")
    for budget in (False, True):
        with tempfile.TemporaryDirectory() as work:
            source = (BUDGET if budget else HANDLERS) + """
on("tick", function(tick)
  state.marker = state.trace .. "!"
end)
"""
            game = hooks.project(Path(work), "scripts/orders.lua", source)
            rules = game / "rules.json"
            extra = json.dumps(LIMITS if budget else RULES)[1:-1]
            rules.write_text(rules.read_text().replace('"victory":', extra + ',"victory":'))
            check((args.native.resolve(), args.fledge.resolve()), game, budget, args.repeat)
