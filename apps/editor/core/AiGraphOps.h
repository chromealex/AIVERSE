// Documents of AI: plans and frozen models as the library of behavior reads them, for the editor and Studio.
#pragma once
#include "Workspace.h"
#include <nemilib/BehaviorData.h>
#include <nemilib/BehaviorIdentity.h>
#include <nemilib/BehaviorModelBinding.h>
#include <stdexcept>

namespace nemi::editor {
namespace ai_graph_ops {
inline constexpr std::size_t maxBytes=256*1024;
inline Json validate(const Json& graph) {
    if (!graph.isObject() || graph.dump(-1).size()>maxBytes)
        throw std::runtime_error("AI graph must be an object within 256 KiB");
    const auto authored=lib::readAiPlanning(graph);
    auto canonical=lib::writeAiPlanning(authored);
    if (canonical.dump(2).size()+1>maxBytes) throw std::runtime_error("Canonical AI graph exceeds 256 KiB");
    Json out=Json::object();out.set("ok",Json::fromBool(true));
    out.set("graph",std::move(canonical));
    out.set("definitions",Json::number(static_cast<int64_t>(authored.definitions.size())));
    Json hashes=Json::object();
    for(const auto& d:authored.definitions)
        hashes.set(std::to_string(d.id),Json::string(std::to_string(
            lib::aiDefinitionHash(std::span<const lib::AiPlanningDefinition>(&d,1)))));
    out.set("definitionHashes",std::move(hashes));
    return out;
}
inline Json validateModel(const Json& doc){
    if(!doc.isObject()||doc.dump(-1).size()>maxBytes)throw std::runtime_error("Invalid AI model document size");
    const auto model=lib::readAiModel(doc);
    Json out=Json::object();out.set("ok",Json::fromBool(true));
    out.set("model",lib::writeAiModel(model));
    out.set("modelHash",Json::string(std::to_string(lib::aiFrozenModelHash(model))));
    return out;
}
} // namespace ai_graph_ops

// What the operations of apps/editor/fledge/ai_ops.fdg ask of the library, the files and the history of the project.
std::optional<Json> aiAnswer(Workspace& ws,const std::string& what,const Json& with);
} // namespace nemi::editor
