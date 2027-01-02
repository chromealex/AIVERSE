# Match data and server judgement

Implementation 66ab552e52.

Base 52032ec2ea. Migration before landing stood at 31.3% switched and 56.0% written.

## Scope

Compared apps/server/GameData.cpp with engine/data/JsonCompose.cpp, engine/sim/Replay.cpp, engine/core/Hash.h and tests/net_tests.cpp (net_server_verdict_matches_offline_on_a_tile_map). The new game/server_data.fdg takes a file reader and directory map from the host. It reads game.json and composed rules, prepares the requested map through battle_map.prepare, and embeds script sources through battle_project._embed. The game identifier selects a configured directory. The server uses the requested path even if the manifest lists another map first.

headless_replay.composed_sum shares the replay hash over the original rules and their includes, followed by the raw map. The server hashes the bytes it loaded. The old server reopens the files. A manifest, a tileset or a script file outside this list does not enter the game hash. headless_rules.bind verifies script sources separately and starts fresh handlers for each simulation. Unsupported Lua still needs a compiled binding.

server_data.create starts a game for the caller's simulation role. server_data.arbiter(dirs, read, ms) gives match_host a judge. It refuses missing projects, mismatched data and unsupported modules in native order. Existing match_judge owns replay injection, time slicing, first differing checkpoint, early result and final checksum.

## Verification

The server_data_test fixture uses two halls and a recorded surrender at tick 3 in place of the long bot match. A local match and the judge both report team 2 at tick 4. Two corrupted checkpoints identify tick 2. Changing only whitespace in an included file triggers rejection. The raw data hash 12609719407123235845 was independently calculated in Python using the length-prefixed byte sequence from Hasher.str.

The pinned compiler passed check on game/server_data.fdg. Filtered interpreter tests passed all three server data cases in fixed mode and all three with --feature float. Fixed-mode regressions passed for the Replay.cpp v3 header and ordered Hasher.str fixture and for headless rules verification of a changed import. The third server test checks independent script state and rejects changed source bytes even when the game hash stays unchanged.

No native rebuild, network session or original tiles2d template run was attempted. C++ entry points and build selection remain in place. Next run the full native tile-map scenario against the matching Fledge project with identical inputs.
