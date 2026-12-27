#include "MeshReduce.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

MeshReduceResult reduceMesh(const MeshReduceInput& input, const MeshReduceOptions& options) {
    MeshReduceResult result;
    const size_t width = input.weights.size();
    if (input.indices.size() % 3 || input.indices.size() > kMost || input.vertexCount > kMost ||
        (width && input.vertexCount > kMost / width) || (input.vertexCount && !input.positions) ||
        (width && input.vertexCount && !input.attributes)) {
        result.failure = "invalid mesh";
        return result;
    }
    for (uint32_t i : input.indices)
        if (i >= input.vertexCount) {
            result.failure = "an index is not a vertex of the mesh";
            return result;
        }
    std::vector<float> points, values;
    const float* positions = input.positions;
    if (input.positionStride != 3 * sizeof(float)) {
        append(points, input.positions, input.vertexCount, input.positionStride, 3);
        positions = points.data();
    }
    const float* attributes = input.attributes;
    if (width && input.attributeStride != width * sizeof(float)) {
        append(values, input.attributes, input.vertexCount, input.attributeStride, width);
        attributes = values.data();
    }
    const ThreadMemory memory;
    const fl_arr_decimate_Point corners{reinterpret_cast<decimate_Point*>(const_cast<float*>(positions)), int64_t(input.vertexCount)};
    const fl_arr_int list = nemi_fdg_mesh_reduce(
        corners, view(input.indices), int32_t(options.targetIndexCount / 3), options.maxError,
        (options.lockBorder ? 1 : 0) | (options.absoluteError ? 2 : 0), view(std::span(attributes, width * input.vertexCount)),
        view(input.weights), {&result.error, 1});
    if (const char* error = nemi_fdg_error()) {
        result.failure = error;
        result.error = 0;
        return result;
    }
    result.indices = copied(list);
    return result;
}

std::vector<uint32_t> orderTriangles(std::span<const uint32_t> indices, size_t vertexCount) {
    std::vector<uint32_t> same(indices.begin(), indices.end());
    if (indices.size() % 3 || indices.size() > kMost || vertexCount > kMost) return same;
    for (uint32_t i : indices)
        if (i >= vertexCount) return same;
    const ThreadMemory memory;
    const fl_arr_int list = nemi_fdg_triangle_order(view(indices), int32_t(vertexCount));
    return nemi_fdg_error() ? same : copied(list);
}

} // namespace nemi::fledge
