# fledge-apps, stage 52: launch screens

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-icons.md, target `6.0.0`.

- `apps/editor/fledge/launch_screens.fdg`: the storyboard and catalogues of iOS, the themes and window of Android, the head of a web page,
  sizes of the logo, and the strip of frames of a splash. `tools/branding/Splash.cpp` reads and writes the files.
- Left in C++: which picture of the splash is the logo and the frames themselves. They follow `engine/splash/SplashData.h`, which belongs to
  the thread of view, fx and ui.

Results (Linux container, GCC): `tests/fledge/launch_screens.cpp` (60 random games, pictures and texts of all three platforms, three strips)
gives the same digest with the C++ before and now (b8edd78973aca52e), in the same time (1.33 and 1.32 s).

NOT RUN: the full build and CTest of this stage, WebAssembly, MSVC, macOS.
