#include "engine/fx/fledge/EffectGraph.h"
#include "engine/fledge/Call.h"
#include "engine/fledge/generated/nemi_fdg.h"
#include "engine/fx/SpectraDataInterfaces.h"
#include <limits>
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

bool graphName(std::string_view name, bool dash) { return nemi_fdg_effect_graph_name(detail::given(name), dash); }

Json graphNodes() {
    const detail::SmallMemory memory;
    return Json::parse(detail::text(nemi_fdg_effect_graph_nodes()));
}

bool editGraph(Json& graph, const std::string& action, const Json& args, std::string& error) {
    const detail::SmallMemory memory;
    const std::string from = graph.dump(-1), values = args.dump(-1);
    std::string out = detail::text(nemi_fdg_effect_graph_edit(detail::given(from), detail::given(action), detail::given(values)));
    if (!out.starts_with('{')) {
        error = std::move(out);
        return false;
    }
    graph = Json::parse(out);
    error.clear();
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

std::vector<float> dataInterfaceRows(const DataInterfaceBindings& bindings, const InstanceParameterTable& parameters) {
    std::vector<float> rows;
    for (const auto& [name, b] : bindings) {
        const auto found = parameters.find(name);
        if (found == parameters.end() || found->second.slot >= 8) return {};
        const auto& p = found->second;
        rows.insert(rows.end(), {float(p.slot), p.minimum, p.maximum, b.scale, b.offset, b.fallback, b.required ? 1.f : 0.f});
    }
    return rows;
}

bool sampleDataInterfaces(const DataInterfaceBindings& bindings, const InstanceParameterTable& parameters, const DataInterfaceRegistry* registry,
                          render::float3 at, const std::array<float, 8>& previous, std::array<float, 8>& out, std::string& error,
                          DataInterfaceSampleStats* stats) {
    std::array<int32_t, 3> counts{};
    int missing = -1;
    if (!bindings.empty()) {
        auto rows = dataInterfaceRows(bindings, parameters);
        if (rows.empty()) {
            error = "SpectraFX dataInterfaces: invalid parameter slot";
            if (stats) *stats = {};
            return false;
        }
        std::vector<float> given;
        for (const auto& [name, b] : bindings) {
            float value = 0;
            given.push_back(registry && registry->sample(b.provider, b.channel, at, value) ? value : std::numeric_limits<float>::quiet_NaN());
        }
        std::array<float, 8> next = previous;
        const SmallMemory memory;
        missing = nemi_fdg_graph_take(view(rows), view(given), view(next), items(std::span(counts)));
        if (missing < 0) out = next;
    } else out = previous;
    if (stats) *stats = {uint32_t(counts[0]), uint32_t(counts[1]), uint32_t(counts[2])};
    if (missing < 0) error.clear();
    else error = "SpectraFX dataInterfaces: required provider/channel or value unavailable for '" + std::next(bindings.begin(), missing)->first + "'";
    return missing < 0;
}

bool migrateLiveInstanceParameters(const InstanceParameterTable& before, const InstanceParameterTable& after, const std::array<float, 8>& current,
                                   std::array<float, 8>& migrated) noexcept {
    std::vector<float> old, now;
    for (const auto& [name, p] : before) {
        const auto found = after.find(name);
        const bool stays = found != after.end();
        old.insert(old.end(), {float(p.slot), p.minimum, p.maximum, stays ? float(found->second.slot) : -1.f, stays ? found->second.minimum : 0.f,
                               stays ? found->second.maximum : 0.f});
    }
    for (const auto& [name, p] : after) now.insert(now.end(), {float(p.slot), p.initial, p.minimum, p.maximum, before.count(name) ? 0.f : 1.f});
    auto next = current;
    const SmallMemory memory;
    if (!nemi_fdg_graph_inputs_go_on(view(old), view(now), view(next))) return false;
    migrated = next;
    return true;
}

} // namespace nemi::spectra
