# IMPRINT and CROWD movement

Implementation c2cdc8e69f.

Started at fb1580ecba. Current migration figures are 31.3% switched and 55.7% written.

## Scope

Compared engine/world/ImprintEcs.h and ProcessTrails.h, the bindings in engine/world/fledge/Processes.cpp and ProcessTrails.cpp and the nemilib/world headers ImprintTrails.h, ImprintCrowdBridge.h, WorldProcessesExtendedAuthoring.h, WorldProcessesExtendedLinks.h and WorldProcessesSuite.h.

engine/fledge/game/process_imprint.fdg registers imprint.cell, imprint.link, imprint.deposit and imprint.tracker with their v1 native field order and widths, including on an empty enabled suite. The map pass resolves generation-stamped links before installation. The regular planar sequence after CROWD movement is imprint.crowd_sampling, imprint.motion_trails and imprint.diffusion. Without CROWD the first system is absent. A host may use bind and sample to provide its own centimetre coordinates before the motion barrier.

The CROWD adapter validates the whole group of participating trackers before sampling any of them. A pending sample can be replaced during its tick. The existing trails kernel stamps only after a valid first position and the configured displacement. imprint.advance runs on staged cell values so a refused deposit leaves the previous tick intact.

## Checks

fledge check passed. The five tests in tests/fledge/modules/process_imprint_test.fdg passed in both fixed and float with fledge test --filter "IMPRINT". Temporary package-root links were removed.

The match fixture moves two actual CROWD agents 20 cm per tick. The 25 cm threshold leaves the first sample at 20 cm until both reach 60 cm. Both stamp the same cell before fade, diffusion and a separate authored deposit. The test verifies all three channels, one stamp per tick, COW rollback, save/load and matching continuation checksums. Other fixtures cover invalid and stale generations, replacement of manual samples, the enabled empty suite, malformed tracker data and the byte widths of all four schemas. The source checks include the sampling cases of tests/fledge/trails.cpp. The original planet-demo map provides a separate cell and deposit fixture.

Only the planar motion producer is connected here. A planet with a live surface needs its own imprint.surface_history schema and imprint.surface_trails system per WorldProcessesNativeModule.h. The map fixture exercises the authored components only. No C++ build or full planetary run was made. Next compare the combined planar module with its native host and integrate the separate surface producer.
