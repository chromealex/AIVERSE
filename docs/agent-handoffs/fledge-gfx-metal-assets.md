# fledge-gfx — shaders and pipelines of Metal that were compiled before

Owner: render. Branch `claude/project-thread-js72uj`, into `claude/project-thread-85kgdi`, target `6.0.0`.

`engine/gfx/metal/fledge/metal/assets.fdg` took the place of `MetalShaderAssets.h`: libraries by the digest of a shader's text, the archive of
pipelines of a package, both captures for packing, the strict mode, and the archive that a computer fills while the game runs. The host only
reads a file of the game now. `MetalDevice.mm` has no Objective-C left.

Run on Linux with stand-ins for Metal, its files and queues (no Mac): capture, a run with the captured files from the package and from a
folder, `NEMI_METAL_PRECOMPILED=off`, the strict mode without files, the archive of the computer: new, loaded, spoiled. The digests are those of
`sha256sum`, names of files and the lines in the log are the same as before.

Differences: folders of `NEMI_METAL_SHADER_CACHE` are made one level deep. If the queue is still busy ten seconds after the end of the device, the
file is not written, as the queue may be writing it. The queue is called `nemi.metal.pipeline-cache`.

## On a Mac, 2026-12-29 (466bda6316)

- The engine, `fledge_gfx_metal` and `nemi_renderbench` build and link, the test passes. A frame of Sponza is the same to the pixel in all seven runs.
- Capture: 24 shaders, all compile to `.metallib`. With them and an archive: `libraries=24 sourceMisses=0 pipelines=37 pipelineFailures=0 archive=1`,
  also with `NEMI_METAL_REQUIRE_PRECOMPILED=1`.
- `NEMI_METAL_SHADER_CACHE`: `runtimeCache=new`, then `loaded`. Both runs also say once `runtime pipeline cache write failed: ... expecting
  'fragment' stage in pipeline no. '1'`; the file is there and loads. The C++ before the port
  (c541fe8471) says the same in every run, only with other pipeline numbers, and its files are as large (6.5 to 6.9 MB): the port did not bring it.
