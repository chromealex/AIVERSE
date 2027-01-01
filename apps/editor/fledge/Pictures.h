#pragma once
// Pictures for icons and launch screens, for tools/branding. Written in Fledge (pictures.fdg). `px`: four bytes for each pixel,
// rows from top to bottom, colours not multiplied by alpha; w and h must fit it. The functions without a result change `to`.
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

struct Pixels {
    std::span<const uint8_t> px;
    int w, h;
};

struct Canvas {
    std::span<uint8_t> px;
    int w, h;
};

struct Paint {
    float r, g, b, a;
};

struct TurnedPicture {
    float cx, cy, w, h;
    float turn; // radians
    float opacity;
    float u0, v0, u1, v1; // the part of the picture, from 0 to 1
};

enum class PictureMask : int32_t { Rounded, Circle, Squircle };

std::vector<uint8_t> resizedPicture(Pixels from, int w, int h);
Paint pictureEdge(Pixels from); // the mean of the opaque pixels of the border, white without any
void flattenPicture(std::span<uint8_t> px, Paint on);
void blitPicture(Canvas to, Pixels from, int x, int y, float opacity);
void fillPicture(Canvas to, int x, int y, int w, int h, Paint paint);
void maskPicture(Canvas to, PictureMask shape, float radius);
void drawPicture(Canvas to, Pixels from, const TurnedPicture& place);
void drawLetters(Canvas to, int x, int y, std::string_view text, Paint paint, int scale);

// Another size: the mean of the pixels under each new one, or with `mean` false only the first of them.
std::vector<uint8_t> averagedPicture(Pixels from, int w, int h, bool mean);
// A smaller one, the mean of the pixels weighted by alpha.
std::vector<uint8_t> shrunkPicture(Pixels from, int w, int h);
void turnGreenDown(Canvas normals); // a normal map with green up the rows becomes one with green down

// Square pictures of size x size (icon_art.fdg).
std::vector<uint8_t> markPicture(int size);       // the dark mark with the orange diamond on white
std::vector<uint8_t> pagePicture(int size);       // paper with a folded corner and an orange band
std::vector<uint8_t> haloPicture(std::span<const uint8_t> art, int size, int step); // a soft edge around `art`

std::string iconBitmap(Pixels from);              // a part of an .ico file
std::string iconRuns(std::span<const uint8_t> px); // the colours of a part "is32" or "il32" of an .icns file
// Files of parts. `sizes`: width and height of each. `names`: four letters each.
std::string icoFile(std::span<const int32_t> sizes, std::span<const std::string> parts);
std::string icnsFile(std::string_view names, std::span<const std::string> parts);

} // namespace nemi::fledge
