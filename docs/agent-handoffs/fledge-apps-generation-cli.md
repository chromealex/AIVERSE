# Shared map generation in headless

Base 7797673086, implementation 3530e6247c, compiler 7e23e18aa9. Shared progress 31.3% switched and 58.4% written. Roadmap and manifest registration in docs/fledge/apps.md and docs/features/fledge-apps.json are coordinated by the integrator.

## Ownership

Compared apps/headless/main.cpp lines 317–331 and 345–362 with game/headless_generate.fdg. engine/fledge/generation_cli.fdg now owns both the generate object and the multiline summary. The request keeps the original insertion order, match seed marker, player override or minimum of two, optional params and relative template path. The summary distinguishes a flat size from ordered planetary bodies, then reports paths and warnings. The native host sends only generated metadata, dimensions, entity count and the original compact-map digest from engine/game/gen/MapGen.cpp. No terrain or entity array crosses this ABI. Each host keeps its own path handling, map writer and replay file naming.

The native host replaces 20 C++ lines with 12, saving eight lines after counting error handling and marshalling. The standalone host saves 31 lines. The two exports in engine/fledge/nemi_game_fdg.fdg require a refreshed game library. Generated sources are outside this commit.

## Checks

- Pinned fledge check passed on nemi_game_fdg.fdg and game/headless_generate.fdg. Native clang++ syntax check of apps/headless/main.cpp passed with cached arm64 Release flags and temporary declarations of the two new exports.
- Interpreted fixed and float passed 8/8 each. Filters were generation CLI (generation_cli_test.fdg, 2), generated headless (headless_generate_test.fdg, 3) and headless generation guard (headless_generation_guard_test.fdg, 3). Cases include high digest bits, decimal lexemes, bad parameters, planet sizes, output failure and original C++ compact digest.
- tests/tools/fledge_headless_generation_cli.py passed with the previous fixed arm64 native and standalone runners. Seed 7, field 36x24, map digest 5c60962bee7424b2, one-second checksum a9a0b24d04233d1c. The new comparison checks both map files byte for byte, the printed report, playback, quiet export and rejection of malformed params before any request file is written.

## Integration

The previous binaries establish the reference. This stage did not compile or link a fresh game library. Regenerate both numeric modes, build the runners and repeat each comparison on the same architecture.

```sh
python3 -B tests/tools/fledge_headless_generation_cli.py "$NATIVE" "$STANDALONE"
python3 -B tests/tools/fledge_headless_generation_cli.py "$NATIVE_FLOAT" "$STANDALONE_FLOAT"
```
