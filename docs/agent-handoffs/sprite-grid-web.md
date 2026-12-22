# Sprite grid publication

78288f9995e5fd785d493425c27a0c33b6a8c620 updated the existing in-progress
roadmap item in docs/devlog/systems.json and docs/features/sprite-deformation.json.
No runtime changes or tests at this stage. Next exercise the native sprite
recipe in a WebAssembly viewer, verify cold and repeat visits and capture
the result for the UI page.

ce265c79a835ef20ed648065d7b62f3f925c6952 adds demos/sprite-grid and
support for additional system demos in tools/site/render.py. Built via
bash demos/sprite-grid/build.sh with Emscripten 6.0.13 on macOS and ran
node demos/sprite-grid/check.cjs "$BUILD_ROOT/web" "$BUILD_ROOT/frames"
using Chrome. The first compile preceded the HTML template and could
not package it. After adding it and moving recipe strings off the stack,
both visit types and both layouts passed. Tests compare rendered pixels,
check 3 points, undo, reset, keyboard controls and 8 to 1824 triangles.
Only the 2D recipe is displayed. Next pin the page and check the site.
