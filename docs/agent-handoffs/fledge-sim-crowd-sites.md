# Fledge: ways and places of crowds, evidence, weather of regions, places on planets

Area sim of the move to Fledge, 2026-12-29.

## Done

- `crowd_ways.fdg`: agents that walk along points, agents that get places on the ground of planets (`CrowdRoutes.h`, `CrowdSurfaceSlots.h`).
- `forensics.fdg`: who had a thing, claims of witnesses (`SocietyForensics.h`).
- `climate_links.fdg`: weather of PHYSIS as a pressure on regions of EVOLVE (`EvolvePhysisBridge.h`).
- `planet_sites.fdg`: whether gravity holds a thing, layers of grains and their tops, the weather nearest to a root, shade of crowns, where seeds land,
  how trees lean and how a trunk lies.
- C++ sides: `engine/fledge/PlanetSites.*`, `engine/world/CrowdWays.h`, `engine/world/ProcessRules.h`. The rest of these headers only finds rows of the world.

## Checked

- Old and new C++ side by side on random worlds, 8 groups: 9200 cases of each in fixed point and in float, equal bit for bit.
- `tests/fledge/crowd_sites.cpp` keeps digests of the old code. Times: `docs/fledge/sim.md`.
- Shade, seeds, leaning and trunks lie inside of large functions of forests: compared with the old lines, not through these functions.

## Not run

The old tests of forests, forensics and planets, the whole engine, the whole test suite, macOS, iOS, Android, Windows, WebAssembly.

## Next

The parts of PHYSIS and of forests of planets that still call no Fledge.
