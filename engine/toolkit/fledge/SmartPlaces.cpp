#include "SmartPlaces.h"
#include "StockRows.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cstddef>

namespace nemi::lib {

using namespace fledge::detail;

namespace {

static_assert(sizeof(AiSmartSlot) == sizeof(::SmartPlace) && offsetof(AiSmartSlot, sample) == offsetof(::SmartPlace, sample) && int(AiQueryStatus::BudgetExceeded) == 2);

int64_t few(size_t n) { return int64_t(std::min(n, kMost)); }
AiQueryResult result(std::span<const AiSmartSlot> slots, int32_t told, const fl_arr_long& rows) {
    AiQueryResult out{AiQueryStatus(told), {}};
    out.ranked.reserve(size_t(rows.len / 2));
    for (int64_t i = 0; i < rows.len; i += 2) out.ranked.push_back({slots[size_t(rows.ptr[i])].sample.id, rows.ptr[i + 1]});
    return out;
}

} // namespace

AiQueryResult querySmartObjects(std::span<const AiSmartSlot> slots, const AiQueryConfig& config, size_t budget, size_t top) {
    const ThreadMemory memory;
    std::array<int32_t, 1> told{};
    const auto rows = nemi_fdg_smart_ranked(items(slots), value(config), few(budget), few(top), items(std::span(told)));
    return result(slots, told[0], rows);
}

AiQueryResult queryAvailableSmartObjects(std::span<const AiSmartSlot> slots, const systems::ReservationBook& book, const systems::Quantities& capacity, const AiQueryConfig& config,
                                         size_t budget, size_t top, size_t ticketBudget) {
    const ThreadMemory memory;
    const auto all = systems::stockRows::row(book), there = systems::stockRows::row(capacity);
    std::array<int32_t, 1> told{};
    const auto rows = nemi_fdg_smart_best(items(slots), items(std::span(all)), items(std::span(there)), few(book.tickets.size()), value(config), few(budget), few(top), few(ticketBudget), items(std::span(told)));
    return result(slots, told[0], rows);
}

} // namespace nemi::lib
