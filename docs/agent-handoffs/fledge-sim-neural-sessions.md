# Sessions of neural networks in Fledge

Branch `claude/project-thread-5t7520`, lands in `claude/project-thread-85kgdi`.

- `engine/fledge/neural_session.fdg`: `open`, `give`, `run`, `run_here`, `encode` and `fetch`, `taken`, `close`; plans that depend on numbers of the run, the last few
  are kept; calls for the profiler. `neural_gpu.fdg`: the steps as dispatches.
- `neural_filter.fdg`: pictures of any size in tiles. `neural_policy.fdg`: entities of `ecs_world.fdg` that decide by a network, its saves, examples for training.
- `neural_model.fdg` (`settle`, `numbered`), `neural_onnx.fdg` (`load`), `neural_examples.fdg` (`Examples`), `neural.fdg` (`twin`) got what was missing for them.
- No new functions for C++. All of `engine/neural` waits for its callers: `docs/fledge/sim.md`. `installNeuralPolicy` goes with `Simulation`: its two systems are
  `neural_policy.step` and `neural_policy.record`.
- Checked against the old C++ (sums in the tests of the modules): see `docs/fledge/sim.md`, "Ready, waits for its callers".
- Mended: `sun_solids.fdg` did not compile after a merge (`Look` had new fields); it now takes the plain look of `model_trial.fdg`. `land.sh` checks the
  changed modules that nothing calls yet, which `generate.py` does not see.
- The tests of roads in C++ with the generated code of the last merge: data, model, net, paint, view pass. `road_edit` was not run (it needs the whole editor).
- `module_tests.py` still fails on `light_bake.fdg` and `texture_slots.fdg`: they are listed as ready and have no test of their own.
- Not run: a real GPU, `nemi_tests`, speed, wasm.
- Next: free parts of `engine/animation/capture`, then `engine/destruction` with `engine/cloth`.
