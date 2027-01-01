# fledge-engine — stage 49: checks and codes of bytes

Owner: engine. Branch `claude/project-thread-85kgdi`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-game-data.md.

`engine/fledge/digests.fdg` has SHA-256 (in pieces too), HMAC, CRC-32, Adler-32, base64, hex and PNG files without compression. The headers
`engine/data/{Sha256,Base64,Checksums,PngWriter}.h`, `engine/meta/Encoding.h` and `engine/pack/Sha256.h` only declare them;
`engine/fledge/Digests.cpp` has the calls. `engine/meta/Encoding.cpp` and `engine/pack/Sha256.cpp` are gone, and so is the CRC in pieces, which only a
test used. The `crypto` of Fledge's standard library is not in use: it brings libsodium and takes no bytes in pieces.

A program or script that computes a digest has to link `nemi_fledge` now, or compile `Digests.cpp` and the generated C, as
`tests/run_ecs_experiment_suite.sh`, `tests/studio_plugins/run_standalone.sh` and `tools/studio/verify_headless.sh` do.

Results (Linux container, x64), 32 MB, milliseconds before and now: SHA-256 145 / 163, CRC-32 345 / 84, Adler-32 229 / 26, PNG 568 / 173,
base64 63 / 81, back 227 / 167. A SHA-256 of 40 bytes: 0.33 and 0.91 µs.

- 200000 random byte strings, cut into random pieces, broken base64 among them, and 10000 pictures: the same as the C++.
- PASSED: `byte_codecs` (known answers and recorded files) on x64 and in WebAssembly, `markup_history`, `markup_native_identity`,
  `markup_object_transaction`, `tests/studio_plugins/run_standalone.sh`.

NOT RUN: `tools/studio/verify_headless.sh`, Studio, the client, MSVC, macOS, iOS, Android, the whole suite.

Next: fonts of a project (`FontSet`), `engine/meta/MsgPack.cpp`, the rest of `engine/markup` and `engine/pack`.
