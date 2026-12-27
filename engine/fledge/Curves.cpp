#include "Curves.h"
#include "Call.h"
#include <algorithm>
#include <bit>

namespace nemi::fledge {
using namespace detail;

static_assert(sizeof(EditPlace) == sizeof(Vec3) && sizeof(FlatPoint) == sizeof(Flat));
static_assert(sizeof(SurfaceVertex) == sizeof(Vertex) && sizeof(LoftSection) == sizeof(Section));

// Fledge refuses a result with more than this.
static constexpr size_t kMostSamples = 4096, kMostCorners = 1500000;

static fl_arr_Vec3 view(std::span<const EditPlace> list) {
    return {reinterpret_cast<Vec3*>(const_cast<EditPlace*>(list.data())), int64_t(list.size())};
}

static fl_arr_Flat view(std::span<const FlatPoint> list) {
    return {reinterpret_cast<Flat*>(const_cast<FlatPoint*>(list.data())), int64_t(list.size())};
}

template<class Out, class List> static std::vector<Out> copied(const List& list) {
    std::vector<Out> out(static_cast<size_t>(list.len));
    if (!out.empty()) std::memcpy(out.data(), list.ptr, out.size() * sizeof(Out));
    return out;
}

CurveResult drawCurve(std::span<const EditPlace> points, const CurveStyle& style) {
    CurveResult result;
    result.lengths.resize(kMostSamples + 1);
    const ThreadMemory memory;
    fl_arr_Vec3 made{};
    if (nemi_fdg_curve(view(points), std::bit_cast<::CurveStyle>(style), detail::view(result.lengths), &made)) return {{}, {}, nemi_fdg_error()};
    result.points = copied<EditPlace>(made);
    result.lengths.resize(result.points.size() + (style.closed ? 1 : 0));
    return result;
}

// A grid of `rings` times `across` points with two ends has at most this many corners.
template<class Call> static SurfaceMesh surface(size_t rings, size_t across, Call call) {
    SurfaceMesh result;
    std::vector<uint32_t> made(std::min(rings * across * 6 + across * 6 + 12, kMostCorners));
    int32_t count = 0;
    const ThreadMemory memory;
    fl_arr_Vertex vertices{};
    if (call(detail::view(made), fl_arr_int{&count, 1}, &vertices)) {
        result.failure = nemi_fdg_error();
        return result;
    }
    made.resize(size_t(count));
    result.indices = std::move(made);
    result.vertices = copied<SurfaceVertex>(vertices);
    return result;
}

SurfaceMesh sweepOutline(std::span<const FlatPoint> outline, std::span<const EditPlace> path, std::span<const float> lengths, const SweepStyle& style) {
    return surface(path.size(), outline.size(), [&](fl_arr_int made, fl_arr_int count, fl_arr_Vertex* out) {
        return nemi_fdg_sweep(view(outline), view(path), detail::view(lengths), std::bit_cast<Sweep>(style), made, count, out);
    });
}

SurfaceMesh loftOutlines(std::span<const FlatPoint> outlines, std::span<const LoftSection> sections, const LoftStyle& style) {
    return surface(sections.size() * size_t(style.steps), size_t(style.samples), [&](fl_arr_int made, fl_arr_int count, fl_arr_Vertex* out) {
        return nemi_fdg_loft(view(outlines), {reinterpret_cast<Section*>(const_cast<LoftSection*>(sections.data())), int64_t(sections.size())},
                             std::bit_cast<Loft>(style), made, count, out);
    });
}

SurfaceMesh turnOutline(std::span<const FlatPoint> outline, const LatheStyle& style) {
    return surface(size_t(style.segments) + 1, outline.size() + 2, [&](fl_arr_int made, fl_arr_int count, fl_arr_Vertex* out) {
        return nemi_fdg_lathe(view(outline), std::bit_cast<Lathe>(style), made, count, out);
    });
}

} // namespace nemi::fledge
