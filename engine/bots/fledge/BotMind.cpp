#include "BotMind.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using detail::Items;
using detail::items;
using detail::pick;
using detail::SmallMemory;

#define CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)
#define BOT items(std::span(&w.slot, 36)), items(std::span(&n.known.x, 33))

namespace {
template <class Item, class Row> Items flat(std::span<const Row> rows) {
    return {const_cast<Row*>(rows.data()), rows.size() * (sizeof(Row) / sizeof(Item)), sizeof(Item)};
}
}

bool soundBotRules(const BotWords& w, const BotNumbers& n) { return CALL(bot_sound_rules)(BOT); }
bool soundBotState(const BotWords& w, const BotNumbers& n) { return CALL(bot_sound_state)(BOT); }
bool botThinks(BotWords& w, BotNumbers& n, std::span<const BotPerson> who, std::span<const BotPlace> at, int32_t me, std::span<const Vec3> points, std::span<const uint8_t> cover,
               bool (*ask)(void*, int32_t, int64_t), void* own) {
    const SmallMemory memory;
    return CALL(bot_mind_think)(BOT, flat<int64_t>(who), flat<Real>(at), me, flat<Real>(points), items(cover), {ask, own});
}

bool soundBotPoints(std::span<const Vec3> points, std::span<const int32_t> from, std::span<const int64_t> links) {
    return CALL(bot_points_sound)(flat<Real>(points), items(from), items(links));
}
int32_t nextBotPoint(std::span<const int32_t> from, std::span<const int64_t> links, int64_t budget, bool (*clear)(void*, int32_t, int32_t), void* own) {
    const SmallMemory memory;
    return nemi_fdg_bot_next_point(items(from), items(links), budget, {clear, own});
}
std::vector<Real> botFloors(const BotAgent& agent, int32_t wide, int32_t deep, int64_t most, std::span<Real, 6> box, std::span<const Real> near, std::span<int32_t> count,
                            int32_t (*ask)(void*, int32_t), void* own) {
    const detail::ThreadMemory memory;
    return detail::copiedAs<Real>(CALL(bot_floors)(items(std::span(&agent.x, 8)), wide, deep, most, items(box), items(near), items(count), {ask, own}));
}

} // namespace nemi::fledge
