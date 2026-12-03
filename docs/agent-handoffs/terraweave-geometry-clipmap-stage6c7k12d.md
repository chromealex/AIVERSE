# TerraWeave Geometry Clipmap — stage 6c7k12d

Parent: `32d7c2d25fb3c1e8cc33a42b906c0ff909efbd4e`. Branch: `integration/terraweave-macro-20261130`.

## Implementation

Stage 6c7k12d: explicit Metal ALR2 sorted CPU caster publication, shared bounded continuous/composite ray traversal and checked PBR permutation; fixed GPU-refit/Vulkan/live ModelDraw still pending.

- Shared Metal BVH source adds an ALR2-only height descriptor/byte decoder, periodic bilinear field and bounded 64-cell quadratic traversal. Anchored grain union reuses standalone hash/jitter, caps the total authored envelope, preflights a 64-candidate swept window and discards incomplete candidates. Negative/unresolved/unsupported height keeps base, incomplete substrate returns base, incomplete grain search keeps the complete substrate. Existing receiver 20 mm bias, 1 mm cutoff, projected base footprint and front-facing .6 angle gate remain unchanged; not displaced receiver or silhouette parity.
- Separate ALR2 PBR permutation checks ALR2 magic; ALPH still checks ALPH and has unchanged semantics. Existing alpha/grain rows and base BVH traversal are shared. No new GPU resource binding or ABI change.
- `LumaWeaveScreenMetal::setReliefGeometry` builds the sorted packet synchronously against current receipts, warms the dedicated Metal pipeline, writes the existing inactive paged slot transactionally and publishes the same-view alpha stamp and explicit relief mode only on success. Private upload route excludes Vulkan. Dispatch chooses the ALR2 PBR variant only for the exact stamped scene and complete receivers, never diffuse/ordinary history. Successful ordinary/ALPH/mixed-refit replacement clears relief mode. Shader/upload failure leaves previous geometry unchanged.
- `LumaWeavePostProcess::publishFreshCheckedReliefGeometry` declares checked view demand before attempting publication. Existing receiver registration and no stale composition contract remain in force. Caller must certify complete scene and live material binding. No fixed-tail encoder admission or automatic ModelDraw/terrain owner integration yet.
- Authored recording regression for pipeline/backend refusal, failed transfer, stamp expiry, ALPH/ordinary transitions. Added real Metal ray dispatch/readback and PBR compile fixture to existing native MACRO GPU acceptance target; it exercises R8/RG16, cone fade, backface and base footprint, continuous positive hit beyond base segment, a nearer opaque base visited before the corrected hit, and anchored grain total cap.

## Verification

Source-level review and branch publication only. Container DNS lookup for github.com returned no address; full local clone/build unavailable. C++ build, CTest, catalog generation/check, native Metal shader compilation/execution, visual/performance acceptance NOT RUN. The native fixture is authored, not evidence of GPU parity. No Vulkan, fixed GPU-refit, live ModelDraw capture or production activation.

## Next

Add Vulkan ALR2 traversal/admission and explicit status-gated mixed refit, then automatic retained ModelDraw and terrain material provenance and displaced receiver parity. Run native and consolidated acceptance before enabling production.
