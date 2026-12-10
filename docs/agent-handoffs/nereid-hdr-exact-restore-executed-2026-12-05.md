# NEREID exact GLES restore: executed isolated shader evidence — 2026-12-05

Tested code fd50b6e12529229527d1a0dd2f580d0216aeb339. Branch codex/nereid-water-governor-dec05. Metadata-only checkpoint, no native workflow restart requested.

## Executed local experiment

OpenGL ES 3.2, Mesa 25.0.7-2, llvmpipe LLVM 19.1.7 (256 bits), EGL surfaceless Linux container. Python 3 + ctypes calls real EGL/GLES; NumPy deterministic input seed 413. Not a full renderer or physical-GPU run. Vertex and fragment raw-string bodies copied from exact source `engine/render/Shaders.h` (new blob 05debcf147d6bc4030c638d7e8e50f860c9c2091, old blob 919ae0bb6de0a75b2e7cb1f41e243018657b31b0). Verified source lengths and FNV-1a checksums against both GitHub blobs and locally executed strings: VS 222 bytes/2bf2019a; old FS 226 bytes/9f7d047e; new FS 492 bytes/b6b8b417.

Source is RGBA16F with linear filtering, random finite RGB [0,8], alpha 1; Depth24 random normalized unsigned input, nearest filtering. Draw actual shader bodies with standard GLES prelude, full-screen triangle, U0 params (0,0,0,0) old and (0,1,0,0) new; depth clear 1, LEQUAL. Separate integer RGBA32UI probe reads sampled float bits using highp texelFetch and floatBitsToUint. Compare source vs restored target at every pixel.

| Extent | Old color differing pixels | New color differing pixels | Old/new depth differing pixels | Max depth delta |
|---|---:|---:|---:|---:|
| 17x13 | 143 | 0 | 61 | 5.960464477539063e-8 |
| 127x65 | 3709 | 0 | 2549 | 5.960464477539063e-8 |
| 1200x540 | 312294 | 0 | 202525 | 5.960464477539063e-8 |

Old maximum absolute HDR channel error 0.00390625 at every extent; new 0.0. Exact color assertion and existing 1.2e-7 shader-depth tolerance PASS at all extents. Depth differences are not eliminated by integer fetch: shader Depth24 write quantization can differ from original depth bits. The integrated LENS native/shader RGB assertion remains unchanged. This experiment provides direct evidence for the color-loss hypothesis, not proof that every full-frame difference is solved.

## GitHub CI

Standalone run [47487373096](https://github.com/chromealex/AIVERSE/actions/runs/47487373096) completed success. Native run [47487373072](https://github.com/chromealex/AIVERSE/actions/runs/47487373072) status at inspection: in_progress, conclusion not available. Await actual RHI test and LENS/PRISMA result; no physical GPU, Metal or merged Mac gate claim. No main merge.

Changed only docs/agent-handoffs/nereid-hdr-exact-restore-executed-2026-12-05.md and docs/features/nereid-ocean-acceptance.json.
