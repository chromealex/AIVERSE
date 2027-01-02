# Income Fledge source and default host

Plans eab9b6e3f7 and 381066a1b6, implementation d9c8eee11a for 6.0.0.

examples/native/income now contains income.twin.fdg alongside the C++
registration and original module. The old Lua example moved to
tests/livepatch/twins/income.twin.lua for compatibility comparisons.
apps/headless/fledge/Default.cmake selects the compiled Fledge Income
owner under AUTO and generic kit selection for both pinned local
inventories (with and without that original Lua file). Detached registration
allows the exact Fledge copy, leaving edited and mixed variants local.
The runtime does not activate a script without an interpreter-enabled
build and an explicit request. No removal of legacy runtime support here.

## Checks

- tests/tools/fledge_income_interpreter_auto.py passed all eight selection
  combinations and same-stamp edits. fledge_headless_copies.py passed
  including detached registration, factory and project input guards.
- Five fledge_headless_kit.py cases passed for explicit and distribution
  kits and universal Income catalogs using the fixture compiler double.
  No new binary distribution was published.
- Built both single-architecture Release AUTO programs from source with
  interpreter off. No NativeRegistrar, createIncomeModule, luaL_newstate
  or nemi_script_open symbols in either program. The original C++ references
  use 257968fad3 game objects and createIncomeModule. An initial float link
  omitted libnemi_native_registry.a and failed. Linking the registration
  object before the original libraries resolved the missing symbols.
- tests/tools/fledge_income_auto_parity.py verified 1200 ticks, checksum
  logs, byte-identical save and AI files, restore and bidirectional load.
  Seed 7 ended at 67741af9658f5126 deterministic and 61719d629bef2c96 float.
  Eleven alternating paired medians in ms for the 60-second run:

| Mode | Optional Lua file | Native | AUTO |
| --- | --- | ---: | ---: |
| deterministic | absent | 18.352 | 6.557 |
| deterministic | present | 18.994 | 7.071 |
| float | absent | 19.526 | 6.794 |
| float | present | 19.295 | 6.917 |

- fledge_headless_income.py compared original and edited legacy hooks in
  both modes. Typed save and replay tests passed in both modes. Generated
  and interpreted twins passed, as did 30012 literal checks. Seven
  affected Fledge modules and their dependencies passed 416/416 in each
  numeric mode under JIT and interpretation. Both feature manifests passed
  structural checks. Full client and protected packs were not retested.

Next migrate Wizard authoring without routing data documents into the
legacy client script executor. Progress 31.4% switched, 59.9% written.
Remaining legacy count fell by ten lines as the example left production.

Follow-up 6d264b6a82 removed the fixture from READY after progress.py
warned that tests are outside the production inventory. Rerun without
warnings confirmed the same 673942 remaining and 279730 ready.
