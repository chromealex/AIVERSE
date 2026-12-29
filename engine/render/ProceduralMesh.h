// Procedural rigid meshes written straight into a render::Model: boxes, ellipsoids, tapered
// cylinders and discs attached to a node, in that node's local space. Used for asset-free
// presentation props (mannequin bodies, markers, segment displays, impact marks) by any host.
// Every shape gets smooth normals and planar UVs; call Model::finalize() once after writing.
#pragma once
#include "engine/render/Model.h"
#include <string>

namespace nemi::render {

struct ProceduralMaterial {
    std::string name;
    float4 baseColor{1, 1, 1, 1};   // linear
    float metallic = 0, roughness = 0.6f;
    float3 emissive{0, 0, 0};
    float emissiveStrength = 1;
    bool castShadow = true;
};

int addProceduralMaterial(Model& model, const ProceduralMaterial& spec);

// Appends one mesh to `node`. Shapes are grouped in primitives by material (setMaterial
// starts a new primitive). Destruction without finish() leaves the mesh unattached.
// The shapes are engine/fledge/body_shapes.fdg.
class ProceduralMeshWriter {
public:
    ProceduralMeshWriter(Model& model, int node, std::string name);
    void setMaterial(int material);
    // Axis-aligned in `orientation` (rotation of the box around its centre).
    void box(float3 center, float3 half, quat orientation = {});
    // Ellipsoid with radii along the axes of `orientation`.
    void ellipsoid(float3 center, float3 radii, quat orientation = {}, int rings = 10, int segments = 16);
    // Tapered cylinder from a (radius ra) to b (radius rb), with flat caps when `caps`.
    void frustum(float3 a, float3 b, float ra, float rb, int segments = 16, bool caps = true);
    // Flat disc facing `normal`.
    void disc(float3 center, float3 normal, float radius, int segments = 24);
    // Attaches the mesh to the node. Returns the mesh index.
    int finish();

private:
    friend struct ProceduralShapes;
    void close();
    Model& m_;
    int node_;
    MeshDef mesh_;
    Primitive current_;
    bool open_ = false;
};

} // namespace nemi::render
