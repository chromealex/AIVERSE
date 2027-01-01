#include "Contours.h"
#include "Call.h"
#include <bit>

namespace nemi::fledge {
using namespace detail;

namespace {
// Each outline has three points or more.
constexpr size_t kMostOutlines = 200000 / 3;

fl_arr_u8 bytes(std::string_view text) {
    return {reinterpret_cast<uint8_t*>(const_cast<char*>(text.data())), int64_t(text.size())};
}

void take(FlatOutlines& out, const fl_arr_Flat& points, int32_t ends) {
    static_assert(sizeof(FlatPoint) == sizeof(Flat));
    out.ends.resize(size_t(ends));
    out.points.resize(size_t(points.len));
    if (points.len) std::memcpy(out.points.data(), points.ptr, out.points.size() * sizeof(FlatPoint));
}

template <class Result> Result refused(std::string why) {
    Result out;
    out.failure = std::move(why);
    return out;
}
} // namespace

TextOutlines drawText(const Font& font, std::string_view text, const TextLayout& layout) {
    static_assert(sizeof(TextLayout) == sizeof(Layout));
    if (text.size() > kMost) return refused<TextOutlines>("the text is too long");
    TextOutlines out;
    out.ends.resize(kMostOutlines);
    out.missing.resize(text.size());
    int32_t counts[2]{};
    const ThreadMemory memory;
    fl_arr_Flat made{};
    if (nemi_fdg_text_contours(bytes(font.file_), std::bit_cast<Tables>(font.tables_), bytes(text), std::bit_cast<Layout>(layout),
                               view(out.ends), view(out.missing), {counts, 2}, &made))
        return refused<TextOutlines>(nemi_fdg_error());
    take(out, made, counts[0]);
    out.missing.resize(size_t(counts[1]));
    return out;
}

SvgOutlines drawSvg(std::string_view document, float width, float height, float tolerance) {
    if (document.size() > kMost) return refused<SvgOutlines>("the document is too long");
    SvgOutlines out;
    out.ends.resize(kMostOutlines);
    int32_t counts[7]{};
    const ThreadMemory memory;
    fl_arr_Flat made{};
    if (nemi_fdg_svg_contours({document.data(), int64_t(document.size())}, width, height, tolerance, view(out.ends), {counts, 7}, &made))
        return refused<SvgOutlines>(nemi_fdg_error());
    take(out, made, counts[0]);
    out.foreignObjects = counts[1];
    out.images = counts[2];
    out.texts = counts[3];
    out.uses = counts[4];
    out.lines = counts[5];
    out.unfilled = counts[6];
    return out;
}

} // namespace nemi::fledge
