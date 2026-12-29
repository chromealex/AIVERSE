# Programs of models in Fledge

Branch `claude/project-thread-uonxyl`, target 6.0.0. Not connected: the C++ stays until the renderer of scenes is Fledge.

Done: `model_choice.fdg`, `model_texts.fdg`, `model_programs.fdg` (Renderer3DPipelines.cpp and the texts of ModelProgram.h), `choice_trial.fdg` with random
cases and tests. `model_queue.plain_item` is new. What differs from the C++ on purpose is in `docs/fledge/passes.md`, "Programs of models".

Checked on Linux:

- 24000 random things and passes (18000 with Clang, 6000 with GCC): the same refusals, texts for OpenGL, Vulkan and Metal, slots and pipelines as
  `ModelPipelineCache::get`, 0 wrong. About 17300 of them were drawn, among them 850 plates, 350 with pages of the sun's shadow, 490 with rays.
- Warm-up of 1500 random models with a card that is slow and sometimes fails: the same calls in the same order, the same states, counts and messages, 0 wrong.
  A third of the cases has things that the C++ mixed up; there every program of the C++ is made here too, and what is more is explained by the list above.
  All that was made was destroyed once.
- `fledge test --in choice_trial.fdg not_called.fdg`: 2 passed; `--in model_trial.fdg`: 7 passed.

Not run: the whole engine, MSVC, macOS, the web, real cards (no shader was compiled from the new texts; they are equal to the old ones), speed. `poll` for an
asynchronous card other than the one of the test, `retire` against the C++ (only that nothing is lost).

Next: the batches (`Renderer3DModelBatches.cpp`), then draws that the card makes (`Renderer3DModelGpu.cpp`, `Renderer3DModelReplay.cpp`).
