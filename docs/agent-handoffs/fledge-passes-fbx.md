# fledge-passes — stage 1: FBX files

Owner: passes (FBX, the passes of Renderer3D, PRISMA). Branch `claude/project-thread-uonxyl`, target `6.0.0`.

FBX is read in `engine/fledge/model_fbx.fdg` with nine modules `fbx_*.fdg`; `engine/render/ModelFbx.cpp` and the library ufbx are gone, its licence
stays. `AnimClip::sourceStart` and `sourceFps` come over with a call of their own (`More.Times`). Parts, differences and speed: docs/fledge/render.md,
"FBX files".

- The old reader and ufbx, kept outside of the repository, and the new one read the same random files: versions 3 to 7.7, bytes and text, meshes,
  layers, skins, shapes, materials with shaders, pictures, movements in layers. About 60000 files, half of them with wrong or damaged values. Whole
  files: no difference. Damaged ones: 7 of 20000, all named in docs/fledge/render.md.
- `tests/fledge/model_fbx.cpp` records the result for 4000 files that `tests/fledge/fbx_files.h` makes.
- A movement of 600 curves takes 1.7 times as long as before; meshes a quarter of the time.

NOT RUN: Studio, the client, MSVC, macOS, iOS, Android, WebAssembly; real files besides the four of the repository.

Next: Prisma.cpp, then the passes of Renderer3D.
