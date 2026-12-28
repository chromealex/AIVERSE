#pragma once
// Flat outlines of text and of SVG documents, their curves drawn as short lines. Written in Fledge (contours.fdg,
// svg.fdg). For building models, not for the render loop.
#include "Curves.h"
#include "Font.h"

namespace nemi::fledge {

struct FlatOutlines {
    std::vector<FlatPoint> points; // at most 200000
    std::vector<uint32_t> ends;    // of each closed outline, into `points`
    std::string failure;           // empty: it worked
};

enum class TextSide : int32_t { Left, Middle, Right };

struct TextLayout {
    float size;    // the height of an H
    float spacing; // between letters, a part of the size
    float leading; // the distance of lines, a part of what the font wants
    TextSide side; // which part of each line is at x = 0
    float tolerance; // how far a line may be away from the curve, a part of the size
};

struct TextOutlines : FlatOutlines {
    std::vector<uint32_t> missing; // characters that the font has not, except spaces and tabs
};

// UTF-8; the first line stands on y = 0 and the others below.
TextOutlines drawText(const Font& font, std::string_view text, const TextLayout& layout);

struct SvgOutlines : FlatOutlines {
    // What is left out: elements of these names, lines, which have no area, and shapes without a fill.
    int foreignObjects = 0, images = 0, texts = 0, uses = 0, lines = 0, unfilled = 0;
};

// The filled shapes with x = 0 in the middle, y up and the lowest point at 0. They get this height, or this width if the
// height is 0, or the height 1 if both are. `tolerance` is a part of the longer side.
SvgOutlines drawSvg(std::string_view document, float width, float height, float tolerance);

} // namespace nemi::fledge
