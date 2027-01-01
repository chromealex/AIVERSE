// Growth forms of known species for TerraWeaveArborGrowth.h. Sizes are those of a grown tree in the open.
#pragma once
#include "engine/world/TerraWeaveArborGrowth.h"
#include <array>
#include <string_view>

namespace nemi::terraweave {

struct ArborSpecies {
    std::string_view name;      // also the leaf species (leafForm) unless `leaf` says otherwise
    std::string_view leaf;
    std::string_view bark;      // vegetation-pbr stem
    ArborGrowthForm form;
    uint32_t sprigPermille = 1000; // size of a sprig against leafForm's natural one
    std::array<float, 3> barkTint{1, 1, 1};
    uint32_t boughSides = 0, boughPermille = 1000; // cards show a bough of so many side sprigs, so long against a sprig
};

// The table is engine/fledge/tree_species.fdg.
inline const std::vector<ArborSpecies>& arborSpecies() {
    static const fledge::TreeSpecies table = fledge::treeSpecies(); // the names point into it
    static const auto all = [] {
        constexpr size_t width = fledge::kTreeForm + 3;
        std::vector<ArborSpecies> out(table.numbers.size() / width);
        for (size_t i = 0; i < out.size(); ++i) {
            const auto row = std::span(table.numbers).subspan(i * width, width);
            const float* tint = &table.tints[i * 3];
            out[i] = {table.texts[i * 3], table.texts[i * 3 + 1], table.texts[i * 3 + 2], arborFormOf(row), uint32_t(row[24]),
                      {tint[0], tint[1], tint[2]}, uint32_t(row[25]), uint32_t(row[26])};
        }
        return out;
    }();
    return all;
}
inline const ArborSpecies* findArborSpecies(std::string_view name) {
    for (const auto& s : arborSpecies()) if (s.name == name) return &s;
    return nullptr;
}

} // namespace nemi::terraweave
