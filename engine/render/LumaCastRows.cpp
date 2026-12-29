// Calls cast_rows.fdg for GiCpuAlphaVisibility.h, LumaGpuAlphaPacket.h and MacroUploadedRelief.h.
#include "engine/render/LumaCastRows.h"
#include "engine/render/GiGpuBvhValidator.h"
#include "engine/render/MacroFlat.h"
#include "engine/render/MacroUploadedRelief.h"
#include <cstring>

namespace nemi::render {
using namespace lit;
namespace {
constexpr uint32_t kFar = 1u << 30; // more than anything may be
int32_t some(uint64_t v) { return int32_t(std::min<uint64_t>(v, kFar)); }
vec2 v2(float2 v) { return {v.x, v.y}; }
bool finite(float3 p) { return macro::rayGrainFinite(p); }

CastCover cover(const GiCpuAlphaTriangle& c, size_t at) {
    const auto& g = c.grain.grain;
    CastCover out{g.seed, g.cellMetres, g.minDiameter, g.maxDiameter, g.maxHeight, g.minAspect, c.grain.density, g.microShadowStrength, int32_t(g.layoutVersion),
                  v2(c.uv[0]), v2(c.uv[1]), v2(c.uv[2]), c.vertexAlpha[0], c.vertexAlpha[1], c.vertexAlpha[2], c.baseAlpha, c.cutoff, 0, some(c.image), int32_t(at)};
    if (c.image == GiCpuAlphaTriangle::Grain) out.kind = -2;
    if (c.image == GiCpuAlphaTriangle::Relief) out.kind = -3, out.source = some(c.reliefSource);
    return out;
}
} // namespace

CastRows::CastRows(std::span<const GiCpuAlphaTriangle> coverage, std::span<const std::shared_ptr<const GiCpuAlphaImage>> images, size_t reliefSources) {
    if (coverage.size() > GiGpuBvh::kMaxPagedTriangles || images.size() > GiCpuAlphaVisibility::kMaxImages || reliefSources > GiCpuAlphaVisibility::kMaxReliefSources) return;
    for (const auto& image : images) {
        if (!image || image->levels.empty() || image->levels.size() > 13) return;
        pictures.push_back({int32_t(image->filter), image->repeatU, image->repeatV, int32_t(levels.size()), int32_t(image->levels.size())});
        for (const auto& l : image->levels) {
            levels.push_back({int64_t(l.alpha.size()), some(l.width), some(l.height)});
            bytes.push_back(l.alpha);
        }
    }
    for (size_t i = 0; i < coverage.size(); ++i)
        if (coverage[i].image != GiCpuAlphaTriangle::Opaque) covers.push_back(cover(coverage[i], i));
    const SmallMemory memory;
    pictureBytes = nemi_fdg_cast_check(listAs<fl_arr_CastCover>(covers), listAs<fl_arr_CastPicture>(pictures), listAs<fl_arr_CastLevel>(levels), int32_t(reliefSources));
}

void CastRows::add(const macro::RayReliefSource& source, bool wide, std::span<const uint8_t> heights) {
    const auto& t = *source.tile;
    CastRelief r{};
    r.material = macro::flatMaterial(source.material);
    r.picture = {some(t.width), some(t.height), GrainGround_Picture, t.explicitHeight};
    r.bytes = int64_t(heights.size());
    r.wide = wide;
    r.grains = source.mode == macro::RayReliefMode::Composite;
    reliefs.push_back(r);
    bytes.push_back(heights);
}

CastUp CastRows::charts(std::span<const GiGpuBvhTri> triangles, bool whole) const {
    const SmallMemory memory;
    return nemi_fdg_cast_charts(listAs<fl_arr_CastCover>(covers), {reinterpret_cast<GiTri*>(const_cast<GiGpuBvhTri*>(triangles.data())), int64_t(triangles.size())},
                                listAs<fl_arr_CastRelief>(reliefs), whole);
}

std::optional<std::vector<GiGpuBvhNode>> CastRows::nodes(uint32_t magic, size_t triangles, size_t most) const {
    const SmallMemory memory;
    const auto rows = listAs<fl_arr_CastCover>(covers);
    const auto images = listAs<fl_arr_CastPicture>(pictures);
    const auto mips = listAs<fl_arr_CastLevel>(levels);
    const auto ground = listAs<fl_arr_CastRelief>(reliefs);
    const size_t count = 1 + (size_t(nemi_fdg_cast_words(int32_t(triangles), rows, images, mips, ground)) + 3) / 4;
    if (count > most) return {};
    std::vector<GiGpuBvhNode> out(count);
    std::vector<int32_t> starts(bytes.size());
    static_assert(sizeof(GiGpuBvhNode) == 48 && offsetof(GiGpuBvhNode, meta) == 32);
    const fl_arr_int words{reinterpret_cast<int32_t*>(out.data()), int64_t(out.size() * 12)};
    nemi_fdg_cast_write(int32_t(magic), int32_t(triangles), rows, images, mips, ground, words, list(starts));
    for (size_t i = 0; i < bytes.size(); ++i) nemi_fdg_cast_put({const_cast<uint8_t*>(bytes[i].data()), int64_t(bytes[i].size())}, starts[i], words);
    return out;
}

// ---- GiCpuAlphaVisibility.h
struct GiCpuAlphaVisibility::Rows {
    CastRows cast;
    std::vector<int32_t> of; // for each triangle its place in cast.covers, or -1
};

std::optional<GiCpuAlphaVisibility> GiCpuAlphaVisibility::build(std::vector<GiGpuBvhTri> triangles, std::vector<GiCpuAlphaTriangle> coverage,
                                                                std::vector<GiCpuAlphaImage> images, std::vector<macro::RayReliefSource> reliefSources) {
    if (images.size() > kMaxImages) return {};
    std::vector<std::shared_ptr<const GiCpuAlphaImage>> shared;
    shared.reserve(images.size());
    for (auto& image : images) shared.push_back(std::make_shared<const GiCpuAlphaImage>(std::move(image)));
    return buildShared(std::move(triangles), std::move(coverage), std::move(shared), std::move(reliefSources));
}

std::optional<GiCpuAlphaVisibility> GiCpuAlphaVisibility::buildShared(std::vector<GiGpuBvhTri> triangles, std::vector<GiCpuAlphaTriangle> coverage,
                                                                      std::vector<std::shared_ptr<const GiCpuAlphaImage>> images,
                                                                      std::vector<macro::RayReliefSource> reliefSources) {
    if (coverage.size() != triangles.size()) return {};
    CastRows cast(coverage, images, reliefSources.size());
    if (cast.pictureBytes < 0) return {};
    size_t reliefBytes = 0;
    for (const auto& source : reliefSources) {
        if (!macro::validRayReliefSource(source)) return {};
        // Two sources with the same tile are counted twice.
        const size_t size = source.tile->heights.size() * (sizeof(float) + sizeof(float3));
        if (size > kMaxReliefBytes - reliefBytes || size > kMaxAlphaBytes - size_t(cast.pictureBytes) - reliefBytes) return {};
        reliefBytes += size;
        cast.add(source);
    }
    const CastUp up = cast.charts(triangles, true);
    if (!up.good) return {};
    GiCpuAlphaVisibility result;
    std::vector<uint32_t> order;
    result.bvh_ = GiGpuBvh::fromPackedTrianglesWithSourceOrder(std::move(triangles), order);
    std::vector<int32_t> cover(order.size(), -1), of(order.size());
    for (size_t i = 0; i < cast.covers.size(); ++i) cover[size_t(cast.covers[i].at)] = int32_t(i);
    result.coverage_.reserve(order.size());
    for (size_t i = 0; i < order.size(); ++i) {
        result.coverage_.push_back(coverage[order[i]]);
        of[i] = cover[order[i]];
    }
    result.images_ = std::move(images); // the pictures stay where they are
    result.alphaBytes_ = size_t(cast.pictureBytes);
    result.grainPadding_ = up.grains_up;
    result.grainCount_ = size_t(up.grains);
    result.reliefSources_ = std::move(reliefSources);
    result.reliefBytes_ = reliefBytes;
    result.reliefCount_ = size_t(up.reliefs);
    result.reliefPadding_ = up.relief_up;
    result.rows_ = std::make_shared<const Rows>(Rows{std::move(cast), std::move(of)});
    return result;
}

std::optional<size_t> GiCpuAlphaVisibility::validateCoverage(std::span<const GiCpuAlphaTriangle> coverage,
                                                             std::span<const std::shared_ptr<const GiCpuAlphaImage>> images,
                                                             std::span<const macro::RayReliefSource> reliefSources) {
    const CastRows cast(coverage, images, reliefSources.size());
    if (cast.pictureBytes < 0) return {};
    return size_t(cast.pictureBytes);
}

std::optional<GiGpuBvh::RayHit> GiCpuAlphaVisibility::traceWithCone(float3 origin, float3 direction, float limit, float lod, float2 cone) const {
    const float d2 = dot(direction, direction);
    if (!finite(origin) || !finite(direction) || !std::isfinite(limit) || limit <= 0.f || !std::isfinite(lod) || !std::isfinite(d2) || d2 <= 0.f ||
        !std::isfinite(cone.x) || !std::isfinite(cone.y) || cone.x < 0 || cone.y < 0 || ((grainCount_ || reliefCount_) && std::abs(d2 - 1.f) > 1e-3f))
        return {};
    struct Ray {
        const GiCpuAlphaVisibility& self;
        float3 direction;
        float limit;
        float2 cone;
    } ray{*this, direction, limit, cone};
    std::array<int32_t, GiGpuBvh::kGpuStackCapacity> stack;
    const SmallMemory memory;
    const auto& c = rows_->cast;
    const GiHit h = nemi_fdg_cast_trace(
        listAs<fl_arr_GiNode>(bvh_.nodes), listAs<fl_arr_GiTri>(bvh_.triangles), listAs<fl_arr_CastCover>(c.covers), listAs<fl_arr_int>(rows_->of),
        listAs<fl_arr_CastPicture>(c.pictures), listAs<fl_arr_CastLevel>(c.levels), {v3(origin), v3(direction), limit, lod, maxRayPadding(), cone.x, cone.y},
        items(std::span(stack)), {[](void* x, int32_t level, int32_t at) { return int32_t(static_cast<const CastRows*>(x)->bytes[size_t(level)][size_t(at)]); }, const_cast<CastRows*>(&c)},
        {[](void* x, int32_t at, float b, float c, float hit) {
             const Ray& r = *static_cast<Ray*>(x);
             const auto& cov = r.self.coverage_[size_t(at)];
             return macro::rayReliefDistance(r.self.bvh_.triangles[size_t(at)], cov.uv, r.self.reliefSources_[cov.reliefSource], r.direction, b, c, hit, r.limit, r.cone);
         },
         &ray});
    if (h.nodes < 0) throw std::runtime_error("GPU GI BVH stack overflow");
    return GiGpuBvh::RayHit{h.distance, back(h.normal), back(h.color), uint32_t(h.tris), uint32_t(h.nodes)};
}

// ---- LumaGpuAlphaPacket.h
bool LumaGpuAlphaFixedTail::matchesPrefix(std::span<const GiGpuBvhTri> prefix) const noexcept {
    if (prefix.size() != prefixCount_) return false;
    for (const auto& [at, triangle] : grainPrefix_)
        if (at >= prefix.size() || std::memcmp(&triangle, &prefix[at], sizeof(GiGpuBvhTri))) return false;
    return true;
}

std::optional<std::vector<GiGpuBvhNode>> LumaGpuAlphaPacket::packCoverage(std::span<const GiCpuAlphaTriangle> coverage,
                                                                          std::span<const std::shared_ptr<const GiCpuAlphaImage>> images) {
    const CastRows cast(coverage, images, 0);
    if (cast.pictureBytes < 0 || cast.pictureBytes > int64_t(kMaxAlphaBytes)) return {};
    return cast.nodes(kMagic, coverage.size(), kMaxPhysicalNodes);
}

std::optional<LumaGpuAlphaPacket> LumaGpuAlphaPacket::build(const GiCpuAlphaVisibility& source) {
    // Relief needs LumaGpuReliefPacket.h.
    if (!source.reliefSources_.empty() || source.reliefCount_ || !source.triangleCount() || source.alphaBytes_ > kMaxAlphaBytes ||
        !giValidateGpuBvh(source.bvh_, GiGpuBvh::kMaxPagedTriangles).valid || source.coverage_.size() != source.bvh_.triangles.size())
        return {};
    auto tail = packCoverage(source.coverage_, source.images_);
    if (!tail || tail->size() > kMaxPhysicalNodes - source.bvh_.nodes.size()) return {};
    LumaGpuAlphaPacket result;
    result.bvh_ = source.bvh_;
    result.tail_ = std::move(*tail);
    return result;
}

std::optional<LumaGpuAlphaFixedTail> LumaGpuAlphaPacket::buildFixed(std::span<const GiCpuAlphaTriangle> prefixCoverage,
                                                                    std::span<const std::shared_ptr<const GiCpuAlphaImage>> images, size_t total,
                                                                    std::span<const GiGpuBvhTri> prefixGeometry) {
    if (!total || total > GiGpuBvh::kMaxPagedTriangles || prefixCoverage.size() > total ||
        (!prefixGeometry.empty() && prefixGeometry.size() != prefixCoverage.size()))
        return {};
    const CastRows cast(prefixCoverage, images, 0);
    if (cast.pictureBytes < 0 || cast.pictureBytes > int64_t(kMaxAlphaBytes)) return {};
    LumaGpuAlphaFixedTail result;
    for (const auto& c : cast.covers)
        if (c.kind == -2) {
            if (prefixGeometry.empty()) return {};
            result.grainPrefix_.emplace_back(uint32_t(c.at), prefixGeometry[size_t(c.at)]);
        }
    if (!result.grainPrefix_.empty() && !cast.charts(prefixGeometry, false).good) return {};
    auto nodes = cast.nodes(kMagic, total, kMaxPhysicalNodes);
    if (!nodes) return {};
    result.prefixCount_ = prefixCoverage.size();
    result.triangleCount_ = total;
    result.nodes_ = std::move(*nodes);
    return result;
}
} // namespace nemi::render

