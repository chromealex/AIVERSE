# Adjacent actor chunks in the project reader

Base `8e0c2ebc19`, implementation `d6fefd12c2`. Plan in `docs/fledge/core.md`, manifest `docs/features/fledge-engine.json`. Last shared progress reading 31.3% switched and 58.4% written.

## What changed

`apps/headless/ActorRunner.h` creates one project reader and shares it with the continuation check. `apps/actor/server.cpp` uses the same factory for the authority. The Fledge consumers are `game/headless_actor.fdg` and `apps/actor/fledge/server.fdg`. The original project metadata, map and rules remain loose inputs.

`engine/platform/ContentReader.cpp` attempts to attach each local split source when the reader opens. The prior Fledge adapter looked for a source on every read. A missing or mismatched chunk repaired after opening could therefore enter a running match. `engine/fledge/game/actor_content.fdg` now calls pack_reader.attach once per available adjacent source and retains the reason for a failed attachment until a new reader is created. As before, failed reads of known entries never use loose copies. The explicit cache manager path still observes completed transfers.

The new limited reader matches the caller-supplied maxFileBytes check on packed and loose payloads. The default stays 32 MiB. Directory bounds remain independent. Sources still check headers and entry hashes on read. Fledge disk sources perform bounded reads by path. They do not pin a file descriptor across a rename like the C++ FileSource. A changed source can therefore fail verification even after successful attachment. Existing corruption checks remain active.

## Native comparison

The available arm64 library predates the new compression queue. The initial fixture link against the latest PackWriter.cpp failed on the two new writer exports. Used the preceding writer only to make fixture bytes, with the current Pack.cpp and ContentReader.cpp under test. Run with a fresh output directory under BUILD_DIR.

```sh
git show 5d8cc505a4:engine/pack/PackWriter.cpp > "$BUILD_DIR/Writer5d8.cpp"
clang++ -O1 -g0 -std=c++20 -ffp-contract=off -fno-fast-math -Wl,-dead_strip -I. -Iengine/pack \
  tests/fledge/compare/old_sums/actor_pack_mount.cpp "$BUILD_DIR/Writer5d8.cpp" \
  engine/pack/Pack.cpp engine/platform/ContentReader.cpp -L"$BUILD_DIR" \
  -lnemi_pack -lnemi_fledge -lnemi_engine -lnemi_apple -framework Foundation \
  -o "$BUILD_DIR/actor_pack_mount"
"$BUILD_DIR/actor_pack_mount" "$BUILD_DIR/adjacent-$$"
python3 tools/fledge/module_tests.py actor_pack_mount
```

Native output was `0 0 1 packed` and `0 1`. Both previously unavailable readers still failed. A fresh reader saw the six-byte packed file and limit five refused it while six accepted. The focused module command passed. Pinned Fledge 7e23e18aa9 passed 2/2 actor pack mount, 5/5 actor content and 3/3 pack reader in each of fixed and float, including streamed CLI restore, late cache availability and data mutation. No full module pass or packaged executable build in this stage.

Next investigate a retained range-file API when the standard library offers one. No protected build, writer or generated changes.
