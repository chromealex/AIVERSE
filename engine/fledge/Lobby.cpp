#include "Lobby.h"
#include "Call.h"

namespace nemi::fledge::lobby {
using namespace nemi::fledge::detail;

Install install(std::string_view file) {
    const ThreadMemory memory;
    Install out;
    const auto lines = nemi_fdg_lobby_install(given(file), items(std::span(&out.key, 1)));
    out.name = text(lines.ptr[0]);
    out.address = text(lines.ptr[1]);
    return out;
}

std::string installed(const Install& from) {
    const ThreadMemory memory;
    return text(nemi_fdg_lobby_installed(from.key, given(from.name), given(from.address)));
}

std::string clock(int64_t seconds) {
    const SmallMemory memory;
    return text(nemi_fdg_lobby_clock(seconds));
}

int queueState(int told, bool inMatch) { return nemi_fdg_lobby_queue(told, inMatch); }

std::string queueNote(int state, bool own) {
    const SmallMemory memory;
    return text(nemi_fdg_lobby_note(state, own));
}

Doors doors(int phase, int taken, int seats, bool sameMap) {
    const int bits = nemi_fdg_lobby_doors(phase, taken, seats, sameMap);
    return {(bits & 1) != 0, (bits & 2) != 0};
}

Room room(uint32_t me, uint32_t host, bool iHost, std::span<const Seat> seats) {
    const ThreadMemory memory;
    std::vector<LobbySeat> all;
    for (const auto& s : seats) all.push_back({int32_t(s.client), s.kind, s.ready, s.named});
    std::vector<int32_t> facts(seats.size() * 2 + 1);
    const auto keys = nemi_fdg_lobby_seats({int32_t(me), int32_t(host)}, iHost, items(std::span(all)), items(std::span(facts)));
    Room out;
    for (size_t i = 0; i < seats.size(); ++i) {
        const int bits = facts[2 * i];
        out.rows.push_back({text(keys.ptr[2 * i]), text(keys.ptr[2 * i + 1]), facts[2 * i + 1], (bits & 1) != 0, (bits & 2) != 0, (bits & 4) != 0, (bits & 8) != 0});
    }
    out.ready = (facts.back() & 1) != 0;
    out.canStart = (facts.back() & 2) != 0;
    return out;
}

} // namespace nemi::fledge::lobby
