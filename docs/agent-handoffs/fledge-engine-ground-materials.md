# Fledge port: materials of the ground

Branch `claude/project-thread-85kgdi`, on top of 9d65d9b958, compiler 90dc4d3cc0.

- `engine/fledge/ground_words.fdg`: the words of `TerrainControlMap` (two sorted lists instead of a `std::map`), edits and snapshots, the picture around
  the camera, the pages of far levels, places of textures, the height blend, the hash of squares, the charts of grains and tints.
- `engine/fledge/ground_relief.fdg`: relief of the geometry clipmap from the pictures of heights, its check, and adding it to the heights.
- C++ sides: `engine/world/fledge/GroundWords.cpp`, `engine/render/fledge/GroundPaint.cpp` and `GroundRelief.cpp`. The headers only declare.
  `TerrainControlMap::visitOverrides` is gone: `keys()` and `words()` are the lists.
- One text differs: a page with a wrong word is refused with "TerrainControl reserved bits or unresolved palette slot" for both faults.

Checked with gcc 13, Linux: 3,678 edits, pictures and pages, 400,000 places and charts, 12 tables and 104 reliefs (64 of them added to heights) give the
same bytes as the C++ before; `tests/fledge/ground_relief.cpp` also with clang. Numbers in `docs/fledge/core.md`.
Not run: a GPU, Studio, Windows, macOS, web, phones.

Next: `TerrainControlMacroSampling.h`, `TerrainControlMacroRayVisibility.h`, then the water, cave and STRATA headers.
