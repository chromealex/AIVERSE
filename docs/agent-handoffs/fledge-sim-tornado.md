# Fledge port, area sim: tornadoes

Date: 2026-12-28. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`.

## Done

- `engine/fledge/tornado.fdg` holds the rules of `PhysisTornado.h` and `PhysisTornadoNature.h`: life, ways, fire, water, scoured ground,
  embers, debris, harm, carried objects. The headers gather from the ECS what a rule needs and write back what it changed.
- `winds.carry` serves debris, embers and carried objects; the export `wind_carry` is gone.

## Checked

- 240 random worlds against the C++ from before (120 for each number), 14 million comparisons of all state, saved bytes included: equal.
- `tests/fledge/physis.cpp` has a digest of worlds with tornadoes; it comes from the C++ from before.
- Speed: table in `docs/fledge/sim.md`; about as fast or faster.

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android, Vulkan and the whole suite.

## Next

`PhysisSnowContacts.h`, `PhysisPlanarSnowContacts.h`, `PhysisSnowContactKernel.h`, then `engine/mechanics`.
