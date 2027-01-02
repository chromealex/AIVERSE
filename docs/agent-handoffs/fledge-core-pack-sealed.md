# Protected packs are written in Fledge

2027-01-02, branch `feature/aiv600_fledge_engine`. Base `b180e154b4` of 6.0.0, on top of the [open pack writer](fledge-core-pack-writer.md) and the [protected reader](fledge-core-pack-access.md).

## What changed

- `pack_writer.fdg`: `Options.seal`. `Seal.close(out, once, plain)` belongs to the host that has the key (for example `sealing.seal`), so the writer never sees a key. The nonces are those of the reader (`pack_access.entry_nonce`, `directory_nonce`). `Seal.table` hides names and sizes too.
- `pack_reader.fdg`: `listed` opens a protected pack without its key for tools. If its table is open, names and sizes can be read and every file is refused, as `Pack::open` without a key does. `open` and the readers of games refuse protected packs as before.
- `tests/fledge/compare/old_sums/pack_sealed.cpp` prints the sums of the C++ writer.

## Checks

Linux x86_64, GCC 13, Fledge `7e23e18aa9`.

- Eight cases (compressed or not, table sealed or not, one file or split) and 200 sets of made up files with random keys, levels, limits and equal contents: the same bytes as `engine/pack/PackWriter.cpp`, 17 refusals in the same rounds. The sums are in `tests/fledge/modules/pack_writer_test.fdg`.
- What was written opens with the right key through `protected_directory` and not with another one.
- `python3 tools/fledge/module_tests.py pack_writer pack_reader pack_access` passed.
- 10.5 MB in 65 files, one thread, medians of three in ms, C++ / Fledge: open 158 / 120, protected 156 / 138.

NOT RUN: macOS, Windows, `tests/tools/fledge_pack_access.py` (it needs macOS libraries).

## Next

`tools/nemibuild` still calls the C++ writer and reader. It makes the key of a build, puts it into the program and checks the digest of the finished pack: with that in Fledge `Pack`, `PackWriter` and `PackCrypto` lose their last callers of the build tool. `ProtectedKey.cpp` keeps what is compiled into the program.
