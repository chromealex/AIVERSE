# LumaWeave — GPU-derived reactive bounds for deformed geometry

Base: 24da5deb4704bac89872fba585a038c791c6362c. Feature development only; QA deferred.

The optional deformed reactive mode marks actual accepted pose jobs (skinning, baked palettes, sparse morphs and VIVID compute vertex streams) in the published snapshot. No approximate CPU pose bounds are used. Rigid models retain the existing exact old/new reactive proof. Up to 128 pose instances are supported by this initial optional temporal mode; exceeding the limit invalidates temporal proof, not raw AO or geometry capture. A missing/malformed source, raw/custom/alpha/partial producer, or geometry substitution cannot certify this mode. GPU snapshot proof carries exact instance IDs, which the regional owner translates to current, sorted, fence-pinned TLAS leaf indices. A zero-pose frame is still a valid empty set when this mode is requested, allowing the next stage to account for objects removed since the preceding frame.

This commit implements capture and publication metadata, not temporal consumption. The next stage reduces the current TLAS leaf bounds on GPU into the history allocation, preserving old occupied bounds across allocation reuse, and rejects affected history. No GPU readback, duplicate pose evaluation, new BLAS or geometry-cache revision change. No tests run, no main merge.

## GPU reduction and temporal storage

The new portable compute kernel reads only the current publication's pinned posed TLAS leaves, validates their exact node ABI and conservative bounds, and reduces them into one expanded occupied world-space AABB. A single invalid leaf or nonfinite/out-of-range transformed bound marks the entire trailer invalid. Empty is explicit. The trailer is written to the extra 80-byte record of the current history slot, not to the geometry arena. Previous occupied support survives independently of BLAS/TLAS refit, removal and retirement. The temporal shader rejects reuse inside either current or previous occupied support and resets age while preserving current AO evidence; invalid support rejects all history. It never uses an approximate CPU bound or silently truncates a pose list. The optional aggregate can be conservative for distant animated characters.

Each of the three slots includes one extra record only in the GPU-bounds mode (240 additional logical bytes total). The owner charges the reduction and four additional box memberships per receiver, validates fence/extent/buffer sizes, and retains slots even after partial encoding. Shader uniforms are now 384 bytes, with no new temporal storage binding. The compositor sees the original pixel range only. No new readback or GPU wait. Failure to allocate or encode the optional stage leaves raw AO eligible. No tests run. Host authoring and request wiring follow.

## Native scene-host policy

The opt-in deformedTemporal field defaults false and is effective only with temporal=true and reactiveTemporal=true. The ordinary geometry path still has to admit and publish the exact current snapshot. The provisional history request and capture settings agree on whether GPU pose bounds are required. The published pose packet must match the current fence, view and all expected leaves. If the optional proof cannot be established, the host invalidates history and retains ordinary raw AO. The memory planner accounts for the extra history record per slot. The existing region/alpha/custom restrictions remain intact; no pose-tracking authorization is inferred merely from a model being animated. No test run or merge.

## Studio and diagnostics

The normalized native schema, Studio web authoring types and Lighting panel
expose deformedTemporal=false by default, effective only when both temporal
and reactiveTemporal are enabled. GameClient reports reactivePoseSources
from its current capture and the scene host status includes the pose-source
count when temporal is consumed. These counts describe the submitted proof,
not the number of GPU pixels that reused history. The existing skill and
handoff index are updated. The source path is wired; compilation, Metal/
Vulkan/GLES shader and image acceptance, history disappearance/overflow,
budget pressure and validation of all supported pose variants are deferred
until the feature phase ends. No build/test run and no main merge.

## Spatially partitioned GPU pose history

Follow-up from `996d5a8c`. Replaces the single union trailer with four
fixed 80-byte History records per slot (960 bytes total across three slots,
720 more than the initial single-union mode). Non-posed modes allocate no
trailers. For up to four posed leaves the kernel stores each whole leaf
separately. Larger sets use four bins along the longest axis of the exact
TLAS leaf-centroid extent. The bin includes the entire leaf AABB and is
expanded by the certified world-space halo. No source sorting, CPU bounds,
readback, extra binding, pose evaluation or geometry-cache changes.

Every trailer is initialized invalid before any source validation. The
kernel validates every pinned leaf, then writes occupied or explicitly empty
records. Any invalid record prevents all history reuse; no malformed leaf
or overflow can silently disappear. The shader tests all current and previous
slot groups at both receiver positions. A group's index need not be stable
between frames: only the union of occupied support matters. Removal, addition
and repartition preserve prior support via the existing fenced slots. The
compositor still receives exactly the receiver pixel records. The existing
128-source limit and capture/coverage restrictions are unchanged.

Budget accounting uses four trailer records per slot, a bounded two-pass
reduction (four records + twice the source count in logical work units),
and sixteen extra membership work units per receiver. The native planner
checks minimum posed-history cost; the temporal owner charges actual pose
count and rigid dirty boxes. Dispatch validates both buffer declarations and
logical buffer extents. A history budget failure keeps the raw AO path.
The 384-byte temporal uniform ABI and 544-byte reduction uniform ABI remain
unchanged. Studio help and the existing lighting skill describe the new
behavior. The four-bin approximation may still merge separated objects in
one bin; it does not certify per-vertex motion.

Changed files: `HybridAoReactiveHistory.h`,
`LumaWeaveHybridAoPoseHistoryBounds.h`, `LumaWeaveHybridAoTemporal.h`,
`HybridAoScenePolicy.h`, Studio Lighting controls, lighting skill and this
handoff. Feature-only stage: no engine build, shader compilation, physical GPU
acceptance or main merge. Final QA must cover separated clusters, more than
four sources, zero/removed sources, malformed leaves, memory/work refusal,
rigid/posed mixed frames and Metal/Vulkan/GLES image/age parity.
