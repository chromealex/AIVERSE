# City server startup and file accounts

Code `42b1bb1d31` on `d93f15bf88`, registration `ccb9177738`. Last reported progress was 31.4% switched and 58.6% written. Filtering the progress.py left list to engine/net found the generic headless and server entry points already covered. CityNet.cpp was the largest remaining standalone server file, used by `apps/city/main.cpp`.

## Native comparison

`engine/fledge/game/city_project.fdg` implements `engine/net/city/CityNet.cpp` prepare, contentId, accountId and FileAccounts. Preparation mutates private rules and map documents in the native order. It retains the first player's hero type, selects junctions before premises, sets external ownership of commerce accounts, and checks the 250-player cap before each addition. The existing game_data and data_fields readers, game/num and json_tree.places produce the native five-decimal coordinates. The content hash uses protocol 7, ordered type and resource names and three compact map projections through game/digest.

Account storage preserves insertion order and copies values at the API boundary. It uses a caller clock or wall seconds and publishes by renaming a sibling temporary file. The Fledge API reports file errors and rejects a symlink at the temporary filename. Native streams and rename can silently fail. Failed writes leave the in-memory state changed, so the caller should handle the error before accepting more requests.

## Checks

- `tests/fledge/modules/city_project_test.fdg` staged alongside engine/fledge. The first check rejected raw backtick literals. Switched the fixtures to escaped strings. Pinned JIT passed 30/30 under each of default and `--feature float`, including four new checks.
- `python3 tests/tools/fledge_city_project.py "$BUILD_ROOT/perf-arm-reference"` compiled the original C++ functions from the base revision against existing arm64 deterministic libraries. Repeated with `"$BUILD_ROOT/float-match"` for x86_64 float. The script runs the same inputs through Fledge JIT on the host. Each mode matched 256 projects, all 550 result lines and all 4931 bytes of the persisted account file. Inputs included exponent errors, fractional owners, overflow, exhausted seats, UTF-8 player names, repeated account entry and offline expiry after reopening. No shared libraries were regenerated.

CityNet.cpp still needs the city authority and client loops. Next connect project setup to the authority simulation and implement its seat lifecycle before switching apps/city. No ticket, authentication or live network changes here.
