// Planar mirrors (any game): a rectangle in the world that shows an exact reflection of the scene.
// Renderer3D::setPlanarMirrors() takes them as data (recipe / map "planarMirrors"); every frame the
// renderer picks the most visible mirror, draws the scene once more from the camera mirrored in
// its plane (oblique near plane = the mirror plane, so nothing behind it leaks in) into a
// reduced-resolution target, and lays that image over the rectangle in the main pass.
// Mirrors that are behind the camera, outside the view, too small or too far are skipped:
// whatever surface the game put behind the rectangle (e.g. a glossy PBR panel) shows instead.
// GPU-free math lives here (unit-tested); the passes are in Renderer3DMirror.cpp.
#pragma once
#include "Math3D.h"
#include "../gfx/Gfx.h"
#include "../data/Json.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

namespace aiverse::render {

struct PlanarMirror {
    std::string id;
    float3 center{0, 0, 0};        // centre of the reflecting rectangle (world)
    float3 normal{0, 0, 1};        // the reflecting side
    float3 up{0, 1, 0};            // rectangle up direction (made orthogonal to the normal)
    float halfWidth = 1, halfHeight = 1;
    float3 tint{0.9f, 0.9f, 0.9f}; // reflectance: silvered glass ~0.9, polished steel ~0.6
    float resolutionScale = 0.5f;  // reflection target / main view size (0.25..1)
    float maxDistance = 0;         // > 0: skipped when the camera is further from the rectangle
    float minScreenFraction = 0.002f; // skipped when it covers less of the screen
    bool enabled = true;
    // Optional wet-surface mask (puddles on a roof, a wet street): only where the mask is set does the
    // rectangle reflect, with water Fresnel (2 % straight down, total at grazing) times the tint. The mask
    // spans the rectangle: u along right = cross(up, normal) from the -right edge, v along up from the -up
    // edge; red channel = coverage. "mask" is a content path the host loads into maskTexture (the renderer
    // reads no files); without a valid maskTexture the mirror stays a full mirror.
    std::string mask;
    gfx::TextureHandle maskTexture;
};

struct PlanarMirrorStats {
    int mirrors = 0, candidates = 0;   // declared / passed the visibility tests this frame
    int active = -1;                   // index of the rendered mirror, -1 none
    int width = 0, height = 0;         // reflection target
    float screenFraction = 0;          // of the active mirror (bounding box, 0..1)
    float ms = 0;                      // CPU time of the reflection pass
};

namespace planar_mirror {

// Plane (n, d) with n·x + d = 0, n = unit normal of the reflecting side.
inline float4 plane(const PlanarMirror& m) {
    const float3 n = normalize(m.normal);
    return {n.x, n.y, n.z, -dot(n, m.center)};
}
inline float signedDistance(const float4& p, float3 x) { return p.x * x.x + p.y * x.y + p.z * x.z + p.w; }

// Reflection through the plane: x' = x - 2 (n·x + d) n. det = -1 (flips triangle winding).
inline mat4 reflection(const float4& p) {
    const float n[3] = {p.x, p.y, p.z};
    mat4 r;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) r.at(i, j) = (i == j ? 1.f : 0.f) - 2.f * n[i] * n[j];
        r.at(i, 3) = -2.f * p.w * n[i];
    }
    return r;
}

// Rectangle corners (counter-clockwise seen from the reflecting side).
inline void corners(const PlanarMirror& m, float3 out[4]) {
    const float3 n = normalize(m.normal);
    float3 up = m.up - n * dot(m.up, n);
    if (length(up) < 1e-4f) up = std::fabs(n.y) < 0.9f ? float3{0, 1, 0} - n * n.y : float3{0, 0, 1} - n * n.z;
    up = normalize(up);
    const float3 right = cross(up, n);
    const float3 u = up * m.halfHeight, r = right * m.halfWidth;
    out[0] = m.center - r - u; out[1] = m.center + r - u; out[2] = m.center + r + u; out[3] = m.center - r + u;
}

