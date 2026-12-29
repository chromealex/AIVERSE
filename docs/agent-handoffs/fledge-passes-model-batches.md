# Batches of models in Fledge

Branch `claude/project-thread-uonxyl`, target 6.0.0. Not connected: the C++ stays until the renderer of scenes is Fledge.

Done: `model_batches.fdg` and `model_commands.fdg` (Renderer3DModelBatches.cpp, the kept rows of Renderer3DCpuBatches.cpp), `model_costs.fdg` (its policies),
`look_match.fdg` (equality of materials of GpuMaterialState.cpp), `batch_trial.fdg` (random scenes).

Changed for others: `drawn_model.Model.pool` is now `page` (a number, 0: a buffer of its own), new are `Model.clips`, `Model.shapes_wide`, `Part.first_shape`,
`Look.graphed`, `plain_look()`. `Graph.moves` means the places of vertices, not their normals. `sun_solids.fdg` did not pass its check and does again.

Checked on Linux (how: `docs/fledge/passes.md`, "How the batches were compared"):

- 16000 random scenes against the C++, 10000 with Clang and 6000 with GCC: 1 differs, for a known reason (a program of the C++ that depended on who came first).
- 100000 pairs of materials: 0 wrong. A test in `batch_trial` keeps the counts of 5999 of them.
- The comparison found three faults of the new code, all mended: an exact fine surface did not meet rays, the reach of the wind used the wrong number, and
  drawing went on after rays had lost the card.
- `fledge test`: batch_trial 1, choice_trial 2, model_costs 2, model_queue 1, model_trial 7 passed.

Not run: the whole engine, MSVC, macOS, the web, real cards, speed, receivers from the very triangles of STRATA, `model_costs.permit` and `learn` against the C++.

Next: what the card chooses (`Renderer3DModelGpu.cpp`), then `Renderer3DModelPass.cpp` and `Renderer3DModelReplay.cpp`.
