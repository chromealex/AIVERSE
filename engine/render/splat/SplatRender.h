// CPU side of the splat draw (stage G3), in engine/fledge/splat_picture.fdg: the draw-order gather shared by both paths and the CPU
// reference rasterizer that the GPU render is compared against (render output: tolerance, see
// docs/splats.md). The rasterizer is also a software fallback for thumbnails and tests; it is not
// used per frame by the engine.
#pragma once

#include "SplatProject.h"

#include <algorithm>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::render::splat {

// Draw texture: RGBA32F, two texels per splat (SplatProjected a, b), rows of kSplatDrawTexWidth texels.
inline constexpr uint32_t kSplatDrawTexWidth = 4096;
inline constexpr uint32_t kSplatsPerDrawRow = kSplatDrawTexWidth / 2;
inline constexpr uint32_t kSplatDrawMaxRows = 8192;  // 16.7 M splats per drawn cloud
inline constexpr size_t kSplatDrawRowBytes = size_t(kSplatDrawTexWidth) * 16u;

inline uint32_t splatDrawRows(uint32_t count) {
    return std::max<uint32_t>(1u, (count + kSplatsPerDrawRow - 1u) / kSplatsPerDrawRow);
}

// Rank r of the back-to-front order -> projected record. Output is padded to whole rows (zero
// records have radius 0 and draw nothing). The GPU gather kernel produces the same bytes.
void gatherSplatsCpu(std::span<const SplatProjected> projected, std::span<const SplatSortKey> order,
                     std::vector<SplatProjected>& out);

// Reference compositing of `count` gathered splats (back to front) into a premultiplied RGBA float
// image, rows bottom-up (pixel centre (x + 0.5, y + 0.5), the projection's pixel frame). Mirrors the
// fragment shader: power = -0.5 (A dx^2 + C dy^2) - B dx dy, alpha = min(0.99, a exp(power)),
// fragments under 1/255 discarded, quad = centre +- radius.
void rasterizeSplatsCpu(std::span<const SplatProjected> gathered, uint32_t count, int width, int height,
                        std::vector<float>& rgba);

// Reference of the depth-from-alpha pass (G6): per pixel, the smallest view depth of a splat whose own alpha
// at that pixel reaches `cut` (fragments as in rasterizeSplatsCpu), or +inf. Rows bottom-up.
void splatAlphaDepthCpu(std::span<const SplatProjected> gathered, uint32_t count, int width, int height,
                        float cut, std::vector<float>& depth);

} // namespace nemi::render::splat
