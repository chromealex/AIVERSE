// The edits of the fields of a world from an editor to a server (engine/net/physis, engine/fledge/field_edits.fdg): thousands of
// scripted sessions over links that lose, repeat and damage packets, servers that go back in time or cannot write their journal, and
// journals with damage. Every answer, packet and text goes into sums that the C++ which these rules replaced gave as well.
#include "engine/net/physis/PhysisRemoteClient.h"
#include "engine/net/physis/PhysisRemoteJournal.h"

#include <cstdio>
#include <deque>
#include <memory>

using namespace nemi;
using namespace nemi::physis;
using namespace nemi::physis::remote;

namespace {
constexpr uint16_t kEdit = 53011;
uint64_t seed = 7, sum = kFnv64Offset;
int fails = 0;
uint32_t R(uint32_t n) { seed = seed * 6364136223846793005ull + 1442695040888963407ull; return uint32_t(seed >> 33) % n; }
void add(uint64_t v) { sum = fnv1a64Le(sum, v); }
void add(const std::string& s) { sum = fnv1a64(s, sum); add(s.size()); }
void add(const net::Bytes& b) { sum = fnv1a64(b.data(), b.size(), sum); add(b.size()); }
void add(const Receipt& r) { add(uint64_t(r.result)); add(r.scheduledTick); add(r.revision); add(r.detail); }
void check(const char* what, uint64_t want) {
    std::printf("%s 0x%016llx\n", what, static_cast<unsigned long long>(sum));
    if (want && want != sum) { ++fails; std::printf("FAIL %s: wanted 0x%016llx\n", what, static_cast<unsigned long long>(want)); }
    sum = kFnv64Offset;
}

struct Host {
    std::string name() const { return "field-edits"; }
    void setup(Simulation& s, const Json&, const Json& m) { (void)installEditableFromMap(s, m); }
    void applyCommand(Simulation& s, const Command& c) { if (c.type == kEdit) (void)applyFieldEditCommand(s, c, kEdit); }
    void hashState(Simulation&, Hasher&) {}
    int result(Simulation&) { return 0; }
    bool serializeState(Simulation&, Archive& a) { return a.ok(); }
};
Json map() {
    return Json::parse(R"({"physis":{"enabled":true,"grid":{"originX":0,"originZ":0,"width":2,"height":2,"cellSizeMeters":100,"seed":17},
        "climate":{"baseTemperature":15,"baseHumidity":0.5},"enableWindZones":true,"enableGravityFields":true,"enableStorms":true,
        "floodMode":"ExternalAuthority","windZones":[{"id":"wind-1","center":[0,0,0],"radiusMeters":100,"velocity":[5,0,0]},
        {"id":"wind-2","center":[20,0,0],"radiusMeters":50,"velocity":[1,0,2]}]}})");
}
std::unique_ptr<Simulation> make() {
    SimConfig c;
    auto s = std::make_unique<Simulation>(c, std::make_unique<Host>());
    s->setup(Json::object(), map());
    return s;
}
FieldEditBatch edit(int speed, uint64_t revision, bool both = true) {
    static const std::vector<AuthoredField> all = [] { const auto j = map(); const auto o = optionsFromMap(j); return parseFieldAssets(j["physis"], *o); }();
    auto fields = all;
    auto w = std::get<WindZone>(fields[0].data);
    w.velocity.x = Real::fromInt(speed);
    fields[0].data = w;
    if (!both) fields.pop_back();
    return {revision, std::move(fields)};
}

// A link that the script looks into: packets get lost, come twice or come damaged.
struct Wire {
    std::deque<net::Bytes> to, back;
    bool up = true;
    uint32_t loss = 0;
};
class End final : public net::Conn {
public:
    End(Wire& w, bool server) : w_(w), server_(server) {}
    void update(uint64_t) override {}
    net::ConnState state() const override { return w_.up ? net::ConnState::Connected : net::ConnState::Closed; }
    void send(const net::Bytes& m) override {
        add(m);
        if (R(100) < w_.loss) return;
        auto& q = server_ ? w_.back : w_.to;
        q.push_back(m);
        if (R(100) < w_.loss / 4) q.push_back(m);
        if (R(100) < w_.loss / 8) q.back()[R(uint32_t(m.size()))] ^= uint8_t(1u << R(8));
    }
    bool recv(net::Bytes& m) override {
        auto& q = server_ ? w_.to : w_.back;
        if (q.empty()) return false;
        m = std::move(q.front());
        q.pop_front();
        return true;
    }
    void close() override { w_.up = false; }
    std::string describe() const override { return "script"; }
private:
    Wire& w_;
    bool server_;
};

