# Fledge: what LIQUA does between its steps

Area sim of the move to Fledge, 2026-12-29. Taken from the list of free parts: engine/fluid, part 1 of 3.

## Done

- `liquid_hold.fdg` with `engine/fledge/LiquidHold.h`: particles that go in and out, the zone of particles around a camera or a boat, what lakes and floods of
  NEREID take and give, the ground under a liquid, bodies, impulses, presets, the sum for replays, the report of a preview.
- `liquid_mesh.fdg` also has the grid around a box and the vertices that a mesh uses.
- `BasicLiquaSolver::drainIf` with a function of C++ is gone: `drain(region, numbers)` names the region. `liquaInsideWater` and `liquaFromFixed` are gone with it.

## Checked

- Old and new C++ side by side, eight groups of random scenes, two seeds in fixed point and in float, and six times as many scenes for one more seed each: equal bit
  for bit. `tests/fledge/liquid_hold.cpp` keeps digests of the old code.
- Times are in `docs/fledge/sim.md`: moving a zone and the sum are faster, drains 2 to 5 times slower on 100,000 particles (0.1 to 0.2 ms), the ground 1.6 to 3 times.

## Not run

The whole engine, the whole test suite, macOS, iOS, Android, Windows, WebAssembly.

## Next

- Part 2: the steps on the GPU (`GpuLiqua*.h`, `LiquaGpuStep.h`). Part 3: `LiquaRender.cpp`.
