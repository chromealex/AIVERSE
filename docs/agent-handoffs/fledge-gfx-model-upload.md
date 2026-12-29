# fledge-gfx — models and their pictures on the way to the graphics card

Owner: render. Branch `claude/project-thread-js72uj`, into `claude/project-thread-85kgdi`, target `6.0.0`.

`image_upload.fdg`, `model_upload.fdg`, `model_batching.fdg` and `ktx2_check.fdg` took the place of `uploadImage`, the checks and the layout of
`uploadModel`, the reader of `<model>.batching.json` in `Model.cpp`, and of the code in `AlphaCoverageMips.h`, `Ktx2Transcode.h`,
`ModelImageUploadTransaction.h` and `MaterialTechniqueData.h`. C++ sides: `engine/render/fledge/Uploads.cpp`, `PictureCopies.cpp`.

Run on Linux: `fledge_model_upload` (built against the C++ before too, the same digests), `ktx2_transcode`, `ktx2_layers`, `alpha_coverage_mips`,
`render_model_image_transaction`. Not run: a real graphics card, Metal (`metal_texture_gpu` now takes the copies from the library).

Left in C++: `ModelResourceCache.h`, `TextureCache.cpp`, `ModelTextureCache` (they own C++ objects), `ModelProgram.h` (goes with the pipelines of
`Renderer3D`), reading PNG and JPEG with `stb_image` (see docs/fledge/render.md).

`examples/world/building-caverns-web/CMakeLists.txt` lists only two C++ sides for `Model.cpp`, which has needed more since earlier stages.

Next: `GeometryClipmapGpuRenderer.h`.
