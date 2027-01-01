// The lobby of online play (lobby.fdg): the file with the player's name, rows of queues, rooms and seats.
#pragma once
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge::lobby {

struct Install { // net.txt; key 0: there is none
    uint64_t key = 0;
    std::string name, address;
};
Install install(std::string_view file);
std::string installed(const Install& from);
std::string clock(int64_t seconds); // 1:05

inline constexpr int kIdle = 0, kFound = 2;                 // states of a queue
int queueState(int told, bool inMatch);                     // found is stale once that match is over
std::string queueNote(int state, bool own);                 // the key of a text or nothing
struct Doors { bool enter, watch; };
Doors doors(int phase, int taken, int seats, bool sameMap);

struct Seat { uint32_t client; int kind; bool ready, named; }; // kind: net::SlotKind
struct Row {
    std::string title, button; // keys of texts; without a title: the name of who sits there
    int next;                  // what the button makes of the seat, -1: no button
    bool mine, host, ready, free;
};
struct Room {
    std::vector<Row> rows;
    bool ready = false, canStart = false; // ready: the player who asks
};
Room room(uint32_t me, uint32_t host, bool iHost, std::span<const Seat> seats);

} // namespace nemi::fledge::lobby
