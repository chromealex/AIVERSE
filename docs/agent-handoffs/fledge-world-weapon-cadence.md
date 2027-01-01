# Per-attacker weapon clocks and scratch

Implementation b951247526.

Base ac4e339447. Migration before landing stood at 31.3% switched and 56.0% written.

## Native comparison

Compared sysWeaponCadence and sysWeapons in engine/game/GameCore.cpp and Combat.cpp at d5df4972c4^ with game/game_core.fdg and game/combat.fdg. Positive cooldowns default to precise timing in rules_game.fdg. The pre-movement phase still advances all precise clocks, including an idle timed weapon's first windup. An ordinary ready weapon earns zero regardless of attack speed. The targeted phase advances legacy clocks, consumes the earlier precise credit, cancels ineligible windups and clears leftover credit following all returns from _try_fire. A speed sample is local to one attacker and one phase. Data can change between the two systems.

The four windup flags and time slots are reset per attacker using a single pair of arrays per pass. The cooldown reference for the pre-movement pass is reused. The old per-attacker CadenceBoundary allocation is replaced with the same finalization loop after _try_fire.

## Checks

The initial tests passed fixed 3/3. Float lost one tick on reacquisition after a cancelled windup. game/numeric_mode.fdg had a constant false float selector, suppressing the timer tolerance from engine/mechanics/AttackTiming.h at 4763357827^ and the equivalent weapon_clock.fdg rule. It now follows num.FLOAT. game/planets.fdg also uses this selector for radial corrections at cell borders.

tests/fledge/modules/weapon_cadence_test.fdg reproduces the sub-tick recovery and cancellation fixture from tests/tests_gameplay_kits.cpp. It also checks the order of precise and legacy cooldowns on a buffed attacker, scratch isolation between successive attackers and a change of attack speed during a legacy windup. Final filtered interpreter runs passed 4/4 in fixed mode and 4/4 with --feature float. No native test executable was built for this change.

In the integrating agent's 5,000-tick lua_lab seed 2 profile, peak RSS increases attributed to weapons fell from 53,136 to 10,000 KiB and weapon.cadence from 33,456 to 1,280 KiB. These are phase measurements, not a bound on total match memory. Repeat the full seed run and compare its final checksum to tests/checksums/baseline.txt.
