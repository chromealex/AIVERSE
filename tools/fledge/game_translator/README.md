# The translator of the game layer

It wrote the first version of `engine/fledge/game/*.fdg` from `engine/game/*.cpp` as they were at 2f0b06df1c. That work is done, and the modules were changed by
hand since: **`engine/fledge/game` is what counts, never write over it with the output of this.** It is kept for two uses: to see what C++ a function came from, and
as a start for other C++ on the entities of a match. For plain C++ without entities use `tools/fledge/translate.py` (docs/fledge/translate.md).

How it ran: `unity.py` puts the files of `files.txt` into one source (`names.json` renames what they define twice), clang writes its tree as JSON, `slim.py`
keeps what counts as `tree.pkl`, `main.py OUT all` writes the modules. `make_steps.py` made the exports, `repo_fledge.py` and `repo_crossing.py` put the parts in place.

    export NEMI_OLD=...              a checkout of 2f0b06df1c
    export NEMI_OLD_BUILD=...        its build folder
    export NEMI_TRANSLATOR_WORK=...  a folder with tree.pkl, gl/ and o/
    python3 unity.py
    clang++ -std=c++20 -fsyntax-only -w -I. -I$NEMI_OLD_BUILD/gen -I$NEMI_OLD -I$NEMI_OLD/third_party/lua -Xclang -ast-dump=json unity.cpp | python3 slim.py

`engine/game/Driving.cpp` had small changes by hand so that clang takes it in one source with the others. The paths were made settable when the files came here; NOT RUN
since then. Functions written by hand in place of translated ones are only in `engine/fledge/game`.

What it gets wrong, to look for in each function: `m[k] += v` when the key is missing; a reference to a conditional or from a lambda; functions that return `int*`; `std::swap` with
a random index (drawn twice); `break` in an `if` in a `switch`; a `for` whose bound changes; `uint16_t` that wraps; `int(int64_t)`; `sizeof(T)`; fields of `std::bitset`;
an entity destroyed in the wrong world; `v == Vec3{}`; `uint8_t(-1)`; conditions that became `true`.
