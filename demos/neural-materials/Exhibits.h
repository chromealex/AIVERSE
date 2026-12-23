// Three vases of one surface: the original maps, and the same maps compressed by a network ten and thirty eight times.
#pragma once
#include "engine/render/Model.h"
#include <memory>
#include <string>

namespace aiverse::neuraldemo {
constexpr int kSurfaces = 2, kVariants = 3;            // wood, plates; original, detail, small
struct Exhibits {
    std::unique_ptr<render::Model> model;              // one vase; materials[surface * kVariants + variant]
    Json comparisons[kSurfaces][2];                    // "comparison" of the detail and the small tier
};
Exhibits build(const std::string& folder);             // throws when a file of demos/neural-materials/content is missing
std::vector<render::Material> dressed(const Exhibits&, int surface, int variant);   // materials for one draw
} // namespace aiverse::neuraldemo
