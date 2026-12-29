# Fledge port: grass, trees, rocks, levels of a square of ground

Branch `claude/project-thread-85kgdi`, compiler 90dc4d3cc0. Modules and C++ sides: the table in `docs/fledge/core.md`.
The headers only declare; the C++ sides hold the glue to `render::Model`, names, materials, threads for the pictures of leaves, and the gfx buffers.

Checked with gcc 13, Linux, old C++ against Fledge, same bytes: 4,000 patches of grass; 400 rocks; 300 squares of ground (135 of them refused with the
same words); 200,000 trunks; 180 models of ten kinds of trees with random settings; 16 grown and 16 bare trees; 6 ageing trees with 40 ages each.
Own tests: grass 15, rocks 10, levels 8, trees 14, trunks 1 passed. The C++ tests of these headers run with the next build of the whole.
Not run: clang, a GPU, Studio, Windows, macOS, web, phones. Slower than before: the ageing tree, see `docs/fledge/core.md`.

Next: caves and STRATA, then the water scenes and the terrain runtime.
