# Mac fixes for 5.2.0

Branch `claude/mac-fixes-520` from `6731acc7ec`, code commit `b6a71ae3ea8e44ef00b07ac149f91c3e06c91b68`. Requested by the owner on 2026-12-25.
Machine: Apple M3 Ultra, macOS 27.3.1, Xcode 27.3 (27C47).

| Failure | Cause | Change |
| --- | --- | --- |
| `aiverse_client` does not compile (issue 693) | `PlatformMac.mm` calls `resolveGpuPreference` without `GraphicsSettings.h`; with it `detail::` is ambiguous | The include, calls through `platform::detail` |
| `nereid_sea_renderer`: MSL error in "sea levels", no spectral sea | Metal 4.1, the default of macOS 27.3, binds a field to a `thread` reference only in a `thread` qualified member function. 4.0 and older accept both | `PortableShader.h` qualifies the functions of a stage |
| `lighting_animated_host`: "GI waiting for prior GPU users" | `DynamicGiHost::gpuIdle` waited for the GI job, not for submitted frames that sample the atlas; publication then refused | `GiMainGpuBridge::sourceBusy` covers both |
| `strata_metal_two_pass_hiz` | Test only: `records.assign(99, records.back())` read a freed element, the GPU got empty records | The element is copied first |
| CI "Plugins (iOS SDKs)": deployment target 12.0 or 13.0 of a pod is refused (main run 51821505172) | Xcode 27.3 builds iOS 15.0 and later only | The Podfile of `aiversebuild` raises pods to the version of the app |

## Checked

- Release, arm64: `aiverse_client` compiles and draws the `skirmish` map; `nereid_sea_renderer` and `strata_metal_two_pass_hiz` pass, `lighting_animated_host` three times in a row.
- `./run-tests.sh --quick` (Debug, arm64) at 66fa5fb312: 1122 of 1125 without a failure. The other three:
  `aiverse_tests` (`native_editor_build_helpers`) and `skill_library_isolation` do not expect `CMAKE_GENERATOR=Ninja`, which this run
  had set; `world_persistence_mcp_stdio` ran out of time on a busy machine. All three pass when run again without the
  variable (`aiverse_tests` whole, before the Podfile change; its `aiversebuild` tests again after it).
- The Podfile text with a local pod that asks for iOS 12.0: refused by Xcode before, all targets at 15.0 now.

## NOT RUN

x86_64, Studio, iOS with the real SDK pods, other platforms: CI of 5.2.0. Frame times.

## Release checks repaired on 2026-12-26

- main is merged: its manifest holds the checksum of `demos/sprite-grid/index.html` that gh-pages serves (check "site").
- `readme-translations`: eight translations link `docs/distributed-world.md`.
- `site-web-demos`: the roadmap has the item of 5.1.0; the two water items have manifests, with their open checks as not_run.
- `aiverse_pkg.py` asks again for an archive when the server answers 429, 502, 503 or 504, as it did for the index.
- Pass on this Mac: both suites, `test_aiverse_pkg.py`, `build.py check`, `build.py build`.

Next: the Renderer3D modules, then the whole CI and the Mac gate of 5.2.0.
