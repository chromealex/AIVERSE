// Replication of objects (engine/net/replica): what a server sends to two clients, one of which loses packets, and what they know at the
// end. The digest is that of the C++ that the Fledge code took the place of; nemi_replica_tests plays the rest.
#include "engine/net/replica/Replica.h"
#include <cmath>
#include <cstdio>
using namespace nemi::net;
using namespace nemi::net::replica;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state >> 20u) % n;
}
static uint64_t hash = 1469598103934665603ull;
static void add(uint64_t x) { hash = (hash ^ x) * 1099511628211ull; }
static float part(uint32_t n, float step) { return float(below(n)) * step; }

struct Way {
    std::vector<Bytes> there, back;
    int lost = 0;
};
struct End : Conn {
    std::shared_ptr<Way> way;
    bool server = false;
    void send(const Bytes& m) override { (server ? way->there : way->back).push_back(m); }
    void sendLatest(const Bytes& m) override {
        if (server) {
            add(m.size());
            for (const uint8_t b : m) add(b);
        }
        if (way->lost == 0 || below(uint32_t(way->lost)) != 0) send(m);
    }
    bool recv(Bytes& m) override {
        auto& from = server ? way->back : way->there;
        if (from.empty()) return false;
        m = from.front();
        from.erase(from.begin());
        return true;
    }
    void update(uint64_t) override {}
    ConnState state() const override { return ConnState::Connected; }
    void close() override {}
    std::string describe() const override { return "test"; }
};

int main() {
    Schema schema;
    ClassDef def{"prop", {}, 1, 60, false, 0};
    def.fields = {{"pos", FieldKind::Vec3, -512, 512, 0.0625, 0, false, true}, {"turn", FieldKind::Quat, 0, 0, 0, 10, false, true},
                  {"health", FieldKind::Int, 0, 100}, {"speed", FieldKind::Float, -8, 8, 0.125}, {"awake", FieldKind::Bool}, {"name", FieldKind::String}};
    const ClassId prop = schema.add(def);
    ServerOptions options;
    options.bytesPerSecond = 24000;
    Server server(schema, options);
    std::vector<std::unique_ptr<Client>> clients;
    for (int c = 0; c < 2; ++c) {
        auto way = std::make_shared<Way>();
        way->lost = c * 4;
        auto a = std::make_unique<End>(), b = std::make_unique<End>();
        a->way = b->way = way;
        a->server = true;
        server.attach(std::move(a));
        clients.push_back(std::make_unique<Client>(schema, std::move(b)));
    }
    std::vector<ObjectId> things;
    const auto change = [&](ObjectId id) {
        Value v;
        for (size_t i = 0; i < 3; ++i) v.f[i] = part(2048, 0.125f) - 128;
        server.set(id, 0, v);
        for (float& x : v.f) x = part(17, 0.125f) - 1;
        server.set(id, 1, v);
        v = {};
        v.i = int64_t(below(101));
        server.set(id, 2, v);
        v.f[0] = part(128, 0.125f) - 8;
        server.set(id, 3, v);
        v.i = int64_t(below(2));
        server.set(id, 4, v);
    };
    for (int i = 0; i < 300; ++i) {
        things.push_back(server.create(prop));
        change(things.back());
        Value name;
        name.s = "prop " + std::to_string(i);
        server.set(things.back(), 5, name);
    }
    uint64_t now = 1000;
    for (int tick = 0; tick < 900; ++tick) {
        now += 17;
        server.poll(now);
        for (int i = 0; tick < 800 && i < 20; ++i) {
            const ObjectId id = things[below(uint32_t(things.size()))];
            Value v = server.get(id, 0);
            v.f[0] += part(9, 0.0625f) - 0.25f;
            server.set(id, 0, v);
            if (i == 0) change(id);
        }
        if (tick % 40 == 39 && tick < 800) {
            const uint32_t which = below(uint32_t(things.size()));
            server.destroy(things[which]);
            things[which] = server.create(prop);
            change(things[which]);
            const ObjectId mine = things[below(uint32_t(things.size()))];
            server.setOwner(mine, uint8_t(below(3)));
        }
        for (int c = 0; c < 2; ++c) {
            const float way = float(tick < 800 ? tick : 800) * 0.125f;
            server.setViewer(uint8_t(c + 1), {c == 0 ? way - 50 : 50 - way, 0, 0});
        }
        server.tick();
        server.broadcast(now);
        for (auto& client : clients) client->poll(now);
    }
    int wrong = 0;
    size_t seen = 0;
    for (auto& client : clients)
        for (const ObjectId id : client->objects()) {
            ++seen;
            const Value &here = client->latest(id, 0), &there = server.get(id, 0);
            for (size_t i = 0; i < 3; ++i) wrong += std::fabs(here.f[i] - there.f[i]) > 0.04f || std::fabs(client->sample(id, 0).f[i] - here.f[i]) > 0.01f;
            for (int f = 2; f < 6; ++f) wrong += f != 3 && (client->latest(id, f).i != server.get(id, f).i || client->latest(id, f).s != server.get(id, f).s);
            wrong += client->ownerOf(id) != server.ownerOf(id);
        }
    const ServerStats& s = server.stats();
    for (const uint64_t x : {s.entries, s.creates, s.deltaFields, s.starved, s.relevant}) add(x);
    std::printf("%016llx, %zu objects, %d wrong, %llu entries, %llu differences\n", static_cast<unsigned long long>(hash), seen, wrong,
                static_cast<unsigned long long>(s.entries), static_cast<unsigned long long>(s.deltaFields));
    return seen > 0 && wrong == 0 && hash == 0x078357aa0ae87917ull ? 0 : 1;
}
