#include "Town.h"
#include <cmath>

namespace aiverse::town {
namespace {
CrowdOptions crowd() { CrowdOptions o{kPeople, kReach, kRegion, 11}; o.balanceEvery = 10; return o; }
} // namespace

Town::Town() : world_(crowdRules(crowd()), kServers, RegionMap::split(kServers, kReach)), single_(crowdRules(crowd()), 1, RegionMap::split(1, kReach)) {
    starts_.fill(1);
    look();
}
int Town::ownerOf(int x, int z) const { const auto it = regions_.find({x, 0, z}); return it == regions_.end() ? 0 : it->second; }

void Town::look() {
    std::map<EntityId, Person> next;
    coins_ = int(world_.coins());
    for (int i = 0; i < kServers; ++i) {
        const auto& s = *world_.server(i);
        count_[size_t(i)] = int(s.owned().size());
        if (!i) regions_ = s.regions().cells();
        for (const auto& [id, e] : s.owned()) {
            const auto& w = *s.world().tryGetConst<Walker>(e);
            Person p;
            p.now = {float(w.at.x.toDouble()), 0, float(w.at.z.toDouble())};
            p.before = p.now;
            p.owner = i; p.young = id >> 63;
            const float vx = float(w.speed.x.toDouble()), vz = float(w.speed.z.toDouble());
            if (const auto old = people_.find(id); old != people_.end()) {
                p.before = old->second.now; p.yaw = old->second.yaw; p.step = old->second.step;
                crossings_ += old->second.owner != i;
            }
            if (std::hypot(vx, vz) > .2f) p.yaw = std::atan2(vx, vz);
            p.step += std::hypot(vx, vz) * float(kTick) * 4;
            next.emplace(id, p);
        }
    }
    people_ = std::move(next);
}

void Town::update(double dt) {
    clock_ += dt;
    for (int i = 0; i < kServers; ++i) if (!up(i) && (rest_[size_t(i)] -= dt) <= 0 && world_.revive(i)) ++starts_[size_t(i)];
    for (int most = 4; clock_ >= kTick && most; --most) {
        // Four servers that lack nobody finish a tick in two rounds; without one of them the others wait.
        if (!world_.run(tick_ + 1, 8)) { clock_ = kTick; return; }
        single_.run(tick_ + 1);
        ++tick_;
        clock_ -= kTick;
        WorldAudit a, b;
        std::string why;
        same_ = same_ && world_.whole(a, why) && single_.whole(b, why) && a == b;
        look();
        if (called_) {
            const Vec3 goal{Real::fromRatio(int64_t((*called_)[0] * 100), 100), 0_fx, Real::fromRatio(int64_t((*called_)[1] * 100), 100)};
            std::string value;
            Archive a2(&value);
            auto copy = goal;
            io(a2, copy);
            // The server of that region takes the order; the people it is for may be anywhere.
            const int at = ownerOf(int(std::floor((*called_)[0] / kRegion)), int(std::floor((*called_)[1] / kRegion)));
            for (const auto& [id, p] : people_) {
                const Effect e{id, 1, uint32_t(tick_), kCallEffect, value};
                world_.server(at)->order(e);
                single_.server(0)->order(e);
            }
            called_.reset();
        }
    }
    clock_ = std::min(clock_, kTick);
}
void Town::stop(int server) {
    if (server < 0 || server >= kServers || !up(server)) return;
    world_.kill(server);
    rest_[size_t(server)] = kRest;
}
void Town::call(float x, float z) { const float edge = kReach * kRegion - 1.f; called_ = {{std::clamp(x, -edge, edge), std::clamp(z, -edge, edge)}}; }
} // namespace aiverse::town
