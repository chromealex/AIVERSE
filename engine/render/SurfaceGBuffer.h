// Shared surface G-buffer (rt/materials stage 3): world normal (octahedral) + roughness + metallic of
// the frontmost opaque model surface, written by the opaque model pass as a second colour attachment
// (MRT) ONLY while some consumer requested it (PostProcess::wantsSurfaceGBuffer or
// Renderer3D::setSurfaceGBufferRequested). Without a request no texture exists and no pass is split.
// Written by shaders/model_draw.fdg with NEMI_SURFACES >= 1.
//
// Format (RGBA16F, cleared to 0, linear, same size as the scene target):
//   xy = octahedral world normal in [-1, 1] (on_eight of shaders/model_draw.fdg), z = perceptual roughness in
//   [0.045, 1] (z < kSurfaceGBufferValidMin: no model surface, e.g. sky, terrain, lit meshes,
//   unlit materials: consumers fall back to their own normal), w = metallic in [0, 1].
// Consumers: PRISMA SSR (screenSpaceReflections.surfaceGBuffer = 1), the RT reflection pass (stage 4).
// The normal includes normal maps, Shader Graph "normal" outputs and back-face flipping exactly as
// the visible PBR shading. Not LumaWeave's format (signed xyz normal + roughness): LumaWeave keeps
// its own receiver pass (see docs/handoffs/rt-materials-2026-11-29.md, "LumaWeave adapter").
#pragma once

#include <algorithm>
#include <cmath>

namespace nemi::render::gbuffer {

constexpr float kSurfaceGBufferValidMin = 0.02f;

// ---- C++ reference of the shader encoding (tests, CPU tools). Same math as on_eight there.
struct OctNormal { float x = 0, y = 0; };
inline OctNormal octEncode(float nx, float ny, float nz) {
    const float l1 = std::fabs(nx) + std::fabs(ny) + std::fabs(nz);
    if (!(l1 > 0.0f)) return {0.0f, 0.0f};
    nx /= l1; ny /= l1; nz /= l1;
    if (nz >= 0.0f) return {nx, ny};
    return {(1.0f - std::fabs(ny)) * (nx >= 0.0f ? 1.0f : -1.0f), (1.0f - std::fabs(nx)) * (ny >= 0.0f ? 1.0f : -1.0f)};
}
inline void octDecode(OctNormal e, float& nx, float& ny, float& nz) {
    nx = e.x; ny = e.y; nz = 1.0f - std::fabs(e.x) - std::fabs(e.y);
    const float t = std::max(-nz, 0.0f);
    nx += nx >= 0.0f ? -t : t;
    ny += ny >= 0.0f ? -t : t;
    const float l = std::sqrt(nx * nx + ny * ny + nz * nz);
    if (l > 0.0f) { nx /= l; ny /= l; nz /= l; }
}

} // namespace nemi::render::gbuffer
