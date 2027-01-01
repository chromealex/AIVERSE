// 3D Gaussian splat cloud: the one in-memory form every splat importer produces and every
// later stage (projection, sorting, rendering, LOD, Studio) consumes. Presentation data only:
// it never feeds authoritative ECS state, so it stays float (no fixed point).
//
// Conventions (engine space: right-handed, +Y up, -Z forward, metres = "RUB"):
//   position  3 floats per splat
//   scale     3 floats per splat, linear standard deviation along the local axes (not log)
//   rotation  4 floats per splat, unit quaternion (x, y, z, w) with w >= 0, like render::quat
//   opacity   1 float per splat in [0, 1] (already through the sigmoid)
//   shDc      3 floats per splat, raw degree-0 SH coefficient; base colour = 0.5 + kShC0 * dc
//   shRest    shRestCount(shDegree) * 3 floats per splat, coefficient-major with RGB inner
//             (c1.r c1.g c1.b c2.r ...), basis order of the reference 3DGS implementation.
#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <string>
#include <vector>

namespace nemi::render::splat {

inline constexpr float kShC0 = 0.28209479177387814f;
inline constexpr int kMaxShDegree = 3;
// Hard ceiling for one cloud; larger scans are split into several clouds/chunks (stage G4).
inline constexpr uint32_t kMaxSplatsPerCloud = 1u << 26;

constexpr int shRestCount(int degree) { return degree <= 0 ? 0 : (degree + 1) * (degree + 1) - 1; }
constexpr int shDegreeForRestCount(int rest) {
    return rest >= 15 ? 3 : rest >= 8 ? 2 : rest >= 3 ? 1 : 0;
}

struct SplatCloud {
    uint32_t count = 0;
    uint8_t shDegree = 0;
    bool antialiased = false;   // trained with the mip-splatting 2D filter (SPZ flag)
    std::vector<float> position, scale, rotation, opacity, shDc, shRest;

