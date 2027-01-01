// Use the flags and libraries of nemi_headless. A two-client virtual clock
// exercises the same lease transitions as replica_ecs_tests.cpp.
#include "engine/net/replica/EcsReplica.h"
#include "tests/replica/ReplicaTest.h"
#include <chrono>
#include <cstdio>
using namespace rt;

int main() {
    World world;
    LoopWorld loop;
    auto& a = loop.add();
    auto& b = loop.add();
    loop.run(15);
    EcsReplica bridge(loop.server, world, 121);
    EcsReplicaCache cache[2];
    Bytes old;
    auto receive = [&](int slot, uint16_t channel, const Bytes& packet) {
        if (channel != 121 || !cache[slot-1].receive(packet)) std::abort();
        if (old.empty()) old = packet;
        std::printf("%d ", slot);
        for (auto byte : packet) std::printf("%02x", int(byte));
        std::puts("");
    };
    a.onMessage = [&](uint16_t ch, const Bytes& packet) { receive(1,ch,packet); };
    b.onMessage = [&](uint16_t ch, const Bytes& packet) { receive(2,ch,packet); };
    auto e = world.create();
    auto id = bridge.bind(e, loop.game.player);
    if (!bridge.setOwner(e,1) || !bridge.publishOwner(e,{6,9})) return 1;
    loop.run(15);
    if (!bridge.setOwner(e,2) || !bridge.publishOwner(e,{42})) return 2;
    loop.run(10);
    if (cache[0].receive(old) || cache[0].get(id) || !cache[1].get(id)) return 3;
    loop.server.setVisibleTo(id,2,false);
    loop.run(10);
    loop.server.resetVisibility(id,2);
    if (!bridge.publishOwner(e,{44})) return 4;
    loop.run(10);
    const auto token = bridge.lease(e);
    auto start = std::chrono::steady_clock::now();
    int accepted = 0;
    for (unsigned i=0; i<100000; ++i) accepted += bridge.accepts(e,2,token+(i&1));
    std::printf("checks %d elapsed %lld us\n",accepted,
        (long long)std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now()-start).count());
    world.destroy(e);
    bridge.prune();
    loop.run(10);
    return accepted != 50000 || loop.server.exists(id) || cache[1].get(id);
}
