"""Example model for tools/balance/economy_model.py: a tiered idle ladder with machines, a gate per tier,
respawns and rewarded-ad placements. Placeholder numbers; replace PARAMS, TIERS and DAY with your design's.

Shape worth keeping: every quoted number lives in PARAMS or TIERS; the buyer follows the screen's pointer,
then the best payback, then the cheapest once nothing pays (so "the shop is empty" is measurable); every ad
reward is minutes of the player's income with an explicit cap; the target profile's ad habit is capped per
session and per day.

    python3 tools/balance/economy_model.py run examples/balance/tier_ladder_model.py --days 40
"""

from __future__ import annotations

import random
from dataclasses import dataclass, field

PROFILES = ("target", "none", "heavy")

# returning players' sessions per day and minutes per session by day since install (from analytics)
DAY = {
    "sessions_by_day": (3.2, 4.3, 4.4, 4.4, 4.1, 4.0, 3.8, 3.6, 3.4, 3.2, 3.0),
    "session_min_by_day": (9.4, 9.5, 10.3, 8.6, 8.0),
    "wake_h": (8.0, 23.5),
    "min_gap_min": 25.0,
}

# name, value of one harvested unit, a boss's grow time in minutes (None: the last tier has no boss)
TIERS = [("t1", 4, 3), ("t2", 20, 15), ("t3", 100, 60), ("t4", 500, 180), ("t5", 2_500, 240), ("t6", 25_000, None)]
NT = len(TIERS)

PARAMS = {
    "tier_jump": 10.0,  # every price of tier n+1 = tier n's x this (against x5 value: each tier slower than the last)
    "price_growth": 1.2,  # every ladder's next level
    "levels": 10,
    "tool_base": 400.0, "machine_base": 4_000.0, "machine_level_base": 3_000.0,
    "tool_yield_top": 2.0,  # units per cut: x1 at lv 1 -> x2 at lv 10
    "finger_units_s": 3.0, "machine_units_s": (0.5, 4.0),  # a machine's rate at lv 1 .. lv 10
    "bank_cap_h": 3.0,  # what machines bank while away is capped (a barn, a vault, a fuel tank)
    "boss_bouts": 3.0, "boss_level": 5, "power_step": 1.12, "bout_cooldown_min": 20.0, "heal_h": 72.0,
    # rewarded ads, in minutes of income
    "ticket_h": 4.0,  # a free next level every 4 h after use
    "return_cap_min": 60.0,  # x2 on what the machines banked, the bonus capped
    "respawn_days": (1.0, 5.0), "respawn_reward_min": (45.0, 75.0), "respawns_a_day": 2,
    "crates_a_day": 8, "crate_min": 8.0,  # optional extras a heavy viewer takes and a relaxed player mostly skips
    "target_ads_per_session": 2, "target_ads_per_day": 6,  # the target player's habit: relaxed, not every timer
}




