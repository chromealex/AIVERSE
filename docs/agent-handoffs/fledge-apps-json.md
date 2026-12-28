# fledge-apps, stage 23: reading and writing of JSON

Owner: apps (`engine/data/Json.{h,cpp}` handed over by the core thread). Branch `claude/project-thread-cysi54`, after
docs/agent-handoffs/fledge-apps-camera-ways.md, target `6.0.0`.

- `engine/fledge/game_data.fdg` now has the only parser: `scan` gives kinds and places in the text, `parse` makes `Node`s of them for
  Fledge code, `Json::parse` makes the C++ tree. `dump` writes a document of rows with the line rules of `Json::dump`.
- `nemi::Json` keeps the tree, its access, `number`, `integer` and `fx`, because C++ still holds references into it.
- `ThreadMemory` (Call.h) counts scopes: one inside of another keeps what the outer one got (`nemi_fdg_keep`) and the outermost frees. Without
  that, a document that is read between two calls of Fledge would free the results of the first.
- Tests that compile `Json.cpp` by themselves link `nemi_fledge`.

Results (Linux container, GCC, -O2): the C++ before and Fledge on 300000 random and broken texts (170290 read, 129720 refused with the same
message) and on all 4380 JSON files of the repository (37.5 MB), written with indents -1, 0, 2 and 4: 0 differences.
Times for all files: reading 271 and 286 ms, writing in one line 118 and 178 ms, with lines 120 and 189 ms; 200000 times `{"a":1}`
13 and 41 ms. `tests/fledge/json_text.cpp` has the digest of the C++ before (61bc885c) and passes, linked by hand.

Difference: a text of 2 GB and more is refused.

NOT RUN: a full build with the new `Json.h`, `nemi_tests`, Studio, WebAssembly, MSVC, macOS, iOS, Android.
