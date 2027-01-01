# fledge-engine — stage 47: what MARKUP takes out before export

Owner: engine. Branch `claude/project-thread-85kgdi`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-convex.md. Before it stage 43 of the
shaders (PRISMA) was merged from `feature/aiv600_fledge_engine`, without conflicts.

`engine/fledge/redact.fdg` replaces absolute paths, e-mail addresses and listed words in a text, reads the list of words and blackens rectangles of
pixels. `MarkupRedact.h` keeps `Redactions` (the rectangles and words of a draft) and two calls. The limits of a word are in the Fledge file.

Results (Linux container, Release):

- 2000000 random texts and as many lists, 100000 random pictures: the same as the C++. Letters outside ASCII and broken UTF-8 were among them.
- A text of 1 MB takes 30 ms, 54 before.
- `fledge_redact`: one digest from the old C++, the new code on x64 and in WebAssembly.
- PASSED: `markup_redact`, `fledge_redact`, `fledge test redact.fdg`.

NOT RUN: Studio and the client with it, MSVC, macOS, iOS, Android, the whole suite.

Next: `engine/data/JsonCompose.cpp` and `engine/i18n`, then the rest of `engine/markup`.
