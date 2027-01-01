// What a player can do at the door of a place in a city with an economy (city_deals.fdg).
#pragma once
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge::city {

struct Door { // money in whole coins, wages by the week
    int64_t price = 0, rent = 0, sells = 0, debt = 0, credit = 0, stash = 0, net = 0, wage = 0, managerWage = 0;
    int staff = 0, needed = 0, atWork = -1; // percent of the staff that came, -1: nothing to say
    bool owes = false, saved = false; // there may be less than one whole coin
    bool city = false, mine = false, free = false, rented = false, home = false, armed = false, works = false, managed = false;
};
struct Ware {
    enum What { Service, Thing, Business } what;
    int index; // in the rules
    int64_t number; // the rank of the player in a service, -1: not in it; else the price
    std::string name, rank;
};
struct Deal {
    std::string label;
    int what; // CommerceOp
    int64_t worth;
    int career; // -1: none
};
std::vector<Deal> deals(const std::string& kind, const std::string& business, const Door& door, std::span<const Ware> wares, std::string& title);
int nearestDoor(std::span<const int64_t> far, int64_t reach); // -1: none

} // namespace nemi::fledge::city
