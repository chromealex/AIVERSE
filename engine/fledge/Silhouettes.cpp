#include "Silhouettes.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {
fl_arr_u8 bytes(std::span<const uint8_t> list) { return {const_cast<uint8_t*>(list.data()), int64_t(list.size())}; }
} // namespace

std::array<uint8_t, 3> borderColor(std::span<const uint8_t> rgba, int width, int height) {
    const ThreadMemory memory;
    const fl_arr_int made = nemi_fdg_border_color(bytes(rgba), width, height);
    std::array<uint8_t, 3> out{};
    for (int64_t i = 0; i < made.len; ++i) out[size_t(i)] = uint8_t(made.ptr[i]);
    return out;
}

MaskBounds cleanMask(std::span<uint8_t> mask, int width, int height, float least, bool largest, bool fillHoles) {
    const ThreadMemory memory;
    int32_t dropped = 0;
    const Bounds b = nemi_fdg_silhouette_clean(bytes(mask), width, height, least, largest, fillHoles, {&dropped, 1});
    return {b.left, b.top, b.right, b.bottom, b.count, dropped};
}

FlatOutlines outlineMask(const MaskView& mask, float height, float tolerance) {
    static_assert(sizeof(FlatPoint) == sizeof(Flat));
    const ThreadMemory memory;
    FlatOutlines out;
    out.ends.resize(4097);
    int32_t count = 0;
    fl_arr_Flat made{};
    if (nemi_fdg_silhouette_outlines(bytes(mask.pixels), mask.width, mask.height, height, tolerance, view(out.ends), {&count, 1}, &made)) {
        FlatOutlines refused;
        refused.failure = nemi_fdg_error();
        return refused;
    }
    out.ends.resize(size_t(count));
    out.points.resize(size_t(made.len));
    if (made.len) std::memcpy(out.points.data(), made.ptr, out.points.size() * sizeof(FlatPoint));
    return out;
}

std::vector<ProfilePoint> turnMask(const MaskView& mask, float height, int samples) {
    static_assert(sizeof(ProfilePoint) == sizeof(Turned));
    const ThreadMemory memory;
    const fl_arr_Turned made = nemi_fdg_silhouette_profile(bytes(mask.pixels), mask.width, mask.height, height, samples);
    std::vector<ProfilePoint> out(size_t(made.len));
    if (made.len) std::memcpy(out.data(), made.ptr, out.size() * sizeof(ProfilePoint));
    return out;
}

std::vector<uint32_t> maskWidths(const MaskView& mask, int count) {
    const ThreadMemory memory;
    return copied(nemi_fdg_silhouette_widths(bytes(mask.pixels), mask.width, mask.height, count));
}

} // namespace nemi::fledge
