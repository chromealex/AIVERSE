# idle-numbers-prestige — implementation handoff (2026-12-05)

Branch: feature/i2-idle-dec05. Code commit: 0454849bd (merged with origin/main in 136f3a739).
Capability: I2 moved to `core` in docs/capability-status.json (tests strategy_libraries, prestige_layers,
idle_numbers_mcp, meta_liveops).

## What exists
- `libraries/include/aiverselib/strategy/BigNumber.h` (big-numbers 0.2.0): `BigFloat` signed decimal
  float, 18-digit uint64 mantissa, exponent |e| <= 10^15, rounding half away from zero, integer-only
  (no __int128, no libm) — parse/text, plus/minus/times/dividedBy, pow, root(1..64) by Newton from
  above, log10 (24 fractional bits by squaring), floor, rounded, BigNumber bridge, approx() for views.
  `formatNumber` (Suffix/Scientific/Engineering/Letters/Full), `numberFormatFor(lang)` presets for
  en ru uk de fr es pt it pl tr ja zh ko (UTF-8 escaped), `applyNumberOverrides(format, lookup)` for
  game localization tables (keys number.decimal/group/exponent/suffixStep/suffixes).
- `strategy/Persistence.h`: io for BigFloat, record kind 11.
- New package `prestige-layers` 0.1.0, `libraries/include/aiverselib/mechanics/prestige/`:
  `PrestigeLayers.h` (graph, validation, add/set/pending/prestige, atomic resets with keep rules),
  `PrestigeData.h` (JSON definitions/state), `Persistence.h` (magic PRST, revision, strict reload,
  NativeState store/restore). Catalog entry and CMake target `AIVERSE::lib_prestige_layers`.
- MCP `number_format_preview`, `prestige_preview` (`apps/editor/core/NumberOps.cpp`), Studio Balance
  panel group. Skills: aiverse-big-numbers (rewritten), aiverse-prestige-layers (new).
- Meta research prestige (engine/meta/PolicyResearch.cpp) is unchanged and remains the server-side
  single-tree owner; no parallel LiveOps graph was added.

## Tests
- Written: tests/libraries/strategy_tests.cpp (bigFloats, formatting), tests/libraries/prestige_tests.cpp,
  tests/idle_numbers_mcp.py; registered in CMakeLists.txt and tests/libraries/CMakeLists.txt.
- Container: syntax-only compile of strategy_tests.cpp, prestige_tests.cpp, NumberOps.cpp passed;
  check_layers, check_registry, skills catalog check, libraries catalog check, generate_liveops --check OK.
- Builds/tests: NOT RUN here (owner instruction: C++ builds run on the Mac). Mac job queued:
  ops queue `i2-idle-tests` (targets aiverse_strategy_library_tests, aiverse_prestige_layers_tests,
  aiverse_meta_liveops_tests, aiversemcp; ctest strategy_libraries|prestige_layers|meta_liveops|idle_numbers_mcp).

## Next
- Read the Mac log; fix any failure; record evidence with tools/agents/evidence.py and flip the
  manifest's not_run checks only for what actually passed.
- Remaining scope (not in this branch): tetration/hyper-operators, an in-game prestige UI widget,
  live Studio run of the Balance panel ops.

## Mac verification (2026-12-05)
- Job 12 (0454849bd/136f3a739): meta_liveops, prestige_layers passed; strategy_libraries failed — Full
  notation rounding up to one unit of the last decimal place printed "1" instead of "0.01". Fixed in 31434baac.
- Job 15 (31434baac): 3/3 library tests passed; idle_numbers_mcp failed because the server marks a
  `"valid": false` result with isError. Test adjusted in 6d2b82fd5.
- Job 16 (6d2b82fd5, macOS arm64 Release): strategy_libraries, prestige_layers, meta_liveops 3/3 passed,
  idle_numbers_mcp 1/1 passed, audit_registry: tools/list == mcp_registry, both tools registered.
  Scrubbed log: docs/evidence/idle-numbers-prestige-mac.log.txt.
- Still not run: live native Studio Balance panel, non-Mac platforms; no evidence.py report (tests ran
  on the Mac, not through evidence.py), so `check_feature.py --ready` stays partial by design.