// Oblique near-plane clipping (Lengyel): replace the near plane of the world->clip matrix with
// `clipPlane` (world, the kept side positive). x, y and w rows are unchanged, so every point keeps
// its screen position; points with clipPlane·x < 0 fall in front of the near plane and are clipped.
// Same derivation as Camera::proj with obliqueClip (camera space); this form takes any combined
// matrix, including a mirrored view (det < 0) that no Camera pose can express.
inline mat4 obliqueNearPlane(const mat4& clip, const float4& c, bool zeroToOne) {
    const mat4 inv = clip.inverse();
    // plane in clip space: C' = inv^T C
    float cc[4];
    for (int j = 0; j < 4; ++j)
        cc[j] = inv.at(0, j) * c.x + inv.at(1, j) * c.y + inv.at(2, j) * c.z + inv.at(3, j) * c.w;
    const auto sgn = [](float v) { return v >= 0 ? 1.f : -1.f; };
    const float4 q = inv * float4{sgn(cc[0]), sgn(cc[1]), 1, 1};   // far corner opposite the plane
    const float r4q = clip.at(3, 0) * q.x + clip.at(3, 1) * q.y + clip.at(3, 2) * q.z + clip.at(3, 3) * q.w;
    const float cq = c.x * q.x + c.y * q.y + c.z * q.z + c.w * q.w;
    if (!std::isfinite(cq) || std::fabs(cq) < 1e-12f) return clip;
    mat4 r = clip;
    const float a = (zeroToOne ? 1.f : 2.f) * r4q / cq;
    const float cv[4] = {c.x, c.y, c.z, c.w};
    for (int k = 0; k < 4; ++k) r.at(2, k) = a * cv[k] - (zeroToOne ? 0.f : clip.at(3, k));
    return r;
}

// Screen footprint of the rectangle: the quad clipped against the view volume in homogeneous
// space (exact, also when it crosses the near plane), bounding box in NDC.
struct Footprint {
    bool visible = false;
    float x0 = 0, y0 = 0, x1 = 0, y1 = 0;   // NDC, y up
    float fraction() const { return visible ? (x1 - x0) * (y1 - y0) * 0.25f : 0.f; }
};
inline Footprint footprint(const mat4& viewProj, const float3 quad[4], bool zeroToOne) {
    std::vector<float4> poly, next;
    poly.reserve(12); next.reserve(12);
    for (int i = 0; i < 4; ++i) poly.push_back(viewProj * float4{quad[i].x, quad[i].y, quad[i].z, 1});
    // x+w, w-x, y+w, w-y, near, w-z
    for (int k = 0; k < 6 && !poly.empty(); ++k) {
        const auto dist = [&](const float4& v) {
            switch (k) {
            case 0: return v.w + v.x; case 1: return v.w - v.x;
            case 2: return v.w + v.y; case 3: return v.w - v.y;
            case 4: return zeroToOne ? v.z : v.w + v.z;
            default: return v.w - v.z;
            }
        };
        next.clear();
        for (size_t i = 0; i < poly.size(); ++i) {
            const float4& a = poly[i]; const float4& b = poly[(i + 1) % poly.size()];
            const float da = dist(a), db = dist(b);
            if (da >= 0) next.push_back(a);
            if ((da >= 0) != (db >= 0)) {
                const float t = da / (da - db);
                next.push_back({a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t});
            }
        }
        poly.swap(next);
    }
    Footprint f;
    if (poly.size() < 3) return f;
    f.x0 = f.y0 = 1e9f; f.x1 = f.y1 = -1e9f;
    for (const auto& v : poly) {
        const float w = std::max(v.w, 1e-6f), x = v.x / w, y = v.y / w;
        f.x0 = std::min(f.x0, x); f.x1 = std::max(f.x1, x); f.y0 = std::min(f.y0, y); f.y1 = std::max(f.y1, y);
    }
    f.x0 = std::clamp(f.x0, -1.f, 1.f); f.x1 = std::clamp(f.x1, -1.f, 1.f);
    f.y0 = std::clamp(f.y0, -1.f, 1.f); f.y1 = std::clamp(f.y1, -1.f, 1.f);
    f.visible = f.x1 > f.x0 && f.y1 > f.y0;
    return f;
}

// Distance from a point to the rectangle (0 on it).
inline float distanceTo(const PlanarMirror& m, float3 p) {
    float3 q[4]; corners(m, q);
    const float3 right = normalize(q[1] - q[0]), up = normalize(q[3] - q[0]);
    const float3 d = p - m.center;
    const float u = std::clamp(dot(d, right), -m.halfWidth, m.halfWidth);
    const float v = std::clamp(dot(d, up), -m.halfHeight, m.halfHeight);
    return length(d - right * u - up * v);
}

