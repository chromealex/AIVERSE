# MACRO Stage 18B1a — production fixture device lifetime

Branch: `feature/macro-microgeometry-20261130`; observed parent: `41f156a6a9ef569a7ebe3f7018aaf6c080d59973`.

## User-reported Mac execution
- Production macro_renderer_metal target built and launched on Apple M3 Ultra.
- material_off and native_analytic completed native HDR/depth/display
  capture. No local replay requested in those cases.
- First local 2x2 request failed at enableMacroLocalTiles; CTest aborted
  after 7.02 seconds. No actual local replay or final pixel comparison passed.

## Root cause and repair
Renderer3D::enableMacroLocalTiles requires gpuDeviceLease_.validFor(*dev_).
The Stage 18B1 fixture omitted the explicit host RenderDeviceLifetime
generation; ordinary rendering can run without this optional lease, so
the first two cases completed. The automatic scratch owner correctly
refused the unleased generation. Existing GameClient.cpp and
StudioScene.cpp create/forward an explicit owner-thread lifetime.

The fixture now creates RenderDeviceLifetime on the real device before
initialization, forwards its same live lease to Renderer3D and PRISMA,
logs the generation, and retires it only after successful renderer/post/
model/output teardown. No bypass or weakening of production fence or
lease checks. No change to capture cases, quality assertions or terrain.

## Changed paths
- tests/render/macro_renderer_metal.cpp
- docs/features/macro-microgeometry.json
- docs/handoffs/macro-stage18b1a-scene-device-lease-2026-12-01.md

## Targeted Mac rerun
```sh
cd /Volumes/KINGSTON/AIVERSE-macro-stage18
git pull --ff-only origin feature/macro-microgeometry-20261130
cmake --build /Volumes/KINGSTON/AIVERSE-builds/macro-stage18 --config Release --parallel 8 --target aiverse_macro_renderer_metal
ctest --test-dir /Volumes/KINGSTON/AIVERSE-builds/macro-stage18 -C Release -R '^macro_renderer_metal$' -V --output-on-failure --no-tests=error
```

Source repair verified against actual guard and production hosts; new
fixture compilation and native execution NOT RUN in this continuation.
Stage 18B1 real replay/occlusion/visual assertions still pending. Stage 18A
focused PASS remains historical evidence on 67f022c8; release_ready=false.
No main merge.
