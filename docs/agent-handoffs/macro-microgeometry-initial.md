# MACRO — initial handoff

Owner: render (new presentation capability, no second simulation owner).
Branch: `feature/macro-microgeometry-20261130`; base `aa9a389d2ba9c6621df6f8abe200630080fcb143`.
Roadmap: render/macro-microgeometry, in-progress.
Manifest: docs/features/macro-microgeometry.json.
Stage plan: stable material grain keys on a canonical surface lattice, local patch coordinates,
bounded procedural quadtree and per-view representation selection. The host supplies immutable
surface frames, material profiles and revisions; no individual grain ECS entity, no authoritative
physics or soil copies. GRANULAR owns cellular loose-solid simulation, TerraWeave owns terrain
soil, PHYSIS owns environmental fields, NEREID owns water, SpectraFX owns airborne VFX.
Renderer3D owns submission and shading; reuse RHI, existing materials, LENS view contracts
and STRATA where applicable. Independent camera planning and base surface fallback required.
Stage 1 acceptance: deterministic partition/rebase-stable samples, conservative frustum
rejection, bounded quadtree traversal and grain budget, mutually exclusive region coverage,
invalid-input transactionality, portable CPU reference tests. No GPU or rendering claim.
Later stages: GPU procedural generation and culling, RHI draws/depth/materials/lighting,
temporal transitions, surface/planet adapters, ECS-derived changes, Studio/Inspector/MCP,
skill, assets, examples, real device captures and merged-tree gates.
Risks: existing GRANULAR skill documents partial experimental implementation; verify actual
owner APIs before binding. Legacy genre implementation registry is absent at base; global
WIP count could not be established. User explicitly requested this planned feature; no main merge.
Tests: NOT RUN.
