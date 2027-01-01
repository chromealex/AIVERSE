#include "Shapes.h"
#include "SurfaceCall.h"
#include <bit>
#include <numeric>

namespace nemi::fledge {
using namespace detail;

static_assert(sizeof(EditPlace) == sizeof(Vec3) && sizeof(FullVertex) == sizeof(Full));

static fl_arr_Vec3 view(std::span<const EditPlace> list) {
    return {reinterpret_cast<Vec3*>(const_cast<EditPlace*>(list.data())), int64_t(list.size())};
}

static fl_arr_Full view(std::span<const FullVertex> list) {
    return {reinterpret_cast<Full*>(const_cast<FullVertex*>(list.data())), int64_t(list.size())};
}

static Vec3 vec(EditPlace p) {
    return {p.x, p.y, p.z};
}

// These functions of Fledge cannot fail.
template<class Call> static SurfaceMesh shape(size_t squares, Call call) {
    return surfaceOf(squares * 6, [&](fl_arr_int made, fl_arr_int count, fl_arr_Vertex* out) {
        *out = call(made, count);
        return 0;
    });
}

SurfaceMesh makeBox(EditPlace size, float bevel, int steps) {
    return shape(size_t(steps) * size_t(steps) * 6, [&](fl_arr_int made, fl_arr_int count) { return nemi_fdg_box(vec(size), bevel, steps, made, count); });
}

SurfaceMesh makeBall(float radius, int rings, int segments) {
    return shape(size_t(rings) * size_t(segments), [&](fl_arr_int made, fl_arr_int count) { return nemi_fdg_ball(radius, rings, segments, made, count); });
}

SurfaceMesh makeDrum(float bottom, float top, float height, int segments) {
    return shape(size_t(segments) * 3, [&](fl_arr_int made, fl_arr_int count) { return nemi_fdg_drum(bottom, top, height, segments, made, count); });
}

SurfaceMesh divideMesh(std::span<const EditPlace> places, std::span<const uint32_t> indices, int levels) {
    return surfaceOf(indices.size() << (2 * levels), [&](fl_arr_int made, fl_arr_int count, fl_arr_Vertex* out) {
        return nemi_fdg_mesh_divide(view(places), detail::view(indices), levels, made, count, out);
    });
}

SurfaceMesh chamferMesh(std::span<const EditPlace> places, std::span<const uint32_t> indices, float amount) {
    SurfaceMesh result;
    const ThreadMemory memory;
    fl_arr_Vertex vertices{};
    if (nemi_fdg_mesh_chamfer(view(places), detail::view(indices), amount, &vertices)) {
        result.failure = nemi_fdg_error();
        return result;
    }
    result.vertices = copiedAs<SurfaceVertex>(vertices);
    result.indices.resize(result.vertices.size());
    std::iota(result.indices.begin(), result.indices.end(), 0u);
    return result;
}

void moveMesh(std::span<FullVertex> vertices, EditPlace by, EditPlace angles, EditPlace scale) {
    const ThreadMemory memory;
    nemi_fdg_mesh_move(view(vertices), vec(by), vec(angles), vec(scale));
}

void repeatMesh(std::span<FullVertex> vertices, std::span<uint32_t> indices, size_t vertexCount, size_t indexCount, const MeshCopies& copies) {
    const ThreadMemory memory;
    nemi_fdg_mesh_repeat(view(vertices), detail::view(indices), int32_t(vertexCount), int32_t(indexCount), std::bit_cast<Copies>(copies));
}

void shadeMesh(std::span<FullVertex> vertices, std::span<const uint32_t> indices) {
    const ThreadMemory memory;
    nemi_fdg_mesh_shade(view(vertices), detail::view(indices));
}

void atlasMesh(std::span<const FullVertex> vertices, std::span<const uint32_t> indices, float gap, std::span<FullVertex> out) {
    const ThreadMemory memory;
    nemi_fdg_mesh_atlas(view(vertices), detail::view(indices), gap, view(out));
}

void projectMesh(std::span<FullVertex> vertices, Projection way, float scale) {
    const ThreadMemory memory;
    nemi_fdg_mesh_project(view(vertices), int32_t(way), scale);
}

FitShape fitShape(std::span<const EditPlace> points, std::span<const EditPlace, 3> axes) {
    const ThreadMemory memory;
    return std::bit_cast<FitShape>(nemi_fdg_fit(view(points), view(axes)));
}

double volumeOf(std::span<const EditPlace> points) {
    const ThreadMemory memory;
    return nemi_fdg_volume(view(points));
}

} // namespace nemi::fledge
