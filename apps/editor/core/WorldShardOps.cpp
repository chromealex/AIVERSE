// Agent operations of distributed worlds (engine/net/shard, docs/distributed-world.md).
#include "Workspace.h"
#include "engine/net/shard/ShardTrial.h"
#include <algorithm>
#include <cstdio>

namespace aiverse::editor {
using namespace net::shard;
void registerWorldShardOps(Workspace& ws);
void registerWorldShardOps(Workspace& ws) {
    ws.registerOp({"world_shard_trial",
        "Run one world on several servers in this process and compare it with the same world on one server, every tick: a crowd walks across the borders, "
        "trades and has children while packets are lost and servers stop in the middle of a write. Says whether the worlds stayed the same bit for bit, "
        "how much moved between the servers and how much they sent. Changes nothing in the project.",
        Json::parse(R"({"type":"object","properties":{
            "servers":{"type":"integer","minimum":1,"maximum":16,"description":"default 4"},
            "people":{"type":"integer","minimum":1,"maximum":2000,"description":"default 200"},
            "ticks":{"type":"integer","minimum":1,"maximum":2000,"description":"20 are one second, default 300"},
            "stops":{"type":"integer","minimum":0,"maximum":50,"description":"how many times a server stops and starts again, default 3"},
            "lossPercent":{"type":"integer","minimum":0,"maximum":60,"description":"lost packets, default 5"},
            "gather":{"type":"boolean","description":"everybody walks to one place and the servers share its regions anew"},
            "seed":{"type":"integer","minimum":0}},"additionalProperties":false})"),
        [](const Json& p) {
            TrialOptions o;
            const auto number = [&](const char* key, int64_t fallback, int64_t lo, int64_t hi) {
                const int64_t v = p.has(key) ? p.getInt(key) : fallback;
                if (v < lo || v > hi) throw std::runtime_error(std::string("world shard trial: '") + key + "' is " + std::to_string(lo) + " to " + std::to_string(hi));
                return v;
            };
            o.servers = int(number("servers", 4, 1, 16));
            o.crowd.people = int(number("people", 200, 1, 2000));
            o.ticks = uint64_t(number("ticks", 300, 1, 2000));
            o.stops = uint32_t(number("stops", 3, 0, 50));
            o.network.lossPercent = uint32_t(number("lossPercent", 5, 0, 60));
            o.crowd.seed = uint64_t(number("seed", 1, 0, INT64_MAX));
            o.crowd.reach = 4; o.crowd.cellSize = 8;
            if (p.getBool("gather")) { o.crowd.gather = true; o.crowd.balanceEvery = 10; }
            const auto t = shardTrial(o);
            Json r = Json::object();
            r.set("same", Json::fromBool(t.same));
            if (!t.same) { r.set("problem", Json::string(t.why)); return r; }
            char checksum[24];
            std::snprintf(checksum, sizeof checksum, "%016llx", static_cast<unsigned long long>(t.checksum));
            r.set("checksum", Json::string(checksum));
            const auto put = [&](const char* key, uint64_t v) { r.set(key, Json::number(int64_t(v))); };
            put("ticks", t.ticks); put("people", t.entities); put("servers", uint64_t(o.servers)); put("stops", t.stops);
            put("movedBetweenServers", t.moved); put("copiesAtBorders", t.copies); put("regionsMoved", t.regionsMoved);
            put("packetsSentAgain", t.resent); put("bytesPerTick", t.bytes / t.ticks);
            return r;
        }});
}
} // namespace aiverse::editor
