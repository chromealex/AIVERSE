# Fledge: stories, ways around, clocks of attacks, steps of cloth

Area sim of the move to Fledge, 2026-12-29.

## Done

- `story_scenes.fdg`: the rules of `nemilib/mechanics/NarrativeScenes.h`; C++ side `engine/mechanics/fledge/Stories.{h,cpp}`. The types stay in the header for the files, the
  owners and the saves.
- `keyed.fdg`: sorted rows of one or two keys, what a `std::map` of the C++ holds.
- `small_stories.fdg`: `engine/mechanics/Narrative.h`; C++ side `engine/mechanics/fledge/SmallStories.cpp`.
- `traffic_ways.fdg`: `engine/mechanics/traffic/TrafficRoutes.h`, with the search of the package graphs.
- `weapon_clock.fdg` has the windups, recoveries and cooldowns of `engine/mechanics/AttackTiming.h` too.
- `cloth_lod.fdg`: which cloths move at a tick (`engine/cloth/TemporalLod.cpp`).

## Checked

- Old and new C++ side by side on random numbers, fixed and floating point: equal bit for bit; stories with every kind of fault.
- `tests/fledge/story_scenes.cpp`, `ways_and_tales.cpp` keep digests of the old code.
- Times: a way around a jam 233 and 103 microseconds, a wide exit 9.8 and 2.8, 64 cloths 3.7 and 3.0. Slower places: `docs/fledge/sim.md`.

## Not run

The whole engine, the whole test suite, macOS, iOS, Android, Windows, WebAssembly.

## Next

Fights of a scenario, perception, smart objects, treaties, the rest of PHYSIS and LIQUA that is joined to the ECS.
