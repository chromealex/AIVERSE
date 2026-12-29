#pragma once
#include "engine/toolkit/Tags.h"
#include "engine/toolkit/fledge/Stages.h"
#include "engine/gameplay/Diagnostics.h"
#include <span>
#include <vector>
namespace nemi::lib::systems {
struct Interaction {std::int64_t id=0,priority=0;TagQuery targetTags;};
struct InteractionOption {std::int64_t id=0;gameplay::Decision decision;};
// Deterministic menu order: descending priority then ascending action ID. Pure previews are advisory.
template<class Check>
std::vector<InteractionOption> interactions(std::span<const Interaction> definitions,std::uint64_t tags,Check check){
    static_assert(sizeof(Interaction)==sizeof(fledge::TaggedAct));
    std::vector<InteractionOption> result;
    for(const auto i:fledge::actsFor({reinterpret_cast<const fledge::TaggedAct*>(definitions.data()),definitions.size()},tags)){
        const auto id=definitions[std::size_t(i)].id;
        result.push_back({id,check(id)});
    }
    return result;
}
}
