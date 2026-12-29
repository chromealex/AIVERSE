# fledge-passes — stage 10: PRISMA brings frames together

Owner: passes (FBX, the passes of Renderer3D, PRISMA). Branch `claude/project-thread-uonxyl`, target `6.0.0`.

- `post_together.fdg`: the pictures of a view, receivers of MACRO that find their place one by one, which of them look with rays (one piece, two, a patch of
  up to 2, 16 or 128 triangles), the budget of places, the fallback to the usual way, the picture of receivers for the next frame.
- `engine/render/fledge/PrismaTogether.cpp` gives it the state and makes the programs with the relief of a material; these and the pictures of triangles go when
  `MacroHistoryProgram.h` goes.
- `tests/fledge/prisma_calls.cpp` has a third group: 1000 scenes with receivers. 5802 frames wrote receivers down, 3394 used those before, 906 looked with
  rays in all five ways, 493 while the picture was shifted. Sums of the C++ before: 8a7e0673, 24bfaafc, 1f536b84; GCC and Clang, both number modes.
- `tests/fledge/relief_receivers.h` was cut out of `relief_history.cpp`, whose recorded sums hold.

NOT RUN: the whole engine and its tests on the merged tree (the core thread does), Metal, MSVC, phones, web, a real card.

Next: the frame itself (begin and end of a frame, the choice of the last program, sizes and views), live tuning.
