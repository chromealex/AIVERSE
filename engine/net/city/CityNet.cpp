#include "CityNet.h"
#include <algorithm>
#include <chrono>
#include <ctime>
#include <fstream>
#include "engine/net/Crypto.h"
#include "engine/fledge/Call.h"
#include "engine/net/HeroInput.h"
#include "engine/core/Archive.h"
#include "engine/game/Career.h"
#include "engine/game/Commerce.h"
#include "engine/game/Driving.h"
#include "engine/game/GameCore.h"
#include "engine/game/DirectControl.h"
#include "engine/game/Traffic.h"

namespace nemi { void io(Archive& a, Command& c); }   // engine/sim/Simulation.cpp

namespace nemi::net::city {
namespace {
using game::GameCore;
using namespace nemi::fledge::detail;
// The kinds of packets; engine/fledge/city.fdg writes and reads them.
enum class Msg : uint8_t { Hello = 1, Command = 2, Welcome = 3, Snapshot = 4, Account = 5, Event = 6, Fixed = 7, Gone = 8, Sim = 9, Premises = 10 };
constexpr size_t kEntityBytes = 14, kNewsBytes = 39, kTextBytes = 8272, kPremiseBytes = 41;
static_assert(sizeof(EntityState) == sizeof(CityUnit) && sizeof(Shot) == sizeof(CityFlying) && sizeof(PremiseState) == sizeof(CityPremise));

template <class T> Items items(std::vector<T>& list) { return fledge::detail::items(std::span(list)); }
fl_arr_u8 bytes(const uint8_t* data, size_t n) { return {const_cast<uint8_t*>(data), int64_t(n)}; }
fl_arr_u8 bytes(const Bytes& b) { return bytes(b.data(), b.size()); }
Bytes small(Msg kind, std::initializer_list<int64_t> numbers) {
    Bytes out(40);
    out.resize(size_t(nemi_fdg_city_small_packet(int32_t(kind), {const_cast<int64_t*>(numbers.begin()), int64_t(numbers.size())}, bytes(out))));
    return out;
}
uint32_t packetTick(const Bytes& b) { return uint32_t(b[1]) | uint32_t(b[2]) << 8 | uint32_t(b[3]) << 16 | uint32_t(b[4]) << 24; }
uint16_t q64(Real v) { return uint16_t(std::clamp<int64_t>((q16(v) * 64) >> kQ16FracBits, 0, 65535)); }
}

uint64_t contentId(const Json& rules, const Json& map) {
    Hasher h;
    h.u32(kProtocol);
    if (rules["types"].isObject()) for (auto& [id, def] : rules["types"].members()) { (void)def; h.str(id); }
    if (rules["resources"].isObject()) for (auto& [id, def] : rules["resources"].members()) { (void)def; h.str(id); }
    h.str(map["size"].dump(-1)); h.str(map["players"].dump(-1)); h.str(map["entities"].dump(-1));
    return h.value();
}

void prepare(Json& rules, Json& map, int seats) {
    if (Json* c = rules.find("commerce"); c && c->isObject()) c->set("accounts", Json::string("external"));
    Json* players = map.find("players");
    Json* entities = map.find("entities");
    if (!players || !entities || !players->isArray() || !entities->isArray()) throw std::runtime_error("city: the map needs players and entities");
    std::string heroType;
    for (const Json& e : entities->items()) if (e.getInt("owner") == 1 && heroType.empty()) heroType = e.getStr("type");
    if (heroType.empty()) throw std::runtime_error("city: player 1 has no hero on the map");
    std::vector<std::pair<Real, Real>> spots;
    if (const Json& j = map["city"]["junctions"]; j.isArray())
        for (const Json& n : j.items()) spots.push_back({n["x"].fx(), n["z"].fx()});
    if (spots.size() < size_t(std::max(0, seats)))
        if (const Json& pr = map["premises"]; pr.isArray())
            for (const Json& p : pr.items()) spots.push_back({p["at"][size_t(0)].fx(), p["at"][size_t(1)].fx()});
    for (int i = 1; i < seats; ++i) {
        if (spots.empty() || players->size() >= 250) throw std::runtime_error("city: no room for " + std::to_string(seats) + " seats");
        Json p = Json::object();
        p.set("name", Json::string("Citizen " + std::to_string(i + 1)));
        p.set("team", Json::number(int64_t(1)));
        players->push(p);
        const auto spot = spots[size_t(i) * spots.size() / size_t(seats)];
        Json e = Json::object();
        e.set("type", Json::string(heroType));
        e.set("owner", Json::number(int64_t(players->size())));
        Json pos = Json::array();
        pos.push(Json::number(spot.first)); pos.push(Json::number(spot.second));
        e.set("pos", pos);
        entities->push(e);
    }
}
std::vector<uint8_t> ticket(const std::vector<uint8_t>& key, const std::string& player, int64_t expiresUnix) {
    const ThreadMemory memory;
    return copiedAs<uint8_t>(nemi_fdg_city_ticket(bytes(key), given(player), expiresUnix));
}
std::string toHex(const std::vector<uint8_t>& list) {
    const ThreadMemory memory;
    return text(nemi_fdg_city_hex(bytes(list)));
}
std::vector<uint8_t> fromHex(const std::string& from) {
    const ThreadMemory memory;
    return copiedAs<uint8_t>(nemi_fdg_city_from_hex(given(from)));
}
uint64_t accountId(const std::string& player) { Hasher h; h.str("city-account"); h.str(player); const uint64_t v = h.value(); return v ? v : 1; }

// ================================================================= server

Server::Server(const Json& rules, const Json& map, uint64_t seed, Options options, AccountStore* accounts)
    : opt_(options), accounts_(accounts), content_(contentId(rules, map)) {
    SimConfig cfg;
    cfg.role = WorldRole::Authority;
    cfg.seed = seed;
    cfg.inputDelayTicks = 0;
    cfg.recordCommands = false;
    sim_ = std::make_unique<Simulation>(cfg, std::make_unique<GameCore>());
    sim_->setup(rules, map);
    if (!game::directControlRules(sim_->world())) throw std::runtime_error("city server: the rules have no \"directControl\" heroes");
    // The city goes on from where it was: everybody's property is theirs again before anyone comes in.
    if (const game::CommerceRules* c = game::commerceRules(sim_->world()); accounts_ && c)
        for (auto& [player, doc] : accounts_->known())
            if (doc.isObject()) game::commerceImportAccount(*sim_, accountId(player), doc["commerce"]);
    for (auto& p : sim_->players()) if (game::directControlHeroOf(*sim_, p.slot).valid()) seats_.push_back(p.slot);
    for (uint8_t slot : seats_) queueController(slot, SeatController::Empty, true);
    if (opt_.emptySeats) {   // nobody is in the city yet
        for (uint8_t slot : seats_) {
            game::DirectControlPilot& pilot = game::sideOf<game::DirectControlPilot>(sim_->world(), slot);
            if (sim_->world().alive(pilot.hero)) sim_->world().destroy(pilot.hero);
            pilot.hero = kNullEntity; pilot.respawnAt = 0;
        }
        sim_->world().flush();
    }
    if (!opt_.clock) opt_.clock = [] { return int64_t(std::time(nullptr)); };
    opt_.radius = std::clamp(opt_.radius, 4, 500);
    opt_.snapshotRate = std::clamp(opt_.snapshotRate, 1, int(sim_->tickRate()));
    opt_.maxEntities = std::clamp(opt_.maxEntities, 8, 4000);
}
Server::~Server() = default;
GameCore& Server::module() { return sim_->module().as<GameCore>(); }

std::vector<uint8_t> Server::seats() const { return seats_; }
bool Server::occupied(uint8_t slot) const { for (auto& p : peers_) if (p.slot == slot) return true; return false; }
uint8_t Server::freeSeat() const { for (uint8_t s : seats_) if (!occupied(s)) return s; return 0; }

bool Server::seat(Peer& p, uint8_t slot, const std::string& player) {
    if (slot == 0 || occupied(slot) || std::find(seats_.begin(), seats_.end(), slot) == seats_.end()) return false;
    if (!player.empty()) for (auto& q : peers_) if (q.player == player) return false;
    p.slot = slot; p.player = player;
    const game::CommerceRules* c = game::commerceRules(sim_->world());
    Json saved;
    if (!player.empty() && c) {
        p.account = accountId(player);
        saved = accounts_ ? accounts_->enter(player) : Json{};
        if (saved.isObject() && !game::commerceAccountById(*sim_, p.account)) game::commerceImportAccount(*sim_, p.account, saved["commerce"]);
        if (!game::commerceBind(*sim_, slot, p.account)) { p.account = 0; return false; }
        if (game::careerRules(sim_->world()) && saved.isObject() && saved.has("career")) game::careerLoad(sim_->world(), slot, saved["career"]);
    }
    if (opt_.emptySeats) {   // his hero walks in: where he left, else at the seat's place on the map
        game::DirectControlPilot& pilot = game::sideOf<game::DirectControlPilot>(sim_->world(), slot);
        if (saved.isObject() && saved["pos"].isArray() && saved["pos"].size() == 2)
            pilot.home = Vec3{fromQ16(saved["pos"][size_t(0)].integer(0)), Real{}, fromQ16(saved["pos"][size_t(1)].integer(0))};
        if (!pilot.hero.valid()) pilot.respawnAt = std::max<uint32_t>(1, sim_->tick());
    }
    return true;
}

bool Server::attach(uint8_t slot, std::unique_ptr<Conn> conn, const std::string& player) {
    if (!conn) return false;
    Peer p;
    p.conn = std::move(conn);
    if (!seat(p, slot, player)) return false;
    peers_.push_back(std::move(p));
    return true;
}

void Server::admit(std::unique_ptr<Conn> conn) {
    if (!conn) return;
    if (waiting_.size() >= 256) { conn->close(); return; }
    Peer p;
    p.conn = std::move(conn);
    waiting_.push_back(std::move(p));
}

void Server::queueController(uint8_t slot, SeatController kind, bool initial) {
    Command cmd = seatControllerCommand(slot, kind, initial);
    cmd.tick = sim_->tick();
    cmd.seq = ++controllerSequence_;
    sim_->inject(std::move(cmd));
}

void Server::send(Peer& p, const uint8_t* packet, size_t n) {
    p.conn->send({packet, packet + n});
    stats_.reliableBytes += n;
}

void Server::welcome(Peer& p) {
    if (!p.ready) queueController(p.slot, SeatController::Human);
    p.ready = true;
    p.premises.clear();
    const Bytes w = small(Msg::Welcome, {p.slot, game::directControlHeroOf(*sim_, p.slot).index, sim_->tickRate(), opt_.radius, opt_.keepaliveMs});
    send(p, w.data(), w.size());
}

// The hello of a connection. A seated one (attach) only has to know the content; a waiting one also says who it
// is and gets a seat. false: refused, the connection is closed.
bool Server::hello(Peer& p, const Bytes& packet, bool seated) {
    const int32_t from = nemi_fdg_city_read_hello(bytes(packet), kProtocol, int64_t(content_));
    auto refuse = [&] { ++stats_.rejected; p.conn->close(); return false; };
    if (from < 0) return refuse();
    if (seated) { welcome(p); return true; }
    const std::string name(reinterpret_cast<const char*>(packet.data()) + from, packet[size_t(from) - 1]);
    const std::vector<uint8_t> tk(packet.begin() + from + long(name.size()) + 1, packet.end());
    std::string player;
    if (opt_.key.size() == 32) {
        if (name.empty() || tk.size() != 40) return refuse();
        const int64_t expires = nemi_fdg_city_until(bytes(tk));
        const auto good = ticket(opt_.key, name, expires);
        if (good.size() != 40 || !equalBytes(good.data(), tk.data(), 40) || expires < opt_.clock()) return refuse();
        player = name;
    } else {
        if (!nemi_fdg_city_guest_name(given(name))) return refuse();
        player = "guest-" + (name.empty() ? std::to_string(++guests_) : name);
    }
    const uint8_t slot = freeSeat();
    if (!slot || !seat(p, slot, player)) return refuse();
    welcome(p);
    return true;
}

void Server::store(Peer& p, bool leaving) {
    if (!accounts_ || p.player.empty() || !p.account) return;
    Json doc = Json::object();
    doc.set("commerce", game::commerceExportAccount(*sim_, p.account));
    doc.set("career", game::careerSave(sim_->world(), p.slot));
    if (const Entity hero = game::directControlHeroOf(*sim_, p.slot); hero.valid() && sim_->world().alive(hero)) {
        const Vec3 at = sim_->world().get<Transform>(hero).pos;
        Json pos = Json::array();
        pos.push(Json::number(int64_t(q16(at.x)))); pos.push(Json::number(int64_t(q16(at.z))));
        doc.set("pos", pos);
    }
    accounts_->save(p.player, doc, leaving);
}

void Server::leave(Peer& p) {
    if (p.ready) queueController(p.slot, SeatController::Empty);
    Command release = heroInputCommand(p.slot, direct_control::Input{});   // never leave a stick or a trigger held
    release.tick = sim_->tick();
    sim_->inject(release);
    store(p, true);
    if (p.account) {
        game::commerceUnbind(*sim_, p.slot);
        game::careerClear(sim_->world(), p.slot);
    }
    if (opt_.emptySeats) {   // his hero leaves the city with him
        game::DirectControlPilot& pilot = game::sideOf<game::DirectControlPilot>(sim_->world(), p.slot);
        if (sim_->world().alive(pilot.hero)) { sim_->world().destroy(pilot.hero); sim_->world().flush(); }
        pilot.hero = kNullEntity; pilot.respawnAt = 0; pilot.input = {}; pilot.vel = {};
    }
}

bool Server::sellOut(const std::string& player) {
    const game::CommerceRules* c = game::commerceRules(sim_->world());
    if (!accounts_ || !c || player.empty()) return false;
    for (auto& p : peers_) if (p.player == player) return false;
    const uint64_t id = accountId(player);
    if (!game::commerceAccountById(*sim_, id) || !game::commerceSellOut(*sim_, module(), id)) return false;
    Json doc = Json::object();
    for (auto& [who, old] : accounts_->known()) if (who == player && old.isObject()) doc = old;   // his career stays
    doc.set("commerce", game::commerceExportAccount(*sim_, id));
    accounts_->save(player, doc, true);
    return true;
}

void Server::saveAll() { for (auto& p : peers_) store(p, false); }

void Server::poll(uint64_t now) {
    for (auto& p : peers_) {
        if (!p.born) p.born = now + 1;
        p.conn->update(now);
        if (!p.ready && now + 1 - p.born > 10000) p.conn->close();
        Bytes packet;
        int count = 0;
        while (count++ < 64 && p.conn->recv(packet)) {
            if (packet.empty() || packet.size() > 600) { ++stats_.rejected; p.conn->close(); break; }
            if (Msg(packet[0]) == Msg::Hello && !p.ready) {
                if (!hello(p, packet, true)) break;
                continue;
            }
            if (!p.ready || Msg(packet[0]) != Msg::Command || p.commands.size() >= 16) { ++stats_.rejected; continue; }
            const std::string data(packet.begin() + 1, packet.end());
            Archive a(data);
            Command c;
            io(a, c);
            if (!a.ok() || a.remaining() || c.units.size() > 64 || c.args.size() > 32) { ++stats_.rejected; continue; }
            c.player = p.slot;   // the connection is the identity
            p.commands.push_back(std::move(c));
        }
    }
    for (auto it = peers_.begin(); it != peers_.end();)
        if (it->conn->state() == ConnState::Closed) { leave(*it); it = peers_.erase(it); }
        else ++it;
    for (size_t i = 0; i < waiting_.size();) {   // admitted connections: a hello within ten seconds, then a seat
        Peer& p = waiting_[i];
        if (!p.born) p.born = now + 1;
        p.conn->update(now);
        if (now + 1 - p.born > 10000) p.conn->close();
        Bytes packet;
        bool seated = false;
        if (p.conn->state() != ConnState::Closed && p.conn->recv(packet)) {
            if (packet.empty() || packet.size() > 600 || Msg(packet[0]) != Msg::Hello) { ++stats_.rejected; p.conn->close(); }
            else seated = hello(p, packet, false);
        }
        if (seated) { peers_.push_back(std::move(p)); waiting_.erase(waiting_.begin() + long(i)); }
        else if (waiting_[i].conn->state() == ConnState::Closed) waiting_.erase(waiting_.begin() + long(i));
        else ++i;
    }
}

void Server::step() {
    for (auto& p : peers_) if (auto* pi = sim_->player(p.slot)) pi->alive = true;   // a player in the city plays, whatever the match rules think of a seat that stood empty
    for (auto& p : peers_)
        while (!p.commands.empty()) {
            Command c = std::move(p.commands.front());
            p.commands.pop_front();
            c.tick = sim_->tick();
            sim_->inject(std::move(c));
            ++stats_.commands;
        }
    sim_->step();
    if (opt_.emptySeats)   // a seat nobody plays stays without a hero
        for (uint8_t slot : seats_) if (!occupied(slot)) game::sideOf<game::DirectControlPilot>(sim_->world(), slot).respawnAt = 0;
    collectEvents();
    const uint64_t t = sim_->tick(), rate = sim_->tickRate();
    if (t % rate == 0 && opt_.trafficPerPlayer > 0)   // the streets fill with the players
        if (game::trafficData(sim_->world())) {
            const double scale = std::clamp(1.0 + opt_.trafficPerPlayer * (double(peers_.size()) - 1.0), 1.0, std::max(1.0, opt_.trafficMaxScale));
            game::trafficScaleLimits(sim_->world(), int(scale * 100.0));
        }
    if (t * uint64_t(opt_.snapshotRate) / rate != (t - 1) * uint64_t(opt_.snapshotRate) / rate) {
        const auto from = std::chrono::steady_clock::now();
        broadcast();
        stats_.broadcastNs += uint64_t(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - from).count());
    }
    if (accounts_ && opt_.saveSeconds > 0 && t % (rate * uint64_t(opt_.saveSeconds)) == 0) saveAll();
}

