# Mac fixes for 5.2.0

Branch `claude/mac-fixes-520` from `6731acc7ec`, code commit `b6a71ae3ea8e44ef00b07ac149f91c3e06c91b68`. Requested by the owner on 2026-12-25.
Machine: Apple M3 Ultra, macOS 27.3.1, Xcode 27.3 (27C47).

| Failure | Cause | Change |
| --- | --- | --- |
| `aiverse_client` does not compile (issue 693) | `PlatformMac.mm` calls `resolveGpuPreference` without `GraphicsSettings.h`; with it `detail::` is ambiguous | The include, calls through `platform::detail` |
| `nereid_sea_renderer`: MSL error in "sea levels", no spectral sea | Metal 4.1, the default of macOS 27.3, binds a field to a `thread` reference only in a `thread` qualified member function. 4.0 and older accept both | `PortableShader.h` qualifies the functions of a stage |
| `lighting_animated_host`: "GI waiting for prior GPU users" | `DynamicGiHost::gpuIdle` waited for the GI job, not for submitted frames that sample the atlas; publication then refused | `GiMainGpuBridge::sourceBusy` covers both |
| `strata_metal_two_pass_hiz` | Test only: `records.assign(99, records.back())` read a freed element, the GPU got empty records | The element is copied first |

Next: integrate into `5.2.0` before the parallel tick and the Renderer3D modules, which are then checked again on top.