    size_t restPerSplat() const { return size_t(shRestCount(shDegree)) * 3; }
    void resize(uint32_t n, uint8_t degree) {
        count = n; shDegree = degree;
        position.assign(size_t(n) * 3, 0.0f);
        scale.assign(size_t(n) * 3, 0.0f);
        rotation.assign(size_t(n) * 4, 0.0f);
        opacity.assign(n, 0.0f);
        shDc.assign(size_t(n) * 3, 0.0f);
        shRest.assign(size_t(n) * restPerSplat(), 0.0f);
    }
    bool sizesConsistent() const {
        return shDegree <= kMaxShDegree && position.size() == size_t(count) * 3 &&
               scale.size() == size_t(count) * 3 && rotation.size() == size_t(count) * 4 &&
               opacity.size() == count && shDc.size() == size_t(count) * 3 &&
               shRest.size() == size_t(count) * restPerSplat();
    }
};

struct SplatBounds {
    std::array<float, 3> lo{0, 0, 0}, hi{0, 0, 0};
    bool valid = false;
};

inline SplatBounds splatBounds(const SplatCloud& c) {
    SplatBounds b;
    if (!c.count) return b;
    b.lo = {std::numeric_limits<float>::max(), std::numeric_limits<float>::max(), std::numeric_limits<float>::max()};
    b.hi = {-b.lo[0], -b.lo[1], -b.lo[2]};
    for (uint32_t i = 0; i < c.count; ++i)
        for (int k = 0; k < 3; ++k) {
            const float v = c.position[size_t(i) * 3 + k];
            b.lo[k] = std::min(b.lo[k], v);
            b.hi[k] = std::max(b.hi[k], v);
        }
    b.valid = true;
    return b;
}

// Base (view-independent) linear colour of splat i, clamped to [0, 1].
inline std::array<float, 3> splatBaseColour(const SplatCloud& c, uint32_t i) {
    std::array<float, 3> rgb{};
    for (int k = 0; k < 3; ++k) rgb[k] = std::clamp(0.5f + kShC0 * c.shDc[size_t(i) * 3 + k], 0.0f, 1.0f);
    return rgb;
}

// Also used when baking glTF node rotations into the directional coefficients at import.
inline std::array<float, 15> splatShBasis(std::array<float, 3> d, int degree) {
    constexpr float C1 = 0.4886025119029199f;
    constexpr float C2[5] = {1.0925484305920792f, -1.0925484305920792f, 0.31539156525252005f, -1.0925484305920792f, 0.5462742152960396f};
    constexpr float C3[7] = {-0.5900435899266435f, 2.890611442640554f, -0.4570457994644658f, 0.3731763325901154f,
                             -0.4570457994644658f, 1.445305721320277f, -0.5900435899266435f};
    const float x = d[0], y = d[1], z = d[2];
    std::array<float, 15> basis = {};
    if (degree >= 1) { basis[0] = -C1 * y; basis[1] = C1 * z; basis[2] = -C1 * x; }
    if (degree >= 2) {
        const float xx = x * x, yy = y * y, zz = z * z;
        basis[3] = C2[0] * x * y; basis[4] = C2[1] * y * z; basis[5] = C2[2] * (2.0f * zz - xx - yy);
        basis[6] = C2[3] * x * z; basis[7] = C2[4] * (xx - yy);
        if (degree >= 3) {
            basis[8] = C3[0] * y * (3.0f * xx - yy); basis[9] = C3[1] * x * y * z;
            basis[10] = C3[2] * y * (4.0f * zz - xx - yy); basis[11] = C3[3] * z * (2.0f * zz - 3.0f * xx - 3.0f * yy);
            basis[12] = C3[4] * x * (4.0f * zz - xx - yy); basis[13] = C3[5] * z * (xx - yy);
            basis[14] = C3[6] * x * (xx - 3.0f * yy);
        }
    }
    return basis;
}

// View-dependent linear colour of splat i seen along unit direction d (camera -> splat), with the
// SH basis and constants of the reference 3DGS rasteriser. Not clamped. CPU reference for the
// projection kernel (stage G2).
inline std::array<float, 3> evalSplatSh(const SplatCloud& c, uint32_t i, std::array<float, 3> d, int maxDegree = kMaxShDegree) {
    const int degree = std::min<int>(c.shDegree, maxDegree);
    const auto basis = splatShBasis(d, degree);
    std::array<float, 3> rgb{};
    const size_t rest = c.restPerSplat();
    for (int ch = 0; ch < 3; ++ch) {
        float v = kShC0 * c.shDc[size_t(i) * 3 + size_t(ch)];
        for (int j = 0; j < shRestCount(degree); ++j) v += basis[j] * c.shRest[size_t(i) * rest + size_t(j) * 3 + size_t(ch)];
        rgb[size_t(ch)] = v + 0.5f;
    }
    return rgb;
}

// Axis frames the common splat sources use, named by the directions of +X, +Y, +Z.
enum class SplatFrame : uint8_t {
    RUB,   // engine, OpenGL, three.js, SPZ default
    RDF,   // 3DGS .ply / .splat (COLMAP / OpenCV camera space)
    LUF,   // glTF assets as stored by some exporters
    RUF,   // Unity
};

inline std::array<float, 3> frameToEngineFlip(SplatFrame f) {
    switch (f) {
    case SplatFrame::RDF: return {1.0f, -1.0f, -1.0f};
    case SplatFrame::LUF: return {-1.0f, 1.0f, -1.0f};
    case SplatFrame::RUF: return {1.0f, 1.0f, -1.0f};
    case SplatFrame::RUB: default: return {1.0f, 1.0f, 1.0f};
    }
}

// Reflects the cloud by the diagonal matrix M = diag(f), f of 1 and -1. Rotations stay rotations (M R M) even for an odd number of flips,
// the SH coefficients change their signs. In engine/fledge/splat_cloud.fdg, like the next two.
void reflectAxes(SplatCloud& c, std::array<float, 3> f);

// Normalises quaternions to unit length with w >= 0 (degenerate ones become identity).
void canonicaliseRotations(SplatCloud& c);

// Removes splats with non-finite values, zero opacity or degenerate scale; returns how many were dropped. The others keep their order.
uint32_t dropInvalidSplats(SplatCloud& c);

} // namespace nemi::render::splat
