# fledge-view, stage 21: lights of a scene

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/scene_lights.fdg`, `exports/scene_lights.fdg`, `engine/view/fledge/SceneLights.cpp` (was `GameLightsData.cpp`); `engine/render/SunDirection.h` is
  `GameLights::sunDirection` now.
- `GameLights.h` has the rows of Fledge field by field; whole numbers stand where it had `bool`.
- Compared with the old C++ on 7800 random games: docs/fledge/view.md has the result and the times.

Not run at this commit: the full build and its tests, Metal, a phone.

Next: GameLook (looks of units), then keyboard and fonts.
