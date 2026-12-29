#pragma once
// Which places of things are free for someone, the best first: smart_places.fdg.
#include "engine/fledge/Minds.h"
#include "engine/toolkit/Reservations.h"

namespace nemi::lib {

// Slot IDs are positive, stable IDs allocated by the existing capacity owner.
// object is the owner's stable semantic identity; the ECS adapter must resolve
// it to a live, generation-safe Entity before query/commit.
struct AiSmartSlot {
    std::int64_t slot{};
    std::uint64_t object{}, action{};
    AiQueryCandidate sample{};
};
// Availability, reachability and permission are owner-supplied snapshot facts.
// No occupancy state is stored in this descriptor or the ranking result.
AiQueryResult querySmartObjects(std::span<const AiSmartSlot> slots, const AiQueryConfig& config, std::size_t budget, std::size_t top);
// Owner snapshot: filter unavailable slots using the exact same admission
// check as reserve. Validate all descriptors before filtering; an unavailable
// slot cannot conceal duplicate or malformed data. Bounded by candidate count
// and ticket inspections; the reservation owner still revalidates on commit.
AiQueryResult queryAvailableSmartObjects(std::span<const AiSmartSlot> slots, const systems::ReservationBook& book, const systems::Quantities& capacity,
                                         const AiQueryConfig& config, std::size_t budget, std::size_t top, std::size_t ticketBudget);

} // namespace nemi::lib
