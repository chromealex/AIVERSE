// The recipes of TERRAWEAVE for its generators (apps/editor/core/TerraWeaveRecipe.h), checked in apps/editor/fledge/terraweave_ops.fdg.
#include "apps/editor/core/TerraWeaveRecipe.h"
#include <cassert>
#include <stdexcept>
using namespace nemi;
using namespace nemi::editor;

template <class F> bool refused(F f) {
    try { f(); } catch (const std::exception&) { return true; }
    return false;
}

int main() {
    const auto hills = terraWeaveRecipe(Json::parse(R"({"seed":42,"reliefCm":1600,"basePeriodCm":2800,"octaves":4,"originXcm":-500})"));
    assert(hills.terrain.seed == 42 && hills.terrain.reliefCm == 1600);
    assert(hills.terrain.basePeriodCm == 2800 && hills.terrain.octaves == 4);
    assert(hills.origin.worldOriginXcm == -500 && hills.origin.cellSizeCm == 100);
    assert(refused([] { terraWeaveRecipe(Json::parse(R"({"octaves":13})")); }));
    assert(refused([] { terraWeaveRecipe(Json::parse(R"({"reliefCm":-5})")); }));

    const Json forest = terraWeaveForest(Json());
    assert(forest.getBool("enabled") && forest.getInt("spacingCm") == 1100 && forest.getInt("maxSlopePermille") == 1250);
    assert(refused([] { terraWeaveForest(Json::parse(R"({"seedOffset":-1})")); }));

    const auto painted = terraWeaveSparse(Json::parse(
        R"({"version":1,"chunkMetres":64,"spacingCm":50,"baseHeightCm":7,"revision":3,"chunks":[{"x":-1,"z":2}],"heights":[{"x":5,"z":-6,"h":90}]})"));
    assert(painted.chunkMetres == 64 && painted.baseHeightCm == 7 && painted.soil.spacingCm == 50 && painted.soil.revision == 3);
    assert(painted.chunks.size() == 1 && painted.chunks[0].x == -1 && painted.chunks[0].z == 2);
    assert(painted.soil.heights.size() == 1 && painted.soil.heights[0].first.z == -6 && painted.soil.heights[0].second == 90);
    assert(refused([] { terraWeaveSparse(Json::parse(R"({"version":2})")); }));
}
