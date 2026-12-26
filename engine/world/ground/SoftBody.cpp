// GPU-TWIN: exempt — every link starts from what the one before it left (Gauss-Seidel); at most 4913 points.
// SIMD: exempt for the same reason.
#include "SoftBody.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace aiverse::ground {
namespace {
constexpr SoftMaterial kSoft[]{
    //         density stiff  damping yield creep friction colour
    {"jelly",  1050,   .10f,  .90f,   0,    0,    .3f,  0xe2476a},
    {"rubber", 1100,   .75f,  .60f,   0,    0,    .8f,  0x3b4048},
    {"foam",     60,   .30f,  .97f,   0,    0,    .7f,  0xf0d264},
    {"flesh",  1060,   .30f,  .95f,   .35f, .01f, .6f,  0xd08a78},
    {"dough",  1150,   .12f,  .99f,   .04f, .06f, .7f,  0xeedcb4},
    {"clay",   1800,   .45f,  .99f,   .03f, .30f, .8f,  0xb0683f},
};
constexpr int kSubsteps = 8, kPasses = 3;
using Point = SoftBody::Point;
int32_t unit(double metres) { return int32_t(std::clamp(std::llround(metres * SoftBody::kUnit), -(1ll << 30), 1ll << 30)); }
int64_t root(int64_t v) {
    if (v <= 0) return 0;
    int64_t r = int64_t(std::sqrt(double(v)));
    while (r * r > v) --r;
    while ((r + 1) * (r + 1) <= v) ++r;
    return r;
}
int64_t distance(const Point& a, const Point& b) {
    int64_t s = 0;
    for (size_t i = 0; i < 3; ++i) { const int64_t d = int64_t(a[i]) - b[i]; s += d * d; }
    return root(s);
}
} // namespace

std::span<const SoftMaterial> softMaterials() { return kSoft; }
int findSoftMaterial(std::string_view name) {
    for (size_t i = 0; i < std::size(kSoft); ++i) if (name == kSoft[i].name) return int(i);
    return -1;
}

