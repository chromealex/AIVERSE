#pragma once
// Light that is worked out when a scene loads. The code is Fledge: lit_scene.fdg.
#include "Math3D.h"
#include "engine/spatial/fledge/RayTree.h"
#include <cstdint>
#include <vector>

namespace nemi::render {
struct StaticPointShadow {
    int resolution=0;
    float bias=.025f;
    // Cheap receiver filter: at most the 4x4 tent PCF (no 6x6 B-spline, no PCSS widening).
    // Rides in the sign of the packed bias (StaticLightGrid.h, LightShaders.h gridVisibility).
    bool fastFilter=false;
    float3 emitterNormal{}; // Nonzero: diffuse-only hemisphere emitter for a baked bounce.
    std::vector<float> distances;
    std::vector<float3> normals; // Hit-plane normals allow receiver-plane depth correction.
    std::vector<float> squares;  // Nonempty: probe visibility moments (distances = mean, squares = mean square).
};
// Load-time acceleration structure for immutable opaque geometry. Two-sided occlusion.
class StaticShadowGeometry {
public:
    struct Triangle { float3 a,b,c; uint32_t surface=0; };
    std::vector<Triangle> triangles;
    std::vector<float3> albedos;
    static float3 cubeDirection(int face,float u,float v);
    // Puts the triangles in the order of the leaves of the tree.
    void build();
    // The way to the nearest triangle that is further than a millimetre, `limit` without one.
    float distance(float3 origin,float3 direction,float limit,float3* normal=nullptr,float3* albedo=nullptr) const;
    StaticPointShadow bake(float3 origin,float radius,int resolution) const;
    // Probe visibility as distance moments over sub x sub rays per cube texel (Chebyshev at runtime).
    StaticPointShadow bakeMoments(float3 origin,float radius,int resolution,int sub=4) const;
    const std::vector<fledge::RayNode>& nodes() const { return nodes_; }
    const std::vector<fledge::RayTri>& rays() const { return rays_; }
private:
    std::vector<fledge::RayNode> nodes_;
    std::vector<fledge::RayTri> rays_;   // `triangles` as the tree reads them
};
}
