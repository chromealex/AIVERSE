#include "LiveForest.h"
#include "Call.h"
#include <algorithm>
#include <bit>

namespace nemi::fledge {
using namespace detail;

render::mat4 LivingShape::frame(render::float3 at, render::float3 scale) const {
    render::mat4 out;
    const render::float3 sides[] = {right * scale.x, up * scale.y, ahead * scale.z, at};
    for (int i = 0; i < 4; ++i) {
        out.at(0, i) = sides[i].x;
        out.at(1, i) = sides[i].y;
        out.at(2, i) = sides[i].z;
    }
    return out;
}

std::vector<LivingShape> forestShapes(std::span<const LivingPlant> plants, float flora) {
    const EditorMemory memory;
    return copiedAs<LivingShape>(nemi_editor_fdg_forest_shapes(items(plants), flora));
}

std::vector<LivingCorner> forestCorners(std::span<const LivingPlant> plants, float flora) {
    const EditorMemory memory;
    return copiedAs<LivingCorner>(nemi_editor_fdg_forest_corners(items(plants), flora));
}

std::vector<LivingPick> forestPlan(const render::Camera& camera, float aspect, float inner, std::span<const LivingPlant> plants,
                                   std::span<const LivingChunk> chunks, float flora, int plantBytes, int chunkBytes) {
    struct {
        render::float3 eye, target, ahead;
        float inner, distance;
        int32_t flat;
    } view{camera.eye(), camera.target, render::normalize(camera.target - camera.eye()), inner, camera.distance, camera.ortho};
    const auto clip = camera.proj(aspect, false) * camera.view();
    const EditorMemory memory;
    return copiedAs<LivingPick>(nemi_editor_fdg_forest_plan(items(std::span(clip.m)), value(view), items(plants), items(chunks), flora,
                                                            plantBytes, chunkBytes));
}

std::vector<float> forestFades(std::span<const LivingFade> plants, float step, bool jumps, int most) {
    const EditorMemory memory;
    return copiedAs<float>(nemi_editor_fdg_forest_fades(items(plants), step, jumps, most));
}

LivingSeason forestSeason(int64_t foliage, std::optional<int64_t> season, bool evergreen) {
    const auto small = [](int64_t x) { return int32_t(std::clamp<int64_t>(x, INT32_MIN, INT32_MAX)); };
    const BriefEditorMemory memory;
    return std::bit_cast<LivingSeason>(nemi_editor_fdg_forest_season(small(foliage), small(season.value_or(0)), season.has_value(), evergreen));
}

render::float4 forestLeaves(render::float4 color, LivingSeason season, bool evergreen) {
    const BriefEditorMemory memory;
    return std::bit_cast<render::float4>(nemi_editor_fdg_forest_leaves(value(color), value(season), evergreen));
}

LivingSway forestSway(double x, double z, uint64_t tick, uint64_t key) {
    const BriefEditorMemory memory;
    return std::bit_cast<LivingSway>(nemi_editor_fdg_forest_sway(x, z, int32_t(tick % 7680), int32_t(key % 1000)));
}

std::optional<render::mat4> forestTrunk(const LivingTrunk& trunk) {
    const BriefEditorMemory memory;
    const auto made = nemi_editor_fdg_forest_trunk(value(trunk));
    if (made.len != 12) return {};
    render::mat4 out;
    for (int i = 0; i < 9; ++i) out.at(i / 3, i % 3) = made.ptr[i];
    for (int i = 0; i < 3; ++i) out.at(i, 3) = made.ptr[9 + i];
    return out;
}

uint32_t forestRoots(int64_t depth, int64_t exposed) {
    const BriefEditorMemory memory;
    return uint32_t(nemi_editor_fdg_forest_roots(depth, exposed));
}
} // namespace nemi::fledge
