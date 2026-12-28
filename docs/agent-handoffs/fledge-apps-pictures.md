# fledge-apps, stage 4: pictures of icons and launch screens

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-atlas.md, target `6.0.0`.

- `apps/editor/fledge/pictures.fdg`: a new size, the colour of the border, one picture over another, rectangles, masks, turned pictures,
  letters of 5 by 7 points, the parts of `.ico` and `.icns` files.
- `tools/branding/BrandImage.cpp` only passes the data on. It still writes PNG with stb_image_write, as other parts of the engine do.
- Kept as it was, though its comment said the opposite: in `drawText` "16x16" gets a large X, and a text with another x keeps all x small.

Results (Linux container, GCC, -O3 for the Fledge code):

- The C++ before and Fledge with the same input, 60300 random calls: no difference in a byte. Turned pictures were tried with parts
  of 0.2 of the source and more.
- Time, 300 pictures of up to 700 pixels a side: a new size 0.34 s, before 0.19 s; turned pictures 0.44 s, before 0.32 s.
- `tests/fledge/pictures.cpp` gives the digest that the C++ gives. Circles and squircles are not in it, because their curves come from
  the C library of the platform.

RESULTS_AFTER_BUILD
