# Handoff: MessagePack and zstd write straight into the memory of the caller

2026-12-29, landed in `claude/project-thread-85kgdi`: e49196af56, 55c3a3d96b. Written after the stage, from its commits, `docs/fledge/core.md` and the full test run.

## Done

- A message is written a part at a time, zstd reads straight to the place of the content.

## Results

- Still slower than the C++: a small message 0.84 / 1.13 us, a large one 1930 / 2575 us; unpacking 6 MB 4.2 ms with the C library / 8.8 ms.
- Full run on Linux x64 at 37ee8644ff (whole set: 1514 of 1543 passed). Passed here: `fledge_pack_file`, `fledge_zstd`.

## Not run, open

- Windows (MSVC), iOS, Android and the web at these commits.

## Next

- Speed up after the move, before 6.0.0.
