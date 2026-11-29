#!/usr/bin/env python3
"""Unit tests for tools/balance/economy_model.py and the example model in examples/balance/."""
import importlib.util
import io
import json
import sys
import tempfile
import unittest
from contextlib import redirect_stdout
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
EXAMPLE = ROOT / "examples/balance/tier_ladder_model.py"
spec = importlib.util.spec_from_file_location("economy_model", HERE / "economy_model.py")
em = importlib.util.module_from_spec(spec)
sys.modules["economy_model"] = em
spec.loader.exec_module(em)

TOY = '''
PROFILES = ("a", "b")
PARAMS = {"rate": 1.0, "goal": 50_000.0}
DAY = {"sessions_by_day": (3.0,), "session_min_by_day": (10.0,)}

class P:
    def __init__(self, profile, params, rng):
        self.k = 2.0 if profile == "b" else 1.0
        self.p, self.t, self.coins, self.done = params, 0.0, 0.0, None
    def play(self, s):
        self.coins += s * self.p["rate"] * self.k
        self.t += s
        if self.done is None and self.coins >= self.p["goal"]:
            self.done = round(self.t / 86400, 3)
    def away(self, s):
        self.t += s
    def report(self):
        return {"done_day": self.done, "coins": self.coins}

def make(profile, params, rng):
    return P(profile, params, rng)
'''


class DayPlanTest(unittest.TestCase):
    def test_deterministic_and_seed_dependent(self):
        self.assertEqual(em.day_plan(10, 3), em.day_plan(10, 3))
        self.assertNotEqual(em.day_plan(10, 3), em.day_plan(10, 4))

    def test_gaps_lengths_and_day_alignment(self):
        day = {"sessions_by_day": (4.4,), "session_min_by_day": (9.0,), "min_gap_min": 25.0}
        plan = em.day_plan(14, 5, day)
        self.assertTrue(all(play == 9 * 60 for play, _ in plan))
        self.assertTrue(all(away >= 25 * 60 - 1e-6 for _, away in plan[:-1]))
        self.assertEqual(plan[0][0], 9 * 60)  # day 0 starts with a session at the install
        total = sum(a + b for a, b in plan)
        self.assertGreater(total, 13 * 86400)

    def test_counts_follow_the_mean(self):
        plan = em.day_plan(200, 1, {"sessions_by_day": (3.5,), "session_min_by_day": (5.0,)})
        self.assertAlmostEqual(len(plan) / 200, 3.5, delta=0.25)

    def test_invalid(self):
        with self.assertRaises(ValueError):
            em.day_plan(0, 1)
        with self.assertRaises(ValueError):
            em.day_plan(1, 1, {"wake_h": (20.0, 8.0)})


class HarnessTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        path = Path(self.tmp.name) / "toy.py"
        path.write_text(TOY)
        self.path = path
        self.model = em.load_model(path)

    def tearDown(self):
        self.tmp.cleanup()

    def test_run_same_plan_for_every_profile(self):
        r = em.run(self.model, days=5, seed=2)
        self.assertAlmostEqual(r["b"]["coins"], 2 * r["a"]["coins"])
        self.assertEqual(r, em.run(self.model, days=5, seed=2))

    def test_overrides_do_not_leak(self):
        em.run(self.model, 3, 1, {"rate": 5.0})
        self.assertEqual(self.model.PARAMS["rate"], 1.0)
        with self.assertRaises(KeyError):
            em.run(self.model, 3, 1, {"typo": 1})

    def test_sweep_rows(self):
        rows = em.sweep(self.model, "rate", [1.0, 2.0], [1, 2], days=3)
        self.assertEqual([(r["value"], r["seed"]) for r in rows], [(1.0, 1), (1.0, 2), (2.0, 1), (2.0, 2)])
        self.assertAlmostEqual(rows[2]["reports"]["a"]["coins"], 2 * rows[0]["reports"]["a"]["coins"])

    def test_check_hits_and_misses(self):
        reports = {"a": {"done_day": 3.0}, "b": {"done_day": None}}
        rows = em.check(reports, [{"profile": "a", "metric": "done_day", "min": 2, "max": 4},
                                  {"profile": "a", "metric": "done_day", "max": 2},
                                  {"profile": "b", "metric": "done_day", "max": 99}])
        self.assertEqual([r["hit"] for r in rows], [True, False, False])
        with self.assertRaises(KeyError):
            em.check(reports, [{"profile": "zz", "metric": "done_day"}])

    def test_cli_check_exit_status(self):
        targets = Path(self.tmp.name) / "t.json"
        targets.write_text(json.dumps([{"profile": "a", "metric": "coins", "min": 1}]))
        with redirect_stdout(io.StringIO()):
            self.assertEqual(em.main(["check", str(self.path), "--targets", str(targets), "--days", "2"]), 0)
            targets.write_text(json.dumps([{"profile": "a", "metric": "coins", "min": 1e12}]))
            self.assertEqual(em.main(["check", str(self.path), "--targets", str(targets), "--days", "2"]), 1)

    def test_missing_contract(self):
        bad = Path(self.tmp.name) / "bad.py"
        bad.write_text("PARAMS = {}\n")
        with self.assertRaises(ValueError):
            em.load_model(bad)


class ExampleModelTest(unittest.TestCase):
    def test_example_golden(self):
        model = em.load_model(EXAMPLE)
        r = em.run(model, days=40, seed=1)
        self.assertEqual(set(r), {"target", "none", "heavy"})
        self.assertTrue(all(rep["tiers_open"] == 6 for rep in r.values()))
        self.assertEqual(r["none"]["ads_per_day"], 0.0)
        # the ordering the example exists to show: heavy <= target < no ads
        self.assertLessEqual(r["heavy"]["done_day"], r["target"]["done_day"])
        self.assertLess(r["target"]["done_day"], r["none"]["done_day"])
        self.assertEqual((r["target"]["done_day"], r["none"]["done_day"], r["heavy"]["done_day"]),
                         (7.36, 15.64, 6.35))


if __name__ == "__main__":
    unittest.main()
