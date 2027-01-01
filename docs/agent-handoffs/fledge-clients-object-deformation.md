# Object deformation and contact

Implementation 6c091a32ed.

Base `7d9a014b68`. The last measurement before this stage was 31.3% switched and 57.1% written.

## Source comparison

- `engine/game/ObjectDeformation.h` stores a snapshot on a living entity. The previous rule binding retained the caller's mutable shape, including references to individual points. `game/object_deformation.fdg` now validates before replacing, copies each point and clears only a live entity. `game/rule_api.fdg` keeps the additional live unit and transform requirement for scripts.
- The rule binding, map reader and archive now use one validator. `game/deformation_reader.fdg` checks the grid and optional interior metadata including finite coordinates. `game/saved_parts.fdg` still writes two signed 32-bit dimensions, a health flag, point count and eight Real fields per point. A rejected read leaves the previous controls in place.
- Compared `engine/game/DeformationCollision.h` with `game/match_setup.fdg` and `game/deformation_collision.fdg`. The existing paths handle sprite and model defaults, disabled collision, ground sprites, scale, health, tangent orientation, surface frame, broad-phase reach and radius clamping. The swept test samples both intervals around closest approach with 16 samples each and 12 bisections.

## Verification

The pinned interpreter passed 3/3 tests in fixed mode and 3/3 in float mode with filter `object deformation` on `tests/fledge/modules/object_deformation_test.fdg`. The first test uses the plate positions, controls and thresholds from `tests/render/object_deformation.cpp` for model, sprite, disabled and runtime-only cases. It checks directional radius, shot travel, restored checksum, separation before and after clearing, and health-driven swelling. The other tests cover live non-unit entities, rejected replacement, stale entities, bad archives and malformed controls.

Comparison was by source and interpreter. Native renderer, camera and physics binaries were not run. Next verify native consumers and shared match regeneration before removing headers.
