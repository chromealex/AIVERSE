# Medical SDK · stage 9 · institutions and research

Branch feature/medical_sdk. Integration base fd0a521e6, including origin/main 41cf5f3b6. Owner review follows the stage 8 handoff in medical-patient.md. No tests until all four parts have been developed.

- HOSPITAL uses BuildingStructureGraph for rooms and vertical connections, nav::Mesh for horizontal traversal and explicit mobility envelopes. Compare a closed door with a usable bypass and a disconnected destination.
- FLOW runs deterministic ECS arrivals, priority queues, shift availability, transport and evacuation. Check conservation and exclusive resource tickets through Reservations. Reuse CROWD for occupancy.
- SIMULATION LAB compares ten authored layouts with one recorded arrival stream per seed, heat maps, statistics and export. Include the 1000-agent profiling target.
- SYNTHETIC consumes one completed tick, with varied cameras, people, light and occluders. Cross-check joint projections, gaze, tracks, visibility, RGB, depth, normals, masks, IDs and PNG/EXR/JSON/COCO products.

Expose through the optional module, Modeling workspace and project-bound preview operation. Keep project documents local and examples synthetic. Capture native and web evidence before acceptance.