void addClient(const RemoteClient& c) {
    add(uint64_t(c.status())); add(c.requestId()); add(c.nextRequestId()); add(c.remoteRevision());
    add(uint64_t(c.hasRemoteRevision()) | uint64_t(c.probingRevision()) << 1 | uint64_t(c.unresolved()) << 2 | uint64_t(c.waiting()) << 3);
    add(c.receipt());
}
void addServer(const ServerGateway& g) {
    add(g.entries().size()); add(uint64_t(g.journalHealthy()));
    for (const auto& [k, e] : g.entries()) { add(k.principal); add(k.instance); add(k.request); add(e.receipt); add(e.expectedRevision); add(e.observedTick); add(e.lastTouchedMs); }
}

void sessions(int count) {
    std::string why;
    for (int n = 0; n < count; ++n) {
        auto sim = make();
        auto gate = std::make_unique<ServerGateway>();
        Wire w;
        End mine(w, false), theirs(w, true);
        w.loss = R(3) ? R(40) : 0;
        RemoteClient client(R(9) ? 40 + R(3) : 0);
        bool writes = true, reads = true, disk = true;
        const bool journal = R(2) != 0;
        const uint16_t kind = R(5) ? kEdit : 77;
        if (R(3)) gate->setReservedCommandType(kEdit);
        std::map<ServerGateway::Key, ServerGateway::Entry> stored;
        const auto connect = [&] {
            if (journal) gate->setJournalWriter([&](const auto& entries, std::string* e) { if (!disk && e) *e = "full"; if (disk) stored = entries; return disk; });
        };
        connect();
        uint64_t now = R(1000);
        net::Bytes out;
        for (int step = 0; step < 70; ++step) {
            now += R(4) ? 40 + R(60) : R(3000);
            switch (R(44)) {
            case 0: case 1: case 2: case 3: case 4: case 5: {
                const int speed = int(R(4)) + 6;
                const bool both = R(4) != 0;
                const uint8_t slot = uint8_t(R(9) ? 4 : 0);
                const uint64_t ahead = R(9) ? 0 : 1;
                why.clear();
                add(uint64_t(client.begin(edit(speed, (client.hasRemoteRevision() ? client.remoteRevision() : 0) + ahead, both), kind, slot, &why)));
                add(why);
                break;
            }
            case 6: case 7: add(uint64_t(client.requestRevision())); break;
            case 8: case 9: client.retry(); break;
            case 10: w.up = false; w.to.clear(); w.back.clear(); break;
            case 11: case 12: case 13: w.up = true; break;
            case 14: writes = R(3) != 0; break;
            case 15: reads = R(3) != 0; break;
            case 16: disk = R(3) != 0; break;
            case 17: out = client.exportOutstanding(); add(out); break;
            case 18: {
                RemoteClient again(client.instance());
                why.clear();
                add(uint64_t(again.restoreOutstanding(out, &why)));
                add(why);
                if (!R(3)) client = std::move(again);
                break;
            }
            case 19: { // the server starts again, from now or from the beginning
                if (R(2)) sim = make();
                gate = std::make_unique<ServerGateway>();
                connect();
                why.clear();
                add(uint64_t(gate->restoreJournal(stored, &why)));
                add(why);
                break;
            }
            case 20: gate->suspendJournal(); break;
            case 21: client.disconnected(); break;
            default: break;
            }
            client.poll(mine, now);
            addClient(client);
            if (R(5)) gate->poll(*sim, theirs, R(30) ? "editor" : "", [&](const std::string&) { return reads; }, [&](const std::string&, const Command& c) { return writes && c.player == 4; }, now);
            for (uint32_t i = R(4); i > 0; --i) sim->step();
            gate->observe(*sim);
            addServer(*gate);
            client.poll(mine, now + 1);
            addClient(client);
        }
    }
}

// More requests than the server keeps.
void crowd() {
    auto sim = make();
    ServerGateway gate;
    Wire w;
    End theirs(w, true);
    uint64_t now = 0;
    for (int i = 0; i < 700; ++i) {
        Packet p;
        p.kind = Message::Submit; p.clientInstance = 1 + R(5); p.requestId = uint64_t(i) + 1;
        encodeFieldEditCommand(edit(int(R(5)), sim->world().resourceConst<FieldRuntimeState>()->revision), kEdit, p.command);
        p.command.player = 4;
        net::Bytes b;
        add(uint64_t(encode(p, b)));
        w.to.push_back(b);
        now += R(5000);
        gate.poll(*sim, theirs, "editor", [](const std::string&) { return true; }, [](const std::string&, const Command&) { return true; }, now);
        for (uint32_t k = R(6); k > 0; --k) sim->step();
        gate.observe(*sim);
        w.back.clear();
    }
    addServer(gate);
}

