# Open pack construction

Base `777965c583`, implementation `d0c9e4c81d`. Plan in `docs/fledge/core.md`, manifest `docs/features/fledge-engine.json`. Last shared progress reading 31.3% switched and 58.4% written.

## Scope

`engine/fledge/pack_writer.fdg` implements the open in-memory outputs of `engine/pack/PackWriter.cpp` (`writeToString`, `writeSplit`, `build`) and their inputs. Memory data and lazy disk files share normalized names. Directory admission combines the caller's rules with .rpakignore through pack_folder. For merging, add_pack takes the source's ordered names, verified reader and external status. The writer also supports reading and replacing inputs.

pack_file owns ordering, aliases, level selection, placement, offsets, headers, tables and reporting. The writer schedules independent compression by unique owner, checks the native 1/32 saving margin for blobs and accepts any strictly smaller compressed table. It finalizes chunk headers before using the shared digest routine. The whole-pack budget applies after final alignment and table compression. The API returns byte arrays, with each output bounded by signed 32-bit array indexing. A zero worker setting delegates width to Fledge's parallel scheduler.

## Native comparison

On macOS arm64 with the project's compiled libraries, run from the repo root, with BUILD_DIR pointing at the build volume.

```sh
clang++ -O1 -g0 -std=c++20 -ffp-contract=off -fno-fast-math -Wl,-dead_strip -I. \
  tests/fledge/compare/old_sums/pack_writer.cpp engine/pack/PackWriter.cpp \
  -L"$BUILD_DIR" -lnemi_pack -lnemi_fledge -lnemi_engine -lnemi_apple \
  -framework Foundation -o "$BUILD_DIR/pack_writer"
"$BUILD_DIR/pack_writer"
python3 tools/fledge/module_tests.py pack_writer
```

The existing build had no separate nemi_pack_writer archive. Linking the live PackWriter.cpp against the listed libraries resolved the initial undefined symbols. It already calls shared Fledge layout and codec routines. The comparison tests orchestration and the complete output bytes.

Both C++ runs (one and three threads) emitted the same six lines. Fledge matched the ordinary pack, split base and data.001.rpkc byte for byte, including an empty entry, embedded NUL, compressed shared owner pinned into the base by its duplicate, case warning, external flag and per-path rules. Six inputs gave 408 raw bytes, 430 total split bytes, one duplicate, four chunk entries and content hash 5669672691252731756. The test reopens the split result through game/actor_content and rebuilds the exact ordinary pack. The first report assertion incorrectly expected a duplicate in the largest files. The corrected test checks its exclusion and the presence of the unique owners.

Pinned Fledge `7e23e18aa9` passed the module command and focused tests in both fixed and float. Per mode, pack writer passed 3/3, actor content 5/5, chunk store 4/4. The additional fixtures exercise concurrent compression of five different blobs, stored output, budget and chunk-size rejection, lazy reads, ignore rules and replacement. No full module run in this stage.

## Next

Wire the open writer to a host with atomic file publication and verify failure paths for split file output. The native writer remains required by existing callers and protected packaging. This stage leaves encryption, key handling, protected pack APIs and build targets unchanged. No Ready entry for the full C++ file.
