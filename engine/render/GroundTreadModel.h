// A model that gives way to bodies on the ground (GroundTread.h): its materials get treadGraph() and every vertex learns
// where the plant it belongs to is rooted.
//
// A patch holds hundreds of plants. Bent by the ground under each vertex, a flower at the edge of a trail would be drawn
// out between what lies and what stands, so all vertices of one plant are bent by the ground at its root. The root is
// found from the mesh: parts that hang together are one plant, a part that touches no ground (a leaf card, a flower on
// a stalk) belongs to the nearest part that does. It is written into the low bits of the texture coordinates, below
// 1/8192 of the texture: no new vertex stream, vertex colours stay the author's.
#pragma once
#include "engine/render/GroundTread.h"
#include "engine/render/Model.h"

namespace nemi::render {

// The code is engine/fledge/tread_roots.fdg.
namespace tread_detail {
float packUv(float uv, float share);                  // share -1..1
float unpackUv(float uv);
} // namespace tread_detail

struct TreadModel {
    bool rooted = false;                              // bends in the shader
    float reach = 0;                                  // mesh units at share 1; 0: every vertex is its own root
    int up = 1;                                       // axis of the mesh that points up
    float height = 0;                                 // model units
    float4 parameters(float root, float bend) const { return {root, bend, reach, float(up)}; }   // ModelDraw::vertexParameters
};

// Finds the plants and writes their roots. False: the mesh is left as it was (no texture room, tilted parts).
// SIMD / GPU-TWIN: exempt — once per model at load.
bool writeTreadRoots(Model& m, TreadModel& out);

// Before the upload. A model with a skin or with shader graphs of its own stays as it is (rooted = false).
TreadModel bindTread(Model& m, gfx::TextureHandle map);

} // namespace nemi::render
