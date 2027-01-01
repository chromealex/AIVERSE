# fledge-gfx — stage 12: archives of virtual texture pages in Fledge

Owner: render. Branch `claude/project-thread-js72uj`, into `claude/project-thread-85kgdi`, target `6.0.0`.

`engine/fledge/page_store.fdg` writes, reads and checks the archives; `VirtualTexturePageArchiveWriter.h` and
`VirtualTextureArchiveManifest.h` keep their structs and functions for callers in C++. Needs `fs.is_link` of Fledge PR 88.

Checked: random pictures, limits and spoiled archives against the old C++ (outside the tree), and `fledge_virtual_pages`, whose new hash
`manifests` was recorded with the old C++.

Next: streaming of textures, which needs Fledge PR 103.
