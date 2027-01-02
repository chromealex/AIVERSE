# Grid objects in shared actor snapshots

Implementation 8693abea51.

Source comparison at `fdf0e00aaa`. Last migration reading 31.3% moved and 57.5% written.

The new section of `engine/fledge/game/actor_wire.fdg` follows `broadcast`, `snapshotRecords`, `recordsSnapshot` and `validGrid` in `engine/net/authority/Session.cpp`. Characters and their associated records take priority. After reserving 1024 bytes for the envelope and charging five bytes per key in addition to the payload, the remaining budget admits one grid object per 160 bytes up to 512. The existing `shared_match.grid_objects` owns sight, fog, range and nearest selection. Each key is `0x70000000 | entity.index`. A solid uses the existing saved grid body codec. The reader verifies the exact key, order, count, flags, coordinates, facing, radius, bounds and record length.

`engine/fledge/game/headless_actor.fdg` restores the single-reader shared setup entry used by `shared_damage_test.fdg` by delegating to the split reader. The ordinary mixed arena is created with `headless_actor.mixed`. This stage covers snapshot records only. Commander channels, classic snapshots, client prediction and collider updates, persistence and failover remain separate. Keep the native session.

## Comparison

A temporary native probe linked with the flags and dependencies of `nemi_shared_match_test` on the build volume. It used the arena in `tests/shared_match_test.cpp`, enabled fog and created an authority with seed 7. As in `screenObjects`, it placed a porter and two keeps. At tick 3 it sampled both players using `gridObjects`, radius 200 and cap 512, and passed the lists to `snapshotRecords`. After setting the porter's HP to zero it advanced 40 more ticks and sampled both players again.

| Tick | Slot 1 indices | Slot 2 indices |
| --- | --- | --- |
| 3 | 4, 5, 6 | 4, 5, 6 |
| 43 | 5 | 5, 6 |

The nine 121-byte solid values have FNV-1a 64 sums 6407690436346696612, 12589517822442249219 and 5787229746990656583 by index. The projectile fixture with entity (121, 7), owner 2 and signed weapon -1 produced 63 bytes and 7201066876503496274. Fixed tests check those lengths and hashes. Float checks structure and visibility. Additional cases exercise malformed input, a narrow budget and loopback with 900 porters as in `overTheNetwork`.

The first test compilation rejected mutation of a temporary Unit. The fixture now puts the changed value back into its ECS pool. The shared damage regression passed 6/6 in fixed mode.

`fledge test --filter "actor grid records" actor_wire_grid_test.fdg` passed 3/3 in both fixed and `--feature float` modes. `fledge test --filter "strategy session" strategy_session_test.fdg` passed 3/3 in fixed mode.
