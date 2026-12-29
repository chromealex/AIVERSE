# How models move and what a game calls for them, in Fledge

`model_moves.fdg` and `model_submit.fdg`. With them all of `Renderer3DModelQueue.cpp` is Fledge; it is not connected and the C++ is untouched. The files that wait
for the switch stand in `docs/fledge/passes.md`, "Ready, waits for its callers".

- Against the old C++, 6000 random scenes with wind, streams of vertices, promises of owners, four views of a rig, a card that is lost or slow: every part and
  counter is the same, with Clang and GCC. The sum of 598 of them is recorded in `model_trial.fdg`.
- `cuts_alike` (`sunVsmEquivalentCutout`) was only read against the C++ and has a test by hand; it was not run against it.
- `fledge test` of `not_called.fdg` for these modules: 4 passed.
- Not run: the engine as a whole (no C++ and no generated file changes), real devices, speed.

Next: `Renderer3DModelBatches.cpp`.
