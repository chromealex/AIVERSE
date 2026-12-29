# Fledge, apps: stage 84, the build for each platform

- `tools/nemibuild/fledge/platforms.fdg`: which commands run in which order for macOS, iOS, Android, the web, Windows and Linux, the
  options of CMake, the Gradle project from its template, AR, the trust in the Agent Bridge, CocoaPods, the choice of an iPhone, `build.bat`,
  and the folder that a game is. `Platforms.h` calls it. For contents, pictures, plugins and keys it asks `buildTarget` of
  `tools/nemibuild/main.cpp` (1846 lines, now 1315), where they still are C++.
- `toolchains.fdg` now also gives the packager the Android SDK: a folder of `ANDROID_HOME` counts only if it has parts of an SDK in it, and
  the SDK that nemibuild installed itself is found without the variable.
- Two tests in `tests/tests_services_build.inc` read the text of `buildWindows`; `tests/fledge/build_platforms.cpp` now runs the builds with
  tools that only write down what they were asked for.
- `apps/editor/core/GraphOps.h` includes what it uses (stage 82 had left `Modeling.h` out, so `Workspace.cpp` did not compile).

Compared outside of the tree with nemibuild from before: 90 builds of a game with a quote and Cyrillic in its paths, with stand-ins for cmake,
gradle, xcodebuild, adb and the others that log their arguments: all targets, Debug and Release, with and without SDK, ninja, CocoaPods,
packs, AR, plugins, MARKUP, protection, and tools that fail. The commands, the exit codes and all files (contents and rights) are the same.
The log differs in one place: the notes on optional modules come before those on the content, as the order in which C++ made the options was
that of its compiler.

Not run: a real build for any platform with this stage, nemibuild on Windows and macOS (their hosts were only played on Linux).
