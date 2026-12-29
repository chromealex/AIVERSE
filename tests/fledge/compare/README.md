# Old C++ against Fledge

Programs that give the same random input to the old C++ and to the Fledge that took its place, and compare every number, name, error or device call. They are run by
hand while a part is moved; no build of the engine and no test list has them. When the last C++ is gone they can go too.

`build.py` puts a small exported module (`trial.fdg`) into `engine/fledge` for as long as the compiler runs, makes a library of it, compiles `t.cpp` with the headers of
an old tree and links the libraries of a build of that old tree. Nothing of the new tree has to be built.

    git worktree add <old> 71045111d8            # the old side of all of these; it still has the C++ that is compared
    cmake -S <old> -B <old-build> -DCMAKE_BUILD_TYPE=Release && cmake --build <old-build> --target nemi_models nemi_fledge nemi_engine nemi_macro nemi_materials nemi_pack
    FLEDGE=<compiler of engine/fledge/generated/VERSION> python3 tests/fledge/compare/build.py trees --old <old> --old-build <old-build> --out <empty folder>
    <empty folder>/t 0 500                       # seeds from, to; the first difference is printed with its seed

| Folder | Compares | Arguments of `t` | Built again on 29 December 2026 |
|---|---|---|---|
| `trees` | models of trees, ages, cards | from to [kind 1 to 8] | yes |
| `models` | whole model, merge, far cards | from to | yes |
| `cameras` | cameras of a world (`c`), walks as clips (`w`) | c or w, from to | yes |
| `shadow_asks`, `shadow_pages` | asks for shadow pages; owners of pages | from to | yes |
| `gi_pages`, `gi_pictures`, `gi_holes` | GI on the card and the processor; its host; leaves with holes | from to | yes |
| `macro_tiles` | squares of the screen for MACRO | from to | yes |
| `gi_movers` | triangles that move | from to | no, needs `--new <tree of 007280c795>` |
| `macro_heights`, `macro_rays` | heights and rays of MACRO | from to | no, needs `--new <tree of b94e2918a3>` |
| `crowd` | ORCA on the card | none | no: the trial was not finished by the compiler in two minutes |

The three with `--new` were written before `drawn_model.fdg` and its neighbours got more fields; the results in their handoffs are of those commits.

`devices/` has the random players for the graphics backends without a build script: compile one with the old headers and once with the new ones, link each with its own
device, and compare what they print. `metal_mock` pretends Metal on Linux (`build.sh` there); its script was made portable on 29 December 2026 and not run since.

A new comparison is best begun from `trees`: `Out` in `t.cpp` takes numbers and texts, `_give` in `trial.fdg` says them in the same order.
Never put two calls of the dice into the arguments of one call or operands of one `+`: GCC and Clang order them differently.

## Others, with scripts of their own

- `core/run.sh water|surfaces FROM TO`: water and the pictures beside the picture of the opaque pass, device calls (`FLEDGE`, `OLD`, `LIBS` in its head). Run again on 29 December 2026.
- `trail/`: movement and covers of the renderer, device calls. `media/`, `editor/`, `studio/`: see the README there.
- Elsewhere: `tests/fledge/view_compare` (view, effects, interface), `tests/fledge/lab_minds` (behaviour), `tests/fledge/rules` (whole matches).
- `by_script/`: animation and rigid bodies, cases written to a file that both sides play; one command, see its README.
- `neural_gpu`, `capture_gpu`, `cloth_gpu`, `wrecks`: what goes to the graphics card, call by call, over a device that writes the calls down (`dev.h`, `tests/fledge/recorder.h`). `old.cpp` prints
  the sums of the old C++, `new.cpp` those of `lab.fdg`, built as a static library with `--emit-c lab.c` beside the modules of `engine/fledge`. No build script: they were linked by hand and
  not built again from here. The old side of `cloth_gpu` and `wrecks` is in the folder (`OldCloth.cpp`, `old.h`).
- `old_sums/`: programs over the old headers that print the numbers which stand as `assert` in the tests of the modules (capture, sessions and policies of networks, view of roads, `engine/spatial`).
  `boxes.cpp` wants `AdaptiveSpatial.h` and `SortedCellGrid.h` of `e7e67f6e37^:engine/spatial` in a folder `old/`. Linked by hand, not built again from here.
