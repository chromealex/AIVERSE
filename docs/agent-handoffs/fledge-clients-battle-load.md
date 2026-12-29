# Hosted battle load loop

2026-12-29 on `claude/project-thread-85kgdi`. Started from `c75e5bfb62` and tested on `f3bd40ffdd` with the in-flight `battle_options.Config` and Fledge `daf7494932`. Before landing, `python3 tools/fledge/progress.py` reports **31.2% moved, 55.4% written**.

## Scope

`engine/fledge/game/battle_load.fdg` runs the server, clients and UnitBattle on the same simulated clock as `apps/battle/BattleLoad.cpp`. It reuses `match_host`, `game/match_client`, `net_sim`, `net_udp`, `net_tickets`, `net_pace` and `battle_report`. No sockets, new transport or C++ adapter. The caller supplies random bytes for tickets independently of the link and command seeds. The tests supply a repeatable stream for simulated traffic only.

A host supplies a factory per player. Each factory keeps the bot's input state across reattachment, while each new match gets a separate run and its own script instance. Commands enter the existing match queue. Peer rollback calls the position hook before and after replay. The view tracks offsets outside the snapshot. GPU-TWIN and SIMD exempt for serial events and command submission. Shared systems own simulation work.

Compared the source of `runBattleLoad` and `BattleLoadResult::summary` for the allocation, seeds, clock, deadlines, suspend, rebind, confirmed-state corruption, the 20 final server updates, per-player traffic denominator and ordering of summary metrics. Allocation failures are returned in `Result.errors` and leave other matches running. The runner rejects invalid clocks, unsupported float lockstep and counts outside the map or virtual address representation. The first compilation caught optional unwraps that needed explicit handling.

## Verification

Direct `fledge test battle_load_test.fdg` in `engine/fledge` with a temporary link to `tests/fledge/modules/battle_load_test.fdg` passed **243/243** on macOS arm64, including five new cases. Removed the link. No native build or live network run. The comparison uses the expectations from `tests/net_mobile/battle_tests.cpp`. The two-drone map and rules patch come from the hosted RTS test. Its external arena template is replaced by a small inline drone definition.

- Two 40-second allocations with the bad link both finished with byte-identical frozen results per match and zero dropped commands, broken sessions or desyncs. Recorded 8 rollbacks, 43 replayed ticks, 8 corrections and maximum raw and drawn jumps of 1.90 and 0.38.
- A six-second suspension and an address change on 4G gave three handshakes, one reconnect, one migration and agreement.
- Deliberate corruption on Wi-Fi gave one server desync. The first fixture used 220 HP, where a one-point change still gave the same final result. At 217 HP, 18 hits for 12 kill only the damaged drone, so the final reports also disagree.
- The other cases check invalid clock and dimension errors and two independent failed allocations.

## Next

Land the shared options first. Integrate the separately tested HeroDuel host, then cover the CLI selection and output. The native `nemi_battle` callers are still pending. This stage leaves `BattleLoad.cpp` out of the ready list.
