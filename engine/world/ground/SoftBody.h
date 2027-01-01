// Soft bodies: jelly and rubber come back after a load, clay and dough keep the dent.
//
//   SoftBody body({.at = {2, 1, 2}, .size = {.6f, .4f, .6f}, .material = "clay"});
//   const float push = body.step(1.f / 60, &ground, presses);   // newtons on the presses; the weight presses the soft ground below
//
// A lattice of points joined by links. A link pulls back in proportion to its stretch; past `yield` its rest length follows, which
// is the lasting dent. Integers only (1/2^20 m), points in one fixed order: the same shape on every machine.
// The rules are in engine/fledge/soft_body.fdg; this class holds the memory and calls them.
#pragma once
#include "SoftGround.h"

namespace nemi::ground {

struct SoftMaterial {
    const char* name;
    float density;                    // kg/m3
    float stiff;                      // 0..1: how much of a stretch one pass takes back
    float damping;                    // share of the speed inside the body lost in a second
    float yield;                      // stretch that leaves a trace; 0: always comes back
    float creep;                      // share of the rest that follows in one step
    float friction;
    uint32_t colour;
};
std::span<const SoftMaterial> softMaterials();
int findSoftMaterial(std::string_view name);

struct SoftBodyConfig {
    std::array<float, 3> at{};                                // metres from the corner of the ground field: the lowest corner of the body
    std::array<float, 3> size{.5f, .5f, .5f};
    std::array<int, 3> cells{6, 6, 6};                        // 1..16 each
    std::string material = "jelly";
    std::array<float, 3> speed{};                             // metres per second
};
struct SoftPress {                                            // a body that is not soft: a boot, a stone, a hand
    enum Shape : uint8_t { Ball, Box };
    Shape shape = Ball;
    std::array<float, 3> at{};                                // centre
    std::array<float, 3> half{.1f, .1f, .1f};                 // Box; Ball: half[0] is the radius
};

class SoftBody {
public:
    static constexpr int32_t kUnit = 1 << 20;                 // one metre
    using Point = std::array<int32_t, 3>;
    SoftBody() : SoftBody(SoftBodyConfig{}) {}
    explicit SoftBody(const SoftBodyConfig& config);         // throws std::invalid_argument
    // One tick. Without a ground field the floor is y = 0. Returns the upward force on the presses, newtons.
    float step(float seconds, GroundField* ground = nullptr, std::span<const SoftPress> presses = {});

    const SoftBodyConfig& config() const { return config_; }
    const SoftMaterial& material() const { return *material_; }
    float mass() const { return config_.size[0] * config_.size[1] * config_.size[2] * material_->density; }
    std::span<const Point> points() const { return point_; }  // x first, then y, then z
    size_t index(int x, int y, int z) const { return size_t(x) + size_t(config_.cells[0] + 1) * (size_t(y) + size_t(config_.cells[1] + 1) * size_t(z)); }
    std::array<float, 3> point(size_t i) const { return {float(point_[i][0]) / kUnit, float(point_[i][1]) / kUnit, float(point_[i][2]) / kUnit}; }
    std::array<float, 3> centre() const;
    std::array<float, 3> extent() const;                      // size of the box around it now
    float dent() const;                                       // 0..1: how far the rest lengths have moved from the start
    float weightOnGround() const { return float(onGround_) / 1000; }        // newtons in the last tick
    uint32_t version() const { return version_; }
    uint64_t checksum() const;

    template <class Archive> friend void io(Archive& a, SoftBody& b) {
        for (auto* v : {&b.config_.at, &b.config_.size, &b.config_.speed}) for (float& x : *v) { uint32_t bits = std::bit_cast<uint32_t>(x); a(bits); x = std::bit_cast<float>(bits); }
        a(b.config_.cells[0], b.config_.cells[1], b.config_.cells[2], b.config_.material);
        if (!a.writing() && !b.restore()) { a.fail(); return; }
        for (auto& p : b.point_) a(p[0], p[1], p[2]);
        for (auto& p : b.speed_) a(p[0], p[1], p[2]);
        for (auto& l : b.link_) a(l.rest);
        for (auto& c : b.carried_) a(c);
        a(b.onGround_, b.version_);
        if (!a.writing()) for (const auto& l : b.link_) if (l.rest < l.first / 8 || l.rest > l.first * 4) { a.fail(); return; }
    }

private:
    struct Link { uint32_t a, b; int32_t first, rest; };
    bool restore();
    SoftBodyConfig config_;
    const SoftMaterial* material_ = nullptr;
    std::vector<Point> point_, speed_;                        // speed_: 1/2^20 m per substep
    std::vector<Link> link_;
    std::vector<int64_t> carried_;                            // millinewtons on the ground below every point, smoothed
    int64_t onGround_ = 0;                                    // millinewtons
    uint32_t version_ = 1;
};

} // namespace nemi::ground
