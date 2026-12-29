#include "CityMirror.h"
#include <cmath>
#include "engine/fledge/Call.h"
#include "engine/net/HeroInput.h"
#include "engine/game/Commerce.h"
#include "engine/game/GameCore.h"
#include "engine/game/DirectControl.h"

namespace nemi::net::city {
namespace {
using namespace nemi::fledge::detail;
game::GameCore& mod(Simulation& sim) { return sim.module().as<game::GameCore>(); }
Real cell(uint16_t q) { return fromQ16(int64_t(q) << (kQ16FracBits - 6)); }
}

Mirror::Mirror(Simulation& local, Client& client) : sim_(local), client_(client) {
    if (!sim_.canAttachSession(WorldRole::Mirror))
        throw std::invalid_argument("incompatible mirror simulation");
    // Both worlds were set up from the same map: at the start a unit has the same index here and there.
    const auto& types = mod(sim_).rules().types;
    sim_.world().each<game::Unit, Transform>([&](Entity e, game::Unit& u, Transform&) {
        if (u.type < types.size() && !types[u.type].structure) map_[e.index] = e;
    });
    sim_.bindSession(WorldRole::Mirror, [this](Command&& c) {
        if (c.type == kCmdHeroInput) {   // the stick: remembered, to draw the hero ahead of the server's word
            const direct_control::Input in = direct_control::unpack(c.param);
            double speed = 0;
            if (hero_.valid() && sim_.world().alive(hero_)) speed = mod(sim_).rules().types[sim_.world().get<game::Unit>(hero_).type].speed.toDouble();
            const Vec3 dir = game::directControlDirection(in.moveAngle);
            const double k = speed * double(in.moveMag) / 1000.0;
            sticks_.push_back({time_, dir.x.toDouble() * k, dir.z.toDouble() * k});
        }
        client_.submit(c);
        return sim_.tick();
    });
}
Mirror::~Mirror() { sim_.setCommandSink({}); }

Entity Mirror::localOf(uint32_t serverId) const {
    const auto it = map_.find(serverId);
    return it == map_.end() ? kNullEntity : it->second;
}

double Mirror::latency() const {
    return std::clamp(double(client_.rttMs()) / 1000.0 + double(interval_) + 1.5 / double(std::max<uint32_t>(1, client_.tickRate())), 0.05, 0.5);
}

void Mirror::update(double seconds) {
    time_ += seconds;
    if (client_.ready() && client_.tick() != tick_) apply();
    sinceSnapshot_ += seconds;
    alpha_ = float(std::min(1.0, sinceSnapshot_ / double(interval_)));
    placeHero(seconds);
    showEvents();
    if (client_.premisesVersion() != premisesVersion_) showPremises();
}

// The hero: between the two told positions, plus what the stick did while the answer was on its way.
void Mirror::placeHero(double seconds) {
    World& w = sim_.world();
    if (!heroKnown_ || !hero_.valid() || !w.alive(hero_)) return;
    const double L = latency();
    size_t late = 0;   // the first one kept may still cover the window's start
    while (late + 1 < sticks_.size() && sticks_[late + 1].at < time_ - L) ++late;
    sticks_.erase(sticks_.begin(), sticks_.begin() + long(late));
    double accel = 0, decel = 0;
    if (const game::DirectControlRules* td = game::directControlRules(sim_.world())) { accel = td->accel.toDouble(); decel = td->decel.toDouble(); }
    double at[2];
    nemi_fdg_city_hero(Items{&step_, 1, sizeof step_}, items(std::span(sticks_)), time_, L, double(alpha_), seconds, accel, decel, predict_ && !heroInside_, {at, 2});
    const double x = at[0], z = at[1];
    Transform& t = w.get<Transform>(hero_);
    t.pos = Vec3{fromQ16(int64_t(x * kQ16One)), t.pos.y, fromQ16(int64_t(z * kQ16One))};
    t.prevPos = t.pos;   // already interpolated: the scene's own alpha must not move it again
}

// The events of the server's simulation go to the local collectors (sound, effects, view scripts, notices).
void Mirror::showEvents() {
    auto remote = client_.takeSimEvents();
    if (remote.empty() && !hadEvents_) return;
    std::vector<SimEvent> events;
    events.reserve(remote.size());
    for (const RemoteEvent& r : remote) {
        SimEvent e;
        e.type = r.type; e.player = r.player; e.value = r.value;
        e.message = r.message;
        if (r.type == game::kEvChainJump)
            e.chain = std::make_shared<ChainJumpPresentation>(ChainJumpPresentation{{cell(r.chainX), {}, cell(r.chainZ)}, int16_t(r.chainPayload)});
        e.flags = r.flags; e.resource = r.resource; e.subjectType = r.subjectType;
        e.subjectOwner = r.subjectOwner; e.subjectKey = r.subjectKey;
        e.a = r.a == UINT32_MAX ? kNullEntity : localOf(r.a);
        e.b = r.b == UINT32_MAX ? kNullEntity : localOf(r.b);
        e.pos = Vec3{cell(r.x), Real{}, cell(r.z)};
        events.push_back(e);
    }
    hadEvents_ = !events.empty();
    sim_.present(std::move(events));   // an empty batch clears the last one
}

// Who owns what, as the door menu reads it: this player, somebody else, nobody.
void Mirror::showPremises() {
    premisesVersion_ = client_.premisesVersion();
    const game::CommerceRules* c = game::commerceRules(sim_.world());
    auto* st = c ? game::commerceStore(sim_) : nullptr;
    if (!st || !bound_) return;
    const uint16_t me = bound_ < st->slotRec.size() ? st->slotRec[bound_] : uint16_t(0);
    if (!others_) {
        game::commerceImportAccount(sim_, 2, Json::object());
        for (size_t i = 1; i < st->accounts.size(); ++i) if (st->accounts[i].id == 2) others_ = uint16_t(i);
    }
    const auto& told = client_.premises();
    for (size_t i = 0; i < told.size() && i < st->premises.size(); ++i) {
        const PremiseState& s = told[i];
        game::Premise& p = st->premises[i];
        p.owner = s.owner == 1 ? me : s.owner == 2 ? others_ : uint16_t(0);
        p.tenant = s.tenant == 1 ? me : s.tenant == 2 ? others_ : uint16_t(0);
        p.business = s.business >= 0 && size_t(s.business) < c->businesses.size() ? int16_t(s.business) : int16_t(-1);
        p.staff = s.staff; p.manager = (s.flags & 1) != 0; p.visited = (s.flags & 2) != 0;
        p.attendance = fromQ16(int64_t(s.attendance) * kQ16One / 255);
        p.lastNet = fromQ16(s.lastNet); p.total = fromQ16(s.total); p.served = fromQ16(s.served); p.stashCash = fromQ16(s.stashCash);
    }
}

void Mirror::apply() {
    game::GameCore& m = mod(sim_);
    World& w = sim_.world();
    const auto& types = m.rules().types;
    if (tick_ && client_.tick() > tick_)   // the time between two snapshots, smoothed: what the interpolation runs over
        interval_ = std::clamp(0.7f * interval_ + 0.3f * float(client_.tick() - tick_) / float(client_.tickRate()), 0.02f, 0.5f);
    tick_ = client_.tick();
    ++snapshots_;
    nemi_fdg_city_hero_turns(Items{&step_, 1, sizeof step_}, double(alpha_));
    // What is drawn now becomes the start of the next stretch.
    for (auto& [id, e] : map_)
        if (w.alive(e)) { Transform& t = w.get<Transform>(e); t.prevPos = t.prevPos + (t.pos - t.prevPos) * fromQ16(int64_t(double(alpha_) * kQ16One)); }
    sinceSnapshot_ = 0;
    alpha_ = 0;

    const auto& seen = client_.entities();
    for (auto& [id, s] : seen) {
        const EntityState& st = s.state;
        if (st.type >= types.size()) continue;
        auto it = map_.find(id);
        if (it != map_.end() && (!w.alive(it->second) || w.get<game::Unit>(it->second).type != st.type)) {   // another unit took the id
            if (w.alive(it->second)) w.destroy(it->second);
            map_.erase(it);
            it = map_.end();
        }
        const Vec3 pos{cell(st.x), Real{}, cell(st.z)};
        Entity e;
        if (it == map_.end()) {
            e = m.spawn(sim_, st.type, st.owner, pos);
            map_[id] = e;
            w.get<Transform>(e).prevPos = w.get<Transform>(e).pos;
        } else e = it->second;
        Transform& t = w.get<Transform>(e);
        const Real y = t.pos.y;   // the ground height stays the local one
        if ((t.pos - pos).lengthSq() > Real::fromInt(36)) t.prevPos = Vec3{pos.x, y, pos.z};   // a jump (respawn, teleport): no slide
        t.pos = Vec3{pos.x, y, pos.z};
        game::Unit& u = w.get<game::Unit>(e);
        const double a = double(st.yaw) * (3.14159265358979323846 / 128.0);
        u.facing = Vec3{fromQ16(int64_t(std::cos(a) * kQ16One)), Real{}, fromQ16(int64_t(std::sin(a) * kQ16One))};
        u.hp = fromQ16(q16(types[st.type].maxHp) * int64_t(st.hp) / 255);
        if (w.has<Owner>(e)) w.get<Owner>(e).player = st.owner;
    }
    // What the server no longer tells about is not there (after the first second: the first lists come in parts).
    if (snapshots_ > uint32_t(std::max<uint32_t>(10, client_.tickRate())))
        for (auto it = map_.begin(); it != map_.end();) {
            if (seen.count(it->first)) { ++it; continue; }
            if (w.alive(it->second)) w.destroy(it->second);
            it = map_.erase(it);
        }
    const Entity was = hero_;
    {   // projectiles: the snapshot names every one in view
        std::unordered_map<uint32_t, Entity> now;
        for (const Shot& sh : client_.shots()) {
            const Vec3 at{cell(sh.x), fromQ16(int64_t(sh.y) << (kQ16FracBits - 3)), cell(sh.z)};
            Entity e;
            if (const auto it = shots_.find(sh.id); it != shots_.end() && w.alive(it->second)) {
                e = it->second;
                Transform& t = w.get<Transform>(e);
                t.prevPos = t.pos; t.pos = at;
            } else {
                e = w.create();
                w.add<Transform>(e, Transform{at, at, Real{}});
                game::Projectile pr;
                pr.source = sh.source == UINT32_MAX ? kNullEntity : localOf(sh.source);
                if (pr.source.valid() && w.alive(pr.source)) { pr.sourceType = w.get<game::Unit>(pr.source).type; if (w.has<Owner>(pr.source)) pr.owner = w.get<Owner>(pr.source).player; }
                w.add<game::Projectile>(e, pr);
            }
            now[sh.id] = e;
        }
        for (auto& [id, e] : shots_) if (!now.count(id) && w.alive(e)) w.destroy(e);
        shots_ = std::move(now);
        w.flush();
    }
    hero_ = localOf(client_.hero());
    if (const auto it = seen.find(client_.hero()); hero_.valid() && it != seen.end()) {
        const double x = double(it->second.state.x) / 64.0, z = double(it->second.state.z) / 64.0;
        if (nemi_fdg_city_hero_told(Items{&step_, 1, sizeof step_}, x, z, double(interval_), !heroKnown_ || hero_ != was)) sticks_.clear();   // a new body or a jump: no slide
        heroKnown_ = true;
        heroInside_ = (it->second.state.flags & 2) != 0;
    } else heroKnown_ = false;
    if (const game::DirectControlRules* td = game::directControlRules(sim_.world()); td)
        if (auto* ts = game::directControlStore(sim_); ts && client_.slot() < game::sideCount<game::DirectControlPilot>(sim_.world())) game::sideOf<game::DirectControlPilot>(sim_.world(), client_.slot()).hero = hero_;
    // His money, as the UI reads it.
    if (const game::CommerceRules* c = game::commerceRules(sim_.world()); c && client_.slot() < sideEconomySlots(w)) {
        if (bound_ != client_.slot()) { game::commerceBind(sim_, client_.slot(), 1); bound_ = client_.slot(); }
        sideEconomy(w, client_.slot()).stock[size_t(c->currency)] = fromQ16(client_.account().cash);
        if (auto* st = game::commerceStore(sim_); st && st->slotRec[bound_]) st->accounts[st->slotRec[bound_]].debt = fromQ16(client_.account().debt);
    }
}
}
