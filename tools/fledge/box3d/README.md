# Box3D in Fledge against Box3D in C

The package `packages/box3d` of chromealex/fledge gives the same bits as `third_party/box3d` built without joined multiply and add (`-ffp-contract=off`), scalar or
SSE. These programs show it. Run them after every change of the package, tuning of speed included. Linux with gcc, Python 3 and a built Fledge compiler:

    export PACKAGE=<checkout of chromealex/fledge>/packages/box3d FLEDGE=<the same checkout>/target/release/fledge
    ./build.sh                          # about a minute; again after each change of the package
    ./fuzz.sh 2000                      # 24 kinds of functions of geometry: "differ 0" everywhere
    ./seeds.sh 120 1 "1 2 3" $(seq 0 28)  # 29 scenes with random calls, whole output compared: only "ok"

Everything is built in `$WORK`, `build/box3d-compare` of this repository if it is not set.

| File | What it does |
| --- | --- |
| `seeds.sh steps mode "seeds" scenes...` | many runs at once, names those that differ; `P=sse` in front compares with the SSE build |
| `one.sh scene seed steps show mode` | one run, the first different lines; `show`: every how many steps the state is printed |
| `trace.sh scene seed step` | every value inside one step, the first differences: this finds the function that is wrong |
| `drawing.sh scene seed step` | the same for the debug drawing |
| `many.sh steps seeds scenes...` | scenes without random calls, several seeds |
| `quiet.sh steps "seeds" scenes...` | records and plays without callbacks |
| `scenes.fdg` | the scenes; `make_scenes.py` makes `scenes.c` out of it (only the forms that are there already are understood) |
| `access.fdg`, `access.h` | every getter and setter of the public header, made by `make_access.py` |
| `live.fdg`, `live.h` | the random calls, saving, loading, recording and playing between the steps |
| `fuzz.fdg`, `fuzz.c` | functions of hulls, meshes, distance, sweeps, manifolds, trees |
| `pack.c` | the numbers in the tests of `packages/box3d/box3d.fdg`: `$WORK/pack_none` |
| `names.txt` | what each C function that the engine calls is named in the package, with its parameters |
| `engine-calls.txt` | the C functions that the engine calls |

Modes: 0 plain, 1 random calls, 2 every value of a step, 3 saves and loads every 7 steps, 4 records, plays and compares the bytes, 5 a second recording from the middle,
6 as 4 without callbacks, 7 debug drawing.

Differences that are no faults: in scene 24 (wheels) some seeds with random calls make the C library itself produce values that are not numbers ("unstable"),
runs are compared up to there; in scene 24, seed 2, step 40 the C code turns a too large ratio into an int, so one colour of the drawing is another one.