// What the simulation said this tick, for those who were near (or whom it is about).
void Server::collectEvents() {
    const auto& events = sim_->events();
    if (events.empty() || peers_.empty()) return;
    World& w = sim_->world();
    struct Eye { Peer* p; Vec2 at; bool has; };
    std::vector<Eye> eyes;
    for (auto& p : peers_) {
        if (!p.ready) continue;
        const Entity hero = game::directControlHeroOf(*sim_, p.slot);
        const bool has = hero.valid() && w.alive(hero);
        const Vec3 at = has ? w.get<Transform>(hero).pos : Vec3{};
        eyes.push_back({&p, Vec2{at.x, at.z}, has});
    }
    const Real r2 = Real::fromInt(opt_.radius) * Real::fromInt(opt_.radius);
    for (const SimEvent& ev : events) {
        Vec3 at = ev.pos;
        bool placed = at.x != Real{} || at.z != Real{};
        if (!placed && ev.a.valid() && w.alive(ev.a) && w.has<Transform>(ev.a)) { at = w.get<Transform>(ev.a).pos; placed = true; }
        RemoteEvent r;
        r.type = ev.type; r.player = ev.player; r.value = ev.value;
        r.flags = ev.flags; r.resource = ev.resource; r.subjectType = ev.subjectType;
        r.subjectOwner = ev.subjectOwner; r.subjectKey = ev.subjectKey;
        if (ev.chain) {
            r.chainX = q64(ev.chain->origin.x); r.chainZ = q64(ev.chain->origin.z);
            r.chainPayload = uint16_t(ev.chain->payload);
        }
        if (ev.type == game::kEvMessage || ev.type == game::kEvChat) {
            r.message = ev.message;
            if (!r.message) {
                const auto& texts = game::triggerState(sim_->world()).messages;
                if (ev.value < 0 || size_t(ev.value) >= texts.size()) continue;
                auto msg = std::make_shared<MatchMessage>();
                msg->text = texts[size_t(ev.value)];
                r.message = std::move(msg);
            }
        }
        r.a = ev.a.valid() ? ev.a.index : UINT32_MAX; r.b = ev.b.valid() ? ev.b.index : UINT32_MAX;
        r.x = q64(ev.pos.x); r.z = q64(ev.pos.z);   // as the simulation gave it (0, 0: no place)
        for (Eye& e : eyes) {
            const bool his = ev.player != 0 && ev.player == e.p->slot;
            if (ev.type == game::kEvMessage) {
                if (ev.player != 0 && !his) continue;
            } else if (ev.type != game::kEvChat && ev.type != game::kEvPlayerLeft && !his && !(placed && e.has && (Vec2{at.x, at.z} - e.at).lengthSq() <= r2)) continue;
            if (e.p->events.size() < 96) e.p->events.push_back(r);
        }
    }
}

