#include "Bevel.h"
#include "Call.h"
#include <algorithm>
#include <bit>

namespace nemi::fledge {
using namespace detail;

BevelResult bevelMesh(std::span<const BevelPlace> places, std::span<const float> uv, std::span<const uint32_t> indices, const BevelStyle& style) {
    BevelResult result;
    // Each edge gives two triangles a segment, and as many corners again to the patches at its ends. Fledge refuses more
    // than the last number.
    const size_t most = std::min<size_t>(indices.size() + indices.size() * 6 * size_t(std::max(style.segments, 1)), 1500000);
    std::vector<uint32_t> made(most);
    int32_t count = 0;
    static_assert(sizeof(BevelPlace) == sizeof(Vec3) && sizeof(BevelVertex) == sizeof(Vertex));
    const ThreadMemory memory;
    fl_arr_Vertex vertices{};
    if (nemi_fdg_bevel({reinterpret_cast<Vec3*>(const_cast<BevelPlace*>(places.data())), int64_t(places.size())}, view(uv), view(indices),
                       std::bit_cast<Style>(style), view(made), {&count, 1}, &vertices)) {
        result.failure = nemi_fdg_error();
        return result;
    }
    made.resize(size_t(count));
    result.indices = std::move(made);
    result.vertices.resize(size_t(vertices.len));
    if (vertices.len) std::memcpy(result.vertices.data(), vertices.ptr, result.vertices.size() * sizeof(BevelVertex));
    return result;
}

} // namespace nemi::fledge
