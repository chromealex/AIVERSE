#pragma once
#include "Modeling.h"
#include <array>
#include <set>

namespace aiverse::modeling::anatomy {
// Stable semantic keys are also Modeling node/material names. Local coordinates
// are metres, Y up. Geometry is an ordinary Modeling specification at each LOD.
struct Layer {
    std::string id, en, ru;
    float3 color;
    float opacity = 1;
};
struct Structure {
    std::string id, en, ru, layer, joint;
    std::vector<std::string> related;
    float3 center, radii;
    std::array<Json, 2> geometry;
    Json detail{}; // Full surface for isolated inspection.
};
struct Catalog {
    std::vector<Layer> layers;
    std::vector<Structure> parts;
    void validate() const;
    const Structure& at(const std::string& id) const;
    Json index(const std::string& language, const std::string& query = {}) const;
};
struct View {
    int lod = 0;
    std::set<std::string> hidden, hiddenLayers;
    std::string isolate;
    Json inspector;
};
const std::string& referenceSurfaces();
const Catalog& teachingBody();
// A normal Modeling document ready for rig binding, export or inspection.
Json document(const Catalog& catalog, const View& view);
Json inspect(const Json& doc, const Json& sample = {});
} // namespace aiverse::modeling::anatomy