// The premises as this player may know them, the ones that changed since he was told.
void Server::tellPremises(Peer& p) {
    const game::CommerceRules* c = game::commerceRules(sim_->world());
    auto* st = c ? game::commerceStore(*sim_) : nullptr;
    if (!st) return;
    if (p.premises.size() != st->premises.size()) p.premises.assign(st->premises.size(), PremiseState{});
    const uint16_t me = p.slot < st->slotRec.size() ? st->slotRec[p.slot] : uint16_t(0);
    std::vector<PremiseState> now(st->premises.size());
    for (size_t i = 0; i < st->premises.size(); ++i) {
        const game::Premise& pr = st->premises[i];
        PremiseState& s = now[i];
        s.owner = pr.owner == 0 ? 0 : me && pr.owner == me ? 1 : 2;
        s.tenant = pr.tenant == 0 ? 0 : me && pr.tenant == me ? 1 : 2;
        s.business = pr.business; s.staff = pr.staff;
        s.flags = (pr.manager ? 1 : 0) | (pr.visited ? 2 : 0);
        s.attendance = int32_t(std::clamp<int64_t>((q16(pr.attendance) * 255) >> kQ16FracBits, 0, 255));
        const bool mine = me && pr.runBy() == me;
        if (mine) { s.lastNet = q16(pr.lastNet); s.total = q16(pr.total); s.served = q16(pr.served); s.stashCash = q16(pr.stashCash); }   // the books are the owner's business
    }
    std::vector<int32_t> sizes(now.size() / 24 + 1);
    Bytes out(now.size() * kPremiseBytes + sizes.size() * 4);
    const int32_t packets = nemi_fdg_city_premises(items(now), items(p.premises), bytes(out), items(sizes));
    size_t at = 0;
    for (int32_t i = 0; i < packets; ++i) {
        const auto n = size_t(sizes[size_t(i)]);
        send(p, out.data() + at, n);
        stats_.premisesTold += out[at + 3];
        at += n;
    }
}

