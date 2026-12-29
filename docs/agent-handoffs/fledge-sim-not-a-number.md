# Fledge, simulation: checks refuse what is not a number

Stage of commit `1b745de07`, landed on 2026-12-29 without a handoff; this one was added later.

## What there is
- In the float mode a comparison with something that is not a number is false. `!(x<a)&&!(b<x)` therefore let it pass where the C++ `x>=a&&x<=b` refused it.
- `real.at_most` and `real.in_range` in `engine/fledge/real.fdg` answer as the C++ did. 27 files of rules use them now: fights, duels, vehicles, races, sports, squads,
  weapons, snow, weather and others.
- Where the C++ asked `x<a||x>b`, something that is not a number passes, and it still does.

## Checked
- Every state and setting of the mechanics that can be copied as bytes was given to the C++ before and to Fledge, with one number after another made not a number: the answers are equal.

## Not done
- Not run for this stage: the whole suite of the engine, Metal, WebAssembly, MSVC, macOS, iOS, Android.

## Next
New checks of settings use `real.in_range` and `real.at_most`, see `docs/fledge/sim.md`.
