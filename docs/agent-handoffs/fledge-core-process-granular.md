# GRANULAR flat maps

Implementation 8a5b2fff00.

Base 5308f98dae. Progress 31.3% switched and 55.7% written.

Compared GranularEcs.h, WorldProcessesExtendedAuthoring.h, ExtendedLinks
and Processes.cpp. game/process_granular.fdg stages all fields before
publishing rows. ECS owns the grids and sources. Reuses granular.ready
and settle. Surface fields require the separate local gravity resolver.

process_granular_test.fdg passed 2+1 fixed and 2+1 float in memory.
One-row motion, obstacle diversion, conservation with a source, snapshot
rollback, loaded match, overflow atomicity, excavation, same tick, malformed
dimensions and blocked mass checked. Native CTest and Surface pending.
