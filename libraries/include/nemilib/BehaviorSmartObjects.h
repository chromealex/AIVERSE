#pragma once
#include <nemilib/BehaviorContext.h>
#include "engine/toolkit/fledge/SmartPlaces.h"

namespace nemi::lib {

inline bool validSmartSlot(const AiSmartSlot& s) {
    return s.slot>0 && s.object && s.action && s.sample.id==std::uint64_t(s.slot);
}
// Call only at the canonical command barrier. Current descriptor and capacity
// are resolved by the host; authorization must validate the actor, object,
// requested action, spatial admission and permission. A proposal is not a lease.
template<class Authorize>
systems::ReserveResult claimSmartObject(systems::ReservationBook& book,
                                       const systems::Quantities& capacity,
                                       const AiSmartSlot& current,
                                       std::int64_t ticket,std::int64_t owner,
                                       Authorize authorize) {
    if (!validSmartSlot(current) || ticket<=0 || owner<=0 ||
        !authorize(owner,current.object,current.action))
        return systems::ReserveResult::Invalid;
    return systems::reserve(book,capacity,ticket,owner,{{current.slot,1}});
}
// Use existing systems::release on completion, cancellation or actor/object
// destruction. Do NOT commit/consume a reusable seat's capacity.

} // namespace nemi::lib
