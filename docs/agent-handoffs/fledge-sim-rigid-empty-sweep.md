# Rigid scenes without swept meshes

Implementation c4a7f23874 from 36b6c9f367. Shared counters 31.3% switched,
58.4% written. This stage optimizes previously ported physics.

## Which host

The ordinary apps/headless/main.cpp leaves singleAuthorityPhysics false.
This remains the right default for standalone and AUTO. The explicit
planet-demo/native/project_physics.fdg installer supplies a real scene to
game/process_forest_physics.fdg. After terrain and body publication that
system applies gravity and calls advance, which invokes rigid_step.step.
Terrain, tree colliders and moving capsules do not request pairwise mesh
sweeps. The host still needs single-authority permission.

## Native comparison

In engine/physics/Scene.cpp the step checks for MeshSweepState before
collecting guards, applying deferred edits and preparing impact reports.
A scene with no such component takes one ordinary step with its configured
substep count and empty traces. The pinned box3d/worlds.world_step calls
world_step_with_curve_trace with these arguments. The Fledge scene can
test its dense sweep pool once instead of walking every slot three times.
It retains the existing traced path for even one sweep component, including
disabled bodies. The decision is recomputed every tick. Both paths increment
the tick, deliver sensor ends and other events, clear old impacts and keep
movement reports in handle order.

tests/fledge/modules/rigid_step_test.fdg and rigid_trial_test.fdg passed
92/92 in each of JIT, float JIT and Release with compiler 7e23e18aa9.
The new tests exercise replacing a swept mesh with a plain mesh in a
recycled slot, single delivery of a sensor end on destruction, and the
native capsule motion and notification count.

## Isolated ARM64 Release measurements

Compared the existing native Release physics and Box3D libraries against
the base and current rigid_step in one Fledge Release program. Temporary
drivers place static boxes at (3*(i%32), 0, 3*(i/32)), and one dynamic
capsule at (1, 4, 0), with zero gravity. It either sleeps or moves at
initial z speed 1 with sleeping disabled. Other settings are defaults.
At 20 Hz and four substeps, warm 32 steps and then time 2400 steps,
including counting moved bodies. After one warm run the native and Fledge
executables alternated order for 21 runs. Medians in milliseconds follow.

| Boxes | Capsule | Native | Previous | Current |
| ---: | --- | ---: | ---: | ---: |
| 0 | sleeping | 0.279 | 0.507 | 0.309 |
| 0 | moving | 1.793 | 2.407 | 2.200 |
| 32 | sleeping | 1.162 | 0.964 | 0.309 |
| 32 | moving | 2.665 | 2.920 | 2.193 |
| 1024 | sleeping | 27.292 | 14.322 | 0.307 |
| 1024 | moving | 28.686 | 16.377 | 2.194 |

All cases returned the same motion report count and final z bits as
native, respectively 0 and 0, or 2400 and 1100980959. The one-body
moving case still trails native by 0.407 ms over 2400 ticks. This measures
scene overhead with static geometry. Dense contact solving, worker support
and old C++ world-save compatibility remain open.

## Integration checks

Regenerated the native inputs with the existing scalar comparison
executables from the rigid integration lab. The physics sources, third-party
library and by_script drivers have no changes since the integration check.
Seed 7, 150 cases each in scenes, forces and files. cases.py reported zero
differences for all 450 against newly built Release Fledge drivers.

Staged project_physics.fdg as project_native.fdg for the explicit host.
All four planet rigid checks in tests/fledge/compare/by_script/rigid/planet_forest_test.fdg
passed, including authority, the falling tree, terrain collision and rollback.
Next measure contact-heavy scenes in the pinned package. No compiler,
CMake, generated code or host admission changes. Integration remains with
the parent branch.
