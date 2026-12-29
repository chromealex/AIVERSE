# Lab: Fledge modules that nothing calls yet, against the C++ they replace

Each folder has one program and one file of exports. The program makes random matches with the old C++, hands the same input to Fledge as bytes, and compares
answers, events and all bytes of the saves after every tick. The three `*_gpu`, `*_draw` folders write down every call to the graphics device instead.

```
FLEDGE=<compiler of engine/fledge/generated/VERSION> BUILD=<CMake build with libnemi_engine, libnemi_game, libnemi_fledge> \
	tests/fledge/lab/run.sh NAME x|f [SEED...]        # x: fixed point, f: floating point; N=400 for more matches a seed
```

It ends with 0 and `wrong 0` (or `equal`) if there is no difference. `MODULES=<folder>` puts changed modules over those of `engine/fledge`, so that a new
part can be tried before it is copied there. `ENGINE=<tree>` is for libraries that were built from another tree.

| Folder | Fledge | C++ |
| --- | --- | --- |
| `states` | combat_states, goal_states, locomotion_states, rail_states, story_states, shadow_rider | Melee, CombatActions, Match, MatchObjectives, Locomotion, Railways, Narrative, UmbraSupport |
| `rules` | transmute, transmute_document, actor_statuses, broken_buildings, foreign_affairs | EcsTransmuteHost, TransmuteDocument, StatusEffects, StructureDestruction, AiTreatyPolicy |
| `fights` | impact_queue, carried, bag_rules, flying_shots, homing_shots, hitscan, motion_world, shooting_range, hit_points | EcsReactiveTargets, EcsKinematicProjectileSystems, EcsLocomotionSystems, EcsImpactQueueSystems, EcsInventorySystems |
| `nature` | nature_world, nature_air, nature_index, nature_map, nature_parts, nature_tornadoes, nature_touch, climate_files | PhysisIntegration, PhysisTornadoAssets, PhysisPresentation, PhysisAutoInstall, PhysisProjectConfig, PhysisDiagnostics |
| `nature_seen` | the same and nature_frame, nature_eye, nature_falls, nature_runtime, nature_cues, nature_view | PhysisNatureRuntime, PhysisNatureGrass, PhysisTerraWeaveFallBridge |
| `snow` | snow_prints, nature_prints, game/planet_snow_world | PhysisPlanetSnowContacts, PhysisPlanarSnowContacts, PhysisSnowContactFootprint, PhysisStreaming |
| `shatter` | shatter_world, fracture | Destruction on the world |
| `liquid_gpu`, `liquid_draw` | liquid_gpu, liquid_steps, liquid_draw | GpuLiqua*, LiquaRender |
| `mechanic_gpu` | mechanic_gpu | GpuPolaris, GpuResonance, GpuUmbra |

On 2026-12-29 all ten ran in both modes with seed 1, the engine built from 029a79350c, without a difference. `float_units.txt` names more C++ of the engine to build
anew for floating point, `prepare.py` changes the copies of modules before they are compiled (snow: without it the whole game comes along).

A folder goes away with the C++ it compares.

How to write the next one: copy `states`. The C++ side is everything in `program.cpp`: random operations, input written with the same `Bytes` helper, one call of
`lab_nemi_fdg_lab_<name>` (and `_float`), then the comparison. `exports.fdg` reads that input, runs the same operations in Fledge and gives back all bytes. Draw
random numbers in statements of their own, never inside the arguments of a call: clang and gcc evaluate those in another order.
