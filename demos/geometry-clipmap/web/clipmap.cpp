#include "engine/render/GeometryClipmap.h"
#include <emscripten/emscripten.h>

using namespace aiverse::render;

namespace {
const GeometryClipmapTemplates mesh{8};
GeometryClipmapPlan plan;
}

extern "C" {
EMSCRIPTEN_KEEPALIVE const GeometryClipmapVertex* lattice() { return mesh.vertices().data(); }
EMSCRIPTEN_KEEPALIVE const uint32_t* indices(unsigned id) {
    return mesh.indices(static_cast<GeometryClipmapTopology>(id)).data();
}
EMSCRIPTEN_KEEPALIVE unsigned indexCount(unsigned id) {
    return mesh.indices(static_cast<GeometryClipmapTopology>(id)).size();
}
EMSCRIPTEN_KEEPALIVE unsigned vertexCount() { return mesh.vertices().size(); }
EMSCRIPTEN_KEEPALIVE void moveCamera(int xCm, int zCm, unsigned levels) {
    plan = planGeometryClipmap({8, levels, 25}, xCm, zCm);
}
EMSCRIPTEN_KEEPALIVE int levelX(unsigned i) { return plan.levels[i].originXcm; }
EMSCRIPTEN_KEEPALIVE int levelZ(unsigned i) { return plan.levels[i].originZcm; }
EMSCRIPTEN_KEEPALIVE int spacing(unsigned i) { return plan.levels[i].spacingCm; }
EMSCRIPTEN_KEEPALIVE int topology(unsigned i) { return int(plan.levels[i].topology); }
}
