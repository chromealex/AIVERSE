# Headless careers and commerce

Implementation 0eec2288a9.

Base `e4fbcc7f37`. Before landing, 31.3% switched and 56.4% written.
Both C++ owners are ready for their callers to move. Keep the sources and generated calls while other clients still use them.

## Source audit

- `engine/game/Career.cpp` parsing maps to `game/career_reader.fdg` (ordering, rank thresholds and limit), setup to `town_setup.careers`. The rank and progress helpers, queries, perks, join, leave, point changes, clearing, command dispatch, hash and archive live in `game/career.fdg`. JSON save and load use `carrying_over.save_careers` and `load_careers`.
- `engine/game/Commerce.cpp` number and document parsing map to `game/commerce_reader.fdg` and `rule_book`, setup to `town_setup.trade` with its account and premise helpers. `game/commerce.fdg` owns the lookups, cash, credit, expected income, day, binding, sale, visits, fines, payments, liquidation, closing, vacating, refusal checks, actions, commands, ticks, hash and archive. Account export and import use `carrying_over.save_account` and `load_account`.
- Checked headless setup in `match_setup`, dispatch and hashing in `game_core`, persistence in `save`. For actions already routed through callMatch, checked the earlier body in `d5df4972c4^:engine/game/Commerce.cpp`. Its ammunition purchase uses the weapon slot to index both the hand and ammunition. That inherited indexing remains a separate gameplay risk.
- Import now checks list types before visiting premises or ammunition, preserves signed integer literals, rejects overflow and exponent notation, and converts decimals through the active Real format following `engine/data/Json.cpp`. Duplicate account IDs export the last matching record. Both load functions propagate errors through the only direct Fledge consumer, `tests/fledge/rules/carry_lab.fdg`. As in C++, a malformed later field may fail after earlier writes.

## Verification

The new `tests/fledge/modules/town_accounts_test.fdg` initially passed two of three cases. An object in place of the premises array incorrectly assigned the kiosk. After the fixes and a fourth case, the interpreter passed 4/4 in fixed and 4/4 with `--feature float` using the filter `town accounts`. Coverage includes invitation and rank changes, raw progress transfer, incompatible archive rejection, binding, refusal, visitor payout, sale, match restore and hash, wrong JSON shapes, clamps and numeric errors. The kiosk economics follow `tests/tests_city_net.inc`. The carry lab passed `fledge check`.

No native build, replay or exhaustive action matrix ran here. Next, run the carry lab alongside the native city tests when native checks resume.
