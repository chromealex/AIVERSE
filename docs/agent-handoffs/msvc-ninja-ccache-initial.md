# msvc-ninja-ccache — handoff

Owner: build. Branch `claude/project-thread-51qola` for `5.2.0`, code commit 4146d1d94190607c6007d23d90a507336c1a7e1e.

What changed: the Windows MSVC job of `ci.yml` builds with Ninja Multi-Config and ccache (shared PCH kept);
preset `windows-msvc-ninja`; `.github/scripts/msvc-env.ps1`; `aiversebuild` takes Ninja when `CMAKE_GENERATOR` asks for it;
Android cache 2 GB; `tools/ecs/check_ecs.py` 5 s to 1.3 s; missing `<string>`/`<array>` in `SoundPropagation.h` (broke a build
without PCH). Measurements: `docs/agents/build-monitor.md`.

Executed:
- Windows, run 51634781760, the delivered setup, with Studio and Vulkan as on `main`: build 109 min cold and 6 min from the
  saved cache (Visual Studio on `main`: 121 min), 1120 of 1120 CTests, Studio checks, bot matches
  and the packaged game pass both times; packaging 20 min cold, 44 s warm.
- Windows, run 51646754542, with depend mode: build 134 min cold, 7 min warm, 1120 of 1120 CTests, then the Studio check
  "linked Studio activation" timed out. The same timeout failed `main` runs 51205196761 and 51415200556 on Visual Studio builds.
  Depend mode was dropped.
- Linux: `aiversebuild` builds; `tests/ecs/strict_gate.py` passes; the ECS report on v4.2.0 (194 lines of findings) is
  identical before and after.
- `tools/studio/test_preview_workflow.py`: 8 of 10; the two failures (`windows_camera`, `windows_physical_scenarios`) are the
  same without this change.

NOT RUN: Mac (Mac quick), full CI on 5.2.0, the 2 GB Android cache (takes effect after the first `main` push).
`game-build.yml`, `release.yml` and `game-release.yml` still use the Visual Studio generator without a cache.

Next: after the first `main` run look at the Android and MSVC hit rates.
