# fledge-passes — stage 11: the end of a frame of PRISMA

Owner: passes (FBX, the passes of Renderer3D, PRISMA). Branch `claude/project-thread-uonxyl`, target `6.0.0`.

- `post_picture.fdg`: the groups of glow, flares, streaks, halation, tilt and shafts (with their graphs), FXAA of a picture with eight bits, a scene that was
  drawn larger, which program the last pass gets, its pictures and their places. It calls `post_frame.compose` and `post_finish.finish` itself.
- `engine/render/fledge/PrismaPicture.cpp`: `drawGlow`, `smoothEdges`, `showPicture`; makes programs, tables and pictures of the author when it is asked to.
  `Prisma::draw`, `Prisma::runSteps` and `PrismaDrawing::finish` are gone, `Prisma.cpp` has 2579 lines (2763 before).
- `tests/fledge/prisma_calls.cpp` has a fourth group: 600 scenes with 0 to 5 pictures in a graph (some missing), dirt, water, larger scenes, refused programs.
  625 frames drew a graph, 147 did without, 228 used the exposure, 936 were made smaller, 898 larger. Sums of the C++ before: 8a7e0673, 24bfaafc,
  1f536b84, 25ae3b1d; GCC and Clang, the first three also with float numbers.

NOT RUN: the whole engine and its tests on the merged tree (the core thread does), Metal, MSVC, phones, web, a real card.

Next: the programs of PRISMA and the text of the last one, sizes of views, live tuning, the state of a view.
