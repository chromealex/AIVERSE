# Fledge: PHYSIS on the ECS

Area sim of the move to Fledge, 2026-12-29.

## Done

- `climate_grid`, `climate_chunks`, `climate_drift`, `climate_picture`, `nature_touch` (.fdg): the steps of PHYSIS on rows of the ECS. C++ side `engine/physis/fledge/Nature.cpp`.
- `climate_files`, `climate_edits`: what a map says about PHYSIS (grid, winds, storms, gravity, tornadoes, weather, fires) and edits of its fields. C++ side
  `engine/physis/fledge/Files.cpp`. Errors have the words and the types of before, and the same keys count as asked for.
- `planet_snow`: snow on the cells of planets; `snow_tracks.relief`: the ground between tracks. C++ side `engine/world/fledge/PlanetSnow.cpp`.
- `real.fdg` has `held` and `bits`: a number of the simulation in a struct that C++ shares.
- `sampleDiagnosticRasterWithFieldSampler` took a callback for each point; now `sampleDiagnosticRasterWithField` takes a kind of field.

## Checked

- Old and new C++ side by side, fixed and floating point: 6,300 random worlds in seven groups, 12,000 random maps (two of three with faults), 12,000 sets of edits, 1,600
  planets. Equal bit for bit.
- `tests/fledge/climate.cpp`, `climate_files.cpp`, `planet_snow.cpp` keep digests of the old code; gcc and clang gave the same.
- Engine tree: the three new tests pass (`climate`, `climate_files`, `planet_snow`). The older `physis` tests were built
  after it landed: 52 of 53 passed; `fledge_physis` lacked `engine/data/Json.cpp` in its list, mended with the next stage.
- Times: `docs/fledge/sim.md`, "PHYSIS on the ECS".

## Not run

The whole engine, the whole test suite, macOS, iOS, Android, Windows, WebAssembly.

## Next

Persistence and transactions of `PhysisFieldRuntime.h`, `PhysisFieldCommands.h`, `PhysisIntegration.h` wait for the World in Fledge. Then `engine/world/Physis*.h`: falls of plants,
the presentation of nature and weather, the bridge to the sky.
