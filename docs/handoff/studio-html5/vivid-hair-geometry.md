# VIVID fitted hair · Studio

Preserve project metadata and install the matching glTF, heads.bin and vivid-strands.png together. Existing style keys and model paths are unchanged. See docs/vivid-creator.md for the builder, pack upgrade and archive checks.

Run the existing native Studio exerciseHeads harness with actors enabled. Inspect Iris waves and bob, Ama curls, Yuna long and Luca short under neutral lighting. Compare the new devlog images with the previous portrait material entry. Inspect the forehead, silhouette and neck. Check save / reopen and the generated walk. Bare and clay should have no Hair primitive. Inspect both pack archives with tests/vivid/head_library.py and tests/vivid/hair_geometry.py.

The current library uses head-bound textured cards. Profile rotation and shoulder clipping, then refine hairline taper and LOD before a general release.
