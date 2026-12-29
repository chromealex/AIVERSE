# Draws that the card decides, in Fledge

Branch `claude/project-thread-uonxyl`, target 6.0.0. Not connected: the C++ stays until the renderer of scenes is Fledge.

Done: `card_draws.fdg`, `card_runs.fdg`, `card_materials.fdg` (Renderer3DModelGpu.cpp without STRATA, Renderer3DGpuDraws.h, GpuLodRuns.h, GpuIcbPolicy.h,
GpuMaterialResourceTable.h), `card_trial.fdg` (random scenes), `tests/fledge/modules/card_draws_test.fdg` (recorded sums, 1652 calls).

Changed for others:

- `gpu_rays.Icb.instances: [u8]` is now `rows: [f32]`, the numbers of the instances as they are; `strata_icb.fdg` follows.
- `drawn_model.Draw.asks_hidden`; `model_batches.same_pages` and `row_number` are public; `choice_trial.stubs` too.
- `pretended_gpu.c` has a list that takes no commands (it was null, so a module that draws crashed) and sums the uniforms of draws by what they hold, not by
  their address (sums changed from run to run).

Checked on Linux with Fledge daf7494932 (how: `docs/fledge/passes.md`, "How the draws that the card decides were compared"):

- 152000 random scenes against the C++, 106000 with Clang and 46000 with GCC: 0 differ.
- The comparison found four faults of the new code, all mended: rows of things that fade were not told to the batches; bent things were let into fine lists;
  the editor's colours of calls and levels showed outside the main pass; passes of motion did not use the row of the picture before.
- `fledge test`: model_queue 1, choice_trial 2, batch_trial 1, card_draws 3, card_materials 3, card_runs 1 passed; module tests card_draws, strata_choice,
  strata_drawn passed.
- The batches were compared again after the changes: 14000 scenes, 1 differs, for the reason known before.

Not run: the whole engine, MSVC, macOS (commands that Metal writes were only recorded), the web, real cards, speed. Lists that mix graphs
were met by only 8 scenes.

Next: the STRATA parts of the same file on `strata_chooser`, `strata_icb`, `strata_source`; then `Renderer3DModelPass.cpp` and `Renderer3DModelReplay.cpp`.
