# TerraWeave Geometry Clipmap — stage 6c7g

Branch: `integration/terraweave-macro-20261130`. Parent: `4884f11e1d625c9d7588e7569ffa47612b0eaf10`. Keep isolated from main.

## Implementation
- Adds GeometryClipmapLumaPublicationRequest and LumaWeavePostProcess::canPublishFreshCheckedGeometry. Prepublication readiness shares the existing exact scene/source/tier/legacy-exclusivity/revision conditions with actual publication; no stale frame eligibility or speculative BVH upload. Scope binds the exact typed post, height pages, complete host caster roster and explicit scene token.
- TerraWeave masked diagnostic (also sparse and imported entry points) now performs the existing coverage and suppression checks, prewarms the actual mask/receiver resources, builds and publishes the 6c7f bounded BVH from the very same immutable mask and origin, checks actual published-revision admission, registers the checked receiver group, then draws only unsuppressed fallback. No independent selection, additional mesh, BVH owner or draw-time allocation. The scope request's borrowed roster is not captured.
- Prepublication refusal leaves the prior Luma packet untouched. If publication succeeds but a subsequent checked admission/registration refuses, the 6c7f checked-only restriction prevents ordinary fallback Luma using the wrong BVH. A newer matching ordinary packet restores ordinary Luma. Native draw execution failures remain diagnostic failures.
- Whole-rectangle automatic requests are refused, existing manual host-certified paths and defaults are unchanged. The host still certifies all caster owners, correct tile tags, presentation coordinates and stable scene configuration. Cap remains 8192 triangles, no truncated packets.

## Verification
Source-level integration and anchor checks executed during the edit. Full repository build, CTest, skill catalog check, Metal/Vulkan visual and performance acceptance NOT RUN. No new claim of green native acceptance.

## Remaining
Production WorldScene caster roster extraction, full-ring/nonzero morph, large-region paged BVH, indirect GI/material albedo, hardware RT, analytical MACRO parity, temporal history and real native acceptance. Do not merge main.
