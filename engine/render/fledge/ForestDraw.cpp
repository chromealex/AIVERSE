// How trees are drawn and how far wind bends them: engine/fledge/forest_draw.fdg, wind_sway.fdg.
#include "engine/fledge/Call.h"
#include "engine/render/TerraWeaveForestDraw.h"
#include "engine/render/TerraWeaveVertexWind.h"
#include <array>
#include <bit>
#include <cstring>
#include <stdexcept>

namespace nemi {
namespace {
using fledge::detail::items;
using fledge::detail::SmallMemory;
using fledge::detail::ThreadMemory;

::SceneAir air(const render::wind::SceneWind& w) { return {.x = w.x, .z = w.z, .seconds = w.seconds, .gust = w.gust, .bends = w.metresPerMps}; }
::ForestWind blows(const terraweave::ForestWindState& w) { return std::bit_cast<::ForestWind>(w); }
fl_arr_int points(const terraweave::ForestWindField* f) {
    static_assert(sizeof(terraweave::ForestWindSample) == 3 * sizeof(int32_t));
    if (!f) return {nullptr, 0};
    return {reinterpret_cast<int32_t*>(const_cast<terraweave::ForestWindSample*>(f->samples.data())), int64_t(3 * f->samples.size())};
}
fl_arr_u64 words(std::span<const terraweave::FoliageInstance> plants) { // rows as engine/world/fledge/ForestView.cpp checks them
    static_assert(sizeof(terraweave::FoliageInstance) == 96);
    return {reinterpret_cast<uint64_t*>(const_cast<terraweave::FoliageInstance*>(plants.data())), int64_t(12 * plants.size())};
}
render::float4 four(const ::vec4& v) { return {v.x, v.y, v.z, v.w}; }
} // namespace

namespace render::wind {
WindDrawParams windRigParamsForDraw(const SceneWind& w, const mat4& world) {
    const ::vec4 p = nemi_fdg_sway_parts(air(w), {world.at(0, 0), world.at(1, 0), world.at(2, 0)}, {world.at(0, 2), world.at(1, 2), world.at(2, 2)});
    WindDrawParams out;
    out.windX = p.x, out.windZ = p.y, out.phase = p.z, out.gust = p.w;
    return out;
}
float windRigMaxOffsetMetres(const WindDrawParams& w) { return nemi_fdg_sway_farthest(w.windX, w.windZ); }
} // namespace render::wind

namespace terraweave {
render::float4 horizonExactFieldVertexParameters(const ForestWindState& policy, uint64_t tick) { return four(nemi_fdg_sway_far_forest(blows(policy), tick)); }
render::float4 canopyWindVertexParameters(const ForestWindState& wind, uint64_t tick, float yawRadians, float strength) {
    return four(nemi_fdg_sway_crown(blows(wind), tick, yawRadians, strength));
}

void planForestDraws(const FloraBatch& batch, const ForestDrawView& v, bool leaves, ForestDrawList& out) {
    enum { NUMBERS = 23, WHOLE = 5, IDS = 2 }; // rows of forest_draw.fdg
    const size_t n = batch.instances.size();
    std::vector<float> numbers(n * NUMBERS);
    std::vector<int32_t> whole(n * WHOLE);
    std::vector<uint64_t> ids(n * IDS);
    ::ForestShot shot{.x = v.origin.x, .y = v.origin.y, .z = v.origin.z, .cx = v.camera ? v.camera->x : v.origin.x, .cz = v.camera ? v.camera->z : v.origin.z,
        .tick = v.tick, .from = v.fromCm, .end = v.endCm, .level = int32_t(batch.lod), .how = 0, .bends = v.bends};
    shot.how = int(v.camera.has_value()) | int(v.field != nullptr) << 1 | int(v.parts) << 2 | int(v.crowns) << 3 | int(leaves) << 4;
    ::WindGrid grid{};
    if (v.field) grid = {.x = v.field->originXcm, .z = v.field->originZcm, .wide = v.field->spacingCm, .columns = int32_t(v.field->columns), .rows = int32_t(v.field->rows)};
    ThreadMemory memory;
    out.fault = 0;
    const int fine = nemi_fdg_forest_draws(words(batch.instances), batch.speciesId, shot, blows(v.wind), blows(v.atEye), grid, points(v.field),
                                           items(std::span(numbers)), items(std::span(whole)), items(std::span(ids)), {&out.fault, 1});
    out.draws.resize(size_t(fine));
    for (size_t i = 0; i < size_t(fine); ++i) {
        const float* f = &numbers[i * NUMBERS];
        const int32_t* w = &whole[i * WHOLE];
        ForestDrawNumbers& d = out.draws[i];
        std::memcpy(d.world.m, f, sizeof d.world.m);
        d.vertexParameters = {f[16], f[17], f[18], f[19]};
        d.maxVertexOffsetMetres = f[20], d.brightness = f[21], d.useVertexParameters = f[22] != 0;
        d.wind = v.wind;
        d.wind.xCmPerSec = w[0], d.wind.zCmPerSec = w[1], d.wind.gustPermille = uint32_t(w[2]);
        d.blows = w[3] != 0, d.bare = w[4] != 0;
        d.id = ids[i * IDS], d.rootId = ids[i * IDS + 1];
    }
}
void ForestDrawList::check() const {
    if (fault == 1) throw std::invalid_argument("TerraWeave invalid forest instance");
    if (fault) throw std::out_of_range("TerraWeave forest instance extent");
}
render::mat4 forestTreeUpright(const FoliageInstance& tree, ForestRenderOriginCm origin) {
    ::ForestShot shot{};
    shot.x = origin.x, shot.y = origin.y, shot.z = origin.z;
    render::mat4 out;
    nemi_fdg_forest_upright(words(std::span(&tree, 1)), 0, shot, {out.m, 16});
    return out;
}
void poseForestBranches(std::span<const std::pair<int32_t, int32_t>> order, std::span<const render::float3> starts, const FoliageInstance& tree,
                        const ForestWindState& wind, uint64_t tick, TreeLOD lod, std::vector<render::mat4>& pose) {
    static_assert(sizeof(order[0]) == 2 * sizeof(int32_t) && sizeof(render::float3) == 3 * sizeof(float) && sizeof(render::mat4) == 16 * sizeof(float));
    ThreadMemory memory;
    nemi_fdg_forest_branches({reinterpret_cast<int32_t*>(const_cast<std::pair<int32_t, int32_t>*>(order.data())), int64_t(2 * order.size())},
                             {const_cast<float*>(reinterpret_cast<const float*>(starts.data())), int64_t(3 * starts.size())}, tree.key, tree.speciesId, tick,
                             blows(wind), int(lod), {reinterpret_cast<float*>(pose.data()), int64_t(16 * pose.size())});
}
uint32_t shownRootTier(bool visible, uint32_t exposedCm, uint32_t depthCm) { return uint32_t(nemi_fdg_forest_roots_shown(visible, exposedCm, depthCm)); }
bool tintCanopy(render::float4& colour, const CanopyPhenology& season, uint32_t coverPermille) {
    int32_t tint[] = {int32_t(season.tintRPermille), int32_t(season.tintGPermille), int32_t(season.tintBPermille)};
    float c[] = {colour.x, colour.y, colour.z, colour.w};
    const bool thin = nemi_fdg_forest_coloured({c, 4}, {tint, 3}, int32_t(coverPermille));
    colour = {c[0], c[1], c[2], c[3]};
    return thin;
}
ForestCameraCm forestCameraCm(render::float3 camera, ForestRenderOriginCm origin) {
    int64_t from[] = {origin.x, origin.z}, out[2] = {};
    const auto far = [](int64_t v) { return v < -kWorldLimitCm || v > kWorldLimitCm; };
    if (!nemi_fdg_forest_eye(camera.x, camera.z, {far(from[0]) || far(from[1]) ? out : from, 2}, {out, 2}))
        throw std::out_of_range("TerraWeave forest camera extent");
    if (far(from[0]) || far(from[1])) throw std::out_of_range("TerraWeave forest origin");
    return {out[0], out[1]};
}
std::optional<double> forestWorldWind(const render::wind::SceneWind& scene, const ForestWindState& wind, const ForestWindField* field, float bends) {
    const double most = nemi_fdg_forest_strongest(air(scene), blows(wind), points(field), field != nullptr, bends);
    return most < 0 ? std::nullopt : std::optional(most);
}
std::optional<float> forestSpeciesRadius(std::span<const render::SunVsmWorldBounds> boxes) {
    std::vector<float> rows;
    for (const auto& b : boxes) rows.insert(rows.end(), {b.lo.x, b.lo.y, b.lo.z, b.hi.x, b.hi.y, b.hi.z});
    SmallMemory memory;
    const float r = nemi_fdg_forest_radius(items(std::span(rows)), render::kSunVsmFiniteWorldLimit);
    return r < 0 ? std::nullopt : std::optional(r);
}

std::optional<std::vector<render::SunVsmWorldBounds>> forestSunVsmOmittedBounds(const ForestSunVsmCoverage& c, uint64_t currentPublication,
                                                                                ForestRenderOriginCm origin, const std::vector<FloraBatch>& batches) {
    if (!currentPublication || c.publication != currentPublication || c.origin.x != origin.x || c.origin.y != origin.y || c.origin.z != origin.z ||
        c.occupied.size() > kForestSunVsmMaxChunks || c.residentChunks.size() > c.occupied.size() || batches.size() > 512)
        return std::nullopt;
    std::vector<uint64_t> squares, keys, groups, drawn;
    for (const auto& chunk : c.occupied) {
        if (!chunk.bounds.valid() || keys.size() + 2 * chunk.placements.size() > 2 * kForestSunVsmMaxOccupancy) return std::nullopt;
        squares.insert(squares.end(), {chunk.chunkId, uint64_t(chunk.placements.size())});
        for (const auto& [species, key] : chunk.placements) keys.insert(keys.end(), {uint64_t(species), key});
    }
    for (const auto& batch : batches) {
        if (drawn.size() + 2 * batch.instances.size() > 1024) return std::nullopt;
        groups.insert(groups.end(), {uint64_t(batch.speciesId), uint64_t(batch.instances.size())});
        for (const auto& v : batch.instances) drawn.insert(drawn.end(), {uint64_t(v.speciesId), v.key});
    }
    ThreadMemory memory;
    const auto list = nemi_fdg_forest_left_out(items(std::span(squares)), items(std::span(c.residentChunks)), items(std::span(keys)), items(std::span(groups)),
                                               items(std::span(drawn)));
    if (list.len && list.ptr[0] < 0) return std::nullopt;
    std::vector<render::SunVsmWorldBounds> out;
    for (int64_t i = 0; i < list.len; ++i) out.push_back(c.occupied[size_t(list.ptr[i])].bounds);
    return out;
}
} // namespace terraweave
} // namespace nemi
