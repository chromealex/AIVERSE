# fledge-view, stage 15: the loading screen

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/splash_file.fdg` (the block of game.json) and `splash_play.fdg` (its play, with the mark of the engine from `EngineIntro.h`, which is gone).
- `engine/splash/SplashData.cpp` is the C++ side; `SplashScreen` and `SplashBoot` draw and call the game, they stay until the graphics device goes over.

Not run at this commit: the full build and its tests, Metal, a phone. Measurements: docs/fledge/view.md.

Next: the keyboard and fonts of the interface; queues as objects after Fledge 103.