void packets(int count) {
    std::string why;
    std::vector<net::Bytes> good;
    for (int i = 0; i < 12; ++i) {
        Packet p;
        p.kind = Message(1 + i % 3); p.clientInstance = 5; p.requestId = 9;
        encodeFieldEditCommand(edit(i, 3), kEdit, p.command);
        p.receipt = {Result(i % 6), 77u, 1ull << 40, std::string(size_t(i) * 21, 'a')};
        net::Bytes b;
        encode(p, b);
        good.push_back(b);
    }
    for (int i = 0; i < count; ++i) {
        auto b = good[R(12)];
        for (uint32_t k = R(3); k > 0; --k) { const uint32_t at = R(R(2) ? std::min<uint32_t>(48, uint32_t(b.size())) : uint32_t(b.size())); b[at] = uint8_t(R(3) ? R(6) : R(256)); }
        if (!R(3)) b.resize(R(uint32_t(b.size()) + 6));
        Packet p;
        why = "old";
        const bool ok = decode(b, p, &why);
        add(uint64_t(ok)); add(why); add(uint64_t(p.kind)); add(p.clientInstance); add(p.requestId); add(p.command.args.size()); add(p.command.units.size()); add(p.receipt);
        if (!R(4)) p.clientInstance = R(2);
        if (!R(4)) p.receipt.detail.resize(R(300), 'z');
        if (!R(4)) p.receipt.result = Result(R(9));
        if (!R(8)) p.kind = Message(R(5));
        if (!R(8)) p.command.args.resize(R(2) ? 0 : R(9000));
        why = "old";
        net::Bytes again;
        add(uint64_t(encode(p, again, &why))); add(why); add(again);
    }
}

void journals(int count) {
    std::string why;
    for (int n = 0; n < count; ++n) {
        std::map<ServerGateway::Key, ServerGateway::Entry> all;
        const uint32_t many = n % 40 == 39 ? 257 : R(5);
        for (uint32_t i = 0; i < many; ++i) {
            const uint32_t length = 1 + R(5), letter = R(4), instance = 1 + R(4), request = 1 + R(99);
            ServerGateway::Key k{std::string(length, char('a' + letter)), instance, request};
            ServerGateway::Entry e;
            Packet p;
            p.kind = Message::Submit; p.clientInstance = k.instance; p.requestId = k.request;
            const uint32_t speed = R(5), from = R(3), both = R(2);
            const auto batch = edit(int(speed), from, both != 0);
            encodeFieldEditCommand(batch, kEdit, p.command);
            encode(p, e.originalFrame);
            e.expectedRevision = batch.expectedRevision;
            for (const auto& f : batch.desired) e.desired.emplace(f.id, std::make_pair(f.kind, authoredFingerprint(f)));
            const uint32_t result = R(6), tick = R(1000), revision = R(9);
            e.receipt = {Result(result), tick, revision, std::string(R(30), 'x')};
            e.observedTick = R(77);
            e.lastTouchedMs = R(100000);
            switch (R(30)) {   // what the writer refuses
            case 0: e.receipt.detail.assign(241, 'x'); break;
            case 1: e.originalFrame.clear(); break;
            case 2: e.expectedRevision += 1; break;
            case 3: e.desired.erase(e.desired.begin()); break;
            case 4: e.desired.begin()->second.second += 'q'; break;
            case 5: k.principal.assign(257, 'p'); break;
            case 6: e.receipt.result = Result(6); break;
            case 7: k.request = 0; break;
            default: break;
            }
            all[k] = e;
        }
        net::Bytes b;
        why = "old";
        const bool ok = FileJournal::encodeEntries(all, b, &why);
        add(uint64_t(ok)); add(why); add(b);
        if (!ok || b.size() < 30) continue;
        for (int t = 0; t < 12; ++t) {
            auto d = b;
            if (t) for (uint32_t k = 1 + R(2); k > 0; --k) { const uint32_t at = R(uint32_t(d.size()) - 8); d[at] = uint8_t(R(3) ? R(4) : R(256)); }
            if (t > 9) d.erase(d.end() - 9 - ptrdiff_t(R(20)), d.end() - 8);
            if (t != 5) {   // a sum that fits, so that the rest is looked at
                const uint64_t h = fnv1a64(d.data(), d.size() - 8);
                for (size_t k = 0; k < 8; ++k) d[d.size() - 8 + k] = uint8_t(h >> (8 * k));
            }
            std::map<ServerGateway::Key, ServerGateway::Entry> read;
            why = "old";
            add(uint64_t(FileJournal::decodeEntries(d, read, &why)));
            add(why); add(read.size());
            for (const auto& [k, e] : read) { add(k.principal); add(k.instance); add(k.request); add(e.originalFrame); add(e.receipt); add(e.expectedRevision); add(e.observedTick); add(e.lastTouchedMs); for (const auto& [id, f] : e.desired) { add(id); add(uint64_t(f.first)); add(f.second); } }
        }
    }
}
} // namespace

int main() {
    packets(60000);
    check("packets", 0xe646eba5b9fd2d5eull);
    journals(1200);
    check("journals", 0xec74b1f2169f56f0ull);
    sessions(900);
    check("sessions", 0x95d03cc901592bb1ull);
    crowd();
    check("crowd", 0x1fb53ed9f8803f6eull);
    std::puts(fails ? "field edits: FAILED" : "field edits: OK");
    return fails ? 1 : 0;
}
