# Removing the native projectile contact and motion helpers

2026-12-29. Removal `feda9849a1`, base `13d9bf18aa`, compiler `daf7494932`. Before landing, `python3 tools/fledge/progress.py` reports **31.3% moved and 55.4% written**.

## Ownership

`python3 tools/fledge/switch.py file engine/game/ProjectileEvents.h engine/game/ProjectileWalls.h` reported four stale includes. A repository search found no native references to `projectileFinishedEvent`, `projectileWall` or `WallContact` outside the definitions. Removed the headers and their includes in `engine/game/Combat.cpp`, `Effects.cpp` and `ProjectilePrograms.cpp`. Removed the one Q16 allowance for the deleted wall query and pointed three trail-alignment evidence links to the Fledge source.

`engine/fledge/game/combat.fdg`, `effects.fdg` and `projectile_programs.fdg` already call `projectile_events.projectile_finished_event`. Projectile programs use `projectile_walls.projectile_wall` for weapons with wall hits enabled. Both modules are unchanged. GPU-TWIN and SIMD exempt for this deletion and the scalar test fixtures.

## Checks

A temporary macOS arm64 driver called the original inline functions directly, with the original World, Unit and Transform types. The first fixed-point link lacked the division operator. Linking `engine/core/Fixed.cpp` resolved it. Built the probe with `NEMI_NUMERIC_FLOAT` set to 0 and 1. `tests/fledge/modules/projectile_contacts_test.fdg` reproduces both fixtures, folding each whole word with `hashes.mix64` from the FNV64 initial value.

- 4,096 wall queries against nine entities in reverse component order, two boxes, an equal-distance pair, dead and absent components, empty and invalid types, varying radii and signed directions including zero. Fold the entity index and Q16 entry distance or all ones for a miss. Both modes hit 1,576 times. The fixed digest was `9781282849553980995` and float was `10811686879710411415`. The two division modes quantize at different times.
- 4,096 finish events covering all four origins with the program on and off, signed weapon values, two packed identities, owner, source type, endpoint and start coordinates and anchoring. Both modes gave `1779476029531611941`.
- Direct `fledge test projectile_contacts_test.fdg` and the same with `--feature float` passed **148/148 each** including imports. Removed the temporary module link.
- All three consumers passed `clang++ -std=c++20 -I. -fsyntax-only` before and after the edit, and again after removal with `-DNEMI_NUMERIC_FLOAT=1`. No engine build or visual test. `python3 tools/numeric/check_numeric_mode.py` passed with 856 Q16 bridge uses.

Next, inspect the remaining native callers of `ProjectilePrograms.cpp` before deciding on a wider cutover. This change only retires the two unused headers.
