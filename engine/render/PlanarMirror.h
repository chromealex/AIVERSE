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
#include <string>
#include <vector>

namespace nemi::render {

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

// The code of all this is engine/fledge/flat_mirror.fdg.
// Plane (n, d) with n·x + d = 0, n = unit normal of the reflecting side.
float4 plane(const PlanarMirror& m);
inline float signedDistance(const float4& p, float3 x) { return p.x * x.x + p.y * x.y + p.z * x.z + p.w; }

// Reflection through the plane: x' = x - 2 (n·x + d) n. det = -1 (flips triangle winding).
mat4 reflection(const float4& p);

// Rectangle corners (counter-clockwise seen from the reflecting side).
void corners(const PlanarMirror& m, float3 out[4]);

// Oblique near-plane clipping (Lengyel): replaces the near plane of the world->clip matrix with `clipPlane` (world, the kept side
// positive). Every point keeps its screen position; points with clipPlane·x < 0 fall in front of the near plane and are clipped.
// Takes any combined matrix, including a mirrored view (det < 0) that no Camera pose can express.
mat4 obliqueNearPlane(const mat4& clip, const float4& c, bool zeroToOne);

// Screen footprint of the rectangle: the quad clipped against the view volume in homogeneous
// space (exact, also when it crosses the near plane), bounding box in NDC.
struct Footprint {
    bool visible = false;
    float x0 = 0, y0 = 0, x1 = 0, y1 = 0;   // NDC, y up
    float fraction() const { return visible ? (x1 - x0) * (y1 - y0) * 0.25f : 0.f; }
};
Footprint footprint(const mat4& viewProj, const float3 quad[4], bool zeroToOne);

// Distance from a point to the rectangle (0 on it).
float distanceTo(const PlanarMirror& m, float3 p);

// JSON: [{ "id", "center": [x,y,z], "normal": [x,y,z], "up": [x,y,z], "size": [w,h],
//          "tint": [r,g,b], "resolutionScale", "maxDistance", "minScreenFraction", "enabled", "mask" }]
std::vector<PlanarMirror> parse(const Json& j);

} // namespace planar_mirror
} // namespace nemi::render
