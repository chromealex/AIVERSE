# Native module staging and candidate selection

Implementation 43b2905d3f.

Compared with `engine/game/NativeHotReload.cpp`, `NativeHotReload.h` and the staging section of `tests/livepatch/native_hot.cpp` at `554913fad9` on `codex/nemi-dec29-port`. Last reported progress 31.3% moved and 57.4% written.

- `engine/fledge/game/native_hot.fdg` reads the host's `NEMI_LIVEPATCH_MODULES` setting and falls back to `livepatch-modules`. The host supplies the platform, a sink scoped to its folder and a list of entries. A proposal cannot select a path. Only a valid module id, a nonempty payload of at most 8 MiB and an exact lowercase SHA-256 match reach the sink. Staged names use the first 16 hex digits and the platform extension.
- `image_digest` hashes the actual image after checking the library limit of 256 MiB. Web additionally applies the 8 MiB limit and eight-byte WebAssembly signature. Staging and loading have independent checks in C++.
- `offer` preserves directory order and the native extension and prefix filters. It skips nonregular entries and rejects path separators even when a caller supplies a path instead of a basename. The host callback must perform the load, ABI validation and registry admission before returning a hash. The static headless build still rejects unlinked code. No library was loaded and no C++ source is marked Ready.

`tests/fledge/modules/native_hot_test.fdg` uses an empty WebAssembly module, its independently calculated SHA-256 and the existing Agent Bridge proposal parser. Tests cover invalid proposals without writes, a rejected write, platform names, hash and header mismatches, failed candidate admission and exact size boundaries. The first test draft used unsupported block lambdas. Named helpers fixed the parser errors. Staged `fledge check game/native_hot.fdg` passed. On `$BUILD_VOLUME` the final `fledge test --interpret --filter NativeHotReload` passed 4/4 in fixed and 4/4 with `--feature float`.

Next integrate a trusted host store and directory enumerator where dynamic debug modules are supported. ABI checks, platform loading, instance lifetime and activation remain with the native host. No native build or full gate here.
