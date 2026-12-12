# AIVERSE 4.0.0

Release preparation on `claude/project-thread-pc4kai` from main (see `git log`). CMakeLists.txt declares 4.0.0; feature manifest docs/features/engine-release-400.json, roadmap item `build/engine-release-400` (in-progress until the tag).

Before this commit: CI failures on main fixed forward — genre_registry test name and studio_plugin_manager UTF-8 (c706f3e24b), unused variable in SunShadowBakedSource.h (720d557bc0), aiverse_pack links bcrypt on Windows (97276568a2). CI on 847280caf6: Linux x64 gcc/clang, Linux arm64, Web, Android, plugins PASS; Windows MSVC/MinGW failed on BCryptGenRandom (fixed in 97276568a2, not yet re-run); macOS + iOS jobs never got a runner.

Release notes draft: project file release-4.0.0/release-notes-draft.md; the `releases.json` entry, `next.version` 3.4.0, AGENTS.md / release-site.md current-release lines and README badges go in the post-tag commit.

Next: wait for protected build stage 4 on main, rebase this commit onto it, full CI on the candidate (workflow_dispatch on this branch), merged-tree Mac quick gate and Android through the Mac thread, then ask the user before tagging `v4.0.0` (release.yml packages all platforms), republishing the `builds` branch and `tools/site/build.py publish`.

2026-12-12: retargeted from 3.3.0 to 4.0.0 at the user's request (major version for breaking changes, first of all optional fixed point). The release now waits for optional fixed point, Lua twins of game logic for mobile, NAV planet and 3D navigation, and SPATIUM spherical structures / icosphere; these are `planned` roadmap items (ecs/fixed-point-optional, gameplay/lua-mobile-twins, navigation/nav-planet-3d, ecs/spatium-spherical). next.version is 4.0.0. No tag until they land and the user confirms.
