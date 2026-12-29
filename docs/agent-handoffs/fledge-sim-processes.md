# Fledge: supports of structures and the processes of the world

Area sim of the move to Fledge, 2026-12-29.

## Done

- `engine/fledge/support_graph.fdg`, `supports.fdg`: what hangs together, followed from tick to tick; FRACTURE; power in nets.
- `engine/fledge/processes.fdg` and `imprint`, `evolve`, `society`, `crowd`, `echo`, `circuit`, `granular`, `morph`, `aether` (.fdg): the steps of the processes as systems of the ECS.
- C++ sides: `engine/world/fledge/Processes.cpp`, `engine/world/fledge/Fracture.cpp`, `engine/fledge/SupportGraph.cpp`. New helper `engine/core/Staged.h`.
- The headers of eight processes went from `libraries/include/nemilib/world` to `engine/world`; the old names include them.
- Callbacks became plainer: GRANULAR asks for the way that grains fall (`granular::WayOf`) instead of a settler, AETHER for what gravity and warmth add
  (`aether::LeanOf`) instead of a transport.

## Checked

- Old and new C++ side by side on random worlds whose entities come and go, with refused steps and left out ticks: 28,000 with fixed point numbers and 6,000 with floating
  point ones for the processes, 24,000 for supports and nets. Equal bit for bit, also the counters of activity.
- `tests/fledge/processes.cpp` and `tests/fledge/supports.cpp` keep digests of the old code; gcc and clang gave the same.
- Built against the engine: `nemi_fledge_processes_tests`, `nemi_fledge_supports_tests`, `nemi_fledge_shatter_tests` and the 31 other tests that touch the processes, FRACTURE, power
  nets, RESONANCE and SHATTER pass. The first build failed for three tests that took includes and a function through the old headers; those are back.
- Times: `docs/fledge/sim.md`, "Processes of the world".

## Not run

The whole engine, the whole test suite, macOS, iOS, Android, Windows, WebAssembly. There is no GPU version of these steps and there was none.

## Next

PHYSIS: what is left in C++ of `engine/physis` and `engine/world/Physis*.h`.
