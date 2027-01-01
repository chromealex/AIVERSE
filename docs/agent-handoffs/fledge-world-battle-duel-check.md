# HeroDuel bot type check in the battle host

Implementation 5086c0d7bd.

Base ee9f86caab. Migration before landing stood at 31.3% switched and 56.0% written.

Fledge 1.0.0 (daf7494932) checked game/battle_duel.fdg in isolation. Checking game/battle_duel_host.fdg, game/battle_cli.fdg or the staged battle main failed with FDG0006 at game/battle_duel.fdg:220. The inferred local receiving hero_duel.think was treated as nothing in both bit tests even though think declares an int return. A filtered interpreter test with the host imports reproduced the same error on the original code. This rules out staging and the check command as unique causes. The compiler internals were not changed or diagnosed further.

apps/battle/BattleLoad.cpp calls duel::think<Real>. engine/fledge/HeroDuel.cpp tests bits 1 and 2 as dashed and steered. The Fledge host now supplies the matching num.Num generic argument explicitly. A temporary copy declaring the return local as int also passed staging. No command packing or simulation arithmetic changed.

The staged battle main passed check using tools/fledge/build_battle.py stage_sources and stage_host with the engine manifest and lock. Direct check passed for battle_duel_host and battle_cli. The new battle_duel_host_test case uses seed 2 to exercise both flags together through a virtual seat, checks the ability before steering and rejects duplicate input on a second call at the same time. No real transport, native compilation or full hosted load run was used.

The filtered host regression passed 1/1 in fixed mode and 1/1 with --feature float.
