// Calls engine/fledge/scene_groups.fdg.
#include "engine/render/SceneGroups.h"
#include "engine/fledge/Call.h"
#include <stdexcept>

namespace nemi::render {
using namespace fledge::detail;
namespace {
static_assert(sizeof(SceneBounds) == sizeof(SceneBox) && sizeof(ModelVertex) == sizeof(DraftVertex));
vec3 flat(float3 v) { return {v.x, v.y, v.z}; }
Items numbers(std::span<const uint32_t> from) { return items(std::span(reinterpret_cast<const int32_t*>(from.data()), from.size())); }
} // namespace

SceneBounds sceneBounds(const mat4& world, float3 low, float3 high) {
    const SceneBox b = nemi_fdg_scene_box(value(world), flat(low), flat(high));
    return {{b.low.x, b.low.y, b.low.z}, {b.high.x, b.high.y, b.high.z}};
}

std::vector<SceneGroupPlan> planSceneGroups(std::span<const SceneBounds> boxes, std::span<const float3> places) {
    if (boxes.size() != places.size()) throw std::invalid_argument("scene groups: a place for each box");
    std::vector<SceneBounds> around(boxes.size() * 2 + 1);
    std::vector<SceneGroupPlan> out;
    const ThreadMemory memory;
    const fl_arr_int rows = nemi_fdg_scene_groups(items(boxes), items(places), items(std::span(around)));
    for (int64_t at = 0; at + 3 <= rows.len;) {
        SceneGroupPlan& g = out.emplace_back();
        g.left = rows.ptr[at], g.right = rows.ptr[at + 1];
        const int32_t* ids = rows.ptr + at + 3;
        g.ids.assign(ids, ids + rows.ptr[at + 2]);
        g.bounds = around[out.size() - 1];
        at += 3 + rows.ptr[at + 2];
    }
    return out;
}

void joinSceneTriangles(const mat4& world, std::span<const ModelVertex> vertices, std::span<const uint32_t> sides, std::vector<ModelVertex>& to, std::vector<uint32_t>& toSides) {
    const size_t first = to.size(), firstSide = toSides.size();
    to.resize(first + std::min(vertices.size(), sides.size()));
    toSides.resize(firstSide + sides.size());
    int count;
    {
        const ThreadMemory memory;
        count = nemi_fdg_scene_join(value(world), items(vertices), numbers(sides), int(first), items(std::span(to).subspan(first)), numbers(std::span(toSides).subspan(firstSide)));
    }
    if (count < 0) throw std::runtime_error("scene groups: a triangle names a vertex that is not there");
    to.resize(first + size_t(count));
}

void joinSceneParts(std::vector<uint32_t>& sides, std::vector<Primitive>& parts, size_t materials) {
    std::vector<int> rows, starts(materials + 1);
    for (const auto& p : parts) rows.insert(rows.end(), {p.material, int(p.firstIndex), int(p.indexCount)});
    std::vector<uint32_t> out(sides.size());
    {
        const ThreadMemory memory;
        nemi_fdg_scene_by_material(numbers(sides), items(std::span(rows)), items(std::span(starts)), numbers(out));
    }
    sides = std::move(out);
    sides.resize(size_t(starts.back()));
    parts.clear();
    for (size_t m = 0; m < materials; ++m) {
        if (starts[m + 1] == starts[m]) continue;
        Primitive& p = parts.emplace_back();
        p.material = int(m), p.firstIndex = uint32_t(starts[m]), p.indexCount = uint32_t(starts[m + 1] - starts[m]);
    }
}

size_t sceneDraws(std::span<int> parts) {
    const ThreadMemory memory;
    return size_t(nemi_fdg_scene_draws(items(parts)));
}

float sceneStretch(const mat4& m) {
    const SmallMemory memory;
    return nemi_fdg_scene_stretch(value(m));
}

bool sceneFar(const SceneView& v, float3 low, float3 high, float largest, float error, float most) {
    return nemi_fdg_scene_far(value(v.clip), flat(low), flat(high), error, float(v.width), float(v.height), v.zeroToOne, largest, most);
}

float sceneErrorScale(float scale, uint64_t drawn, uint64_t wanted) { return nemi_fdg_scene_error_scale(scale, double(drawn), double(wanted)); }
} // namespace nemi::render