// What the simulation said since the last snapshot.
void Server::tellNews(Peer& p, uint32_t tick) {
    std::vector<CityNews> list;
    std::vector<fl_str> texts;
    size_t most = 6;
    list.reserve(p.events.size());
    for (const RemoteEvent& r : p.events) {
        CityNews n{};
        n.value = r.value; n.key = int64_t(r.subjectKey);
        n.kind = r.type; n.player = r.player; n.a = int32_t(r.a); n.b = int32_t(r.b); n.x = r.x; n.z = r.z;
        n.flags = r.flags; n.resource = r.resource; n.subject = r.subjectType; n.owner = r.subjectOwner;
        n.from_x = r.chainX; n.from_z = r.chainZ; n.load = r.chainPayload; n.jumps = r.type == game::kEvChainJump;
        n.text = -1;
        if (r.message) {
            n.lasts = int64_t(std::clamp(double(r.message->duration) * 1000, 0.0, 4294967295.0));
            n.text = int32_t(texts.size());
            texts.push_back(given(r.message->text));
            texts.push_back(given(r.message->style));
            most += kTextBytes;
        }
        most += kNewsBytes + 12;
        list.push_back(n);
    }
    Bytes out(most);
    std::vector<int32_t> sizes(list.size());
    const int32_t packets = nemi_fdg_city_news(items(list), {texts.data(), int64_t(texts.size())}, int32_t(tick), bytes(out), items(sizes));
    size_t at = 0;
    for (int32_t i = 0; i < packets; ++i) { send(p, out.data() + at, size_t(sizes[size_t(i)])); at += size_t(sizes[size_t(i)]); }
    stats_.simEvents += p.events.size();
    p.events.clear();
}

