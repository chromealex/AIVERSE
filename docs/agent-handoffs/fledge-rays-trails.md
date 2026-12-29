# fledge-rays — stage 1: movement of things and what is seen through

Target 6.0.0. Not connected: the C++ stays until the renderer of scenes is Fledge.

Done: `trail_pass.fdg` (Renderer3DMotion.* without `resolvePrisma`), `cover_pass.fdg` (Renderer3DReactive.cpp without the read-back for MARKUP),
`trail_trial.fdg` (random scenes), `tests/fledge/modules/trail_pass_test.fdg` (recorded sum of 400 scenes). Page: `docs/fledge/rays.md`.

Checked on Linux with Fledge daf7494932 (how: `docs/fledge/rays.md`, "How it was compared"):

- 10000 random scenes of 3 to 8 steps against the C++, built with GCC and with Clang: 0 differ, 3.25 million calls. Among them 4605 draws of whole things,
  2855 cut out, 9469 bent, 2926 clips, 136666 covers, 154870 bent covers, 9407 sheets, 11229 draws of others.
- `python3 tools/fledge/module_tests.py trail_pass`: passed.

Not run: the whole engine, MSVC, macOS, the web, real cards, speed.

Open: `Renderer3D::resolvePrisma` in Renderer3DMotion.cpp (the order of the end of a frame), the read-back of the covers for MARKUP.

Next: Renderer3DRayTracing.cpp, Renderer3DTrace.cpp, RtHitShading.h.
