# PHYSIS fire detail • 2026-12-04

codex/physis-fire-detail-dec04 at c934f840703eaa22dff8bf58b1af65e9105e52a1.
Changed engine/world/PhysisNaturePresentation.h, PhysisNatureCues.h and
PhysisTornadoCues.h, docs/agents/feature-policy.json, docs/devlog/systems.json,
docs/physis.md, docs/features/physis-fire-detail.json and
docs/agent-handoffs/physis-fire-detail-initial.md. Automatic spacing now
starts at cell/3 to cell/6 before existing budgets. Scale changes restart
only the affected site, using the old particle fade. Cooling coals are
medium+; no extra light slots. Stable world-space samples and fixed-tick
simulation, saves and project effect override priority are preserved.
Dense fields still coarsen. No post-change tests run per user sequencing.
Next isolate flipbook frames during filtering. Later cover small cells,
budget coarsening, effect parsing, override assets and real near/far frames.

Next stage on 926a49ffaf737a5d73d6cc10b20f4fa3bf6b3729: isolate filtered atlas cells at emitter creation, leaving single sprites untouched.

## 2026-12-04 • Filtered flipbook cells

Commit d9aaa3dc38ca3d8a24c26ba53533ce206dbc7c21 in codex/physis-fire-detail-dec04.
Files engine/fx/{FxInternal.h,FxRender.cpp,ParticleSystem.cpp}, docs/spectrafx.md,
docs/devlog/systems.json, docs/features/physis-fire-detail.json and this log.
Compute signed half-texel bounds once at build for subdivided axes with known
dimensions, clamp at the cell centre, select fixed/random one-column rows.
Separate sprites, absent metadata, simulation and material keys are unchanged.
No new tests run under the user's sequencing. Later cover nested, mirrored
and one-texel cells and real close views. Pre-filtered mip bleed still needs
asset padding. Next implement remaining parity work before running tests.
