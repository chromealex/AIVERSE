# Stage 3r — native InputFlow Select

Implementation 1765d73e1362f138072df259d2826e25b4dab519; branch feature/studio-preview-sessions.

Added InputFlow Select release and PointerMotion actions, cumulative 4 CSS px drag slop and per-owner gesture cancellation. Pick candidate is attached to a physical sample and honored only for the native Select release on an unchanged camera, using existing session/ticket/generation and renderer checks. Dedicated installed packages must have their existing picking grant; no new authority. Programmatic direct pick remains available. Typed result now includes optional pick/pickDenied. Regression source extended for click, drag, modifier, focus cancellation and independent owners.

Consumers still require migration at this stage. Native compile/tests/GPU NOT RUN; git fetch in execution container failed DNS, remote connector available. Next migrate React/Hospital capture, verify grants, queue overflow cancellation and exact frame selection. No authored changes or main merge.
