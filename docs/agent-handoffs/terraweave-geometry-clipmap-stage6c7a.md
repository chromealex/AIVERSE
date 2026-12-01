# TerraWeave Geometry Clipmap — stage 6c7a

Branch: `integration/terraweave-macro-20261130`. Parent: `356e5f77f89ca7fe7cd4ae81649e814dde0fc73d`. Keep the terrain integration branch isolated.

## Implementation
- The canonical ordinary PBR material and world-normal computation now produces the existing RGBA16F LumaWeave material and surface receivers. Shared vertex source, exact mask/seam geometry, displacement atlas, direct/VT/far/appearance sampling; no second geometry or receiver target owner. Material is linear dielectric base RGB, metallic zero; surface is signed world normal and clamped roughness. 32 lazy receiver pipelines; prewarm both required variants outside the encoder.
- Receiver passes use checked pipeline/indexed draw encoding and their own statistics; invalid requests, unavailable RGBA16F, pending warm, mismatched material or origin and unstable Auto+VT routing fail closed before suppression. Forced VT and direct (including an immutable Auto direct lease) are eligible. Native MACRO fragment depth is deliberately not admitted with receivers.
- Renderer3D bridge registers the existing per-view material/surface callbacks only after preflight. Existing shadow and color geometry remain the same. Explicit alternative diagnostic scope takes the exact PostProcess used by the host; rejects known incompatible surface MRT, RT, motion, temporal, SSR, probes and dynamic GI overlay. Host must certify no other passes need the omitted terrain and maintain the same post settings through render. Existing ordinary scope remains default. No automatic production activation.
- Mock fixture and shader source permutation tests authored. No full repository build, CTest, shader compilation, native Metal/Vulkan, visual/performance or catalog checks executed in this session.

## Limitations and next
A post target allocation or encoding failure after callback registration is a diagnostic frame failure, not recoverable production fallback. Host/asset decoder, spot/probe/mirror/RT/motion parity, actual native receiver validation, stable Auto+VT policy, analytic depth receiver parity and production ownership switch remain pending. Do not merge main.