void Server::broadcast() {
    Simulation& sim = *sim_;
    GameCore& m = module();
    World& w = sim.world();
    const auto& types = m.rules().types;
    const uint32_t tick = sim.tick();
    const uint32_t keep = std::max<uint32_t>(1, uint32_t(uint64_t(opt_.keepaliveMs) * sim.tickRate() / 1000));

    const uint32_t rest = std::max<uint32_t>(1, uint32_t(uint64_t(opt_.restMs) * sim.tickRate() / 1000));
    if (tick % (sim.tickRate() * 30) < sim.tickRate() / uint32_t(opt_.snapshotRate) + 1)   // the dead leave the book
        nemi_fdg_city_forget(items(known_), int32_t(tick), int32_t(sim.tickRate() * 5));
    // What may be told at all.
    std::vector<uint8_t> human(256, 0);
    for (auto& p : peers_) human[p.slot] = 1;
    std::unordered_map<uint32_t, uint8_t> driven;   // car index -> driver's slot
    std::unordered_map<uint32_t, uint8_t> inside;   // heroes in a vehicle
    if (game::drivingData(sim.world()))
        for (const Entity e : vehicles::vehicleEntities(sim.world())) {
            const auto& c = *vehicles::driveOf(sim.world(), e);
            if (c.player) { driven[e.index] = c.player; if (c.driver.valid()) inside[c.driver.index] = 1; }
        }
    std::unordered_map<uint32_t, uint8_t> involved;
    auto* ts = game::trafficData(sim.world()) ? game::trafficStore(sim) : nullptr;
    if (ts && opt_.replicate == Replicate::Involved)
        for (auto& inc : ts->incidents) { if (inc.subject.valid()) involved[inc.subject.index] = 1; }
    std::vector<CityThing> things;
    w.each<game::Unit, Transform>([&](Entity e, game::Unit& u, Transform& t) {
        if (u.type >= types.size() || types[u.type].structure) return;
        const uint8_t owner = w.has<Owner>(e) ? w.get<Owner>(e).player : uint8_t(0);
        const auto dr = driven.find(e.index);
        const bool players = human[owner] || dr != driven.end();
        if (opt_.replicate == Replicate::Involved && !players && !involved.count(e.index)) return;
        CityThing c{};
        c.x = q16(t.pos.x); c.z = q16(t.pos.z);
        c.hp = q16(u.hp); c.most = q16(types[u.type].maxHp);
        c.face_x = u.facing.x.toDouble(); c.face_z = u.facing.z.toDouble();
        c.id = int32_t(e.index); c.kind = u.type; c.owner = dr != driven.end() ? dr->second : owner;
        c.flags = (players ? 1 : 0) | (inside.count(e.index) ? 2 : 0);
        if (e.index >= known_.size()) known_.resize(size_t(e.index) + 1 + known_.size() / 2);
        things.push_back(c);
    });
    std::vector<CityState> states(things.size());
    std::vector<int64_t> order(things.size()), kinds(types.size());
    nemi_fdg_city_look(items(things), items(known_), int32_t(tick), int32_t(rest), items(states));
    nemi_fdg_city_squares(items(states), items(order));

    std::vector<CityShot> flying;   // projectiles: few and short-lived, told whole in every snapshot
    w.each<game::Projectile, Transform>([&](Entity e, game::Projectile& pr, Transform& t) {
        flying.push_back({q16(t.pos.x), q16(t.pos.y), q16(t.pos.z), int32_t(e.index), pr.source.valid() ? int32_t(pr.source.index) : -1});
    });

    const Real r = Real::fromInt(opt_.radius), r2 = r * r;
    std::vector<int32_t> work, sizes;
    Bytes out;
    for (auto& p : peers_) {
        if (!p.ready) continue;
        const Entity hero = game::directControlHeroOf(sim, p.slot);
        if (!hero.valid() || !w.alive(hero)) continue;
        const Vec3 hp3 = w.get<Transform>(hero).pos;
        const Vec2 hp{hp3.x, hp3.z};
        CityEye eye{};
        eye.x = q16(hp.x); eye.z = q16(hp.y); eye.id = int32_t(hero.index); eye.radius = opt_.radius;
        eye.tick = int32_t(tick); eye.keep = int32_t(keep); eye.most = opt_.maxEntities;
        for (eye.told = p.unitsUsed;; eye.told = p.unitsUsed) {
            const size_t n = states.size(), rows = p.units.size();
            work.resize(3 * n + rows);
            sizes.resize(n / 60 + rows / 120 + 3);
            out.resize(1024 + 2 * n * (kEntityBytes + 1) + rows * 5);
            nemi_fdg_city_see(items(states), items(order), items(flying), items(p.units), Items{&eye, 1, sizeof eye}, items(work), items(kinds), bytes(out), items(sizes));
            if (eye.told >= 0) break;
            size_t larger = rows * 2;   // the table was too small: a larger one, and once more
            while (larger < size_t(eye.room)) larger *= 2;
            std::vector<Told> next(larger);
            nemi_fdg_city_moved(items(p.units), items(next));
            p.units = std::move(next);
        }
        p.unitsUsed = eye.told;
        p.conn->sendLatest({out.begin(), out.begin() + sizes[0]});
        ++stats_.snapshots; stats_.entities += uint64_t(eye.units); stats_.snapshotBytes += uint64_t(sizes[0]); stats_.fixedTold += uint64_t(eye.stood);
        for (size_t i = 1, at = size_t(sizes[0]); i < size_t(eye.packets); at += size_t(sizes[i++])) send(p, out.data() + at, size_t(sizes[i]));

        if (!p.events.empty()) tellNews(p, tick);
        if (tick % sim.tickRate() == (uint32_t(p.slot) * 2) % sim.tickRate() || tick % sim.tickRate() == (uint32_t(p.slot) * 2 + 1) % sim.tickRate()) tellPremises(p);   // once a second, the players in turn

        // What happened in view since the last look.
        if (ts)
            for (auto& inc : ts->incidents) {
                if (inc.id <= lastIncident_ || (inc.pos - hp).lengthSq() > r2) continue;
                const Bytes ev = small(Msg::Event, {tick, inc.id, inc.kind, q64(inc.pos.x), q64(inc.pos.y), inc.subject.valid() ? inc.subject.index : 0u});
                send(p, ev.data(), ev.size());
                ++stats_.events;
            }
        // His own account, when it changed (looked at once a second).
        if (const game::CommerceRules* c = game::commerceRules(sim.world()); c && tick % sim.tickRate() < uint32_t(sim.tickRate() / opt_.snapshotRate + 1)) {
            AccountState a;
            a.cash = q16(game::commerceCash(sim, p.slot));
            if (const game::CommerceAccount* acc = game::commerceAccount(sim, p.slot)) a.debt = q16(acc->debt);
            a.day = game::commerceDay(sim);
            if (!p.toldAny || !(a == p.told)) {
                const Bytes ac = small(Msg::Account, {a.cash, a.debt, a.day});
                send(p, ac.data(), ac.size());
                p.told = a; p.toldAny = true;
            }
        }
    }
    for (size_t i = 0; i < kinds.size(); ++i) if (kinds[i]) stats_.byType[uint16_t(i)] += uint64_t(kinds[i]);
    if (ts) for (auto& inc : ts->incidents) lastIncident_ = std::max(lastIncident_, inc.id);
}

