#include "MeshReduce.h"
#include "generated/nemi_fdg.h"
#include <cstring>
#include <limits>

namespace nemi::fledge {
namespace {
constexpr size_t kMost = size_t(std::numeric_limits<int32_t>::max());

// Frees what the calls of this thread gave, however the scope is left.
struct ThreadMemory {
    ~ThreadMemory() { nemi_fdg_thread_end(); }
};

std::vector<uint32_t> copied(const fl_arr_int& list) {
    std::vector<uint32_t> out(static_cast<size_t>(list.len));
    if (!out.empty()) std::memcpy(out.data(), list.ptr, out.size() * sizeof(uint32_t));
    return out;
}

// Fledge reads this memory in place and the called functions do not write to it.
fl_arr_int view(std::span<const uint32_t> list) {
    return {reinterpret_cast<int32_t*>(const_cast<uint32_t*>(list.data())), int64_t(list.size())};
}

std::vector<float> packed(const float* data, size_t count, size_t stride, size_t width) {
    std::vector<float> out(count * width);
    const auto* bytes = reinterpret_cast<const unsigned char*>(data);
    for (size_t i = 0; i < count; ++i) std::memcpy(&out[i * width], bytes + i * stride, width * sizeof(float));
    return out;
}
} // namespace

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
        points = packed(input.positions, input.vertexCount, input.positionStride, 3);
        positions = points.data();
    }
    const float* attributes = input.attributes;
    if (width && input.attributeStride != width * sizeof(float)) {
        values = packed(input.attributes, input.vertexCount, input.attributeStride, width);
        attributes = values.data();
    }
    const ThreadMemory memory;
    const auto floats = [](const float* data, size_t count) { return fl_arr_f32{const_cast<float*>(data), int64_t(count)}; };
    const fl_arr_Point corners{reinterpret_cast<Point*>(const_cast<float*>(positions)), int64_t(input.vertexCount)};
    const fl_arr_int list = nemi_fdg_mesh_reduce(
        corners, view(input.indices), int32_t(options.targetIndexCount / 3), options.maxError,
        (options.lockBorder ? 1 : 0) | (options.absoluteError ? 2 : 0), floats(attributes, width * input.vertexCount),
        floats(input.weights.data(), width), {&result.error, 1});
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