// ---- MacroUploadedRelief.h
namespace nemi::render::macro {
using namespace lit;

std::shared_ptr<const NormalHeightTile> decodeUploadedMacroHeight(const UploadedMacroHeightGeneration& gen, const MaterialProfile& p) {
    const bool derived = gen.encoding == UploadedMacroHeightEncoding::SignedRG16;
    if (!heightReliefProfileEnabled(p) || (gen.encoding != UploadedMacroHeightEncoding::RedUNorm8 && !derived) || derived == (p.mode == MaterialMode::NormalHeight) ||
        derived != bool(gen.derivation) || !gen.repeat || gen.nearest != derived || gen.width < 2 || gen.height < 2 || gen.width > maxNormalTileSide ||
        gen.height > maxNormalTileSide || gen.channels.size() != size_t(gen.width) * gen.height * (derived ? 2u : 1u))
        return {};
    if (derived && (gen.derivation->tileMetresU != p.tileMetresU || gen.derivation->tileMetresV != p.tileMetresV ||
                    gen.derivation->maxDisplacementMetres != p.maxDisplacementMetres))
        return {};
    auto tile = std::make_shared<NormalHeightTile>();
    tile->width = gen.width;
    tile->height = gen.height;
    tile->explicitHeight = !derived;
    tile->heights.resize(size_t(gen.width) * gen.height);
    tile->normals.assign(tile->heights.size(), float3{0, 0, 1});
    const SmallMemory memory;
    nemi_fdg_cast_heights(listAs<fl_arr_u8>(gen.channels), derived, p.maxDisplacementMetres, listAs<fl_arr_f32>(tile->heights));
    return tile;
}
} // namespace nemi::render::macro
