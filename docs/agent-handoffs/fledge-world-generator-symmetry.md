# Direct symmetry tests for headless map generation

Target 6.0.0. Plan 813036bc10. Implementation 29f526d5ac. Progress 31.4% switched, 59.8% written. 115 fewer nonblank C++ lines.

The last in-tree GenField caller was gen_symmetry_images. Moved its remaining assertions to map_generation_test.fdg and removed GenField, four MapMake entry points and five C exports. MapGen.h and the noise and distance twins are unchanged. External code including the internal GenField header or those retired exports must move to map_ground and map_build.

- GenField and MapMake from 22a27d7fed compiled against existing Release archives. Checked both automatic layouts and the invalid mirror message. All five exact layouts gave eba0202b0b6ee041 over 8405 corner positions. Direct Fledge reproduced this. Mac arm64 medians of 11 batches of 51 after warmup, 142.02 microseconds through the old C++ wrappers vs 35.99 directly in Fledge. This measures the symmetry loop only.
- module_tests.py map_generation passed. 11 float generation checks passed, including the 8000 cell round trips, integer grid means and quantiles. The changed tests_view.cpp and MapMake.cpp passed clang++ syntax checks with the native test flags before export regeneration.
- tests/tools/fledge_headless_generation_cli.py passed with the mixed Wizard build and standalone desktop host. Field hash 5c60962bee7424b2 and checksum a9a0b24d04233d1c. The older original C++ and earlier mixed references returned success on an absent output directory, failing the refusal assertion before the candidate. The standalone host also passed independently. These were existing deterministic binaries. No full native suite, float CLI or device tests here.

Next verify regenerated exports in the release tree and keep removing test-only native callers alongside the remaining standalone headless work.
