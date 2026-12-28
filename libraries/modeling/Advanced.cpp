// GPU-TWIN: exempt — both are Fledge code (engine/fledge/rounding.fdg): import-time construction of topology, run once per edit.
#include "FledgeMesh.h"
namespace nemi::modeling {
void bevelConvex(Mesh &mesh, float amount) {
    require(amount > 0, "bevel amount must be positive");
    require(mesh.indices.size() <= 15000, "convex bevel input limited to 5000 triangles");
    mesh = meshOf(fledge::chamferMesh(places(mesh), mesh.indices, amount));
    fledge::projectMesh(full(mesh.vertices), fledge::Projection::Box, 1);
}
void smoothSubdivision(Mesh &mesh, int levels) {
    require(levels >= 1 && levels <= 4, "smooth subdivision levels must be 1..4");
    take(mesh, fledge::subdivideMesh(places(mesh), mesh.indices, levels));
    fledge::shadeMesh(full(mesh.vertices), mesh.indices);
    fledge::projectMesh(full(mesh.vertices), fledge::Projection::Box, 1);
}
} // namespace nemi::modeling