// JSON: [{ "id", "center": [x,y,z], "normal": [x,y,z], "up": [x,y,z], "size": [w,h],
//          "tint": [r,g,b], "resolutionScale", "maxDistance", "minScreenFraction", "enabled" }]
inline std::vector<PlanarMirror> parse(const Json& j) {
    std::vector<PlanarMirror> out;
    if (j.isNull()) return out;
    if (!j.isArray()) throw std::runtime_error("planarMirrors: expected an array");
    const auto vec3 = [](const Json& v, const char* key, float3 def) {
        if (v.isNull()) return def;
        if (!v.isArray() || v.size() != 3) throw std::runtime_error(std::string("planarMirrors.") + key + ": expected [x,y,z]");
        float3 r{float(v[0].toDouble()), float(v[1].toDouble()), float(v[2].toDouble())};
        if (!std::isfinite(r.x) || !std::isfinite(r.y) || !std::isfinite(r.z))
            throw std::runtime_error(std::string("planarMirrors.") + key + ": not finite");
        return r;
    };
    const auto number = [](const Json& o, const char* key, float def, float lo, float hi) {
        if (!o.has(key)) return def;
        const double v = o[key].toDouble(std::nan(""));
        if (!o[key].isNumber() || !std::isfinite(v) || v < lo || v > hi)
            throw std::runtime_error(std::string("planarMirrors.") + key + ": expected " + std::to_string(lo) + ".." + std::to_string(hi));
        return float(v);
    };
    for (size_t i = 0; i < j.size(); ++i) {
        const Json& o = j[i];
        if (!o.isObject()) throw std::runtime_error("planarMirrors[" + std::to_string(i) + "]: expected an object");
        static const char* known[] = {"id", "center", "normal", "up", "size", "tint", "resolutionScale",
                                      "maxDistance", "minScreenFraction", "enabled", "mask"};
        for (const auto& [k, v] : o.members())
            if (std::none_of(std::begin(known), std::end(known), [&](const char* n) { return k == n; }))
                throw std::runtime_error("planarMirrors: unknown key '" + k + "'");
        PlanarMirror m;
        m.id = o.getStr("id", "mirror" + std::to_string(i));
        if (!o.has("center") || !o.has("normal") || !o.has("size"))
            throw std::runtime_error("planarMirrors[" + std::to_string(i) + "]: center, normal and size are required");
        m.center = vec3(o["center"], "center", {});
        m.normal = vec3(o["normal"], "normal", {0, 0, 1});
        if (length(m.normal) < 1e-4f) throw std::runtime_error("planarMirrors.normal: zero vector");
        m.normal = normalize(m.normal);
        m.up = vec3(o["up"], "up", {0, 1, 0});
        const Json& size = o["size"];
        if (!size.isArray() || size.size() != 2) throw std::runtime_error("planarMirrors.size: expected [width,height]");
        m.halfWidth = float(size[0].toDouble()) * 0.5f; m.halfHeight = float(size[1].toDouble()) * 0.5f;
        if (!(m.halfWidth > 0.005f) || !(m.halfHeight > 0.005f) || m.halfWidth > 1e4f || m.halfHeight > 1e4f)
            throw std::runtime_error("planarMirrors.size: expected 0.01..20000 m");
        m.tint = vec3(o["tint"], "tint", m.tint);
        m.tint = {std::clamp(m.tint.x, 0.f, 1.f), std::clamp(m.tint.y, 0.f, 1.f), std::clamp(m.tint.z, 0.f, 1.f)};
        m.resolutionScale = number(o, "resolutionScale", m.resolutionScale, 0.25f, 1.f);
        m.maxDistance = number(o, "maxDistance", 0, 0, 1e5f);
        m.minScreenFraction = number(o, "minScreenFraction", m.minScreenFraction, 0, 1);
        m.enabled = o.getBool("enabled", true);
        m.mask = o.getStr("mask", "");
        out.push_back(m);
    }
    return out;
}

} // namespace planar_mirror
} // namespace aiverse::render