// ================================================================= client

Client::Client(std::unique_ptr<Conn> connection, uint64_t content, std::string player, std::vector<uint8_t> ticket)
    : conn_(std::move(connection)), content_(content), player_(std::move(player)), ticket_(std::move(ticket)) {
    if (player_.size() > 64) player_.resize(64);
    if (ticket_.size() > 64) ticket_.clear();
}

bool Client::submit(const Command& command) {
    if (!ready() || !connected()) return false;
    std::string data;
    Archive a(&data);
    Command c = command;
    io(a, c);
    Bytes b;
    b.reserve(data.size() + 1);
    b.push_back(uint8_t(Msg::Command));
    b.insert(b.end(), data.begin(), data.end());
    conn_->send(b);
    bytesOut_ += b.size();
    return true;
}

void Client::poll(uint64_t now) {
    conn_->update(now);
    if (!sentHello_ && conn_->state() == ConnState::Connected) {
        Bytes o(32 + player_.size() + ticket_.size());
        o.resize(size_t(nemi_fdg_city_hello(kProtocol, int64_t(content_), given(player_), bytes(ticket_), bytes(o))));
        conn_->send(o);
        bytesOut_ += o.size();
        sentHello_ = true;
    }
    Bytes packet;
    int count = 0;
    while (count++ < 256 && conn_->recv(packet)) {
        if (packet.empty() || packet.size() > 131072) continue;
        bytesIn_ += packet.size();
        int64_t v[6]{};
        const Items small{v, 6, sizeof v[0]};
        auto& units = unitsRead_;
        const auto room = [&] { if (const size_t n = packet.size() / kEntityBytes; units.size() < n) units.resize(n); };
        switch (Msg(packet[0])) {
        case Msg::Welcome: {
            if (!nemi_fdg_city_read_small(bytes(packet), small) || v[0] == 0 || v[2] == 0 || v[2] > 1000) break;
            const auto rate = uint32_t(v[2]);
            slot_ = uint8_t(v[0]); hero_ = uint32_t(v[1]); tickRate_ = rate;
            expire_ = std::max<uint32_t>(rate, uint32_t(uint64_t(v[4]) * rate * 5 / 2000));
            break;
        }
        case Msg::Snapshot: {
            room();
            shotsRead_.resize(256);
            const CityHead head = nemi_fdg_city_read_snapshot(bytes(packet), int32_t(tick_), items(units), items(shotsRead_));
            if (head.tick < 0) break;   // late or malformed
            const uint32_t tick = uint32_t(head.tick);
            tick_ = tick; hero_ = uint32_t(head.hero);
            for (size_t i = 0; i < size_t(head.units); ++i) entities_[units[i].id] = {units[i], tick, false};
            shots_.assign(shotsRead_.begin(), shotsRead_.begin() + head.shots);
            ++snapshots_;
            for (auto it = entities_.begin(); it != entities_.end();) it = !it->second.fixed && tick - it->second.tick > expire_ ? entities_.erase(it) : std::next(it);
            break;
        }
        case Msg::Fixed: {
            room();
            const int32_t n = nemi_fdg_city_read_standing(bytes(packet), items(units));
            const uint32_t tick = n < 0 ? 0 : packetTick(packet);
            for (int32_t i = 0; i < n; ++i) {
                auto& seen = entities_[units[size_t(i)].id];
                if (seen.tick <= tick) seen = {units[size_t(i)], tick, true};
            }
            break;
        }
        case Msg::Gone: {
            std::vector<uint32_t> ids(packet.size() / 4);
            const int32_t n = nemi_fdg_city_read_gone(bytes(packet), items(ids));
            const uint32_t tick = n < 0 ? 0 : packetTick(packet);
            for (int32_t i = 0; i < n; ++i) {
                const auto it = entities_.find(ids[size_t(i)]);
                if (it != entities_.end() && (it->second.fixed || it->second.tick < tick)) entities_.erase(it);   // a newer moving state stays
            }
            break;
        }
        case Msg::Sim: {
            std::vector<CityNews> list(packet.size() / kNewsBytes);
            const int32_t n = nemi_fdg_city_read_news(bytes(packet), game::kEvChainJump, game::kEvMessage, game::kEvChat, items(list));
            if (n < 0 || simEvents_.size() + size_t(n) > 4096) break;
            for (int32_t i = 0; i < n; ++i) {
                const CityNews& e = list[size_t(i)];
                RemoteEvent& r = simEvents_.emplace_back();
                r.type = uint16_t(e.kind); r.player = uint8_t(e.player); r.a = uint32_t(e.a); r.b = uint32_t(e.b); r.value = e.value; r.x = uint16_t(e.x); r.z = uint16_t(e.z);
                r.flags = uint16_t(e.flags); r.resource = uint16_t(e.resource); r.subjectType = uint16_t(e.subject); r.subjectOwner = uint16_t(e.owner); r.subjectKey = uint64_t(e.key);
                r.chainX = uint16_t(e.from_x); r.chainZ = uint16_t(e.from_z); r.chainPayload = uint16_t(e.load);
                if (e.text < 0) continue;
                auto msg = std::make_shared<MatchMessage>();
                const char* text = reinterpret_cast<const char*>(packet.data()) + e.text;
                msg->duration = float(e.lasts) / 1000.f;
                msg->text.assign(text, size_t(e.letters));
                msg->style.assign(text + e.letters + 2, size_t(e.style));
                r.message = std::move(msg);
            }
            break;
        }
        case Msg::Premises: {
            const int32_t total = nemi_fdg_city_premises_of(bytes(packet));
            if (total < 0) break;
            if (premises_.size() != size_t(total)) premises_.assign(size_t(total), PremiseState{});
            nemi_fdg_city_read_premises(bytes(packet), items(premises_));
            ++premisesVersion_;
            break;
        }
        case Msg::Account:
            if (nemi_fdg_city_read_small(bytes(packet), small)) account_ = {v[0], v[1], uint32_t(v[2])};
            break;
        case Msg::Event:
            if (nemi_fdg_city_read_small(bytes(packet), small) && events_.size() < 4096)
                events_.push_back({uint32_t(v[0]), uint32_t(v[1]), uint8_t(v[2]), uint16_t(v[3]), uint16_t(v[4]), uint32_t(v[5])});
            break;
        default: break;
        }
    }
}

