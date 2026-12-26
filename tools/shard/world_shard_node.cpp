// One server of a distributed world as a process of its own, with its journal in a folder and UDP to the others
// (docs/distributed-world.md). It runs the trial crowd; a game writes the same loop with its own rules.
//   aiverse_world_shard_node --index 0 --servers 3 --port 41000 --journal DIR --ticks 600 [--people 200] [--tick-ms 5]
// Server i listens on port + i. Prints "done <tick> <checksum> <entities>" for its part and serves the others until
// its input closes.
#include "engine/net/Udp.h"
#include "engine/net/shard/ShardTrial.h"
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <thread>
using namespace aiverse;
using namespace aiverse::net;
using namespace aiverse::net::shard;

int main(int argc, char** argv) {
    std::map<std::string, std::string> arg;
    for (int i = 1; i + 1 < argc; i += 2) arg[argv[i]] = argv[i + 1];
    const auto number = [&](const char* k, int fallback) { return arg.contains(k) ? std::atoi(arg[k].c_str()) : fallback; };
    const int index = number("--index", 0), servers = number("--servers", 1), port = number("--port", 41000), pace = number("--tick-ms", 5);
    const auto ticks = uint64_t(number("--ticks", 600));
    CrowdOptions crowd;
    crowd.people = number("--people", 200); crowd.balanceEvery = 20;
    if (!arg.contains("--journal")) { std::fprintf(stderr, "--journal FOLDER is required\n"); return 2; }

    auto journal = openFileJournal(arg["--journal"]);
    std::string why;
    auto shard = WorldShard::open(crowdRules(crowd), index, servers, RegionMap::split(servers, crowd.reach), *journal, &why);
    if (!shard) { std::fprintf(stderr, "server %d: %s\n", index, why.c_str()); return 1; }
    std::printf("open %llu %u\n", static_cast<unsigned long long>(shard->tick()), shard->incarnation());
    std::fflush(stdout);

    UdpListener listener;
    if (!listener.open(uint16_t(port + index), true)) { std::fprintf(stderr, "server %d: port is busy\n", index); return 1; }
    // Two one-way links per pair: a server calls every other one and only sends there, so a restart needs no agreement.
    std::vector<std::unique_ptr<Conn>> out(static_cast<size_t>(servers)), in;
    std::atomic<bool> closed{false};
    std::thread input([&] { while (std::getchar() != EOF) {} closed = true; });
    bool done = false;
    const uint64_t start = nowMs(), first = shard->tick();
    while (!closed) {
        const uint64_t now = nowMs();
        for (auto& c : listener.poll(now)) in.push_back(std::move(c));
        for (auto& c : in) { c->update(now); for (Bytes b; c->recv(b);) shard->receive(b.data(), b.size()); }
        std::erase_if(in, [](const auto& c) { return c->state() == ConnState::Closed; });
        for (int i = 0; i < servers; ++i) {
            auto& c = out[size_t(i)];
            if (i == index) continue;
            if (!c || c->state() == ConnState::Closed) c = connectUdp("127.0.0.1", uint16_t(port + i));
            if (c) c->update(now);
        }
        shard->update(now, std::min(ticks, first + (now - start) / uint64_t(std::max(1, pace))));
        if (!shard->fault().empty()) { std::fprintf(stderr, "server %d: %s\n", index, shard->fault().c_str()); std::fflush(stderr); std::_Exit(1); }
        // What cannot be sent now is sent again later: the shard repeats everything that was not confirmed.
        for (ShardPacket p; shard->poll(p);) if (auto& c = out[p.to]; c && c->state() == ConnState::Connected) c->send(p.bytes);
        if (!done && shard->tick() >= ticks) {
            const auto a = shard->own();
            std::printf("done %llu %016llx %llu\n", static_cast<unsigned long long>(a.tick), static_cast<unsigned long long>(a.checksum), static_cast<unsigned long long>(a.entities));
            std::fflush(stdout);
            done = true;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    input.join();
}
