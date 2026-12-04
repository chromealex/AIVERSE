# MARKUP Stage 3A — pixel ownership contract

Branch: feature/aiverse-markup. Previous HEAD 604d083b0672e5c625c8e6d88dce13d378903a85.
Code: 785021aad5251f2517c2e58f6649f6d133fa6918, f0ffc265ed1b7c7bbea1c7c1477bd3701878dcbe (region decoder); 24bd817573707fe41fce05092cd428797604f713, 9ef97b8afb4f8f4dfd9be90d0fcb37aa2935ef8e (RHI readback); 49c6037a22392c307d22a0eeb9aab9f37de820e9, b6896ba446c5021e7cb7f66e47afd6b4cadc2bff (export).
Fixture: 486a2a4b1403c2ae22397d802e1a0b4e8dd2eee3. Manifest cf0c6695580ba65266ec8032797d406b01bfb857; docs b9dd2bf7deb3189d4f9bc52b5fc08cab7013032f.

Changed paths: engine/markup/{MarkupPixelPicking.h,MarkupPixelReadback.h,MarkupSession.h}, apps/client/MarkupDebugHost.h, tests/markup/markup_session.cpp, docs/{markup.md,features/aiverse-markup.json}.

Implemented bounded, full-resolution same-frame GPU attachment consumer. Dense RGBA8 tokens map to world and generational ECS references. Distinct non-ECS and unknown sentinels. Query rectangle/ellipse/closed freehand, open-pen bounds, arrow tip; aggregate owner pixel counts, optional native depth ranges, reject stale key and invalid tokens, cap work and output. Async RHI adapter validates device serial, texture formats and dimensions, retains callback state across cancellation and supports only real native texture results. Caller owns resource lifetime until all accepted callbacks retire. Debug host accepts matching map on owner thread and includes it in text/bundle.

Important: no renderer ID-pass producer, no actual runtime GPU readback scheduled by the standalone client. Current game still reports projected origin candidates. VIVID selected mesh ID pass is not universal; ModelDraw persistentId is not a guaranteed ECS identity. Need actual selected-command ownership and visibility proof, including opaque/masked, STRATA LOD/ICB, custom/terrain/vegetation and deformed draws, unsupported surfaces unresolved. Output mapping must account for PRISMA. Do not claim exact picking until real evidence.

Tests NOT RUN. Synthetic ID/depth fixture added; existing test remains unregistered in CTest. Attempted repository checkout access via git ls-remote in isolated container; DNS resolution failed, so no current-source compile or GPU/device acceptance. No main merge or publication. Feature remains in progress.

Next: renderer-owned ID attachment and immutable owner table from actual frame submission, bounded opaque producer first; connect async readback to capture coordinator, verify native parity and lifetime, then enrich per-owner component/material provenance. Register CTest and perform packaged Debug/Release and Android acceptance. No invented full-scene support.
