#pragma once
#include "Model.h"
#include "StaticPointShadows.h"
namespace nemi::render {
// Deterministic, camera-independent local visibility (lit_scene.fdg). Radius is in mesh-local units.
float localDiffuseVisibility(const StaticShadowGeometry& geometry,float3 position,float3 normal,float radius,int samples);
// Bake self-occlusion per static mesh, including its opaque primitive boundaries (mesh_open.fdg): the number of vertices.
// Does not include other scene instances. Existing color alpha is never overwritten; a failed bake leaves the model as it is.
// Double-sided cloth (folds seen from both sides) also stores the back-face visibility in COLOR_0 red;
// that needs white vertex colours, which are then switched off for the material (multiplying by white).
size_t bakeMeshOcclusion(Model& model,float radius=.75f,int samples=64);
}
