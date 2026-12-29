// Calls cast_rows.fdg for LumaGpuReliefPacket.h.
#include "engine/render/LumaGpuReliefPacket.h"
#include "engine/render/GiGpuBvhValidator.h"
#include "engine/render/LumaCastRows.h"
#include <cstring>

namespace nemi::render {
using namespace lit;

bool LumaGpuReliefFixedTail::matchesPrefix(std::span<const GiGpuBvhTri> prefix) const noexcept {
    return prefix.size() == prefixCount_ && prefix.size() == prefix_.size() && (prefix.empty() || std::memcmp(prefix.data(), prefix_.data(), prefix.size_bytes()) == 0);
}

// The same relief that the card has: every height is that of the bytes that were sent there.
bool LumaGpuReliefPacket::sourceMatches(const gfx::Device& dev, const macro::RayReliefSource& src, const LumaGpuReliefBinding& b) {
    if (!b.model || !b.material || !b.receipt || !b.receipt->current(dev, *b.model, *b.material) ||
        !macro::sameUploadedReliefProfile(src.material, b.receipt->source.material) || src.mode != b.receipt->source.mode || src.tile != b.receipt->source.tile ||
        !macro::validRayReliefSource(src))
        return false;
    const auto& g = *b.receipt->generation;
    if (src.tile->width != g.width || src.tile->height != g.height) return false;
    const SmallMemory memory;
    return nemi_fdg_cast_same_heights(listAs<fl_arr_u8>(g.channels), g.encoding == UploadedMacroHeightEncoding::SignedRG16, src.material.maxDisplacementMetres,
                                      listAs<fl_arr_f32>(src.tile->heights));
}

std::optional<LumaGpuReliefPacket::PackedTail> LumaGpuReliefPacket::pack(const gfx::Device& dev, std::span<const GiCpuAlphaTriangle> coverage,
                                                                         std::span<const std::shared_ptr<const GiCpuAlphaImage>> images,
                                                                         std::span<const macro::RayReliefSource> sources, std::span<const GiGpuBvhTri> geometry,
                                                                         std::span<const LumaGpuReliefBinding> bindings) {
    if (geometry.size() > coverage.size() || sources.empty() || sources.size() != bindings.size()) return {};
    CastRows cast(coverage, images, sources.size());
    if (cast.pictureBytes < 0 || cast.pictureBytes > int64_t(kMaxImageBytes)) return {};
    const size_t pictures = size_t(cast.pictureBytes);
    size_t sent = 0, decoded = 0;
    for (size_t i = 0; i < sources.size(); ++i) {
        if (!sourceMatches(dev, sources[i], bindings[i])) return {};
        const auto& g = *bindings[i].receipt->generation;
        const size_t more = sources[i].tile->heights.size() * (sizeof(float) + sizeof(float3));
        if (g.channels.size() > kMaxImageBytes - pictures - sent || more > GiCpuAlphaVisibility::kMaxReliefBytes - decoded ||
            more > GiCpuAlphaVisibility::kMaxAlphaBytes - pictures - decoded)
            return {};
        sent += g.channels.size();
        decoded += more;
        cast.add(sources[i], g.encoding == UploadedMacroHeightEncoding::SignedRG16, g.channels);
    }
    const CastUp up = cast.charts(geometry, false);
    if (!up.good || size_t(up.used) != sources.size()) return {}; // each relief is on some triangle
    auto nodes = cast.nodes(kMagic, coverage.size(), kMaxPhysicalNodes);
    if (!nodes) return {};
    return PackedTail{std::move(*nodes), sent};
}

std::optional<LumaGpuReliefPacket> LumaGpuReliefPacket::build(const gfx::Device& dev, const GiCpuAlphaVisibility& source, std::span<const LumaGpuReliefBinding> bindings) {
    if (!source.reliefCount_ || source.reliefSources_.size() != bindings.size() || source.coverage_.size() != source.bvh_.triangles.size() ||
        !giValidateGpuBvh(source.bvh_, GiGpuBvh::kMaxPagedTriangles).valid)
        return {};
    auto tail = pack(dev, source.coverage_, source.images_, source.reliefSources_, source.bvh_.triangles, bindings);
    if (!tail || tail->nodes.size() > kMaxPhysicalNodes - source.bvh_.nodes.size()) return {};
    LumaGpuReliefPacket result;
    result.bvh_ = source.bvh_;
    result.nodes_ = std::move(tail->nodes);
    result.heightBytes_ = tail->heightBytes;
    return result;
}

std::optional<LumaGpuReliefFixedTail> LumaGpuReliefPacket::buildFixed(const gfx::Device& dev, std::span<const GiCpuAlphaTriangle> prefixCoverage,
                                                                      std::span<const std::shared_ptr<const GiCpuAlphaImage>> images, size_t total,
                                                                      std::span<const GiGpuBvhTri> prefixGeometry, std::span<const LumaGpuReliefBinding> bindings,
                                                                      uint64_t sceneToken, uint64_t revision) {
    const GiGpuCasterFrameStamp stamp{dev.frameSerial(), dev.gpuSubmissionFence(), sceneToken, revision};
    if (bool(sceneToken) != bool(revision) || (sceneToken && !stamp.valid()) || !total || total > GiGpuBvh::kMaxPagedTriangles || prefixCoverage.size() > total ||
        prefixGeometry.size() != prefixCoverage.size() || bindings.empty() || bindings.size() > GiCpuAlphaVisibility::kMaxReliefSources)
        return {};
    std::vector<macro::RayReliefSource> sources;
    sources.reserve(bindings.size());
    for (const auto& b : bindings) {
        if (!b.receipt) return {};
        sources.push_back(b.receipt->source);
    }
    std::vector<GiCpuAlphaTriangle> all(total);
    std::copy(prefixCoverage.begin(), prefixCoverage.end(), all.begin());
    auto tail = pack(dev, all, images, sources, prefixGeometry, bindings);
    // Room for the largest tree that a refit makes and one more node for its state on Vulkan
    if (!tail || tail->nodes.size() > kMaxPhysicalNodes - (2u * total + 4096u + 1u)) return {};
    LumaGpuReliefFixedTail result;
    result.prefixCount_ = prefixGeometry.size();
    result.triangleCount_ = total;
    result.nodes_ = std::move(tail->nodes);
    result.heightBytes_ = tail->heightBytes;
    result.prefix_.assign(prefixGeometry.begin(), prefixGeometry.end());
    if (stamp.valid()) {
        if (!stamp.matches(dev.frameSerial(), dev.gpuSubmissionFence(), sceneToken, revision)) return {};
        result.device_ = &dev;
        result.stamp_ = stamp;
    }
    return result;
}
} // namespace nemi::render
