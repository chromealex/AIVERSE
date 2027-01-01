#include "MeshField.h"
#include "engine/fledge/Call.h"
#include <algorithm>

namespace nemi::fledge {
using namespace detail;

namespace {
void say(void* host, fl_str line) { *static_cast<std::string*>(host) = text(line); }

struct Given {
    std::array<float, 16> turn;
    Place place{};
    std::string problem;
    explicit Given(const render::mat4& from) {
        for (int r = 0; r < 4; ++r)
            for (int c = 0; c < 4; ++c) turn[size_t(r * 4 + c)] = from.at(r, c);
    }
    fl_fn_str__void told() { return {say, &problem}; }
    MeshField where() const { return {{place.low.x, place.low.y, place.low.z}, place.step, uint32_t(place.size), {}}; }
};
}

bool bakeMeshField(std::span<const render::float3> points, std::span<const uint32_t> corners, uint32_t dimension,
                   const render::mat4& transform, MeshField& out, std::string& error, uint64_t* work, uint64_t most) {
    const ThreadMemory memory;
    Given given(transform);
    int64_t done = 0;
    const auto values = nemi_fdg_mesh_field(items(points), view(corners), int32_t(std::min(dimension, 100000u)), items(std::span(given.turn)),
        int64_t(std::min<uint64_t>(most, INT64_MAX)), {&given.place, 1}, {&done, 1}, given.told());
    if (work) *work = uint64_t(done);
    error = given.problem;
    if (!error.empty()) return false;
    out = given.where();
    out.samples = copiedAs<float>(values);
    return true;
}

double meshFieldNear(float spacing) { return nemi_fdg_mesh_field_near(spacing); }

bool meshFieldRows(std::span<const render::float3> points, std::span<const uint32_t> corners, uint32_t dimension,
                   const render::mat4& transform, MeshField& out, MeshFieldRows& rows, std::string& error) {
    const ThreadMemory memory;
    Given given(transform);
    std::vector<uint32_t> order(corners.size() / 3);
    std::vector<float> triangles(order.size() * 40);
    const auto nodes = nemi_fdg_mesh_field_rows(items(points), view(corners), int32_t(std::min(dimension, 100000u)), items(std::span(given.turn)),
        {&given.place, 1}, view(order), items(std::span(triangles)), given.told());
    error = given.problem;
    if (!error.empty()) return false;
    out = given.where();
    rows = {copiedAs<BoxNode>(nodes), std::move(order), std::move(triangles)};
    return true;
}

std::vector<BoxNode> boxNodes(std::span<const render::float3> low, std::span<const render::float3> high, std::vector<uint32_t>& order) {
    const ThreadMemory memory;
    order.assign(low.size(), 0);
    return copiedAs<BoxNode>(nemi_fdg_box_nodes(items(low), items(high), view(order)));
}

} // namespace nemi::fledge
