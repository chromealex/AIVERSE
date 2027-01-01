# Fledge port, area sim: things that break (SHATTER) on the ECS, doors, rewinding, doubles, parallax, signs

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-blocks-devices.md.

## Done

- SHATTER: `shatter.fdg` (hits, blasts, breaks, splits, bonds), `shatter_loads.fdg` (weight and bonds that give way), `shatter_fall.fdg` (bodies, breaking where they land, waking, the end). They read
  and write the columns of the World in place (docs/fledge-in-engine.md, "Systems"). `engine/destruction/fledge/Destruction.cpp` makes and removes entities as they say; `Destruction.h` has only
  the components, their files and the functions.
- The box of a chunk has numbers of the simulation, and a `value struct` cannot be generic, so the same rows go a second time as a list of numbers (`boxes`, 13 a row). A body goes as 40 whole numbers a row.
- What only reads a `const World` (`pending`, `stats`, `externalDebris`) stays a loop in C++ until the World is Fledge.
- Doors and seams `portals.fdg`, rewinding `rewind.fdg`, copies of time `chronos.fdg`, forced perspective `parallax.fdg`, signs `sign_glyphs.fdg`; C++ sides `engine/mechanics/fledge/{Portals,Doubles}`.

## Checked

- SHATTER, old and new C++ side by side: 800 random worlds with 24 ticks for each kind of number, all components and the order of their rows after each stage, snapshots taken and restored: equal bit for bit.
- Doors and the rest: 126,000 cases with fixed point numbers and 70,000 with floating point ones, equal.
- `tests/fledge/shatter.cpp` and `tests/fledge/portals.cpp` keep digests of the old code; gcc and clang gave the same.
Linux, gcc, Release: the 317 steps for these tests built without failures. ctest 16 of 16 passed: fledge portals, fledge shatter, fold, parallax, chronos (2), palimpsest, policy mechanics, glyph, destruction core, load, debris, split, adapters, net, shards. The whole engine was not built after the merge; the core thread does that.
- Times and known differences: `docs/fledge/sim.md`.

## Not run

- The whole suite, Metal, WebAssembly, MSVC, macOS, iOS, Android.

## Next

- `engine/world/FractureEcs.h` with `GraphSupportCache.h`, then the rest of PHYSIS on the ECS.
