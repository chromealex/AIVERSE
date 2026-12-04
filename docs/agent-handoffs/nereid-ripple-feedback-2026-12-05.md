# NEREID measured ripple scheduler feedback — 2026-12-05

Base ee17651f9c00186a79ca26959e9866b700936d9e; branch codex/nereid-ripple-feedback-dec04.

Implemented opt-in measured feedback with bounded 32-workload history, comparable counts/budgets, EWMA, three observations per route, 20% hysteresis, eight-view dwell, periodic exploration and 240-view expiry. CPU probes measure actual deferred packet materialization; GPU samples use CPU encode time plus asynchronous valid scoped GPU upload/compute duration. This conservative sum can overcount overlap and excludes final fragment/range-batching costs, so is not frame latency or FPS. No GPU timer result means no CPU exploration and existing heuristic remains. Native GLES scoped queries added to existing EXT_disjoint_timer_query path with separate collection and no overlap with full-frame queries. Invalid/disjoint/late samples discarded, eight pending tags bounded; shutdown cancels owned tickets. Hard scheduler gates and force mode remain authoritative. Opt-in flags: AIVERSE_NEREID_RIPPLE_ATLAS=1, AIVERSE_NEREID_RIPPLE_GPU_SELECTION=adaptive, AIVERSE_NEREID_RIPPLE_FEEDBACK=1, AIVERSE_GLES_GPU_TIMING=1. Auto approval list unchanged.

Added pure feedback CTest; native scope and renderer integration acceptance pending. Actual verification: source inspection and connector write only; no native build or timing claim. No main merge.

Changed paths: engine/gfx/gl/GfxGL.cpp, engine/render/{NereidRippleFeedback.h,NereidRippleScheduler.h,NereidRippleAtlas.h,Renderer3D.h,Renderer3D.cpp}, apps/renderbench/Bench.h, tests/render/nereid_ripple_feedback.cpp, CMakeLists.txt, CI/runner, ocean-lod documentation and this handoff.
