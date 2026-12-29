# The queue of models in Fledge

`drawn_model.fdg`, `model_queue.fdg`, `model_trial.fdg`: what `Renderer3D::drawModelImpl` decides for each node and part of a model, as Fledge for
Fledge. Not connected: no side in C++ (rule of the owner of 2026-12-29), the old C++ is untouched.

- Compared with the old C++ (`Renderer3DModelQueue.cpp` at 907e9cd12): 5998 random scenes, 149,952 parts, each with 90 numbers, and all counters,
  joints and shapes: no difference. Clang and GCC, `NEMI_GPU_ENCODED_ICB` on and off.
- `fledge test` of `not_called.fdg`: the tests of both modules pass. Recorded sums of 598 scenes are those of the C++.
- Not run: the engine as a whole, as no C++ and no generated file changes; real devices; speed.
- Not moved of that file: see `docs/fledge/passes.md`, "The renderer of scenes in Fledge".

Next: kept rows of what never moves, then `Renderer3DModelBatches.cpp`.
