# fledge-passes — stage 8: PRISMA's lens of close views and the report about effects

Owner: passes (FBX, the passes of Renderer3D, PRISMA). Branch `claude/project-thread-uonxyl`, target `6.0.0`.

- `post_lens.fdg` draws the focus of MACRO with the numbers of `lens_focus.fdg`; `post_report.fdg` says what became of each effect.
- `tests/fledge/prisma_calls.cpp` has 400 more scenes: close views, traced reflections, what moves by itself, a foreign program that makes pictures
  larger, targets of the newer kind. Sums of the C++ before: 8a7e0673 and 24bfaafc; GCC and Clang, both number modes.
- One order changed in stage 7 and was given to the C++ before as well: the program for reflections with normals is prepared before the picture for them.

NOT RUN: the whole engine and its tests on the merged tree (the core thread does), Metal, MSVC, phones, web, a real card with ray tracing. No
recorded scene has history of receivers of MACRO or the box resolve of its raster.

Next: traced reflections, frames brought together, the frame.
