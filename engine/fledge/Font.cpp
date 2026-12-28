#include "Font.h"
#include "Call.h"

namespace nemi::fledge {
namespace {

fl_arr_u8 bytes(std::string_view file) {
    return {reinterpret_cast<uint8_t*>(const_cast<char*>(file.data())), int64_t(file.size())};
}

Tables tables(const std::array<int32_t, 25>& numbers) {
    static_assert(sizeof(numbers) == sizeof(Tables));
    Tables out;
    std::memcpy(&out, numbers.data(), sizeof out);
    return out;
}

FontLines linesOf(const Lines& l) { return {l.ascent, l.descent, l.gap}; }

} // namespace

bool Font::open(std::string_view file, int index) {
    detail::ThreadMemory memory;
    Tables found{};
    if (file.size() > detail::kMost || nemi_fdg_font_open(bytes(file), index, &found) != 0) return false;
    file_ = file;
    std::memcpy(tables_.data(), &found, sizeof found);
    em_ = nemi_fdg_font_em(bytes(file_), found);
    return true;
}

int Font::glyph(uint32_t character) const {
    if (character > 0x10ffff) return 0;
    detail::ThreadMemory memory;
    return nemi_fdg_font_glyph(bytes(file_), tables(tables_), int32_t(character));
}

FontSpace Font::space(int glyph) const {
    detail::ThreadMemory memory;
    const Space s = nemi_fdg_font_space(bytes(file_), tables(tables_), glyph);
    return {s.advance, s.bearing};
}

int Font::kern(int a, int b) const {
    detail::ThreadMemory memory;
    return nemi_fdg_font_kern(bytes(file_), tables(tables_), a, b);
}

FontLines Font::lines() const {
    detail::ThreadMemory memory;
    return linesOf(nemi_fdg_font_lines(bytes(file_), tables(tables_), false));
}

FontLines Font::oldLines() const {
    detail::ThreadMemory memory;
    return linesOf(nemi_fdg_font_lines(bytes(file_), tables(tables_), true));
}

std::string Font::family() const {
    detail::ThreadMemory memory;
    const fl_str s = nemi_fdg_font_name(bytes(file_), tables(tables_), 1);
    return s.ptr ? std::string(s.ptr, size_t(s.len)) : std::string();
}

bool Font::box(int glyph, FontBox& out) const {
    detail::ThreadMemory memory;
    outline_Box b{};
    if (nemi_fdg_font_box(bytes(file_), tables(tables_), glyph, &b) != 0) return false;
    out = {b.left, b.bottom, b.right, b.top};
    return true;
}

std::vector<FontStep> Font::outline(int glyph) const {
    detail::ThreadMemory memory;
    const fl_arr_Step steps = nemi_fdg_font_outline(bytes(file_), tables(tables_), glyph);
    std::vector<FontStep> out;
    out.reserve(size_t(steps.len));
    for (int64_t i = 0; i < steps.len; ++i) {
        const Step& s = steps.ptr[i];
        out.push_back({s.x, s.y, s.ax, s.ay, s.bx, s.by, FontStep::Pen(s.pen)});
    }
    return out;
}

FontPicture Font::draw(int glyph, float scale) const {
    detail::ThreadMemory memory;
    int32_t place[4] = {};
    const fl_arr_u8 pixels = nemi_fdg_font_draw(bytes(file_), tables(tables_), glyph, scale, {place, 4});
    FontPicture out;
    if (pixels.len <= 0) return out;
    out.left = place[0];
    out.top = place[1];
    out.width = place[2];
    out.height = place[3];
    out.pixels.assign(pixels.ptr, pixels.ptr + pixels.len);
    return out;
}

} // namespace nemi::fledge
