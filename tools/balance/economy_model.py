#!/usr/bin/env python3
"""Design-time economy model harness: play proposed rules for several player profiles on real days.

Not the game. Before a build exists, a small seeded model of the proposed rules plays the same days for
each profile, so the curves in a design document come from a run instead of a guess. The harness owns
what every model needs; the model module owns the rules.

A model module defines:
    PARAMS            dict of every number the design quotes (one source of truth)
    PROFILES          tuple of profile names, e.g. ("target", "none", "heavy")
    DAY               optional dict for day_plan(): sessions_by_day, session_min_by_day, wake_h, min_gap_min
    make(profile, params, rng) -> player with:
        play(seconds)   one session of active play
        away(seconds)   time between sessions
        report()        dict of numeric metrics (e.g. done_day, ads_per_day); None for "never"

Commands (stdlib only, deterministic for a seed):
    economy_model.py run MODEL [--days N] [--seed S] [--set key=value ...]
    economy_model.py sweep MODEL --param key --values a,b,c [--seeds 1,2] [--days N]
    economy_model.py check MODEL --targets targets.json [--days N] [--seed S]

targets.json: [{"profile": "target", "metric": "done_day", "min": 14, "max": 16}, ...]
Output is JSON on stdout; `check` exits 1 when any target misses.
"""
from __future__ import annotations

import argparse
import copy
import importlib.util
import json
import random
import sys
from pathlib import Path

DAY_DEFAULTS = {
    "sessions_by_day": (4.0,),
    "session_min_by_day": (8.0,),
    "wake_h": (8.0, 23.5),
    "min_gap_min": 25.0,
}


def day_plan(days: int, seed: int, day: dict | None = None) -> list[tuple[float, float]]:
    """(play seconds, away seconds) per session for `days` days since install.

    Each day's session count is its analytics mean rounded at random; sessions fall at random waking hours at
    least min_gap_min apart; day 0 starts at the install, which is the start of the waking window, so model
    days line up with analytics calendar days. The same seed gives every profile the same plan.
    """
    cfg = dict(DAY_DEFAULTS, **(day or {}))
    if days < 1:
        raise ValueError("days must be >= 1")
    lo, hi = cfg["wake_h"][0] * 3600.0, cfg["wake_h"][1] * 3600.0
    if not 0 <= lo < hi <= 86400:
        raise ValueError("wake_h must be (start, end) hours within a day")
    rng = random.Random(seed * 1_000_003 + 17)
    starts: list[tuple[float, float]] = []
    for d in range(days):
        mean = cfg["sessions_by_day"][min(d, len(cfg["sessions_by_day"]) - 1)]
        n = max(1, int(mean) + (rng.random() < mean - int(mean)))
        length = cfg["session_min_by_day"][min(d, len(cfg["session_min_by_day"]) - 1)] * 60.0
        gap = length + cfg["min_gap_min"] * 60.0
        n = min(n, max(1, int((hi - lo) // gap) + 1))
        ts: list[float] = []
        for _ in range(200):
            ts = sorted([lo] + [rng.uniform(lo, hi) for _ in range(n - 1)]) if d == 0 else \
                sorted(rng.uniform(lo, hi) for _ in range(n))
            if all(b - a >= gap for a, b in zip(ts, ts[1:])):
                break
        else:  # evenly spaced fallback keeps the gap rule true
            step = (hi - lo) / n
            ts = [lo + step * k for k in range(n)]
        starts += [(d * 86400.0 + s - lo, length) for s in ts]
    out = []
    for k, (s, ln) in enumerate(starts):
        nxt = starts[k + 1][0] if k + 1 < len(starts) else s + ln + 3600.0
        out.append((ln, max(60.0, nxt - s - ln)))
    return out


def load_model(path: str | Path):
    path = Path(path)
    spec = importlib.util.spec_from_file_location(f"economy_model_{path.stem}", path)
    if spec is None or spec.loader is None:
        raise ValueError(f"cannot load model {path}")
    module = importlib.util.module_from_spec(spec)
    sys.modules[spec.name] = module  # dataclasses in the model resolve their module here
    spec.loader.exec_module(module)
    for name in ("PARAMS", "PROFILES", "make"):
        if not hasattr(module, name):
            raise ValueError(f"model {path} has no {name}")
    return module


def params_with(model, overrides: dict | None = None) -> dict:
    params = copy.deepcopy(model.PARAMS)
    for key, value in (overrides or {}).items():
        if key not in params:
            raise KeyError(f"unknown parameter: {key}")
        params[key] = value
    return params


def run(model, days: int = 30, seed: int = 1, overrides: dict | None = None) -> dict:
    """Every profile on the same seeded day plan. Returns {profile: report}."""
    params = params_with(model, overrides)
    plan = day_plan(days, seed, getattr(model, "DAY", None))
    reports = {}
    for profile in model.PROFILES:
        player = model.make(profile, params, random.Random(seed * 7919 + 1))
        for play_s, away_s in plan:
            player.play(play_s)
            player.away(away_s)
        reports[profile] = player.report()
    return reports


def sweep(model, param: str, values: list, seeds: list[int], days: int = 30) -> list[dict]:
    """One lever at a time, each value on every seed: the noise band is the spread across seeds."""
    rows = []
    for value in values:
        for seed in seeds:
            rows.append({"param": param, "value": value, "seed": seed,
                         "reports": run(model, days, seed, {param: value})})
    return rows


def check(reports: dict, targets: list[dict]) -> list[dict]:
    """Targets as numbers with misses visible. A metric of None ("never happened") misses any bound."""
    rows = []
    for t in targets:
        profile, metric = t["profile"], t["metric"]
        if profile not in reports:
            raise KeyError(f"unknown profile: {profile}")
        value = reports[profile].get(metric)
        lo, hi = t.get("min"), t.get("max")
        hit = value is not None and (lo is None or value >= lo) and (hi is None or value <= hi)
        rows.append({"profile": profile, "metric": metric, "min": lo, "max": hi, "value": value, "hit": hit})
    return rows


def _value(text: str):
    try:
        return json.loads(text)
    except json.JSONDecodeError:
        return text


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    for name in ("run", "sweep", "check"):
        p = sub.add_parser(name)
        p.add_argument("model")
        p.add_argument("--days", type=int, default=30)
        if name != "sweep":
            p.add_argument("--seed", type=int, default=1)
        p.add_argument("--set", action="append", default=[], metavar="KEY=VALUE")
        if name == "sweep":
            p.add_argument("--param", required=True)
            p.add_argument("--values", required=True)
            p.add_argument("--seeds", default="1,2")
        if name == "check":
            p.add_argument("--targets", required=True)
    args = ap.parse_args(argv)
    model = load_model(args.model)
    overrides = {}
    for item in args.set:
        key, sep, value = item.partition("=")
        if not sep:
            ap.error(f"--set needs KEY=VALUE: {item}")
        overrides[key] = _value(value)
    if overrides:
        model.PARAMS = params_with(model, overrides)
    if args.cmd == "run":
        out = run(model, args.days, args.seed)
    elif args.cmd == "sweep":
        out = sweep(model, args.param, [_value(v) for v in args.values.split(",")],
                    [int(s) for s in args.seeds.split(",")], args.days)
    else:
        rows = check(run(model, args.days, args.seed), json.loads(Path(args.targets).read_text()))
        print(json.dumps(rows, indent=1))
        return 0 if all(r["hit"] for r in rows) else 1
    print(json.dumps(out, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
