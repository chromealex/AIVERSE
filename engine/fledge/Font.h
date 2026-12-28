#pragma once
// TrueType and OpenType fonts (.ttf, .otf, .ttc): glyphs of characters, distances, outlines and pictures. Written in
// Fledge (fonts.fdg, Fledge's package glyphs); the results are those of stb_truetype 1.26 to the bit. A broken file
// gives zeros and empty glyphs. Lengths are in units of the font and y goes up; a picture has pixels and y goes down.
#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

struct FontSpace {
    int advance = 0; // how far the next glyph is away
    int bearing = 0; // how far the outline starts from the point where the glyph starts
};

struct FontLines {
    int ascent = 0, descent = 0, gap = 0; // descent is below 0
};

struct FontBox {
    int left = 0, bottom = 0, right = 0, top = 0;
};

// To (x, y); a Curve bends towards (ax, ay), a Cubic first towards (ax, ay), then (bx, by).
struct FontStep {
    enum class Pen : uint8_t { Move, Line, Curve, Cubic };
    int x = 0, y = 0, ax = 0, ay = 0, bx = 0, by = 0;
    Pen pen = Pen::Move;
};

struct FontPicture {
    int left = 0, top = 0; // from the point on the line where the glyph starts
    int width = 0, height = 0;
    std::vector<uint8_t> pixels; // row after row: 0 outside, 255 inside
};

struct TextLayout;
struct TextOutlines;

// A view of the bytes of a font file, which must stay where they are as long as it is used. It never changes after
// `open`, so any number of threads may use one.
class Font {
public:
    // False if this is no font. `index` is for collections.
    bool open(std::string_view file, int index = 0);

    // The glyph of a character, 0 if the font has none.
    int glyph(uint32_t character) const;
    FontSpace space(int glyph) const;
    // What to add to the advance of `a` when `b` follows.
    int kern(int a, int b) const;
    // Pixels per unit for a text of this size.
    float scale(float pixelsPerEm) const { return pixelsPerEm / float(em_); }
    FontLines lines() const;    // as the maker of the font wants them
    FontLines oldLines() const; // those of the table hhea
    std::string family() const; // the English name in UTF-8, empty if there is none
    bool box(int glyph, FontBox& out) const; // false: the glyph is empty
    std::vector<FontStep> outline(int glyph) const;
    // In the smallest size that holds the glyph.
    FontPicture draw(int glyph, float scale) const;

private:
    friend TextOutlines drawText(const Font& font, std::string_view text, const TextLayout& layout); // Contours.h

    std::string_view file_;
    std::array<int32_t, 25> tables_{}; // where the parts are in the file
    int em_ = 1;
};

} // namespace nemi::fledge
