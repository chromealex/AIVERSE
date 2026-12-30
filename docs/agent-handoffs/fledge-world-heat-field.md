# Single heat fields in standalone matches

Implementation 230d743235. The last project reading before this change was 31.3% switched and 57.8% written.

## Scope and comparison

The headless host in game/matter_setup.fdg owns heat through heat_world.Heat and its ECS volumes. HeatField.h and HeatField.cpp still expose operations on a single volume to C++ callers. The Fledge host now offers those operations on the very same heat_world.Matter used by the match.

* heat_world.defaults, matter and io_matter cover configuration, validation, construction and archive restoration. Loading reconstructs rates and still air and rejects invalid cell IDs. Persistent volumes call the same io_matter.
* cell_of returns the stored cell value. Subtract one for the C++ zero-based material index of known materials. Water uses the ice entry and air clears a cell. named_box rejects unknown names before clipping. set_cell accepts only valid indices and delegates to box so edits retain rate changes and version accounting.
* heat.inside and index handle coordinates. heat_world.at, solid, kelvin, temperatures, energy and heat.melted expose occupancy, air, bulk readings, the signed 64-bit total and the phase fraction. The existing heat.materials, heat.checksum, heat.outside and field arrays carry the other observations. matter_skins already depended on heat and now reads that same fraction without changing simulation state.
* calm, set_ambient and heat.blow drive the air. advance runs conduct with the existing reusable work arrays, then settle updates the counters. take_energies copies exactly one full array into the field. This covers the transfer side of a GPU step. GpuHeat.h and GPU device execution stay outside Ready.

## Checks

Used the pinned compiler with fledge fetch --locked and fledge test in isolated build directories. The three tests in tests/fledge/modules/heat_field_test.fdg and the heat fixture in match_setup_test.fdg passed 4/4 in fixed and 4/4 with --feature float. Each mode reproduced all six 60-tick digests from tests/fledge/heat.cpp, which recorded the previous native solver. The checks include clipped fills, the latent interval, retained array identity, a large energy sum, a malformed archive, warm air reset, changed pass count, split-step recovery and 32-bit wrap. The initial test expected unsupported blocks to fall on the last odd tick. The original solver checks them on even ticks, so the test now verifies both sides of wrap. No expected digest changed.

The default heat_world.fdg suite passed 24/24. The extended single-cell skin test passed against both the previous matter_skins source and the shared function. A quarter-melted ice cell produces packed colour 0xffe8bb7c in both.

This stage used checked-in native results. No native binary or GPU scene was built. The next integration step is to move remaining native callers before removing the two CPU adapters. Both files are listed as Ready in world.md. No sources were removed.
