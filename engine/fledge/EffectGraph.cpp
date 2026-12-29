#include "engine/fledge/EffectGraph.h"
#include "engine/fledge/Call.h"
#include "engine/fledge/generated/nemi_fdg.h"
#include "engine/fx/SpectraDataInterfaces.h"
#include <sstream>

namespace nemi::fledge {

bool effectOfGraph(const Json& graph, const Json& overrides, std::string& effect, std::vector<std::string>& errors) {
    const detail::SmallMemory memory;
    const std::string text = graph.dump(-1), values = overrides.dump(-1);
    std::string out = detail::text(nemi_fdg_effect_graph(detail::given(text), detail::given(values)));
    if (out.starts_with('{')) {
        effect = std::move(out);
        return true;
    }
    std::istringstream lines(out);
    for (std::string line; std::getline(lines, line);) errors.push_back(line);
    return false;
}

GraphNode graphNode(std::string_view type) { return GraphNode(nemi_fdg_effect_graph_node(detail::given(type))); }

bool graphName(std::string_view name, bool dash) { return nemi_fdg_effect_graph_name(detail::given(name), dash); }

bool placeAt(Json& object, const std::string& path, const Json& value) {
    const detail::SmallMemory memory;
    const std::string from = object.dump(-1), item = value.dump(-1);
    const std::string out = detail::text(nemi_fdg_effect_graph_placed(detail::given(from), detail::given(path), detail::given(item)));
    if (out.empty()) return false;
    object = Json::parse(out);
    return true;
}

} // namespace nemi::fledge

namespace nemi::spectra {

using namespace fledge::detail;

bool instanceParameterNameOk(std::string_view name) { return fledge::graphName(name, false); }

bool loadInstanceParameterTable(const Json& source, InstanceParameterTable& output, std::vector<std::string>& errors) {
    if (source.isNull()) {
        output.clear();
        return true;
    }
    const SmallMemory memory;
    std::array<float, 32> numbers{};
    const std::string json = source.dump(-1);
    std::string error = text(nemi_fdg_effect_inputs(given(json), view(numbers)));
    if (!error.empty()) {
        errors.push_back(std::move(error));
        return false;
    }
    output.clear();
    const float* n = numbers.data();
    for (const auto& [name, item] : source.members()) {
        output.emplace(name, InstanceParameterDef{uint32_t(n[0]), n[1], n[2], n[3]});
        n += 4;
    }
    return true;
}

bool loadDataInterfaceBindings(const Json& authored, const InstanceParameterTable& parameters, DataInterfaceBindings& output,
                               std::vector<std::string>& errors) {
    if (authored.isNull()) {
        output.clear();
        return true;
    }
    const SmallMemory memory;
    std::vector<std::string> names;
    std::vector<float> inputs;
    for (const auto& [name, p] : parameters) {
        names.push_back(name);
        inputs.insert(inputs.end(), {float(p.slot), p.initial, p.minimum, p.maximum});
    }
    std::array<float, 32> numbers{};
    const std::string json = authored.dump(-1);
    GivenTexts given_names(names);
    std::string error = text(nemi_fdg_effect_sources(given(json), given_names, view(inputs), view(numbers)));
    if (!error.empty()) {
        errors.push_back(std::move(error));
        return false;
    }
    output.clear();
    const float* n = numbers.data();
    for (const auto& [name, item] : authored.members()) {
        output.emplace(name, DataInterfaceBinding{item["provider"].str(), item["channel"].str(), n[0], n[1], n[2], n[3] != 0});
        n += 4;
    }
    return true;
}

} // namespace nemi::spectra
