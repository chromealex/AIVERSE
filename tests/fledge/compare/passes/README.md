# Old C++ against Fledge: the renderer of scenes, PRISMA, FBX

Both sides get the same random cases; every answer and every call of the graphics card has to be equal. Written while the code was moved; the old code stays in
Git, so nothing of it is copied here.

```bash
export WORK=<an empty folder, about 3 GB>   # FLEDGE=<compiler> if `fledge` is not the one of engine/fledge/generated/VERSION
bash setup.sh clang++                       # once, about 10 minutes with 4 cores; again with g++ for GCC
bash run.sh card clang++ 0 4000             # NAME CXX FROM TO; each part ends with "0 wrong"
LOOK=1 bash run.sh card clang++ 17 18       # one case, all that it says
```

| Name | Old code | Fledge |
| --- | --- | --- |
| `queue` | `Renderer3DModelQueue.cpp` | `model_queue.fdg` and its neighbours |
| `rows` | rows of materials, slots of pictures | `look_rows.fdg`, `texture_slots.fdg` |
| `choice` | `Renderer3DPipelines.cpp` | `model_choice.fdg`, `model_texts.fdg`, `model_programs.fdg` |
| `batches` | `Renderer3DModelBatches.cpp`, `Renderer3DCpuBatches.cpp` | `model_batches.fdg`, `model_commands.fdg` |
| `card` | `Renderer3DModelGpu.cpp` | `card_draws.fdg`, `card_runs.fdg`, `card_materials.fdg` |
| `clusters` | the STRATA parts of it | `card_clusters.fdg` |

The Fledge side is `*_inputs.fdg` (`trial_rows.fdg`), a library that is loaded at run time and gets the recording device (`tests/fledge/recorder.h`) through
`gfx::DeviceDoor`. The random cases are `*_trial.fdg` in `engine/fledge`, which the module tests use too. `make.py` cuts out of the old code what a test
has to replace. `support.txt` lists what else the old renderer needs; `find_sources.py` finds more. A program that has no `t` prints what the linker misses.

Checked on 2026-12-29 from an empty folder with Clang: all six, cases 1000 to 1400, none wrong.

The rest is kept as it was used, only with paths from `env.sh`; it was **not run again** after that change, and needs `BUILD`, a CMake build of the engine:

- `renderer/`: every call of the whole old `Renderer3D` (`renderer_calls.cpp`). Its sums differ from run to run, the cause is not found.
- `prisma/`: `calls.sh CXX old|new` builds `tests/fledge/prisma_calls.cpp` with the old and the new headers; `cmpo.sh` shows the first call that differs.
  The other scripts are for `post_*.cpp`.
- `fbx/`: `make.cpp` writes random FBX files, `old.cpp` prints what the old reader makes of them, `zz_dump.fdg` the new one, `cmp.py` compares.
- `finished/`: draws of a scene, rays, order of draws, choices of the card. Their C++ is gone from the branch and their sums stand in `tests/fledge`.
  `order/old.cpp` wants the old `engine/render` headers under the names in it.
