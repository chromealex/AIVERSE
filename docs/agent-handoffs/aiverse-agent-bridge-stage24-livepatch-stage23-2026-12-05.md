# Agent Bridge Stage 24 / LivePatch Stage 23 — runtime VM curves

Branch feature/aiverse-agent-bridge. Base e8a2219bac088f341190488adda1f54693e9308e. No main merge.

Added explicit scalar curve expression in shared ParticleProgram compiler/evaluator. 2..8 strictly increasing normalized finite keys, optional typed scalar input (default ageNormalized), clamped endpoint piecewise interpolation. Lowered to appended opcode 23, same 16-byte instructions, fixed VM payload and particle ABI; matching CPU/MSL/GLSL path. Existing bounded GPU validation and program/graph generation migration apply. Size, velocity, tint and attributes use existing writable VM fields and actions. Alpha retains existing authored lifetime fade. Legacy FxRange/random curves and additional math ops not automatically lowered; PRISMA pending.

Changed: engine/fx/SpectraParticleProgram.h, engine/fx/SpectraGpuProgram.h, engine/fx/SpectraGpuShaders.h, apps/client/MarkupDebugHost.h, tests/livepatch/effect_patch.cpp, docs/livepatch.md, docs/agent-bridge.md, skills/core/aiverse-hot-reload/SKILL.md, docs/features/aiverse-livepatch.json, docs/features/aiverse-agent-bridge.json.

Extended effect fixture for CPU evaluation at endpoints/interior, eight-key GPU payload budget, malformed keys and GPU compiler admission. Tests NOT RUN: native compile, actual shader execution/parity, screenshot/rollback, six-platform and catalog checks remain pending. Next: GPU-compatible legacy range lowering where semantics match or PRISMA. Keep genre-neutral ownership and debug-only authenticated transport.
