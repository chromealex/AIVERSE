// The scene of the soft ground demo: four beds side by side, snow, mud, sand and clay. A walker and a wheel cross all four, stones and soft
// blocks drop where the pointer says. No device here, so tests use the same code as the page.
#pragma once
#include "engine/world/ground/SoftBody.h"
#include <array>
#include <vector>

namespace aiverse::tracksdemo {
using Point = std::array<float, 3>;                      // metres, y up, the middle of the scene is 0
inline constexpr std::array<const char*, 4> kBeds{"snow", "mud", "sand", "clay"};
inline constexpr float kWide = 2, kDeep = 4, kCell = .04f, kSoft = .45f, kGap = .12f;
enum class Drop : int { Stone, Jelly, Rubber, Dough, Clay, Count };

class Beds {
public:
    Beds() { smooth(); }
    void smooth();                                       // all beds fresh, nothing on them
    void walk() { crossing_ = Crossing::Walker; way_ = -kStart; foot_ = 0; }
    void wheel() { crossing_ = Crossing::Wheel; way_ = -kStart; }
    void drop(Drop what, float x, float z);              // from 1.6 m; the oldest of six goes
    void lane(float z) { lane_ = z; }                    // where the walker and the wheel cross
    bool hit(Point from, Point direction, Point& at) const;
    void update(double seconds);

    enum class Crossing { None, Walker, Wheel };
    struct Stone { Point at; float speed = 0; bool lies = false; int bed = 0; };
    struct Block { ground::SoftBody body; int bed; };
    const ground::GroundField& field(int bed) const { return bed_[size_t(bed)]; }
    static Point corner(int bed) { return {(float(bed) - 2) * (kWide + kGap) + kGap / 2, 0, -kDeep / 2}; }
    float height(float x, float z) const;                // of the soft matter, 0 between the beds
    Crossing crossing() const { return crossing_; }
    float way() const { return way_; }                   // x of the walker or the wheel
    float lane() const { return lane_; }
    float carriedAt() const { return carried_; }         // height of the soles or of the lowest point of the tyre
    const std::vector<Stone>& stones() const { return stones_; }
    const std::vector<Block>& blocks() const { return blocks_; }
    float deepest(int bed) const { return deepest_[size_t(bed)]; }     // of the crossing now or before, metres
    int prints() const { return prints_; }
    static constexpr float kStart = 5, kStone = .19f, kTyre = .42f, kSpeed = 1.25f;

private:
    static int bedAt(float x, float z);
    void tick();
    std::array<ground::GroundField, 4> bed_;
    std::array<float, 4> deepest_{};
    std::vector<Stone> stones_;
    std::vector<Block> blocks_;
    Crossing crossing_ = Crossing::None;
    float way_ = 0, lane_ = .3f, carried_ = 0;
    int foot_ = 0, prints_ = 0;
    double left_ = 0;
};

} // namespace aiverse::tracksdemo
