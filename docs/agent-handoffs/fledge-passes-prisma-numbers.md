# fledge-passes — stage 2: the numbers and chains of a PRISMA frame

Owner: passes (FBX, the passes of Renderer3D, PRISMA). Branch `claude/project-thread-uonxyl`, target `6.0.0`.

What PRISMA gives its shaders is calculated in `engine/fledge/post_frame.fdg` (scale, water, sun, last pass), `post_chain.fdg` (passes from the glow
to the shafts, measuring of the light) and `post_passes.fdg` (corners, reflections, movement, shutter, focus, frames together, SMAA, FSR). The C++
side is `engine/render/PrismaFrame.h`. How large the scene of a view is, whether its history fits into memory and by how much its frames are
shifted is decided in `post_view.fdg`. `Prisma.cpp` keeps the targets, the order and the device.

- Old and new code gave the same bits, GCC and Clang, both number modes: 20000 random frames for each kind of numbers, also with values that are not
  finite. `tests/fledge/post_frame.cpp` and `post_passes.cpp`, `post_view.cpp` record the results.
- `fledge_post_frame`, `fledge_post_effects` and `fledge_model_fbx` passed on the merged tree; `Prisma.cpp` compiles without warnings.

NOT RUN: the whole engine and its tests on the merged tree (the core thread does), pictures of the GPU before and after, MSVC, macOS, phones, web.

Next: the lens for close things, the compositor, the graph of passes and its pool, then the whole frame as an object with state.
