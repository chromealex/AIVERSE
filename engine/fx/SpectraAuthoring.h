// Graphs of effects in the editor. The steps are in engine/fx/fledge/EffectGraph.h (editGraph, graphNodes).
#pragma once
#include "SpectraVolumeGraph.h"
#include "VfxGraph.h"

namespace nemi::spectra::authoring {

inline Json* node(Json& graph, const std::string& id) {
    Json* nodes = graph.find("nodes");
    if (!nodes || !nodes->isArray()) return nullptr;
    for (Json& item : nodes->itemsMut())
        if (item.getStr("id") == id) return &item;
    return nullptr;
}
inline bool checkVersion(const Json& graph) { return graph.isObject() && (graph.getInt("version") == 1 || graph.getInt("version") == 2); }
inline Json newGraphV2() { return fledge::graphNodes()["newGraph"]; }

} // namespace nemi::spectra::authoring
