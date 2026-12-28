# fledge-apps, stage 21: what a client of the multiplayer place foresees

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-preview-view.md, target `6.0.0`.

- `engine/fledge/foresight.fdg` behind `engine/fledge/Foresight.h`: speed of turning from two snapshots, a body a tick later, mass and size
  of a body, what other players would press, slipping of a wrong guess, the picture near the edge of the prediction, the place and way of
  a push (server and client), lifts. Sines of a turn are those of Box3D, so both sides keep the same bits.
- `apps/place/{PlacePredict,PlaceServer,PlaceProtocol}.cpp` keep the snapshots, the scene of Box3D and the protocol.

Results (Linux container, GCC, -O2): 300000 random cases of each of 11 functions with the C++ before and with Fledge: 0 differences, the
same bytes (a zero speed of turning may differ in the sign of the zero). `tests/fledge/foresight.cpp` passes, linked by hand; `fledge test`
2 of 2; the three changed files compile.

NOT RUN: tests of the place (`place`, `place_input`, `place_secure`) and its load test, WebAssembly, MSVC, macOS, iOS, Android.
