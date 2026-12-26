#include "Beds.h"
#include <algorithm>
#include <cmath>

namespace aiverse::tracksdemo {
using namespace ground;
namespace {
constexpr float kTick = 1.f / 60, kGravity = 9.81f, kStride = .62f;
constexpr float kPerson = 80, kStoneMass = 75, kWheelLoad = 3500;      // kg, kg, N
constexpr std::array<const char*, int(Drop::Count)> kNames{"", "jelly", "rubber", "dough", "clay"};
}
void Beds::smooth() {
    for (size_t i = 0; i < 4; ++i) bed_[i] = GroundField({.size = {int(kWide / kCell), int(kDeep / kCell)}, .cell = kCell, .material = kBeds[i], .depth = kSoft});
    stones_.clear(); blocks_.clear();
    deepest_ = {}; crossing_ = Crossing::None; prints_ = 0;
}
int Beds::bedAt(float x, float z) {
    for (int i = 0; i < 4; ++i) { const auto c = corner(i); if (x >= c[0] && x < c[0] + kWide && z >= c[2] && z < c[2] + kDeep) return i; }
    return -1;
}
float Beds::height(float x, float z) const {
    const int b = bedAt(x, z);
    return b < 0 ? 0 : bed_[size_t(b)].heightAt(x - corner(b)[0], z - corner(b)[2]);
}
void Beds::drop(Drop what, float x, float z) {
    x = std::clamp(x, corner(0)[0] + .4f, corner(3)[0] + kWide - .4f); z = std::clamp(z, -kDeep / 2 + .4f, kDeep / 2 - .4f);
    int b = bedAt(x, z);
    if (b < 0) b = bedAt(x += kGap * 2, z);
    if (b < 0) return;
    const auto c = corner(b);
    x = std::clamp(x, c[0] + .35f, c[0] + kWide - .35f);
    if (what == Drop::Stone) {
        if (stones_.size() == 6) stones_.erase(stones_.begin());
        stones_.push_back({.at = {x, 1.6f, z}, .bed = b});
        return;
    }
    if (blocks_.size() == 4) blocks_.erase(blocks_.begin());
    blocks_.push_back({SoftBody({.at = {x - c[0] - .25f, 1.3f, z - c[2] - .25f}, .size = {.5f, .42f, .5f}, .cells = {6, 5, 6}, .material = kNames[size_t(what)]}), b});
}
bool Beds::hit(Point from, Point d, Point& at) const {
    for (float t = 0; t < 40; t += .03f) {
        const Point p{from[0] + d[0] * t, from[1] + d[1] * t, from[2] + d[2] * t};
        if (p[1] < height(p[0], p[2]) || p[1] < 0) { at = p; return bedAt(p[0], p[2]) >= 0; }
    }
    return false;
}
void Beds::tick() {
    if (crossing_ != Crossing::None) {
        way_ += kSpeed * kTick;
        const int b = bedAt(way_, lane_);
        const bool wheel = crossing_ == Crossing::Wheel;
        const int step = int((way_ + kStart) / (wheel ? .05f : kStride));
        if (step > foot_ || wheel) {
            const float side = wheel ? 0.f : (step & 1) ? .13f : -.13f;
            float under = 0;
            if (b >= 0) {
                const auto c = corner(b);
                GroundTool t{.shape = wheel ? GroundTool::Wheel : GroundTool::Foot, .at = {way_ - c[0], lane_ + side - c[2]}, .along = {1, 0}, .width = wheel ? .24f : .13f, .length = .32f, .radius = kTyre, .load = wheel ? kWheelLoad : kPerson * kGravity};
                const auto track = bed_[size_t(b)].press(t);
                under = track.height;
                deepest_[size_t(b)] = std::max(deepest_[size_t(b)], kSoft - track.height);
                ++prints_;
            }
            foot_ = step;
            carried_ = under;
        }
        if (way_ > kStart) crossing_ = Crossing::None;
    }
    for (auto& s : stones_) if (!s.lies) {
        s.speed += kGravity * kTick;
        s.at[1] -= s.speed * kTick;
        auto& f = bed_[size_t(s.bed)];
        const auto c = corner(s.bed);
        if (s.at[1] - kStone > f.heightAt(s.at[0] - c[0], s.at[2] - c[2])) continue;
        // the ground stops it on about 12 cm
        const auto t = f.press({.shape = GroundTool::Ball, .at = {s.at[0] - c[0], s.at[2] - c[2]}, .radius = kStone, .load = kStoneMass * (kGravity + s.speed * s.speed / .24f)});
        s.at[1] = t.height + kStone;
        s.lies = true;
    }
    for (auto& b : blocks_) {
        std::vector<SoftPress> press;
        const auto c = corner(b.bed);
        for (const auto& s : stones_) if (s.bed == b.bed) press.push_back({.shape = SoftPress::Ball, .at = {s.at[0] - c[0], s.at[1], s.at[2] - c[2]}, .half = {kStone, kStone, kStone}});
        if (crossing_ == Crossing::Wheel) for (int k = -1; k <= 1; ++k) press.push_back({.shape = SoftPress::Ball, .at = {way_ - c[0], carried_ + kTyre, lane_ - c[2] + .1f * float(k)}, .half = {kTyre, kTyre, kTyre}});
        if (crossing_ == Crossing::Walker) press.push_back({.shape = SoftPress::Ball, .at = {way_ - c[0], carried_ + .28f, lane_ - c[2]}, .half = {.28f, .28f, .28f}});
        b.body.step(kTick, &bed_[size_t(b.bed)], press);
    }
    for (auto& f : bed_) f.step();
}
void Beds::update(double seconds) {
    left_ = std::min(left_ + seconds, .1);
    while (left_ >= double(kTick)) { tick(); left_ -= double(kTick); }
}

} // namespace aiverse::tracksdemo
