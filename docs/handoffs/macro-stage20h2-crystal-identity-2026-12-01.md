# MACRO Stage 20H2 — crystal birth identity, tumble and edge coverage

Parent: `4cbb2e7e5ad36d607fac137e2275523001521f5f`; intended branch `feature/macro-microgeometry-20261130`.

## Delivered
Stage 20H2 adds deterministic per-birth arm/branch lengths, initial 3D orientation, arbitrary world-space rotation axis/direction and bounded normalized-lifetime tumble. Opt-in four-subpixel analytical coverage for resolved crystals. Stable original birth identity through existing GPU sort/compaction index maps and CPU twin packing, including opposite-view repacks in one frame. Legacy billboard and evolution compute shader sources and position/storage ABI unchanged. Fixed crystals and ordinary billboards allocate no identity texture.

## Architecture / API
- `SpectraFxCrystalIdentity.h`: exact four-byte linear RGBA8 pack/unpack, uint32 birth serial (zero dormant, skip zero on wrap), deterministic hash and random. Birth serial is batch-local presentation identity, not ECS ID; resets on reinit and wraps after 2^32-1 births. Each accepted live-slot write is a birth, dormant writes clear identity; identical birth/write ordering in GPU/twin yields identical IDs.
- `SpectraFxGpuEvolution::init/initCapacity`, `SpectraFxGpuParticleSlots::init`: final optional crystalIdentity=false. Allocate one nearest RGBA8 texture with same padded width/height as positions, 4 bytes per padded slot, <=262144 bytes at 65536 slots; count in nominalGpuBytes, destroy with existing resource owner. GPU dirty uploads full identity image; checked paired storage writes retain all pending ranges on partial failure, rebuild sorted index map for retry. Checked ordered texture publication before compute, valid only after accepted dispatch. CPU twin packs position and identity from same original order_, checked ordered position/identity uploads, rejects draw on incomplete pair and rolls back candidate evolution on failure. CPU twin pre-reserves CPU rollback arrays; not zero CPU cost. No new simulation compute bindings or CPU readback. Requires backend checked upload support; otherwise animated draw is refused rather than falling back to unstable slot IDs.
- Appearance new fields: `crystalVariation` [0,1] default 0, `crystalTumbleTurns` [0,8] default 0 (nominal turns per normalized lifetime, random multiplier/direction), `crystalEdgeAA` bool default false, `crystalSeed` integer [0,16777215] default 1. `requiresCrystalIdentity` gates storage allocation to active variation/tumble, not AA alone. Native direct callers must request identity at initialization and publish via step before animated draw. Hybrid emitter/shared arena auto-admit storage; grouping compares active shape/parameters; asset parser is strict and transactional. Updated snowflake sample enables .9 variation, 2.5 turns, AA and seed 42.
- Crystal-only U0 224 B, tex2 optional identity (fixed branch binds existing position texture); legacy 128 B unchanged. Both shader backends read the same remapped texel address for ID/position, compute flat axes and variation in vertex, use same axes for projected proxy and fragment intersection. Deterministic 2x2 subpixel analytic coverage if enabled, nearest covered depth; at most 4 x 19 convex pieces per resolved fragment (plus slab tests), 0 intersections at <=5px. Not per-sample opaque depth, area-calibrated far coverage, physical snow optics or measured performance. Animation is presentation-only normalized lifetime, not simulated angular momentum.

## Verification
- Standalone Linux Clang C++17 -O2 -Wall -Wextra -Werror -pedantic compiled the exact repository `SpectraFxCrystalIdentity.h` (git blob c2baad5db021a78521861586d5ece94cd9c20ce1). PASS: 1,000,000 sequential and mixed full-range identity round trips, deterministic hash/range and wrap. This is not a full engine build.
- 18 static source/JSON checks PASS: legacy GLSL/MSL and compute unchanged, exact helper blob, packet sizes, allocation/accounting, checked write retry, readiness, CPU packing/rollback, draw admission, both remapped shader addresses, bounded AA/far skip, hash constants, parser/pool equality and init propagation, fixtures and sample.
- Authored `spectrafx_contract` bounds/identity checks and `spectrafx_metal_rhi` native GPU/CPU twin parity, nonoverlapping sorted remap, opposite-view same-frame packed publication, rotation silhouette change, slot recycle local change, fixed AA fractional coverage, identical far LOD and absence of ID storage for fixed crystals. Native indirect compaction image acceptance remains pending; common address path is source-inspected. Existing shader/native/full engine/CTest/physical GPU/Studio/catalog/visual/performance acceptance NOT RUN. No main merge.
- Mac acceptance: build existing targets `aiverse_spectrafx_contract_tests`, `aiverse_spectrafx_metal_rhi_test` in the external build, then `ctest --test-dir <build> -R '^(spectrafx_contract|spectrafx_metal_rhi|macro_analytic|macro_appearance_shaders)$' --output-on-failure`; run broader MACRO/SpectraFX and Vulkan acceptance before integration.

## Limitations and next
Unlit single-particle alpha/additive, existing center sort, one fragment depth for AA, approximate far opacity, no arbitrary physically simulated spin or collision. Checked GPU storage/texture support required; no physical GPU or timing evidence yet. Studio typed controls remain pending. Next Stage 20I: PHYSIS/TerraWeave authoritative accumulation/melt/compaction/transport with explicit presentation adapter to coating/geometry (not particle impact counts as gameplay authority).

## Changed paths
- `engine/fx/SpectraFxCrystalIdentity.h`
- `engine/fx/SpectraFxGpuEvolution.h`
- `engine/fx/SpectraFxGpuParticleSlots.h`
- `engine/fx/SpectraFxCrystalParticleShaders.h`
- `engine/fx/SpectraFxGpuBillboardRenderer.h`
- `engine/fx/SpectraFxGpuEmitterAsset.h`
- `engine/fx/SpectraFxHybridEmitter.h`
- `engine/fx/SpectraFxGpuSharedArena.h`
- `engine/fx/SpectraFxHybridPlayback.h`
- `tests/spectrafx_contract_test.cpp`
- `tests/spectrafx_metal_rhi.mm`
- `examples/spectrafx/crystals/snowflake.gpu.json`
- `docs/macro.md`
- `docs/spectrafx-gpu-runtime.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `skills/visuals/aiverse-spectrafx/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/handoffs/macro-stage20h2-crystal-identity-2026-12-01.md`
