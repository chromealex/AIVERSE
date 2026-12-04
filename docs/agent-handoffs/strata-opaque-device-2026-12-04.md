# Galaxy final measurements, 2026-12-04

Head 826d172b650d9bdafad7debc7c3c181dd2c31c6e. Files docs/devlog/systems.json, docs/strata.md,
docs/features/strata-unlit-render.json and docs/evidence/strata-opaque-{android-20261204.json,web-20261204.jsonl}.
Source c98ff001ecff9dc351a9cb945bd32b091dc7c020.
Android Gradle offline arm64 release used the production model shaders,
Renderer3DModels.cpp and CMakeLists.txt. A generated QA host provided
application-local benchmark arguments. The pack was checked before install.
GLES and Vulkan each ran 1200 frames with 0 failures and fallbacks.
17.3 and 9.1 fps respectively. No improvement claimed for Vulkan.
PSS is sampled across the entire app including loading, not isolated STRATA.

Emscripten Release incremental Wasm bdc3482289d57ea2510ab5008d9511720a0ea968e0c1657483bb1fea9362607c.
The first page mixed an older JS loader with the new binary and failed
before loading. Replaced the loader with the matching build. A Chrome tab
then failed before the first frame. Reload succeeded. Independent RGBA8
targets with separate depth buffers at 1169 x 540 matched through all 11
draws (141406 covered pixels). A separate uninstrumented landscape flight
finished at 10.48 fps moving and 12.18 stationary. Earlier portrait data
is not directly comparable. No asset changes or change of default policy.
Next verify recorded regressions, gate the exact tree and investigate the
remaining GPU geometry cost. The 30 fps requirement remains open.
