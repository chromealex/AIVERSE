# MACRO Stage 18A3 — bounded Metal capture readback

Branch: `feature/macro-microgeometry-20261130`; observed parent: `828877dc15f37aaea5ae4d8cf35d1f387558745e`.

## User-supplied Mac evidence
Release, macOS 15.6, Apple M3 Ultra Metal hardware. Report:
macro-828877dc15f3-20261201T081100Z-t69h8jye.
- Core 10/10 PASS, skill/genre 5/5 PASS, Studio 4/4 PASS.
- Runtime, game client, native Metal fixture and Studio builds PASS.
- Real GPU points (3 batches) and resolve (7 batches) PASS.
- Native capture test aborted at readFixtureBuffer, line 321.
  No capture/HDR/feather parity result can be inferred from that failure.
- Focused acceptance FAIL, release_ready=false.

## Root cause and fix
GfxMetal.mm readBufferAsync/readBufferRangeAsync cap each read at 65536
bytes and at most 32 outstanding buffer reads. VkCompute.cpp uses the
same byte limit and 64 outstanding reads. The fixture used ranged reads
only on Vulkan, so Metal rejected the first full 2x2 tile read:
32*32*4*80 = 327680 bytes (5 chunks). The full 4x4 tile requires
32*32*16*80 = 1310720 bytes (20 chunks). The resolved buffer is 49152
bytes (one request). Static assertions keep the entire fixture within
the Metal cap. Use range reads for both native backends; retain exact
size and all-record memcmp checks, HDR and feather pixel assertions.
Add first-mismatch diagnostics. No production readback, RHI limit
change, reduced test resolution or test skip.

## Targeted rerun
```sh
cd /Volumes/KINGSTON/AIVERSE-macro-stage18
git pull --ff-only origin feature/macro-microgeometry-20261130
cmake --build /Volumes/KINGSTON/AIVERSE-builds/macro-stage18 --config Release --parallel 8 --target aiverse_macro_gpu_screen_metal
ctest --test-dir /Volumes/KINGSTON/AIVERSE-builds/macro-stage18 -C Release -R '^macro_gpu_screen_metal$' -V --output-on-failure --no-tests=error
```

Source fix authored; the new native executable has not been run by
the agent. Earlier passing checks apply to parent 828877dc only.
After targeted success rerun focused acceptance on the new revision.
Production selected-geometry replay, visual and performance gates
remain open. No terrain changes or main merge.
