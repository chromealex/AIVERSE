# Planetary climate routing

Implementation 76736ae030.

Base 4555732467. Progress 31.3% switched, 55.9% written.
Compared EvolvePlanetRootClimate.h, EvolvePlanetEcologySampling.h,
EvolveSurfaceRegions.h and WorldProcessesPlanetForestPipeline.h.
game/process_climate.fdg uses the existing ground chart, nearest-source
and water kernels. It freezes explicit per-body mappings for one step,
checks weather identity and applies plant limits in native order.

process_climate_test passed 1/1 fixed and 1/1 float in the interpreter.
PHYSIS wetness limited water to 250, the EVOLVE area limited nutrients
to 500, and the moon retained 900 and 800. Checked stale ticks, duplicate
cells, mismatched bodies and the comparison budget. The first run rejected
a valid cell by requiring matter and hazards. Corrected the read to the
three components in Physis.h. Native execution pending. Next connect
the ordered ecology, deadwood and nutrient systems.