// ================================================================= accounts in a file

FileAccounts::FileAccounts(std::string path, std::function<int64_t()> clock) : path_(std::move(path)), clock_(std::move(clock)) {
    if (!clock_) clock_ = [] { return int64_t(std::time(nullptr)); };
    std::ifstream f(path_, std::ios::binary);
    if (f) { const std::string text((std::istreambuf_iterator<char>(f)), {}); if (!text.empty()) data_ = Json::parse(text); }
    if (!data_.isObject()) data_ = Json::object();
}
Json FileAccounts::enter(const std::string& player) {
    Json* rec = data_.find(player);
    if (!rec) { Json fresh = Json::object(); data_.set(player, fresh); rec = data_.find(player); }
    rec->set("seen", Json::number(clock_()));
    rec->set("online", Json::fromBool(true));
    flush();
    return rec->has("account") ? (*rec)["account"] : Json{};
}
void FileAccounts::save(const std::string& player, const Json& account, bool leaving) {
    Json* rec = data_.find(player);
    if (!rec) { data_.set(player, Json::object()); rec = data_.find(player); }
    rec->set("account", account);
    rec->set("seen", Json::number(clock_()));
    rec->set("online", Json::fromBool(!leaving));
    flush();
}
std::vector<std::pair<std::string, Json>> FileAccounts::known() {
    std::vector<std::pair<std::string, Json>> out;
    for (auto& [player, rec] : data_.members()) if (rec.has("account")) out.push_back({player, rec["account"]});
    return out;
}
std::vector<std::string> FileAccounts::absent(int64_t seconds) const {
    std::vector<std::string> out;
    const int64_t now = clock_();
    for (auto& [player, rec] : data_.members())
        if (!rec.getBool("online") && now - rec.getInt("seen") > seconds) out.push_back(player);
    return out;
}
void FileAccounts::flush() {
    if (path_.empty()) return;
    std::ofstream f(path_ + ".tmp", std::ios::binary | std::ios::trunc);
    f << data_.dump(1);
    f.close();
    std::rename((path_ + ".tmp").c_str(), path_.c_str());
}
}
