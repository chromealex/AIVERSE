# fledge-render — stage 10: files of STRATA models

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-splats-2.md.

- `engine/fledge/strata_tree.fdg`: whether a tree of clusters is right, whether all of it is in memory (two C++ copies of that are gone), which clusters to show.
- `engine/fledge/strata_cook.fdg`: key, bytes and tables of `.stratack` files. `strata_pages.fdg`: the pages, signatures and list of `.strataidx` archives.
- `engine/render/StrataTree.cpp`, `StrataCooked.cpp`, `StrataDiskPages.cpp` hand lists over. In the last one the queue of requests and its threads are
  still C++, and so are `StrataStreamingCoordinator.cpp`, `StrataIndexResidency.cpp`, `StrataIndexPages.cpp`, `StrataModelAdapter.cpp`: next.
- `tests/fledge/strata_files.cpp`: random trees, models and archives, also spoiled ones. Old against new: 9600 cases with eight seeds, the same bytes in the
  files, results and messages, apart from which of two messages comes for a cluster of 2^31 indices.

Speed: docs/fledge/render.md, "STRATA".
