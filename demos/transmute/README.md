# TRANSMUTE — two interactive experiments

A 9 kg weight and a 1 kg coin exchange mass in an ECS world. The gate opens
while the coin on the plate meets a 5 kg threshold. The other experiment swaps
the floor and spring's velocity retention (20% and 90%) for 360 simulation ticks
and drops a ball from 3 m. Watch the peak of its rebound. Repeat the drop after
the exchange expires, or reset to cancel it early.

The experiments use the authoring library's BodyConfig and installBody to
initialize the canonical BodyProperties component. Only mass is enabled for
the coin and weight, and only restitution for the floor and spring. The
scripted endpoints allow exchange and reject copying. The native CMake
test links AIVERSE::lib_transmute.

The browser passes completed control activations through the panel's InputFlow
context. A 60 Hz native Simulation executes the resulting commands. The viewer
reads ECS values and draws the instruments. The plate comparison and dispatch
are single-object control operations, exempt from GPU/SIMD twins. The ball
uses the shared stepProjectile policy against a SpatialWorld floor. The gate
illustrates the plate signal. It has no separate collider.

## Build and verify

Use the repository's configured build volume, an active Emscripten SDK and
Python 3. Chrome and the Playwright Node module are required for browser QA.

```sh
source tools/env/build_volume.sh
export BUILD_ROOT="$(aiverse_build_volume)/AIVERSE-builds/transmute-demo"
bash demos/transmute/build.sh
node demos/transmute/check.cjs "$BUILD_ROOT/web" "$BUILD_ROOT/frames"
```

Serve the web folder over HTTP with the application/wasm MIME type. Use
`?lang=ru` or `?lang=en` to override the browser language. The test serves
only demo files on loopback, checks cold and repeat visits, and captures both
layouts. The native CMake target is `aiverse_transmute_demo_test` (CTest
`transmute_demo`). The demo starts fresh on reload and has no save or network
host. Keep build artifacts outside Git.
