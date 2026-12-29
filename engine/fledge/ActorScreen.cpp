#include "ActorScreen.h"
#include "Call.h"
#include <bit>

namespace nemi::fledge::screen {
using namespace nemi::fledge::detail;

namespace {
template <class T> Items one(const T& x) { return {const_cast<T*>(&x), 1, sizeof(T)}; }

// Marks of a screen: about 40, a line of the feed or an item of the bag one more. A call that fills the room is asked again with more.
template <class T, class Call> std::span<const T> filled(std::vector<T>& room, size_t start, Call call) {
    if (room.empty()) room.resize(start);
    for (;;) {
        const auto n = size_t(call(items(std::span(room))));
        if (n < room.size()) return std::span(room).first(n);
        room.resize(room.size() * 2);
    }
}

std::vector<std::vector<std::string>> split(const fl_arr_str& rows) {
    std::vector<std::vector<std::string>> out;
    for (const auto& row : detail::texts(rows)) {
        auto& parts = out.emplace_back();
        for (size_t at = 0, end; at <= row.size(); at = end + 1) {
            end = std::min(row.find(' ', at), row.size());
            parts.push_back(row.substr(at, end - at));
        }
    }
    return out;
}
} // namespace

const std::vector<Text>& texts() {
    static const std::vector<Text> out = [] {
        const ThreadMemory memory;
        std::vector<Text> list;
        for (const auto& row : split(nemi_fdg_screen_texts())) {
            auto& text = list.emplace_back(row[0]);
            for (size_t i = 1; i < row.size(); ++i)
                text.with.emplace_back(row[i] == "time" ? With::Time : row[i] == "weapon" ? With::Weapon : row[i] == "name" ? With::Item : With::Number, row[i]);
        }
        return list;
    }();
    return out;
}

const std::vector<Button>& buttons() {
    static const std::vector<Button> out = [] {
        const ThreadMemory memory;
        std::vector<Button> list;
        for (const auto& row : split(nemi_fdg_touch_names())) {
            const bool digit = row[1].size() == 1;
            list.push_back({row[0], digit ? "" : "touch." + row[1], digit ? row[1] : ""});
        }
        return list;
    }();
    return out;
}

std::span<const Mark> over(const Hand& hand, const Zone& zone, std::span<const Event> feed, std::span<const double> crates, float width, float height,
                           float letters) {
    static thread_local std::vector<Mark> room;
    const SmallMemory memory;
    return filled(room, 128, [&](Items to) { return nemi_fdg_screen_over(to, one(hand), one(zone), items(feed), items(crates), width, height, letters); });
}

std::span<const Mark> panel(const Panel& from, std::span<const int32_t> bag) {
    static thread_local std::vector<Mark> room;
    const SmallMemory memory;
    return filled(room, 64, [&](Items to) { return nemi_fdg_screen_panel(to, one(from), items(bag)); });
}

std::span<const Wall> wall(const Circle& zone, double x, double z, double reach) {
    static thread_local std::vector<Wall> room;
    const SmallMemory memory;
    return filled(room, 804, [&](Items to) { return nemi_fdg_screen_wall(to, value(zone), x, z, reach); });
}

std::span<const Spot> touch(const TouchPlayer& player) {
    static thread_local std::vector<Spot> room;
    const SmallMemory memory;
    return filled(room, 32, [&](Items to) { return nemi_fdg_touch_spots(to, value(player)); });
}

Felt feel(Feel& state, uint32_t shots, uint32_t hits, uint32_t life, uint32_t reload, bool walks, double dt) {
    const SmallMemory memory;
    const auto said = uint32_t(nemi_fdg_screen_feel(one(state), shots, hits, life, reload, walks, dt));
    return {(said & 1) != 0, (said & 2) != 0, said / 4};
}
} // namespace nemi::fledge::screen
