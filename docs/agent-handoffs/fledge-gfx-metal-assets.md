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