SoftBody::SoftBody(const SoftBodyConfig& config) : config_(config) {
    if (!restore()) throw std::invalid_argument("soft body: 1..16 cells, sides of 0.02..20 m, at most 500 m away, a known material");
}
bool SoftBody::restore() {
    for (size_t i = 0; i < 3; ++i)
        if (config_.cells[i] < 1 || config_.cells[i] > 16 || !(config_.size[i] >= .02f && config_.size[i] <= 20) || !(std::abs(config_.at[i]) <= 500) || !(std::abs(config_.speed[i]) <= 200)) return false;
    if (findSoftMaterial(config_.material) < 0) return false;
    material_ = &kSoft[size_t(findSoftMaterial(config_.material))];
    build();
    return true;
}
void SoftBody::build() {
    const auto [nx, ny, nz] = config_.cells;
    point_.clear(); link_.clear();
    for (int z = 0; z <= nz; ++z) for (int y = 0; y <= ny; ++y) for (int x = 0; x <= nx; ++x) {
        const int at[]{x, y, z};
        Point p;
        for (size_t i = 0; i < 3; ++i) p[i] = unit(double(config_.at[i]) + double(config_.size[i]) * at[i] / config_.cells[i]);
        point_.push_back(p);
    }
    Point v;
    for (size_t i = 0; i < 3; ++i) v[i] = unit(double(config_.speed[i]) / (60 * kSubsteps));       // step() scales it for another tick
    speed_.assign(point_.size(), v);
    old_ = point_;
    carried_.assign(point_.size(), 0);
    // to the 13 neighbours ahead: edges, diagonals of the faces and of the cells
    for (int z = 0; z <= nz; ++z) for (int y = 0; y <= ny; ++y) for (int x = 0; x <= nx; ++x)
        for (int dz = 0; dz <= 1; ++dz) for (int dy = dz ? -1 : 0; dy <= 1; ++dy) for (int dx = dz || dy ? -1 : 1; dx <= 1; ++dx) {
            const int X = x + dx, Y = y + dy, Z = z + dz;
            if (X < 0 || Y < 0 || X > nx || Y > ny || Z > nz) continue;
            const size_t a = index(x, y, z), b = index(X, Y, Z);
            const auto rest = int32_t(distance(point_[a], point_[b]));
            link_.push_back({uint32_t(a), uint32_t(b), rest, rest});
        }
}
void SoftBody::solve() {
    const int64_t stiff = std::llround(double(material_->stiff) * 32768);          // half of it for either end
    for (int pass = 0; pass < kPasses; ++pass) for (const Link& l : link_) {
        Point &a = point_[l.a], &b = point_[l.b];
        const int64_t now = distance(a, b);
        if (!now) continue;
        const int64_t share = (now - l.rest) * stiff / now;                          // of the way from a to b, 1/65536
        for (size_t i = 0; i < 3; ++i) { const auto d = int32_t((int64_t(b[i]) - a[i]) * share / 65536); a[i] += d; b[i] -= d; }
    }
    if (material_->yield <= 0) return;
    const int64_t yield = std::llround(double(material_->yield) * 65536), creep = std::llround(double(material_->creep) * 65536);
    for (Link& l : link_) {
        const int64_t now = distance(point_[l.a], point_[l.b]), free = l.rest * yield / 65536, over = now > l.rest + free ? now - l.rest - free : now < l.rest - free ? now - l.rest + free : 0;
        l.rest = int32_t(std::clamp<int64_t>(l.rest + over * creep / 65536, l.first / 4, int64_t(l.first) * 3));
    }
}
float SoftBody::step(float seconds, GroundField* ground, std::span<const SoftPress> presses) {
    if (!(seconds > 0)) return 0;
    const double h = double(seconds) / kSubsteps;
    const int32_t fall = unit(9.81 * h * h);
    const int64_t keep = std::llround(std::pow(1 - double(material_->damping), h) * 65536), grip = std::llround(double(material_->friction) * 65536);
    const double each = double(mass()) / double(point_.size()), newton = each / h / h / kUnit / kSubsteps;       // of a push of one unit in one substep
    std::vector<int64_t> load(point_.size(), 0);
    int64_t reaction = 0;
    // the ground stands still during a tick
    std::vector<int32_t> floor(point_.size(), 0);
    if (ground) for (size_t i = 0; i < point_.size(); ++i) floor[i] = unit(double(ground->heightAt(float(point_[i][0]) / kUnit, float(point_[i][2]) / kUnit)));
    for (int sub = 0; sub < kSubsteps; ++sub) {
        // speed inside the body fades, the way of the whole body does not
        std::array<int64_t, 3> all{};
        for (const auto& v : speed_) for (size_t i = 0; i < 3; ++i) all[i] += v[i];
        for (auto& a : all) a /= int64_t(speed_.size());
        for (size_t k = 0; k < point_.size(); ++k) {
            old_[k] = point_[k];
            for (size_t i = 0; i < 3; ++i) speed_[k][i] = int32_t(all[i] + (speed_[k][i] - all[i]) * keep / 65536);
            speed_[k][1] -= fall;
            for (size_t i = 0; i < 3; ++i) point_[k][i] += speed_[k][i];
        }
        solve();
        const auto slip = [&](size_t k, int64_t push) {       // friction: at most `friction` times the push
            const int64_t dx = int64_t(point_[k][0]) - old_[k][0], dz = int64_t(point_[k][2]) - old_[k][2], way = root(dx * dx + dz * dz), most = push * grip / 65536;
            if (!way) return;
            const int64_t back = std::min(way, most);
            point_[k][0] -= int32_t(dx * back / way); point_[k][2] -= int32_t(dz * back / way);
        };
        for (const SoftPress& p : presses) {
            const Point c{unit(double(p.at[0])), unit(double(p.at[1])), unit(double(p.at[2]))}, r{unit(double(p.half[0])), unit(double(p.half[1])), unit(double(p.half[2]))};
            for (size_t k = 0; k < point_.size(); ++k) {
                Point& q = point_[k];
                const int32_t was = q[1];
                if (p.shape == SoftPress::Ball) {
                    const int64_t d = distance(q, c);
                    if (d >= r[0]) continue;
                    if (!d) q[1] = c[1] - r[0];
                    else for (size_t i = 0; i < 3; ++i) q[i] = c[i] + int32_t((int64_t(q[i]) - c[i]) * r[0] / d);
                } else {
                    size_t best = 3;
                    int64_t least = INT64_MAX;
                    for (size_t i = 0; i < 3; ++i) { const int64_t in = r[i] - std::abs(int64_t(q[i]) - c[i]); if (in <= 0) { best = 3; break; } if (in < least) { least = in; best = i; } }
                    if (best == 3) continue;
                    q[best] = c[best] + (q[best] < c[best] ? -r[best] : r[best]);
                }
                reaction += int64_t(was) - q[1];
                slip(k, std::abs(int64_t(q[1]) - was));
            }
        }
        for (size_t k = 0; k < point_.size(); ++k) if (point_[k][1] < floor[k]) {
            const int64_t push = int64_t(floor[k]) - point_[k][1];
            point_[k][1] = floor[k];
            load[k] += push;
            slip(k, push);
        }
        for (size_t k = 0; k < point_.size(); ++k) for (size_t i = 0; i < 3; ++i) speed_[k][i] = point_[k][i] - old_[k][i];
    }
    onGround_ = 0;
    const float wide = config_.size[0] / float(config_.cells[0]), deep = config_.size[2] / float(config_.cells[2]);
    for (size_t k = 0; k < point_.size(); ++k) if (load[k] || carried_[k]) {
        const int64_t now = std::llround(double(load[k]) * newton * 1000);
        onGround_ += now;
        carried_[k] = now ? carried_[k] + (now - carried_[k]) / 8 : 0;           // the ground feels the weight, not the shiver of single points
        const double n = double(carried_[k]) / 1000;
        if (ground && carried_[k]) ground->press({.shape = GroundTool::Box, .at = {float(point_[k][0]) / kUnit, float(point_[k][2]) / kUnit}, .width = wide, .length = deep, .load = float(n)});
    }
    ++version_;
    return float(double(reaction) * newton);
}
std::array<float, 3> SoftBody::centre() const {
    std::array<int64_t, 3> s{};
    for (const auto& p : point_) for (size_t i = 0; i < 3; ++i) s[i] += p[i];
    std::array<float, 3> r;
    for (size_t i = 0; i < 3; ++i) r[i] = float(double(s[i]) / double(point_.size()) / kUnit);
    return r;
}
std::array<float, 3> SoftBody::extent() const {
    std::array<float, 3> r;
    for (size_t i = 0; i < 3; ++i) {
        const auto [low, high] = std::minmax_element(point_.begin(), point_.end(), [&](const Point& a, const Point& b) { return a[i] < b[i]; });
        r[i] = float((*high)[i] - (*low)[i]) / kUnit;
    }
    return r;
}
float SoftBody::dent() const {
    double s = 0;
    for (const auto& l : link_) s += std::abs(double(l.rest) / double(l.first) - 1);
    return link_.empty() ? 0 : float(std::min(1., s / double(link_.size())));
}
uint64_t SoftBody::checksum() const {
    uint64_t h = 1469598103934665603ull;
    const auto add = [&](int32_t v) { h ^= uint32_t(v); h *= 1099511628211ull; };
    for (const auto* list : {&point_, &speed_}) for (const auto& p : *list) for (const int32_t v : p) add(v);
    for (const auto& l : link_) add(l.rest);
    return h;
}

} // namespace aiverse::ground
