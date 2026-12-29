# fledge-passes — stage 4: the passes of rays

Owner: passes (FBX, the passes of Renderer3D, PRISMA). Branch `claude/project-thread-uonxyl`, target `6.0.0`.

- `ray_mirror.fdg` (reflections), `ray_smooth.fdg` (their noise), `ray_pose.fdg` (vertices of models that bend, checked jobs too). C++ sides:
  `RtReflections.cpp`, `RtDenoise.cpp`, `RtDeform.cpp`.
- A recording device saw the same calls and bytes from old and new code, with refusals: GCC and Clang. Memory is stable over 60000 frames.
- `tests/fledge/ray_passes.cpp` holds the sums of the old code. Files that use the three classes and five of their tests pass a syntax check.
- Slower on the processor by 1 to 3 us for each noise pass and each pose, numbers in `docs/fledge/render.md`; to be made faster before 6.0.0.

NOT RUN: the whole engine and its tests on the merged tree (the core thread does), rays on a real graphics card, MSVC, macOS, phones, web.

Next: culling and commands of the scene on the GPU, then the lens, compositor and frame of PRISMA.
