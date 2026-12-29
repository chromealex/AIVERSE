// The bench of the heat demo: a figure on a stone stand with a basin, a flame and a frost jet that go where the pointer says.
// No device here, so tests use the same code as the page.
#pragma once
#include "engine/world/heat/HeatField.h"
#include <array>

namespace nemi::meltdemo {
using Point = std::array<float, 3>;                      // metres, y up, the middle of the ground is 0
struct Look { const char* material; float kelvin, flame, speed; };     // speed: times nature
inline constexpr std::array<Look, 5> kFigures{{{"ice", 262, 1100, 2500}, {"wax", 293, 700, 9000}, {"chocolate", 290, 520, 9000}, {"gold", 293, 3900, 2500}, {"iron", 293, 3900, 2500}}};
enum class Tool : int { Flame, Frost, Off, Count };
inline constexpr float kCell = .07f;
inline constexpr std::array<int, 3> kSize{64, 34, 44};

class Bench {
public:
    Bench();
    void figure(int which);                              // a new one, everything clean
    void lava();                                         // molten basalt runs over a slab of ice
    void tool(Tool t) { tool_ = t; }
    void aim(Point p) { at_ = p; }
    bool hit(Point from, Point direction, Point& at) const;      // where a ray meets matter
    void update(double seconds);

    const heat::HeatField& field() const { return field_; }
    Point corner() const { return {-kSize[0] * kCell / 2, 0, -kSize[2] * kCell / 2}; }
    Point at() const { return at_; }
    Tool tool() const { return tool_; }
    int which() const { return which_; }                 // -1: lava
    int solid() const { return solid_; }                 // cells of the figure
    int liquid() const { return liquid_; }
    float hottest() const { return hottest_; }           // K, of the figure
    int melted() const { return melted_; }               // since the figure was set
    int frozen() const { return frozen_; }
    float steam() const { return steam_; }               // 0..1
    float kelvinAt() const;                              // where the tool points

private:
    void build(int shape, float speed);
    void count();
    heat::HeatField field_;
    Tool tool_ = Tool::Flame;
    Point at_{.5f, 1.1f, .35f};
    int which_ = 0, solid_ = 0, liquid_ = 0, melted_ = 0, frozen_ = 0;
    float hottest_ = 0, steam_ = 0;
    double left_ = 0;
};

} // namespace nemi::meltdemo
