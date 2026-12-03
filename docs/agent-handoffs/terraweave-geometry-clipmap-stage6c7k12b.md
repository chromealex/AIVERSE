# TerraWeave Geometry Clipmap — stage 6c7k12b

Parent: `ceca76ed8d24d5601dcb3b8d6364fdb0fce26f32`. Branch: `integration/terraweave-macro-20261130`.

## Implementation

Stage 6c7k12b: actual ordinary Model RGBA8 upload receipts retain compact R/RG height bytes, exact native encoding CPU decode and current material/resource checks; no native relief packet or live caster admission yet.

- `Image::retainMacroHeightVisibility` is a runtime-only opt-in before the first upload. The existing ordinary full-size RGBA8 upload captures only R (authored UNORM8) or high/low RG (derived signed RG16) level-zero channels, after preflight and before GPU allocation. Publish a const receipt only after a valid healthy upload; bind the device, texture, dimensions, encoding, addressing/filter and original derived source identity. No reupload, readback or repeat normal solve. Compressed, runtime graph, VT, HDR, alpha-coverage, arbitrary borrowed/previously uploaded resources are not certified.
- Existing retained-picking Model upload path opts in referenced opaque PBR height images, up to 32 image reservations and 8 MiB compact payload per model (explicit Image opt-ins independently bounded to 512x512). Existing shared texture cache borrow/upload/transaction promotion copies only the owner's receipt; missing receipt cannot be reconstructed by cache key. Model release clears it; original normal pixel generation is now certified only after successful upload.
- Existing resident normal authoring stage accepts trailing explicit retain flag for a newly staged chart. A matching resident chart without a receipt refuses opt-in rather than inferring it; normal authoring defaults remain unchanged.
- `MacroUploadedRelief.h` reuses `residentHeightReliefTexture`, verifies actual RGBA8 resource and matching derived normal generation, decodes signed height from retained native bytes, clamps float endpoints to the material envelope, and returns a CPU relief source plus synchronous material/texture receipt. Flat placeholder normals are only for the existing height oracle shape, not replacement shading normals. The receipt rechecks device, handle, slots, material revision, physical parameters, transform and original derivation. No native bit-parity assertion; Model/Device lifetime is host-owned.
- Recording regression authored for failed upload, exact byte retention, authored/derived decoding, stale material/normal/device, CPU eviction, release, actual cache borrow and legacy cache refusal.

## Verification

Source-level review and branch publication only. Local clone unavailable in this environment (GitHub DNS failure). C++ build, CTest, catalog generation/check, Metal/Vulkan and visual/performance acceptance NOT RUN. Native packet and actual ModelDraw/terrain relief caster routes remain refused; no production activation.

## Next

Add bounded native relief packet storage for these height generations and Metal/Vulkan continuous/composite visibility traversal; then wire exact ModelDraw admission and terrain palette provenance and displaced receiver parity.
