# Handoff: editing together

2026-12-29, landed in `claude/project-thread-85kgdi`: 31bcddff80. Written after the stage, from its commits, `docs/fledge/core.md` and the full test run.

## Done

- `engine/collab` in Fledge: documents, host, participants, sealed lines, relay (`collab_*.fdg`). `engine/collab/fledge` holds the sides for the Studio in C++.

## Results

- Slower: a document crosses as text and is read again after each change of it. Not measured.
- Full run on Linux x64 at 37ee8644ff (whole set: 1514 of 1543 passed). Passed here: `collab_link_tests`, `collab_relay_tests`, `collab_studio_tests`, `collab_tests`, `collab_web_interop`.

## Not run, open

- Windows (MSVC), iOS, Android and the web at these commits.

## Next

- The headers in C++ go with their callers in the Studio.
