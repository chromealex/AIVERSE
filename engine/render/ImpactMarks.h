// Bounded surface marks (bullet holes, scorch spots, paint splats): a fixed-capacity ring of
// oriented quads/discs in a parent's local frame (0 = world, otherwise a host id such as a
// moving target), aged and faded by the host. Presentation only; any host draws them with one
// small Model (a disc facing +Y) and markMatrix().
#pragma once
#include "engine/render/Math3D.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace aiverse::render {

struct ImpactMark {
    uint32_t parent = 0;      // 0: world space; otherwise the host's frame id
    float3 position{}, normal{0, 1, 0};
    float size = 0.02f;       // radius
    float spin = 0;           // radians about the normal (varies the texture/shape)
    float age = 0;
    uint64_t serial = 0;
};

class ImpactMarkBuffer {
public:
    explicit ImpactMarkBuffer(size_t capacity = 128) : capacity_(std::max<size_t>(1, capacity)) { marks_.reserve(capacity_); }
    // Adds a mark; when full the oldest is replaced. Returns its serial (monotonic, from 1).
    uint64_t add(uint32_t parent, float3 position, float3 normal, float size, float spin = 0) {
        const float len = length(normal);
        ImpactMark m{parent, position, len > 1e-6f ? normal * (1.f / len) : float3{0, 1, 0}, size, spin, 0, ++serial_};
        if (marks_.size() < capacity_) marks_.push_back(m);
        else {
            marks_[next_] = m;
            next_ = (next_ + 1) % capacity_;
        }
        return m.serial;
    }
    void age(float dt) { for (auto& m : marks_) m.age += dt; }
    // Removes every mark of a parent (e.g. a target that was reset or destroyed).
    void clearParent(uint32_t parent) {
        std::vector<ImpactMark> kept;
        for (const auto& m : marks_) if (m.parent != parent) kept.push_back(m);
        std::sort(kept.begin(), kept.end(), [](const ImpactMark& a, const ImpactMark& b) { return a.serial < b.serial; });
        marks_ = std::move(kept);
        next_ = marks_.size() % capacity_;
    }
    void clear() { marks_.clear(); next_ = 0; }
    const std::vector<ImpactMark>& marks() const { return marks_; }
    size_t capacity() const { return capacity_; }

    // Mark frame: +Y of the disc onto the normal, scaled by size, lifted `lift` off the surface.
    static mat4 markMatrix(const ImpactMark& m, float lift = 0.002f) {
        const float3 y = m.normal;
        const float3 helper = std::abs(y.y) < 0.95f ? float3{0, 1, 0} : float3{1, 0, 0};
        float3 x = normalize(cross(helper, y));
        float3 z = cross(x, y);
        const float c = std::cos(m.spin), s = std::sin(m.spin);
        const float3 xr = x * c + z * s, zr = z * c - x * s;
        mat4 r;
        const float3 p = m.position + y * lift;
        for (int i = 0; i < 3; ++i) {
            r.at(i, 0) = (&xr.x)[i] * m.size;
            r.at(i, 1) = (&y.x)[i] * m.size;
            r.at(i, 2) = (&zr.x)[i] * m.size;
            r.at(i, 3) = (&p.x)[i];
        }
        return r;
    }

private:
    size_t capacity_;
    size_t next_ = 0;
    uint64_t serial_ = 0;
    std::vector<ImpactMark> marks_;
};

} // namespace aiverse::render
