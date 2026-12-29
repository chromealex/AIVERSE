# What is kept of models that never move, in Fledge

`model_kept.fdg` over `model_queue.fdg` (now in three steps: `ask`, `show`, `parts`). Not connected; the old C++ is untouched.

- Against the old C++, 5996 random scenes drawn twice, second picture compared: places on, parts on, both on. No difference with Clang and GCC, but for the
  two that `docs/fledge/passes.md` names. 512 draws gave kept parts, 4800 kept places.
- `fledge test`: queue with keeping equals queue without it over 6384 pictures with a moving eye and sun and changes of tint, place, materials, meshes.
  Seven faults put in on purpose are found by it.
- Not run: the engine as a whole (no C++ and no generated file changes), real devices, speed.

Next: wind of a draw and what the sun's pages know for sure (rest of `Renderer3DModelQueue.cpp`), then `Renderer3DModelBatches.cpp`.
