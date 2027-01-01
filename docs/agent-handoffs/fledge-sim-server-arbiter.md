# Network match data and replay verdicts

Implementation d40c2c81d4.

Reviewed `apps/server/GameData.h` and `.cpp` from `40fe11238d` on
`codex/nemi-dec29-port`. The clients of this interface are the server,
netbot and `tests/net_tests.cpp`.

- `game/server_data.load` selects the manifest's module and rules with
  defaults, composes rules, prepares terrain and embeds both script lists.
  The original ordered rules files and raw map supply the game hash. Fledge
  uses the bytes from the same read, so files must remain stable during one
  load for comparison with the native second read.
- `Script.cpp::embedScripts` reports the first missing listed script without
  a prefix. Corrected the existing server assertion accordingly. Battle and
  headless retain their own prefix through a wrapper around the shared code.
- `makeArbiter` owns its directory map, even if a server extension later
  changes the configuration. The Fledge arbiter now takes the same snapshot
  and still reloads files on every job. Missing games, data mismatch and
  unknown modules retain that precedence.
- `game/match_judge` replays with the supplied seed, rate and delay,
  recording enabled and replay role. It compares checkpoints after stepping,
  remembers the first mismatch and stops at the first result. The native job
  contains a vector of commands. Reject truncated archives and count mismatches
  before injecting any command from the Fledge byte stream.

Both new cases failed against the earlier code after correcting a test byte
literal. The filtered interpreter runs passed 2/2 fixed and 2/2 float for
`Server arbiter`. Fixed regressions passed 3/3 `server data`, 4/4
`Server parity`, 2/2 `map binding` and 1/1 `UnitBattle project`. The
tile case verifies the raw data hash, a surrender at tick four and two bad
checkpoints. No native build, network run or full suite in this pass.

Keep the pair outside Ready. The network callers use the supported settings,
but the general C++ simulation factory also accepts singleAuthorityPhysics
and an unset role. The Fledge factory requires a role and supports compiled
rule bindings. Next cover legacy role narrowing and physics admission in the
shared setup owner and exercise the paired server and bot with project rules.
