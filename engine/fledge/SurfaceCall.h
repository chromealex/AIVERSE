#pragma once
// Takes the triangles that a Fledge function makes. Only for the .cpp files of this folder.
#include "Call.h"
#include "Curves.h"
#include <algorithm>

namespace nemi::fledge::detail {

static_assert(sizeof(SurfaceVertex) == sizeof(Vertex));

template<class Out, class List> std::vector<Out> copiedAs(const List& list) {
    std::vector<Out> out(static_cast<size_t>(list.len));
    if (!out.empty()) std::memcpy(out.data(), list.ptr, out.size() * sizeof(Out));
    return out;
}

// `call` gets room for `most` corners, or for as many as Fledge allows, and a place for their number and the vertices.
template<class Call> SurfaceMesh surfaceOf(size_t most, Call call) {
    SurfaceMesh result;
    std::vector<uint32_t> made(std::min<size_t>(most, 1500000));
    int32_t count = 0;
    const ThreadMemory memory;
    fl_arr_Vertex vertices{};
    if (call(view(made), fl_arr_int{&count, 1}, &vertices)) {
        result.failure = nemi_fdg_error();
        return result;
    }
    made.resize(size_t(count));
    result.indices = std::move(made);
    result.vertices = copiedAs<SurfaceVertex>(vertices);
    return result;
}

} // namespace nemi::fledge::detail
