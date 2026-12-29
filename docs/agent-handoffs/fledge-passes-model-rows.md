# What the shader of models gets, in Fledge

`look_rows.fdg` (numbers and pictures of a material), `item_rows.fdg` (numbers of each thing, commands that draw many at once, colours of two views of the
editor) and `texture_slots.fdg` (which slot each picture gets). Not connected; the C++ is untouched. `drawn_model.Look` now has the whole fine surface of a
material, and a model tells of each picture what kind it is.

- Against the old C++: 19999 random materials and layouts of slots, and all things of 5998 scenes with their commands. The same in every bit, with Clang and
  GCC (only -0 and 0 count as one number in the rows of things). The sums are recorded in `model_trial.fdg`.
- `fledge test` of `model_trial`: 7 passed.
- Not run: the engine as a whole (no C++ and no generated file changes), real devices, speed.

Next: the choice of programs (`Renderer3DPipelines.cpp`), then the batches themselves (`Renderer3DModelBatches.cpp`).
