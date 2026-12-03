# MACRO Stage 03 — canonical detail ladder

Branch: `feature/macro-microgeometry-20261130`.
API: `ede853583e6f8dd13e4bdf123ec9fa0f6905854a`.
Architecture: `ddb6773d3d0619e7333141b4524786b0325f487e`.
Test source: `999563a4034421f2969820fc7b6671c2128d0321`.
Skill: `4aad3a60ccd5a6cb1af84afc301f7d5a2a669dae`.
Manifest: `f5084101b1463b13092a7aefa25ddf1e984bdf69`.

Owner correction: macro numbers increase with detail. From far to near:
lodN -> ... -> lod0 -> macro1 -> macro2 -> macro3; or
strata -> macro1 -> macro2 -> macro3. STRATA continues to select base clusters
independently when MACRO is active. Base is not necessarily lod0.

Changed engine/render/Macro.h: DetailLevel, referenceDetailLevel,
detailLevelName, Region::detailLevel. Initial reference mapping is Aggregate
-> Base, Point -> Macro1, Surfel -> Macro2, Mesh -> Macro3. Representation
remains independent from the public tier naming; no draw implementation.
Changed docs/macro.md, tests/render/macro.cpp, skills/visuals/aiverse-macro/SKILL.md
and feature manifest. The test source contains static assertions of the names and
mapping. No compile, CTest or GPU checks executed in this stage. No main merge.

Next: material/profile persistence, per-primitive surface binding, shared budgets,
actual backend rendering and coverage-safe transitions. Reuse base LOD/STRATA
ownership; expose effective base and macro tier independently in Studio diagnostics.
