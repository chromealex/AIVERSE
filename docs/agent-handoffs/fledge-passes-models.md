# fledge-passes — stage 3: what the passes of models calculate

Owner: passes (FBX, the passes of Renderer3D, PRISMA). Branch `claude/project-thread-uonxyl`, target `6.0.0`.

- `sun_fit.fdg`: the near and the far map of the shadow of the sun. `stage_times.fdg`: what the steps of a pass cost lately. C++ side
  `engine/render/FrameNumbers.h`.
- `draw_order.fdg`: groups of models in one page of memory and the order of a pass. `batch_choice.fdg`: whether indirect commands pay off. C++ side
  `engine/render/DrawOrder.h`.
- Old and new code gave the same results, GCC and Clang, both number modes; `tests/fledge/frame_numbers.cpp` and `draw_order.cpp` record them. The
  order of see-through parts at equal depth is now that of the scene; before it was not defined.
- The changed files of the renderer compile without warnings.

NOT RUN: the whole engine and its tests on the merged tree (the core thread does), pictures of model scenes before and after, MSVC, macOS, phones, web.

Next: rays (deformed models, reflections, their denoising), culling and commands of the scene on the GPU, then the lens, compositor and frame of PRISMA.
