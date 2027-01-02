# Protected content in the actor reader

Implementation 863136ee57.

Baseline 38a59ed0ec. Compare engine/pack/Pack.cpp, PackCrypto.cpp and
engine/platform/ContentReader.cpp. The host can pass pack_access.Access in
actor_content.Files to the existing headless actor world and streaming jobs.
The host owns the key, digest decision and scratch wipe. Readers require encrypted
content, check the header and directory digest before exposing names, use the existing
blake and sealing codecs, validate each entry and never consult loose files on failure.
Public readers still refuse encrypted packs. No key material is added to build inputs.

## Checks

- python3 tools/fledge/module_tests.py pack_access pack_reader actor_content actor_pack_mount actor_pack_root pack_cache pack_writer passed all seven modules.
- Two focused cases passed in both numeric modes including wrong key, rejected digest,
  corrupted data, missing base, unencrypted base, unsafe and missing names.
- python3 tests/tools/fledge_pack_access.py BUILD with 257968fad3 arm64 Release libraries
  passed eight combinations of compression, split packs and hidden directory. The old
  writer generated the files and reference digests using synthetic data. Seven samples
  of 1000 hot 4096-byte reads, median ns C++ / Fledge, were 12442 / 10819 stored
  and 6902 / 6654 compressed. Excludes opening, key activation and disk.
- Linking today's writer against old generated code failed. Compile the reference
  writer from the original CMake checkout. A stale directory helper name failed the
  first integrated check. A generic byte callback then collided with the voxel native
  pointer sink in spawn checking. Typed pack scratch resolved FDG0012.

Keep the protected CMake gate. The production host still needs activation, build
identity policy, native wipe and debugger checks before selecting standalone.
The benchmark verifies compatibility with the native file format and uses a test
policy. It does not certify key lifetime or removal of all plaintext copies.
