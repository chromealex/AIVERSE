#include "MeshEdit.h"
#include "Call.h"
#include <algorithm>
#include <bit>

namespace nemi::fledge {
using namespace detail;

static_assert(sizeof(EditPlace) == sizeof(Vec3) && sizeof(EditedVertex) == sizeof(Laid));

static fl_arr_Vec3 view(std::span<const EditPlace> list) {
    return {reinterpret_cast<Vec3*>(const_cast<EditPlace*>(list.data())), int64_t(list.size())};
}

// Fledge refuses a result with more corners than this.
static constexpr size_t kMostCorners = 1500000;

template<class Call> static EditedMesh edited(size_t most, Call call) {
    EditedMesh result;
    std::vector<uint32_t> made(std::min(most, kMostCorners));
    int32_t count = 0;
    const ThreadMemory memory;
    fl_arr_Laid vertices{};
    if (call(detail::view(made), fl_arr_int{&count, 1}, &vertices)) {
        result.failure = nemi_fdg_error();
        return result;
    }
    made.resize(size_t(count));
    result.indices = std::move(made);
    result.vertices.resize(size_t(vertices.len));
    if (vertices.len) std::memcpy(result.vertices.data(), vertices.ptr, result.vertices.size() * sizeof(EditedVertex));
    return result;
}

template<class Join> static WeldResult joined(std::span<const EditPlace> places, std::span<const uint32_t> indices, float step, Join join) {
    WeldResult result{std::vector<uint32_t>(places.size()), std::vector<uint32_t>(indices.size())};
    int32_t counts[2]{};
    const ThreadMemory memory;
    join(view(places), detail::view(indices), step, detail::view(result.indices), detail::view(result.kept), {counts, 2});
    result.indices.resize(size_t(counts[0]));
    result.kept.resize(size_t(counts[1]));
    return result;
}

WeldResult weldMesh(std::span<const EditPlace> places, std::span<const uint32_t> indices, float step) {
    return joined(places, indices, step, nemi_fdg_mesh_weld);
}

WeldResult coarsenMesh(std::span<const EditPlace> places, std::span<const uint32_t> indices, float step) {
    return joined(places, indices, step, nemi_fdg_mesh_coarsen);
}

MeshNet connectMesh(std::span<const EditPlace> places, std::span<const uint32_t> indices) {
    MeshNet net;
    net.first.resize(places.size());
    net.point.resize(places.size());
    net.offsets.resize(places.size() + 1);
    net.neighbors.resize(indices.size() * 2);
    net.border.resize(places.size());
    const ThreadMemory memory;
    const fl_arr_Vec3 normals = nemi_fdg_mesh_net(view(places), detail::view(indices), detail::view(net.first), detail::view(net.point),
        detail::view(net.offsets), detail::view(net.neighbors), {net.border.data(), int64_t(net.border.size())});
    const size_t points = size_t(normals.len);
    net.first.resize(points);
    net.offsets.resize(points + 1);
    net.neighbors.resize(net.offsets.back());
    net.border.resize(points);
    net.normals.resize(points);
    if (points) std::memcpy(net.normals.data(), normals.ptr, points * sizeof(EditPlace));
    return net;
}

std::vector<uint32_t> chooseFaces(std::span<const EditPlace> places, std::span<const uint32_t> indices, const FaceChoice& choice) {
    std::vector<uint32_t> chosen(indices.size() / 3);
    const ThreadMemory memory;
    nemi_fdg_mesh_choose(view(places), detail::view(indices), std::bit_cast<Choice>(choice), detail::view(chosen));
    return chosen;
}

EditedMesh solidifyMesh(std::span<const EditPlace> places, std::span<const EditPlace> normals, std::span<const uint32_t> indices, float thickness) {
    // Both surfaces, and two triangles for each open edge.
    return edited(indices.size() * 8, [&](fl_arr_int made, fl_arr_int count, fl_arr_Laid* out) {
        return nemi_fdg_mesh_solidify(view(places), view(normals), detail::view(indices), thickness, made, count, out);
    });
}

EditedMesh extrudeFaces(std::span<const EditPlace> places, std::span<const EditPlace> normals, std::span<const uint32_t> indices,
                        std::span<const uint32_t> chosen, const FacePull& pull) {
    return edited(indices.size() * 7, [&](fl_arr_int made, fl_arr_int count, fl_arr_Laid* out) {
        return nemi_fdg_mesh_extrude(view(places), view(normals), detail::view(indices), detail::view(chosen), std::bit_cast<Pull>(pull), made, count, out);
    });
}

EditedMesh subdivideMesh(std::span<const EditPlace> places, std::span<const uint32_t> indices, int levels) {
    return edited(indices.size() << (2 * levels), [&](fl_arr_int made, fl_arr_int count, fl_arr_Laid* out) {
        return nemi_fdg_mesh_subdivide(view(places), detail::view(indices), levels, made, count, out);
    });
}

} // namespace nemi::fledge
