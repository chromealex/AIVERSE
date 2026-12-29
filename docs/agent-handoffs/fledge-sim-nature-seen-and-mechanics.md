# Fledge: nature as it is seen, targets, damage, tones and shadows

Area sim of the move to Fledge, 2026-12-29.

## Done

- `seen_weather.fdg`: fronts, funnels, hurricanes, lightning, clouds and rain for the eye. C++ side `engine/world/fledge/SeenWeather.cpp`.
- `plant_falls.fdg`, `nature_places.fdg`: the ledger of broken plants, where the pictures of nature look, wind for plants and water, what a map says about it. C++ sides
  `engine/world/fledge/NatureFalls.cpp`, `NatureView.cpp`.
- `plates.fdg`, `weapon_clock.fdg`, `trades.fdg`, `resonance.fdg`, `umbra.fdg`: reactive targets, magazines and shots, hits handed on, exact transfers, tones that break, shadows
  that carry. C++ sides `engine/mechanics/fledge/{ReactiveTargets,WeaponClock,Trades,Tones}.cpp`, `engine/world/fledge/ResonanceLinks.cpp`. The way of a tone through a building
  uses the package graphs.
- `fledge_physis` links again (`engine/data/Json.cpp`).

## Checked

- Old and new C++ side by side on random worlds, fixed and floating point: equal bit for bit.
- `tests/fledge/seen_weather.cpp`, `nature_places.cpp`, `plates.cpp` keep digests of the old code; gcc and clang gave the same. Built in the engine tree, these three and `physis` pass (gcc, fixed point).
- Times: `docs/fledge/sim.md`.

## Not run

The whole engine, the whole test suite, macOS, iOS, Android, Windows, WebAssembly.

## Next

The rest of `engine/world/Physis*.h` that joins PHYSIS to sound, effects, grass and Box3D; perception, smart objects, treaties.
