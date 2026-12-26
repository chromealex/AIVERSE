// GPU-TWIN: exempt — builds one small scene; the heat is heat::HeatField.
#include "Bench.h"
#include <algorithm>
#include <cmath>

namespace aiverse::meltdemo {
namespace {
heat::HeatConfig config(float speed) {
    heat::HeatConfig c;
    c.size = kSize; c.cell = kCell; c.seconds = 1 / 30.f; c.speed = speed; c.ambient = 293; c.airExchange = 8;
    return c;
}
const int kStone = heat::findMaterial("stone") + 1;
constexpr int kMidX = kSize[0] / 2, kMidZ = kSize[2] / 2, kTop = 7;     // the stand is seven cells high
}

Bench::Bench() : field_(config(1)) { figure(0); }

void Bench::stand() {
    field_ = heat::HeatField(config(kFigures[size_t(which_)].speed));
    // a basin with a rim, a plinth in it, a gutter to the front
    field_.box({kMidX - 26, 0, kMidZ - 18}, {52, 1, 36}, "stone", 293);
    for (int side : {0, 1}) {
        field_.box({side ? kMidX + 25 : kMidX - 26, 1, kMidZ - 18}, {1, 2, 36}, "stone", 293);
        field_.box({kMidX - 26, 1, side ? kMidZ + 17 : kMidZ - 18}, {52, 2, 1}, "stone", 293);
    }
    field_.box({kMidX - 11, 1, kMidZ - 9}, {22, 4, 18}, "stone", 293);
    field_.box({kMidX - 9, 5, kMidZ - 7}, {18, 2, 14}, "stone", 293);
}
void Bench::figure(int which) {
    which_ = std::clamp(which, 0, int(kFigures.size()) - 1);
    stand();
    const Look& look = kFigures[size_t(which_)];
    const auto m = uint8_t(heat::findMaterial(look.material) + 1);
    // a small castle tower: a round body, a belt, a crown of teeth, a gate through it
    for (int z = -8; z <= 8; ++z) for (int y = 0; y < 22; ++y) for (int x = -8; x <= 8; ++x) {
        const float r = std::hypot(float(x), float(z)), a = std::atan2(float(z), float(x)) * 8 / 6.2831853f;
        const float width = y < 2 ? 7.3f : y < 15 ? 5.9f - .06f * float(y) : y < 18 ? 6.9f : 6.9f;
        bool in = r <= width;
        if (y >= 18 && (r < 4.4f || (y >= 19 && std::abs(a - std::round(a)) > .27f))) in = false;       // hollow top, teeth
        if (std::abs(x) <= 2 && y < 6 - std::abs(x)) in = false;                                        // the gate
        if (in) field_.set(kMidX + x, kTop + y, kMidZ + z, m, look.kelvin);
    }
    at_ = {.5f, 1.35f, .32f};
    steam_ = 0; left_ = 0; melted_ = frozen_ = 0;
    count();
}
void Bench::lava() {
    which_ = -1;
    field_ = heat::HeatField(config(90));
    field_.box({kMidX - 26, 0, kMidZ - 14}, {52, 1, 28}, "stone", 293);
    for (int side : {0, 1}) field_.box({kMidX - 26, 1, side ? kMidZ + 13 : kMidZ - 14}, {52, 3, 1}, "stone", 293);
    field_.box({kMidX + 25, 1, kMidZ - 13}, {1, 3, 26}, "stone", 293);
    for (int i = 0; i < 16; ++i) field_.box({kMidX - 26 + i, 1, kMidZ - 13}, {1, 16 - i, 26}, "stone", 293);     // a slope
    field_.box({kMidX - 9, 1, kMidZ - 13}, {18, 8, 26}, "ice", 263);
    field_.box({kMidX - 25, 17, kMidZ - 9}, {9, 13, 18}, "basalt", 1900);
    tool_ = Tool::Off;
    steam_ = 0; left_ = 0; melted_ = frozen_ = 0;
    count();
}
bool Bench::hit(Point from, Point d, Point& at) const {
    const Point c = corner();
    for (float t = 0; t < 40; t += kCell * .4f) {
        const Point p{from[0] + d[0] * t, from[1] + d[1] * t, from[2] + d[2] * t};
        const int x = int(std::floor((p[0] - c[0]) / kCell)), y = int(std::floor(p[1] / kCell)), z = int(std::floor((p[2] - c[2]) / kCell));
        if (field_.at(x, y, z)) { at = p; return true; }
        if (p[1] < 0) return false;
    }
    return false;
}
float Bench::kelvinAt() const {
    const Point c = corner();
    return field_.kelvin(int(std::floor((at_[0] - c[0]) / kCell)), int(std::floor(at_[1] / kCell)), int(std::floor((at_[2] - c[2]) / kCell)));
}
void Bench::update(double seconds) {
    left_ = std::min(left_ + seconds, .1);
    while (left_ >= 1 / 30.) {
        left_ -= 1 / 30.;
        field_.calm();
        const Point c = corner();
        const heat::HeatAir air{{(at_[0] - c[0]) / kCell, at_[1] / kCell, (at_[2] - c[2]) / kCell}, .45f / kCell, tool_ == Tool::Frost ? 90.f : which_ < 0 ? 2200.f : kFigures[size_t(which_)].flame, tool_ == Tool::Frost ? 200.f : 400.f};
        if (tool_ != Tool::Off) field_.air(air);
        const auto r = field_.step();
        melted_ += r.melted; frozen_ += r.frozen;
        steam_ = std::min(1.f, steam_ * .96f + .05f * float(r.boiled));
        count();
    }
}
void Bench::count() {
    solid_ = liquid_ = 0; hottest_ = 0;
    const auto m = field_.matter();
    const auto& n = field_.config().size;
    for (size_t i = 0; i < m.size(); ++i) {
        if (!m[i] || m[i] == kStone) continue;
        ++(field_.liquid(i) ? liquid_ : solid_);
        hottest_ = std::max(hottest_, field_.kelvin(int(i % size_t(n[0])), int(i / size_t(n[0]) % size_t(n[1])), int(i / size_t(n[0]) / size_t(n[1]))));
    }
}

} // namespace aiverse::meltdemo
