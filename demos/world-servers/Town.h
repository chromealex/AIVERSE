// One square with people, kept by four servers of the engine that run in this page, and the same square on one server
// next to it to compare with. No device here, so tests run the same town.
#pragma once
#include "engine/net/shard/ShardTrial.h"
#include <array>
#include <map>
#include <optional>

namespace aiverse::town {
using namespace net::shard;
inline constexpr int kServers = 4, kReach = 3, kRegion = 8, kPeople = 110;
inline constexpr double kTick = .05, kRest = 3; // seconds: one tick, and until a stopped server starts again
struct Person { std::array<float, 3> before{}, now{}; float yaw = 0, step = 0; int owner = 0; bool young = false; };

class Town {
public:
    Town();
    void update(double dt);
    void stop(int server);             // cuts the power: only its journal remains
    void call(float x, float z);       // everybody walks there
    const std::map<EntityId, Person>& people() const { return people_; }
    float between() const { return float(std::min(1., clock_ / kTick)); }
    int ownerOf(int x, int z) const;   // of a region
    bool up(int server) const { return world_.server(server) != nullptr; }
    int peopleOf(int server) const { return count_[size_t(server)]; }
    int starts(int server) const { return starts_[size_t(server)]; }
    uint64_t tick() const { return tick_; }
    int crossings() const { return crossings_; }
    int coins() const { return coins_; }
    bool same() const { return same_; } // equal to one server after every tick so far
private:
    void look();
    ShardCluster world_, single_;
    std::map<EntityId, Person> people_;
    std::array<int, kServers> count_{}, starts_{};
    std::array<double, kServers> rest_{};
    std::map<Cell, uint16_t> regions_;
    std::optional<std::array<float, 2>> called_;
    uint64_t tick_ = 0;
    double clock_ = 0;
    int crossings_ = 0, coins_ = 0;
    bool same_ = true;
};
} // namespace aiverse::town
