#pragma once
#include <array>
#include <string_view>
#include <vector>

namespace nemi::ui {
// Register after Rml::Initialise and before parsing any RCSS.
void registerUiPatch();

// The cuts of a stretched picture and what covers its box: engine/fledge/ui_patch.fdg.
namespace patch {
enum class Mode { Stretch, Repeat, Round, Mirror, Hidden, Invalid };
Mode mode(std::string_view name);

struct Rect { int x,y,w,h; };
struct Quad { float left,top,right,bottom, u0,v0,u1,v1; }; // in the box, then in the picture (0..1)
struct Cell { int column,row; Rect from,to; float unit; }; // columns and rows 0..4, the middle is 2, 2
struct Layout {
    Rect outer,inner;
    Rect crest{},fill{}; // optional protected ornament and independent center sample
    bool valid() const;
    // Both RCSS geometry and offline part extraction use the same cuts.
    std::vector<Cell> cells(int width,int height,float density) const;
    // `modes`: the horizontal rails, the vertical ones, the center.
    std::vector<Quad> quads(std::array<Mode,3> modes,float pictureWidth,float pictureHeight,int width,int height,float density) const;
};
// The texel under each pixel of a side that `source` texels cover.
std::vector<int> samples(Mode mode,int extent,int source,float scale);
} // namespace patch
} // namespace nemi::ui
