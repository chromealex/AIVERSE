#pragma once
#include <aiverselib/BehaviorRuntime.h>
#include "engine/core/Hash.h"

namespace aiverse::lib {
// Single identity contract for runtime schedules, captures and native graph authoring.
// Keep field order and domain tag stable for existing saves.
inline std::uint64_t aiDefinitionHash(std::span<const AiPlanningDefinition> definitions) {
    Hasher h;
    h.str("aiverse.ai.planning.v2");
    h.u64(definitions.size());
    for (const auto& d:definitions) {
        h.u32(d.id);h.u32(static_cast<std::uint32_t>(d.kind));h.u32(d.root);
        h.u64(d.stateBudget);h.u64(d.workBudget);h.u64(d.actions.size());
        for (const auto& a:d.actions) {
            h.u32(a.id);h.u32(a.cost);h.u64(a.requiresFacts.yes);h.u64(a.requiresFacts.no);
            h.u64(a.set);h.u64(a.clear);
        }
        h.u64(d.methods.size());
        for (const auto& m:d.methods) {
            h.u32(m.id);h.u32(m.task);h.u64(m.requiresFacts.yes);h.u64(m.requiresFacts.no);
            h.u64(m.subtasks.size());for (auto t:m.subtasks) h.u32(t);
        }
        h.u64(d.nodes.size());
        for (const auto& n:d.nodes) {
            h.u32(static_cast<std::uint32_t>(n.kind));h.u32(n.first);h.u32(n.count);
            h.u32(n.intent);h.u64(n.condition.yes);h.u64(n.condition.no);
        }
        h.u64(d.edges.size());for (auto e:d.edges) h.u32(e);
    }
    return h.value();
}

} // namespace aiverse::lib
