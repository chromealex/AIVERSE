// Stocks of which parts are promised: stock.fdg.
#include "engine/fledge/Call.h"
#include "StockRows.h"

namespace nemi::lib::systems {

using namespace fledge::detail;

namespace {

static_assert(int(ReserveResult::Missing) == 5);
using namespace stockRows;
// A question about one ticket needs no other.
Row row(const ReservationBook& book, int64_t ticket) {
    Row out;
    if (const auto it = book.tickets.find(ticket); it != book.tickets.end()) put(out, *it);
    return out;
}

} // namespace

bool canReserve(const ReservationBook& book, const Quantities& stock, const Quantities& requested) {
    const SmallMemory memory;
    const Row all = row(book), stored = row(stock), asked = row(requested);
    return nemi_fdg_stock_may_keep(items(std::span(all)), items(std::span(stored)), items(std::span(asked)));
}

ReserveResult reserve(ReservationBook& book, const Quantities& stock, int64_t ticket, int64_t owner, const Quantities& requested) {
    const SmallMemory memory;
    const Row all = row(book), stored = row(stock), asked = row(requested);
    const auto found = ReserveResult(nemi_fdg_stock_keep(items(std::span(all)), items(std::span(stored)), ticket, owner, items(std::span(asked))));
    if (found == ReserveResult::Ok) book.tickets.emplace(ticket, Reservation{owner, requested});
    return found;
}

ReserveResult release(ReservationBook& book, int64_t ticket, int64_t owner) {
    const SmallMemory memory;
    const Row one = row(book, ticket);
    const auto found = ReserveResult(nemi_fdg_stock_give_back(items(std::span(one)), ticket, owner));
    if (found == ReserveResult::Ok) book.tickets.erase(ticket);
    return found;
}

ReserveResult commit(ReservationBook& book, Quantities& stock, int64_t ticket, int64_t owner) {
    const SmallMemory memory;
    const Row all = row(book);
    Row stored = row(stock);
    const auto found = ReserveResult(nemi_fdg_stock_take(items(std::span(all)), items(std::span(stored)), ticket, owner));
    if (found != ReserveResult::Ok) return found;
    const int64_t* now = stored.data();
    for (auto& [thing, amount] : stock) {
        amount = now[1];
        now += 2;
    }
    book.tickets.erase(ticket);
    return found;
}

} // namespace nemi::lib::systems
