# Clusters that the card has chosen, in Fledge

Branch `claude/project-thread-uonxyl`, target 6.0.0. Not connected: the C++ stays until the renderer of scenes is Fledge. Before it: `fledge-passes-card-draws.md`.

Done: `card_clusters.fdg`, the STRATA parts of `Renderer3DModelGpu.cpp` (`canSubmitStrataGpuPacket`, `prepareStrataAuxiliaryGpuPackets`, `StrataIcbProbePass`), so that
file is whole in Fledge; `cluster_trial.fdg` (random cases), `tests/fledge/modules/card_clusters_test.fdg`.

For others:

- `drawn_model.Chosen` now says what it was chosen for (picture, place, revisions, frame, room, chooser). Whoever stages STRATA draws has to fill all of it.
  `drawn_model.chosen()` gives commands alone, which are never drawn.
- Lamps and mirrors (thread for rays, shadows and reflections): call `card_clusters.choose_aside` before their pass begins, then ask `may_draw` with what it gave.
- `model_queue.ItemNumbers.look_given`: the draw brought materials of its own.
- `pretended_gpu.FROM_ZERO`.

Checked on Linux with Fledge daf7494932:

- 122000 random cases against the C++, 82000 with Clang and 40000 with GCC: 0 differ (what they cover: `docs/fledge/passes.md`).
- Module tests card_clusters (2), card_draws, strata_choice passed; `fledge test`: model_queue, model_trial, choice_trial, batch_trial, card_draws, card_runs passed.

Not run: the whole engine, MSVC, macOS (commands of Metal only on a pretended card), the web, real cards, speed. Not compared with the C++: a yes for clusters with
one mask for many instances, lists beside a check (`card_draws.Scene.reserved`), writing and drawing a check.

Next: `Renderer3DModelPass.cpp`, `Renderer3DModelReplay.cpp`.
