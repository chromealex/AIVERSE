# TerraWeave Geometry Clipmap — stage 6c7k12h4

Parent: `8a514fe1f8fb057b2fadd78b714a027dbf5413a8`. Branch: `integration/terraweave-macro-20261130`.

## Implementation

Stage 6c7k12h4: staged Vulkan GLSL ALR3 terrain MACRO2/MACRO3 ray consumer, same retained control/phase/height/contrast and world-split grain union as Metal; physical SSBO/status admission and shared native fixture; live uploader/host not yet enabled.

- Ported the Metal ALR3 terrain ray adapter to GLSL 450, including relative descriptor ranges, actual near control words, exact phase rows, signed RG16 decoding, the existing 64-cell bilinear quadratic solver and canonical 18-step monotone / 128-interval bounded mixed-field search. Reuse the exact existing GLSL bounded-search source through a concatenable literal, preserving its original raster string API. Four detile taps and normalized contrast mip sampling reuse the existing packed UNORM8 repeat bilinear/trilinear decoder.
- MACRO3 retains the fixed world X/Z modulo-2^32 grain lattice, split phase, standalone or bounded anchored union; grain incompleteness preserves the completed substrate, combined/detiled/scale-changed fields remain continuous. Existing model ALR2 height/grain and ALPH coverage work within the separate ALR3 permutation.
- Vulkan checks the actual SSBO length, bounded logical node count and coverage extent, the exact accepted mirrored status when enabled, and leaf ranges before reading geometry. Header location is logical nodes for sorted or logical nodes plus one service node for refit. Two separate staged PBR variants use existing four production SSBO bindings. No new resource, mesh, point buffer or hardware RT requirement.
- Both native backends use the same synthetic ALR3 ray fixture. Vulkan adds an accepted status mirror, three rejected status words and truncated sorted/refit payload cases (121 authored Vulkan ray queries; 55 shared Metal queries). The existing Vulkan compile-only test also compiles both ALR3 PBR variants. Synthetic status tests are not execution proof of an actual ALR3 dynamic refit.
- ALPH and ALR2 publication paths and their magic remain unchanged. Current uploaders intentionally do not accept staged ALR3. No new terrain owner or automatic production activation.

## Verification

Source-level review and branch publication only. Rechecked git access: GitHub host resolution failed. No full repository clone, GLSL compiler or native Metal device here. Full C++ build, CTest, catalog generation/check, Metal/Vulkan shader compile/dispatch, visual/performance acceptance NOT RUN. The fixture and compile checks are authored, not executed. Source-level checks confirmed byte-exact existing GLSL bounded-search text and audited new terrain identifiers/vector comparisons. The Metal logical-count and leaf-range guards were aligned with Vulkan; Metal still needs host-certified physical buffer length. No live terrain ALR3 publication, actual ALR3 dynamic GPU refit dispatch, residual/far/VT, fallback material provenance or displaced receiver parity yet.

## Next

Wire the exact selected terrain and retained ModelDraw ALR3 into the existing checked paged sorted and status-gated mixed-refit producer; preserve the same-view stamp, transaction, capacity and complete-roster proof. Add actual native refit and host fixtures, then fallback/receiver parity and consolidated acceptance before enabling production.
