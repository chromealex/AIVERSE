// SpectraFX graph asset v1. Strict, versioned JSON authoring interchange.
// JSON is presentation data and cannot modify deterministic game state.
// Only public node fields and typed defaults are serialized, not runtime FX handles.
// The code is engine/fledge/cue_graph.fdg.
#pragma once
#include <string>
#include <utility>
#include "../data/Json.h"
#include "SpectraFxGraphRegistry.h"

namespace nemi::fx {

struct SpectraFxGraphAsset {
    std::string name;
    SpectraFxGraph graph;
    SpectraFxGraphParameters defaults;
};

class SpectraFxGraphAssetCodec {
public:
    static constexpr int kVersion = 1;

    // All or nothing: a wrong file leaves `out` as it was.
    static bool read(const Json& json, SpectraFxGraphAsset& out, std::string* error = nullptr);
    static bool readText(const std::string& text, SpectraFxGraphAsset& out, std::string* error = nullptr);
    static Json write(const SpectraFxGraphAsset& asset);

    static bool install(SpectraFxGraphRegistry& registry, const Json& json,
                        std::string* error = nullptr) {
        SpectraFxGraphAsset parsed;
        if (!read(json,parsed,error)) return false;
        return registry.define(std::move(parsed.name),std::move(parsed.graph),
                               std::move(parsed.defaults),error);
    }
};
} // namespace nemi::fx
