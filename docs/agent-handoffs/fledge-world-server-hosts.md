# Server peer and judge host selection

Implementation d2f7a5ba7f.

Base 5d43e79ecc. Shared progress 31.3% switched and 57.6% written.

## Native comparison

apps/server/GameData.cpp constructs GameCore only for module game.
GameCore::makeHostSystems in engine/game/HostSystems.cpp checks the map
for actor spawns and colliders before registered systems. Types plus a
grid size enable the grid beside the actor. The previous network paths
called match_setup.begin without a host in both cases. In the new tests
the arena first failed with “rules: no types defined” and the shared
map omitted its characters.

An isolated Apple Clang x86_64 fixed probe linked the existing
nemi_net_tests libraries, including nemi_net_game. For the two documents
in tests/fledge/modules/server_data_test.fdg it used loadMatchData and
makeSimulation with seed 9, rate 20, delay 2, then submitted the first
player's actor command with sequence 1 and forward 1000 at tick 0.
The character moved on both maps. makeArbiter replayed the same command
to tick 4 with all four checksums per map and no discrepancy.

| Map | Original data hash | Native result checksum |
| --- | --- | --- |
| Actors | 10347756027290225846 | 7508486442573807240 |
| Actors with units | 10352684387347628025 | 7915662013724078002 |

## Implementation

game/server_data and game/match_judge now call headless_project.start
with the same project-relative asset reader used at load. The original
module restriction, embedded script checks, role, clock, command delay
and hash refusal order stay in place. The MatchData and Files records
gain an asset callback. The direct constructors in community_server_test
and match_client_test now supply their fixture readers. Public function
signatures are unchanged.

The deterministic test opens a real match_peer session and routes input
through inject_session. The arbiter reads the command archive independently.
An intentional mismatch in the second agreed checksum must report tick 2
without changing the final sum. Float uses the offline role because it
cannot join lockstep. Its check compares the offline and replay runs.

## Verification

- Pinned interpreter, server data 5/5 fixed and 5/5 float, including
  the existing tile, script binding and refusal cases. All eight fixed
  checksums match native. Both asset callbacks resolved the same
  project-relative name.
- Fixed Server parity 4/4 and community server 2/2. The match client
  arbiter case passed fixed, and the float lockstep refusal passed.
  The first match client check rejected an inline fail expression.
  A typed fixture reader now reports missing assets.
- tests/tools/fledge_server_staging.py passed all eight entry checks
  including the ordinary and community server.
- No live sockets, streamed collision map or combined CTest run here.
  Next exercise a real streamed world with asynchronous admission. The
  judge still treats a stalled step as a failed match.
