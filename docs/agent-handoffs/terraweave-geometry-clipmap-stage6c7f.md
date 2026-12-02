# TerraWeave Geometry Clipmap — stage 6c7f

Branch: `integration/terraweave-macro-20261130`. Base: `b7c28d5100cc85eb17060fa3639c51739cef7c7a`. Keep isolated from main.

## Implementation
- Added CPU-only masked ordinary lattice and seam triangle extraction. Exact existing block index ranges and transition indices, full selected tile area, sorted unique blocks and roster, current height stamp, count/budget, finite coordinate and float32 winding checks. No camera frustum culling of shadow casters.
- Uses the canonical centimetre height-to-R32F expression, physical toroidal displacement offsets and the same presentation rebase; seams reconstruct the actual split centimetre vertex. Undisplaced nonzero morph is intentionally refused; displaced views already disable morph in the renderer. No analytic MACRO depth.
- Added a combined BVH builder using the existing GiGpuBvh and validation. Requires exact owner/view/source, matching scene origin and a complete host-certified caster roster. Removes only explicitly tagged fallback heightfield casters in suppressed tiles; does not remove cave volumes, STRATA, authored meshes or unrelated objects. Global cap 8192 triangles (plus bounded scan of 65536 input casters); refuses instead of truncating. Terrain albedo is zero: this packet is direct visibility only.
- Luma fresh checked geometry publication requires the current explicit scene token, fixed supported PBR route, available GPU and published sources, a nonempty packet and a strictly newer revision. CheckedSurfaceOccluderPublication restricts this replacement BVH to the exact checked view and revision. Missing/failed registration, missing completion or view departure cannot compose ordinary Luma from this BVH. A successfully uploaded newer ordinary BVH restores the ordinary route.

## Usage and limitations
The host builds the exact immutable masked plan, resolves/prepares its resources,
provides remaining scene casters in the same presentation coordinates, calls
beginView and publishes sources, builds/publishes the combined BVH, then
registers the same mask with the stage-6c7e checked receiver group. If a
later registration fails, direct Luma is withheld (not silently computed
from the wrong terrain); publish a newer matching fallback BVH to restore
ordinary direct lighting. No automatic transaction in the
TerraWeave sparse wrapper yet; external completeness and fallback ownership
tags remain a host contract. Whole ring, large-scene streamed BVH, nonzero
morph precision, indirect GI/material albedo, hardware RT, analytic MACRO
and native parity/performance remain open. No main merge.

## Tests
Added mask extraction, displaced heights, negative split seam, budget, malformed
mask and stale source regression cases to existing geometry_clipmap_masked
CTest. Mock RHI packet filtering, owner/rebase/cap refusal and checked
publication guard regressions added to geometry_clipmap_gpu_contract.
Repository build/CTest, skill catalog check and Metal/Vulkan NOT RUN.

Executed isolated clang++ C++20 -Wall -Wextra -Werror -O2 on the exact new extraction header (7893 bytes, FNV-1a 2289135982) with narrow topology/cache stand-ins: 10201 regular/displacement/seam/budget/duplicate/stale fixture groups PASS. Exact updated CheckedSurfaceReceiverFrame.h (2441 bytes, FNV-1a 1726891841): 313344 token/revision cases plus departure, refusal and restore checks PASS. Both hashes matched fetched candidate source; 24/24 structural integration and fixture registration checks PASS. This is not a full repository build or GPU test. Build-container git ls-remote failed DNS: Could not resolve host github.com.
