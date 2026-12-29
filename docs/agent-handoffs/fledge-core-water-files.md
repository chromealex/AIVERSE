# Handoff: documents of water, waves of the open sea, the archive of the horizon

2026-12-29, landed in `claude/project-thread-85kgdi`: d3739f7cae, b51394bef9. Written after the stage, from its commits, `docs/fledge/core.md` and the full test run.

## Done

- `water_files.fdg` reads and writes the documents of cascades, confluences, contacts, entities and water.
- `sea_waves.fdg`: amplitudes of the waves, the largest ones, the height at one place. `horizon_archive.fdg`: the land near the horizon as bytes of a file.

## Results

- Tests: `tests/fledge/water_files.cpp`, `tests/ecs_nereid_spectral_sea_test.cpp`.
- Full run on Linux x64 at 37ee8644ff (whole set: 1514 of 1543 passed). Passed here: `ecs_nereid_spectral_sea_test`, `fledge_horizon`, `fledge_horizon_model`, `fledge_water_files`, `terraweave_horizon`, `view_spherical_horizon`.

## Not run, open

- Windows (MSVC), iOS, Android and the web at these commits.

## Next

- The rest of the water belongs to the thread of audio, net and platforms.
