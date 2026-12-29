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

Second pass, because a part that moved must not be slower: the reader fills rows instead of calling back for every value, texts with escapes
go to one buffer, the writer fills memory of the caller, and `BriefMemory` (Call.h) keeps the little memory of such a call for the next one
(on Windows it frees it as `ThreadMemory` does). Again 0 differences on 300018 texts and the 4380 files. Best of seven, -O3, C++ before = 1:

| Documents | read | write with lines | write in one line |
|---|---|---|---|
| 42 over 100 KB | 0.7 | 1.07-1.2 | 1.0-1.07 |
| 1761 from 2 to 100 KB | 0.75 | 0.8 | 0.77 |
| 2577 up to 2 KB | 0.85 | 0.94 | 0.9 |
| `{"a":1}` | 48 ns more | 40 ns more | 38 ns more |

The last row is the price of a call into Fledge.

Difference: a text of 2 GB and more is refused.

The first pass went through a full build: CTest of the Fledge parts and `nemi_tests` (280964 checks, 0 failed). NOT RUN for the second pass:
`nemi_tests`. NOT RUN at all: Studio, WebAssembly, MSVC, macOS, iOS, Android.

Third pass, after 4a9eef63 of the shared branch made the C++ writer faster: a document in one line is written by `JsonText::OneLine` in one
walk over the C++ tree (a copy of the tree in rows and a second pass in Fledge took twice the time for documents of 2 KB). It goes together
with that tree. With lines everything still goes through Fledge. 0 differences to the shared branch before on 300000 random documents and the
4386 files of the repository with indents -1, 0, 2 and 4. Best of 15, microseconds, C++ of 4a9eef63 and now: 2 KB in one line 1.9 and 1.6,
2.9 MB 4424 and 3490, `{"a":3,"b":"hello"}` 0.05 and 0.04; with lines 3.1 and 3.9, 5436 and 6251, 0.05 and 0.09 (files that are saved).
