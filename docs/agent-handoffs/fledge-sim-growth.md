# Fledge port, area sim: clock, weather, growth, prestige

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-plans.md.

## Done

- `daybook.fdg`, `showers.fdg` with `engine/fledge/Calendar.{h,cpp}`; `growth.fdg`, `prestige.fdg` with `Growth.{h,cpp}`. The headers of `nemilib` only
  include them. The packages `libraries/fledge/gametime` and `growth` had the same rules and are gone.
- `chances.fdg` has a `Die`: many random numbers in a row without loading the stream each time, and "is it 0" without a division.
- `BigAccess.h`: the digits of `BigNumber` and `BigFloat` for calls.

## Checked

- Old and new code with the same random input, 1900 runs with wrong input among them: all the same. Digests of the old code are in
  `tests/fledge/growth.cpp`; gcc and clang give the same ones.
- Times are in `docs/fledge/sim.md`. Slower than before: calls of less than 0.1 us (the way from C++, see PR 89 of Fledge), the check of layers
  and adding to a value of a layer.

Linux build of the engine targets: 295 of 295 steps. CTest: `fledge_growth`, `strategy_libraries`, `prestige_layers`, `fledge_plans`, `fledge_minds`: 5 of 5 pass.

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

Still C++: JSON and saving of prestige (`PrestigeData.h`, `Persistence.h`), as they stand on `Json` and `Archive`. Then perception, smart objects, treaties,
reservations and the JSON files of behaviour; survival and ecology.
