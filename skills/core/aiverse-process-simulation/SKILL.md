---
name: aiverse-process-simulation
description: Run bounded deterministic discrete-event what-if scenarios with finite resources, FIFO queues, multistep jobs and paired seeded comparisons.
---
Use `<aiverselib/process/ProcessSimulation.h>` and link `AIVERSE::lib_process_simulation`. See [API guide](../../../docs/process-simulation.md).
Build an immutable Scenario from an authorized snapshot, then call `run(scenario, seed)` or `compare(baseline, variant, repeats, seed)`. Never use the transient model as a second live ECS authority. The host owns authentication, persistence, calibration and presentation. All time values use one integer unit; no clinical assumptions or I/O exist in this library.
H10 core only: FIFO, one pool per step, fixed capacity, uniform duration jitter, fixed arrival population, clipped horizon. Paired p05/p95 are empirical scenario deltas, not validated predictive intervals. Do not promise operational or medical outcomes.
