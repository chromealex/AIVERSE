# PR #563 Mac integration for 4.1.0

Tested squash a542b990dba0b888bf5a388d59cccfbf60f6f1c5 on main 30bfe6b85562f7e7b72714619a083a46df143713.
The SPZ reader and test (engine/render/splat/SplatSpz.cpp and tests/render/splat_import.cpp) match
PR tip bf91176faeff105940a28a4fb17fb4cfe697efb1 and evidence commit 538dcc150917ab91fc59c9a988051171746fe2f0.
The manifest, policy, evidence, roadmap, live site and handoff are included in the squash.
The changes from #558 and #564 were already integrated independently on main.

Mac arm64 Debug with deterministic simulation and the original Inter font in the test fixture:
- ./run-tests.sh --quick --debug-info none --jobs 24 --ctest-jobs 4 --build-dir "$B"
  configured and built all targets. 929 passed, 6 skipped, spatium_segment_cells and spatium_lights_jfa44
  exceeded their 60 second timeouts.
- ./run-tests.sh --quick --no-build --ctest-jobs 6 --build-dir "$B"
  on the same clean commit and build ran the full suite in 1037.36 seconds. Exit 0, 931 passed, 0 failed.
  The six skips were museum_range_assets, material_technique_frame, model_triplanar_frame,
  prisma_compositor_metal, quake3_bsp_frame and lens_metal_frame. No test or timeout changes.
- Readiness and compliance audit both matched the 173 existing roadmap errors in the base.
  No feature registry regressions. Runtime flags, layers including 8 tests, site check and the catalog of
  177 compute algorithms passed. The import guard adds no bulk algorithm. Separate Metal results and
  prior failed attempts are recorded in docs/agent-handoffs/splat-spz-empty-array-memcpy-initial.md
  on the squash. Vulkan and GLES were not run locally.
- Next step is to verify the pushed main SHA, repeat targeted tests and check Site.
