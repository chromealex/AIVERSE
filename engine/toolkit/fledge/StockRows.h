#pragma once
// A stock and its tickets as stock.fdg takes them. Only for the .cpp files of this folder.
#include "engine/toolkit/Reservations.h"
#include <vector>

namespace nemi::lib::systems::stockRows {

using Row = std::vector<int64_t>;

inline void put(Row& out, const Quantities& amounts) {
    for (const auto [thing, amount] : amounts) out.insert(out.end(), {thing, amount});
}
inline Row row(const Quantities& amounts) {
    Row out;
    out.reserve(2 * amounts.size());
    put(out, amounts);
    return out;
}
inline void put(Row& out, const std::pair<const int64_t, Reservation>& ticket) {
    out.insert(out.end(), {ticket.first, ticket.second.owner, int64_t(ticket.second.amounts.size())});
    put(out, ticket.second.amounts);
}
inline Row row(const ReservationBook& book) {
    Row out;
    for (const auto& ticket : book.tickets) put(out, ticket);
    return out;
}

} // namespace nemi::lib::systems::stockRows
