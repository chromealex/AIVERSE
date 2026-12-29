# fledge-passes — stage 12: what PRISMA makes once

Owner: passes (FBX, the passes of Renderer3D, PRISMA). Branch `claude/project-thread-uonxyl`, target `6.0.0`.

- `post_programs.fdg`: names, places and formats of all programs, the text of the last pass (what it does, the graph of the author), tables of SMAA and of
  colours, pictures of files. `engine/render/fledge/PrismaPrograms.cpp` has the texts of the shaders and what was made; `Prisma.cpp` has 2296 lines.
- `PrismaCompositeTextureLayout.h` is gone: its places and contracts are in `post_picture.fdg` and `post_programs.fdg`.
- `prisma_calls`: 8a7e0673, 24bfaafc, 1f536b84, 236fe8ce, equal to the C++ before with Clang and GCC. The last sum is new because pictures of a graph have
  a label now (the C++ before was given the same one for the comparison). The whole texts of all shaders were compared once in 60 scenes of three groups.
- A picture of a graph that cannot be read is also told to stderr now, as the others.

NOT RUN: the whole engine and its tests on the merged tree (the core thread does), Metal, MSVC, phones, web, a real card.

Next: sizes of views, live tuning, the state of a view.
