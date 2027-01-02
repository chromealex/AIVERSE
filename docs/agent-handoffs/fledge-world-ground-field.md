# Soft ground and deformable bodies for standalone CPU callers

Implementation 4392f41891. The last project reading before this change was 31.3% switched and 58.0% written.

## Scope

Compared engine/world/ground/SoftGround.h, SoftGround.cpp, SoftBody.h and SoftBody.cpp. The four files are in the Ready list in docs/fledge/world.md. Native tools, tests, rendering and device dispatch still call them. Keep those files until the callers move. GPU dispatch and planetary simulation are outside this stage.

* engine/fledge/soft_ground.fdg owns all pressure, rim, relaxation, material, interpolation, limits and checksum logic. It now also supplies tool defaults, bounds, individual heights and compaction, a 64-bit total volume and tile queries. Field state includes the packed volume, tick, version and busy rectangle.
* engine/fledge/soft_body.fdg owns lattice construction, reaction, ground loads, links, mass, dent and checksum. It now reports a point, centre and current extent in metres, and supplies press defaults.
* engine/fledge/ground_world.fdg uses the same constructors and step_body for direct CPU consumers and the ECS. Positive steps update the body's carried weight and 32-bit version. A nonpositive duration leaves them untouched. The direct field default has 5 cm cells, while maps still default to 10 cm. Individual io_field and io_body stop before the ECS origin and field reference respectively. The persistent ECS components keep those extra members in the previous order.

## Evidence

With the pinned compiler and fledge fetch --locked in separate build directories, fledge test ground_world.fdg passed 24/24. The three cases in tests/fledge/modules/ground_field_test.fdg and the heat, soft ground and nature fixture from match_setup_test.fdg passed 4/4 fixed and 4/4 with --feature float.

All fourteen original digests from tests/fledge/soft_ground.cpp matched over 160 ticks for each of the seven materials. Each pair includes the tool and body forces, ground motion and checksums. The first test draft consumed the random draws in source order. The C++ fixture draws inside function arguments, whose order varies by compiler. Its recorded results use height, radius, z, x for the heap call. The test makes that order explicit and keeps the original initializer order for the tool. No reference value changed.

A separate native probe linked the existing x86_64 SoftGround and SoftBody objects of nemi_fledge_soft_ground_tests. It used Archive on the default snow field after an 800 N foot press at (0.525, 0.525) of width 0.1 and length 0.28. It also wrote the default jelly before and after a 1/60 s step with one default press and no field. The pinned tests reproduced these raw archive lengths and FNV-1a digests using offset 1469598103934665603.

| Sample | Bytes | Digest |
| --- | ---: | --- |
| Snow | 131204 | dfb7c3305c98de4b |
| Jelly | 24077 | 4ac084e22523caf2 |
| Jelly after step | 24077 | 697a54b81cc5a329 |

The tests also check malformed data, save continuation, tile boundaries, out-of-range observations, large volumes and counter wrap. No full CMake or graphics build ran. The next step is to switch remaining native callers before removing their adapters.
