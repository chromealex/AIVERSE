# Open pack reads and ordered mounts

Base `5d8cc505a4`, implementation `b47f99e9fc`. Plan in `docs/fledge/core.md`, manifest `docs/features/fledge-engine.json`. Last shared progress reading 31.3% switched and 58.4% written.

## Scope

`engine/fledge/pack_reader.fdg` takes the open-content path of `engine/pack/Pack.cpp`. It opens bounded file and memory sources, uses pack_file for header, directory and entry layout, and chunk_store for mount metadata. A source must return the entire requested range. Metadata is checked before decoding and indexing. Chunk replacement validates the candidate before changing the attached source. The existing download manager remains responsible for transfer verification.

PackSet lookup normalizes a path and searches newest first. An unavailable chunk in a newer pack shadows the old entry. A failed read reports a Fledge error to the caller. The reader supports per-entry verification and a mount-wide override. Its direct source API caps each individual buffer at 2,147,483,000 bytes, matching the native zstd adapter. Hosts must serialize attachment changes with reads of a shared mount. No new lock or worker API was introduced.

`engine/fledge/game/actor_content.fdg` now delegates opening and reading to this owner. As in `engine/platform/ContentReader.cpp`, actor lookup uses the exact safe name, always verifies its data and never falls through to loose data after finding an entry. It retains its 32 MiB raw limit, 33 MiB range ceiling, existing refusal of protected packs, and live lookup of adjacent files and completed cache downloads. The live path checks chunk identity each time so replacement after opening is detected.

## Checks

From the repository root with the macOS arm64 libraries in BUILD_DIR, run

```sh
clang++ -O1 -g0 -std=c++20 -ffp-contract=off -fno-fast-math -Wl,-dead_strip -I. \
  tests/fledge/compare/old_sums/pack_reader.cpp engine/pack/PackWriter.cpp engine/pack/Pack.cpp \
  -L"$BUILD_DIR" -lnemi_pack -lnemi_fledge -lnemi_engine -lnemi_apple \
  -framework Foundation -o "$BUILD_DIR/pack_reader"
"$BUILD_DIR/pack_reader"
python3 tools/fledge/module_tests.py pack_reader
```

Both commands passed. The native adapters already use shared layout and codec routines. `tests/fledge/modules/pack_reader_test.fdg` checks the same six native observations, including diagnostics.

```text
0 1 old
2 map/a: not downloaded yet (pack chunk)
content.001.rpkc: belongs to another build (content hash differs)
1 new base 500
New map/a: corrupt data (hash mismatch)
corrupt TOC (hash mismatch)
```

The first test draft used a statement block in an expression lambda. Moving the range recorder to a named function fixed FDG0002. Pinned Fledge `7e23e18aa9` passed focused checks in each of fixed and float, pack reader 3/3, actor content 5/5, pack writer 3/3 and chunk store 4/4. These include real file replacement, rejected short sources, directory limits, the actor CLI restore and cache remount. No full module run in this stage.

## Next

Consider adopting PackSet in remaining open pack consumers. Native callers and protected handling still depend on Pack.cpp. No Ready entry for the whole file. Writer code, exports and protection were unchanged.
