# AIVERSE 5.2.0 · interactive time and space exhibits

Worktree branch feature/aiv520_time_lab from 3a6fcad160. Q3 and Q4.
Use the shared demos/mechanics520/Lab.h Canvas and host command callbacks.
The integration owner supplies InputFlow, the runtime and WebGPU renderer.
Verify two actions and repeat play in Fixed and Float. Browser acceptance
and capture belong to the combined build. Verification pending.

Host contract. The demos receive validated primary and secondary commands at
60 Hz with no additional command delay. Set the command access in setup.
Draw consumes the read-only ECS view. GPU-TWIN and SIMD exemptions are limited
to one button command, canvas drawing, and the per-entity presentation timer.
The demos reuse Chronos playback and motion, StructureDestruction, SpatialWorld,
navigation links, portal transfers and the exclusive host admission APIs.
No build targets or input bindings are introduced here.
