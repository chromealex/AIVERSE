# LIQUA FLIP/APIC · 5.0

## 2026-12-16 · F14 plan

Continue claude/project-thread-tf8bqe at 90f03708d692a3da29955dd45093a4b37f01e75d.
Bounded water in a closed box. Use the existing LiquaSolver particle store, persistence
and host hooks. Transfer to face velocities, project with atmospheric air and sealed
walls, and transfer velocity changes back to particles. Check divergence and GPU parity
for both scalars. No duplicate shallow-water owner. APIC and large scene scaling remain
later work. Tests NOT RUN. See docs/features/liqua-flip-apic.json for paths.
