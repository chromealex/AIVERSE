#pragma once
// How the readers of world_papers.fdg are called. Only for the .cpp files here.
#include "engine/fledge/RulesDoc.h"
#include "engine/world/TerraWeaveTreePresets.h"

namespace nemi::world::papers {
// Calls a reader with a document. What it does not like is a fault of the paper.
template <class Read, class... More> fl_arr_long numbers(const fledge::RulesDoc& doc, Read read, More... more) {
    fl_arr_long out{};
    if (read(doc.texts(), doc.spots(), doc.hears(), doc.tell(), more..., &out)) throw JsonError(nemi_fdg_error());
    return out;
}
// The number of a kind of tree that has a name.
struct Preset {
    template <class Fn> operator Fn() const {
        Fn out{};
        out.fn = [](void*, fl_str name) {
            const auto& all = terraweave::botanicalTreePresets();
            const auto* found = terraweave::findBotanicalPreset(std::string_view(name.ptr, size_t(name.len)));
            return found ? int32_t(found - all.data()) : -1;
        };
        return out;
    }
};
inline constexpr Preset kPreset;
} // namespace nemi::world::papers
