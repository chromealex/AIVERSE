# Library demo production and survival startup

Base `7a10dc1dac` on top of `cf3db29a52`, implementation `efe05bdb2d`. Integrated progress.py reading was 31.4% switched and 58.6% written.

## Scope

`engine/fledge/game/library_production_survival.fdg` follows `examples/native/libraries/ProductionSurvivalConsumer.cpp`. Pass the same normalized settings text as for the other consumers to `initialize(x,document)`. The module reads the embedded definitions, checks the colony mood thresholds and survival configuration, and runs power_grid, settlement_bot, settlement, life_body and ecology in that order at ticks 0 and 1. Colony mood is computed before advancing survival. The initial schedule, stock and needs are detached from the immutable definitions.

The adapter consumes the settlement event stream and changes to reservations and jobs for this one stockpile, single bill, single species fixture. It refuses priorities, new construction or alerts outside this layout. It does not expose a general colony scenario runner. The five stored records use the original kinds 104, 105, 106, 107 and 110. Only the first four state bodies contribute to the combined checksum. A failed stage leaves the supplied state unchanged.

## Comparison

Separate C++20 probes ran the original consumer against existing fixed and float engine libraries. `tests/fledge/modules/library_production_survival_test.fdg` checks the three scalar hashes and all five byte sequences for both defaults and changed settings (mood base 5, 12 ticks per hour, hunger 23 and thirst 16 per tick). The combined hashes were 7709305244301596491 and 1983681333663780258 respectively. Both modes agreed on the complete 858-word output per case. The deterministic probe additionally verified refusal with no output for mood base -70000 and mood low threshold -60000.

Fledge 7e23e18aa9 JIT passed the combined library_cards_turns and library_production_survival suite in both numeric modes, 5/5 each. No failed test runs. Whole-project loading, the remaining consumer chain and release timing still need integration checks.