@dataclass
class Player:
    p: dict
    rng: random.Random
    ads: str = "target"  # "none", "target" or "heavy"
    t: float = 0.0
    coins: float = 0.0
    opened: int = 1
    tool: list = field(default_factory=lambda: [1] + [0] * (NT - 1))
    machine: list = field(default_factory=lambda: [0] * NT)
    boss: dict = field(default_factory=dict)
    ticket_at: float = 180.0
    session_ads: int = 0
    daily: dict = field(default_factory=dict)
    log: list = field(default_factory=list)
    buys: list = field(default_factory=list)
    ads_log: list = field(default_factory=list)
    done_at: float | None = None

    def price(self, tier: int, base: float, level: int) -> float:
        return base * self.p["tier_jump"] ** tier * self.p["price_growth"] ** level

    # -- rates
    def machine_rate(self, t: int) -> float:
        lv = self.machine[t]
        if not lv:
            return 0.0
        lo, hi = self.p["machine_units_s"]
        return (lo + (hi - lo) * (lv - 1) / (self.p["levels"] - 1)) * TIERS[t][1]

    def income(self, active: bool = True) -> float:
        newest = max(t for t in range(self.opened) if self.tool[t])
        finger = 0.0
        if active and not self.machine[newest]:
            yld = 1.0 + (self.p["tool_yield_top"] - 1.0) * (self.tool[newest] - 1) / (self.p["levels"] - 1)
            finger = self.p["finger_units_s"] * yld * TIERS[newest][1]
        return finger + sum(self.machine_rate(t) for t in range(NT))

    # -- the shop
    def options(self) -> list:
        out = []
        for t in range(self.opened):
            if self.tool[t] < self.p["levels"]:
                out.append((self.price(t, self.p["tool_base"], self.tool[t]), ("tool", t)))
            if self.tool[t] and self.machine[t] < self.p["levels"]:
                base = self.p["machine_base"] if not self.machine[t] else self.p["machine_level_base"]
                out.append((self.price(t, base, self.machine[t]), ("machine", t)))
        return out

    def apply(self, act) -> None:
        kind, t = act
        if kind == "tool":
            self.tool[t] += 1
        else:
            self.machine[t] += 1
            grow = TIERS[t][2]
            if self.machine[t] == 1 and grow is not None and t not in self.boss:
                self.boss[t] = {"ripe_at": self.t + grow * 60, "hp": None, "bout_at": 0.0, "first": True}

    def gain(self, act) -> float:
        """Income a second this purchase adds (tried and undone; no boss is sprouted by a trial)."""
        kind, t = act
        ladder = self.tool if kind == "tool" else self.machine
        before = self.income()
        ladder[t] += 1
        after = self.income()
        ladder[t] -= 1
        return after - before

    def buy_step(self) -> bool:
        opts = self.options()
        if not opts:
            if self.done_at is None and self.opened == NT:
                self.done_at = self.t
            return False
        if self.t >= self.ticket_at and self.wants("ticket"):  # a free next level (never a new tool or machine)
            levels = [o for o in opts if (o[1][0] == "tool" and self.tool[o[1][1]]) or
                      (o[1][0] == "machine" and self.machine[o[1][1]])]
            if levels:
                cost, act = max(levels, key=lambda o: self.gain(o[1]))
                self.apply(act)
                self.ad("ticket", cost)
                self.ticket_at = self.t + self.p["ticket_h"] * 3600
                self.buys.append(self.t)
                return True
        if self.coins < min(o[0] for o in opts):
            return False
        newest = self.opened - 1
        for cost, act in opts:  # the screen's pointer: a new tier's tool, then its machine
            if act in (("tool", newest), ("machine", newest)) and (self.tool[newest] == 0 or act[0] == "machine"):
                if self.coins >= cost:
                    return self.pay(cost, act)
                if (cost - self.coins) / max(self.income(), 1e-9) < 150:
                    return False
        best = max(opts, key=lambda o: self.gain(o[1]) / o[0])
        if self.gain(best[1]) <= 0:  # nothing pays any more: a completionist buys the cheapest
            best = min(opts)
        return self.pay(*best) if self.coins >= best[0] else False

    def pay(self, cost, act) -> bool:
        self.coins -= cost
        self.apply(act)
        self.buys.append(self.t)
        return True

    # -- ads: a habit, not every timer
    def wants(self, placement: str) -> bool:
        if self.ads == "none":
            return False
        if self.ads == "heavy" or placement == "respawn":
            return True
        today = sum(n for (d, _), n in self.daily.items() if d == int(self.t // 86400))
        return self.session_ads < self.p["target_ads_per_session"] and today < self.p["target_ads_per_day"]

    def ad(self, placement: str, value: float) -> None:
        self.session_ads += 1
        key = (int(self.t // 86400), placement)
        self.daily[key] = self.daily.get(key, 0) + 1
        self.ads_log.append((self.t, placement, value))

    # -- bosses: the first one of a tier gates the next tier; respawns are one bout, finished by an ad
    def bout_damage(self, t: int) -> float:
        return self.p["power_step"] ** (self.p["levels"] * t + self.tool[t] - 1) * 300 * 0.8

    def bosses(self, dt: float, active: bool) -> None:
        for t, b in self.boss.items():
            if self.t < b["ripe_at"]:
                continue
            if b["hp"] is None:  # ripe now
                if b["first"]:
                    b["hp"] = b["max"] = self.p["power_step"] ** (self.p["levels"] * t + self.p["boss_level"] - 1) * 300 * 0.8 * (
                        self.p["boss_bouts"] if t else 1)
                else:
                    b["hp"] = b["max"] = self.bout_damage(t) / (1 - self.rng.uniform(0.10, 0.40))
            if b["first"]:
                b["hp"] = min(b["max"], b["hp"] + b["max"] * dt / (self.p["heal_h"] * 3600))
                if active and self.t >= b["bout_at"]:
                    b["hp"] -= self.bout_damage(t)
                    b["bout_at"] = self.t + self.p["bout_cooldown_min"] * 60
                    if b["hp"] <= 0:
                        self.opened = max(self.opened, t + 2)
                        self.log.append((self.t, f"{TIERS[t + 1][0]} opens"))
                        self.next_respawn(b)
            elif active:
                if self.wants("respawn"):
                    reward = self.income() * 60 * self.rng.uniform(*self.p["respawn_reward_min"])
                    self.coins += reward
                    self.ad("respawn", reward)
                self.next_respawn(b)  # finished, or let go

    def next_respawn(self, b: dict) -> None:
        b.update(first=False, hp=None, ripe_at=self.t + self.rng.uniform(*self.p["respawn_days"]) * 86400)

    # -- time
    def play(self, seconds: float) -> None:
        end = self.t + seconds
        while self.t < end:
            self.bosses(1.0, True)
            day = int(self.t // 86400)
            while self.daily.get((day, "crate"), 0) < self.p["crates_a_day"] and self.ads == "heavy":
                reward = self.income() * 60 * self.p["crate_min"]
                self.coins += reward
                self.ad("crate", reward)
            while self.buy_step():
                pass
            self.coins += self.income() * 1.0
            self.t += 1.0

    def report(self) -> dict:
        end = self.done_at or self.t
        days = max(1.0, end / 86400)
        return {
            "done_day": None if self.done_at is None else round(self.done_at / 86400, 2),
            "ads_per_day": round(sum(1 for t, _, _ in self.ads_log if t < end) / days, 2),
            "purchases": len(self.buys),
            "tiers_open": self.opened,
            "opened_day": {what: round(t / 86400, 2) for t, what in self.log},
        }

    def away(self, seconds: float) -> None:
        banked = min(seconds, self.p["bank_cap_h"] * 3600) * self.income(active=False)
        self.coins += banked
        self.t += seconds
        self.bosses(seconds, False)
        self.session_ads = 0
        if banked and self.wants("return"):  # x2 on return, the bonus capped
            bonus = min(banked, self.income() * 60 * self.p["return_cap_min"])
            self.coins += bonus
            self.ad("return", bonus)


def make(profile: str, params: dict, rng: random.Random) -> Player:
    if profile not in PROFILES:
        raise ValueError(f"unknown profile: {profile}")
    return Player(p=params, rng=rng, ads=profile)
