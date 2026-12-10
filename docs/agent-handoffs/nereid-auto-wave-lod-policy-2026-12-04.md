# NEREID automatic Shader LOD skill policy — 2026-12-04

User requested documenting automatic Shader LOD after the opt-in experiment. Base 6e8bb5f89411770224ef7e4f2ef08b860b926a74, branch codex/nereid-fragment-profile-dec04.

Updated canonical `skills/gameplay/aiverse-nereid-water/SKILL.md` with the mandatory target policy: automatic GPU-tier selection, screen-space frequency/footprint per camera, distance only as a smooth near guard, full detail for resolved water, graceful fallback, diagnostic-only force controls and physical-device acceptance before promotion. The skill explicitly distinguishes the current opt-in GLES experiment from the required automatic default. Updated feature manifest and this handoff. No renderer, ECS, asset or shader source changed in this documentation stage.

Verification: checked unchanged skill frontmatter and existing matching catalog entry; no registration change needed. Full catalog generation/check, engine builds and device QA were not executed here. Automatic selection and force-off semantics remain implementation follow-up; native image/performance acceptance remains pending. No main merge.
