# Programs that compare engine/view, engine/fx and engine/ui with the C++ of before

Each one plays the same random calls to the old C++ and to the Fledge code and compares numbers, texts and calls of the device. They are tools of the port, not
tests of the build: nothing in CMake names them, and the folder goes with the last C++ file. How they were used stands in `docs/fledge/view.md`.

```sh
WORK=<folder> BUILD=<build folder> FLEDGE=<compiler of engine/fledge/generated/VERSION> FLEDGE_REPO=<clone of chromealex/fledge> sh tests/fledge/view_compare/unpack.sh
cd $WORK
ONLY='view view_show view_extra view_graphs' EXTRA=$PWD/ow/extra.fdg bash gx/few.sh   # about 40 s: a small library, few/fdg.o and few/nemi_fdg.h
cd ow && bash b.sh && ./t 0 20 $(cat f2)                                              # rounds 0 to 20
```

`few.sh` builds only the exports named in `ONLY` (files of `engine/fledge/exports`). `EXTRA` adds one file with exports for the comparison: this is how a module
that no C++ calls yet is compared. `OVER=<folder>` lays other modules over those of the repository. `gpu.c` is linked separately with
`-DNEMI_FLEDGE_LIBRARY`, else rooms do not switch memories.

`ow` was built and run from this folder on 2026-12-29. The others are as they were when their stage landed and were not run again: their old C++ is not here, it
is in the history (`git log --diff-filter=D -- <file>`, then the parent of that commit, into the folder `old` of the program, compiled with `-Dnemi=oldn`).

| Folder | What it compares |
|---|---|
| `ow` | `effects.fdg`, `fx_files.fdg` with `ParticleSystem`, `EffectFile`; the pattern for the next stages |
| `gx` | recorders (`*.inc`): `play` playback, `emit` emitters, `pool`, `many` arenas, `cloud` graph particles, `cues`, `gas`, `show`, `wear` |
| `sv`, `vp`, `vol` | volumes of a scene, pictures and files of volumes, volume graphs |
| `sig`, `sc`, `cg`, `gp`, `ents`, `al` | signals and inbox, fields and hits, cue graphs, routes, effects of entities, files that stay in memory |
| `fl`, `sd`, `ck`, `sg`, `dt` | flames, volumes of distances, checkpoints, shader graphs, particles over time |
| `ul`, `ur`, `u2`, `fo`, `kb`, `mk`, `tc` | linear layer, documents of the interface, letters, keyboard, flat drawing, touch controls and race HUD |
| `gm`, `vg`, `sh`, `fp`, `vd`, `pl` | planets, ground, shores, flora, descriptions |
| `fog`, `ll`, `um`, `or`, `ov`, `hc`, `rs`, `sp2`, `fv`, `au`, `pf` | fog of war, lights, units, overlays, controls, swipes, sprites, fields, sounds, small rules |
| `sk`, `sp`, `qc` | skeletons, loading screen, questions about the compiler |

`scripts` has the helpers: `ck.sh` format, check and test of a module; `syn*.sh` syntax check of C++ with the flags of a build; `doland.sh` landing;
`fj.py` joins both sides of a conflict in `docs/features/fledge-view.json`. `value-stores.patch.txt` is an unfinished change of the compiler (fewer allocations when
a value struct is stored); no pull request has it.
