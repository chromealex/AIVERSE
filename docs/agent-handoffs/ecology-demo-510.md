Plan 92a12ae1dfccc499016e539c40c666ab0d642df1 updates docs/devlog/systems.json,
the three TerraWeave publishing notes and docs/terrain/AGENT_HANDOFF.md.
Diff and path checks passed. Next exercise the real ECS in WebAssembly.

79a2bcda2a21c320e4da7a42d262c1fb545c6d38 adds demos/ecology and pins
its four files in site/manifest.json. Native clang++ sampled both modes
after adding the required CubeSphere object and initializing the field
before reading its first record. Emscripten 6.0.13 produced 163535 bytes
of WASM. The site portability check passed on all four files.

Chrome 159.0.8154.113 with 80 ms latency and 20 Mbps took 594 ms cold
and 416 ms repeat to confirm tick 28 from a button click. A 390×844
touch viewport took 465 ms. Single runs on a local server. The first
visit transferred 182744 bytes including HTTP overhead and a missing
favicon request. Repeat HTML, JS and WASM were revalidated.
The Playwright check passed wet/dry, parentage, changed trait, grass
site release, rewatering, mouse, keyboard, touch and reset. No deploy.
Next attach tested captures and bilingual copy.
