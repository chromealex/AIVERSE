#include "engine/toolkit/fledge/Stages.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {

using namespace detail;

bool stepActions(std::span<const ActionStep> plan, ActionRun& run, uint64_t tick, const ActionAnswers& a) {
    static_assert(sizeof(ActionStep) == sizeof(::PlanStage) && sizeof(ActionRun) == sizeof(::PlanState));
    const SmallMemory memory;
    const ::PlanTurn turn = nemi_fdg_stages_turned(items(plan), value(run), tick, {a.begin, a.owner}, {a.look, a.owner}, {a.end, a.owner});
    std::memcpy(&run, &turn.now, sizeof run);
    return turn.taken;
}

std::vector<int32_t> actsFor(std::span<const TaggedAct> list, uint64_t tags) {
    static_assert(sizeof(TaggedAct) == sizeof(::TagOffer));
    const ThreadMemory memory;
    return copiedAs<int32_t>(nemi_fdg_stages_offered(items(list), tags));
}

} // namespace nemi::fledge
