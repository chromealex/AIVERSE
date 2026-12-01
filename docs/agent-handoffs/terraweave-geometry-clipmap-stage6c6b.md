# TerraWeave Geometry Clipmap — stage 6c6b

Branch: `integration/terraweave-macro-20261130`. Previous handoff HEAD: `56116f282f58876ba32258fd9411a17a9340dddd`. Source/test HEAD: `09f71091760a7217cbfd45dfd8d74581c8b91efd`. Keep the terrain integration branch isolated.

## Goal and scope

VT page gutters alone do not prove a continuous height field: adjacent
pages can resolve different resident mips or fallback sources. Do not
admit a nonzero contrast combined ray merely because a VT height texture
exists. This stage supplies a practical stable source route, NOT a proof
of arbitrary streamed height-page continuity. At fixed UV and explicit
gradients the selected blend-height source no longer depends on page
residency or parent fallback. Actual raster derivatives and mip/LOD can
still vary across cameras and sampling rates.

## Implementation and API

- TerrainControlPbrAssets::macroStableDirectHeightMask selects the
  immutable palette slots whose VT height channels must use the existing
  direct height array. Default zero preserves all legacy VT publications.
  terrainControlMacroBlendExtent is the shared certificate/metadata check:
  require the existing owner's linear height and repeat sampling
  certificates, real sampled normalized R8/RGBA8 array, dimensions
  <=16384. No certificate means no requested override and no nonzero
  contrast analytical blend proof. Metadata alone does not certify pixels,
  sampler continuity, or immutable content.
- TerrainControlVirtualBinding.h accepts the stableDirectHeightMask at
  preparation, validates the originally requested VT bindings and occupied
  mask, then writes only the selected U3 height layer sentinel -1. Base/AO,
  normal/roughness, table/atlas bindings, domain epochs and U3 640-byte
  layout are unchanged. Existing PBR and feedback shaders already interpret
  -1 as the direct channel; an originally virtual height-only publication
  can intentionally route all channels direct. No additional allocation,
  page table, shader texture slot or asset owner. Direct-array policy does
  not mutate the original VT asset.
- Imported MACRO asset plans default to stableHeightBlend=true; callers
  can pass false to buildTerrainMacroImport to preserve authored VT height
  (existing explicitly requested base mask is still preserved). At asset
  commit, OR the planned relief slots into the stable mask only when the
  original owner certificate and live metadata permit it. The policy
  depends on the plan, not actual relief allocation success, camera, or
  per-view macroDetailCap. Missing/failed relief must not switch PBR source
  on a subsequent retry. Uncertified or invalid imports retain existing
  fallback behavior.
- GeometryClipmapGpuRenderer uses the shared blend extent check for the
  existing U6 slope contract. GeometryClipmapMacroCombinedReliefShaders.h
  replaces the former blanket VT rejection with an explicit
  blendHeightDirect argument. GeometryClipmapMacroReliefShaders.h reads
  both active slot height sentinels from the exact bound U3 on VT routes;
  direct variants use true without referencing U3. Mixed nonzero height
  contrast is admitted only if both actual sources are direct and both
  normalized slope certificates are present. Naturally direct VT height
  channels work too. Paint-only blends and single-chart paths preserve
  existing admission. The solver still samples the actual tex5 source
  with fixed explicit gradients shared with final PBR at the ray hit.
  No claim of continuity for actual streamed height fields. U6 remains
  4096 bytes; original geometry, depth and replay pipeline provenance
  unchanged.
- TerrainControlVirtualFeedbackSession requires exact immutable logical
  routes and stable mask in addition to original assets/physical domain
  identity. A prior session refuses a changed routing generation; host
  retires/reinitializes that session rather than reuse stale requests.
  terrainControlVirtualActiveChannels and
  terrainControlFeedbackNextActiveSequence skip fully direct channels
  in the original 48-entry cycle, preserving active overlay/tap/mip order
  and advancing only after an accepted capture. No new capture when all
  channels direct. Existing in-flight work/streamer ownership and explicit
  mutation/fence barrier remain. Existing session allocates its three
  feedback targets as before; no claim of reduced target memory.
- tests/geometry_clipmap_gpu_test.cpp extends real-streamer/mock-RHI
  fixture for exact stable U3 and direct height binding, original VT
  immutability, uncertified and partial-slot refusal, naturally direct
  channels, all-direct height-only policy, detail-cap invariance,
  stale feedback routing, importer opt-out and deferred relief policy.
  All 32 staged relief variants have explicit actual-height gate assertions.
  Repository mock tests authored but not executed here.

## Verification actually executed

- Exact extracted C++20 bodies (byte length/FNV-1a compared against
  fetched repository source): U3 uniform (562/2119157587), apply/direct
  route (402/4230002630), same routing (282/3340736362), blend extent
  (578/4249407516), canonical resource metadata helpers
  (656/3176894063). Compiled clang++ -std=c++20 -Wall -Wextra -Werror -O2
  with narrow stand-ins for existing RHI/publication types.
  10000 masks, 11560000 slot-pair checks, 60000 identity checks,
  46092 metadata cases PASS. Preserved other channels, uniform contents
  and exact 640-byte U3 layout; included high slot, absent/foreign
  handle, uncertified source, wrong format/dimension, size and sample
  constraints.
- Exact extracted active channel and scheduler helpers
  (626/1732056189) compiled with the same flags: 256 active-mask/slot
  cases, 1152 cursor/mask cases and 336 complete active cycles PASS.
  Every active selection visited once; all-direct produces no selection.
- Fetched canonical shader literals and translated actual C++ source
  composition/splice bodies: all 32 final relief variants PASS (16 VT
  and 16 direct, regular/seam, near/far, four phases). Checked original
  vertex, direct gate vs actual pair U3, normalized source certificate,
  canonical PBR height sampling, fixed gradient handoff, phase depth
  rules and unchanged U6. Source construction only, NOT shader
  compilation or fragment execution.
- Container git ls-remote was retried and failed DNS (Could not resolve
  host: github.com). No glslangValidator found. Full repository C++/CTest,
  native GLSL/MSL, real Metal/Vulkan visual/performance and skill catalog/
  feature gates NOT RUN.

## Remaining

A truly streamed height field still needs page-content, mip, seam and
residency-generation continuity proof before analytical nonzero contrast
can use that source. This stage deliberately uses the already resident
certified direct height in selected slots rather than make such a claim.
Host decoded-source loader/production activation, arbitrary slopes and
composite residual, camera-local depth precision, shadow/GI/SSR/temporal
pass parity, Studio/MCP and actual native GPU acceptance remain pending.
Next: production host/pass admission and concrete receiver integration,
including preserving fallback when a required pass cannot consume the
same representation. Do not merge main.
