# Default planet-demo runner for deterministic builds
Apps, claude/project-thread-85kgdi.
Implementation 1aa8802e48.


Verified the checked-in world_processes planet-demo with the paired native directory and project_native.fdg. The installer removes the ordinary gravity baseline as in PlanetDemoModule.h. The optional Box3D host changes the module and stays on the native path. So do mismatched directories and float mode pending two-runner evidence. Explicit ON and OFF retain their previous behavior.

tests/tools/fledge_headless_auto.cmake passed including implicit and explicit directories, foreign content and installer, numeric-mode and physics changes. Reconfigured the actual arm64 Release build with NEMI_FLEDGE_HEADLESS=AUTO and empty NEMI_NATIVE_DIR. Checked the standalone program object on the link line and built nemi_headless. tests/tools/fledge_headless_planet.py passed, including authored gravity and hearing. tests/tools/fledge_headless_processes.py passed all four cases against 257968fad3 including cross-loads and save bytes. See [bank timings](fledge-world-bank-cost.md) for all four 2400-tick comparisons.

31.3% switched, 58.0% written. This selects an existing Fledge installer. No C++ file retired. Next compare the float project with native float before changing its default.
