#include "Arena.h"
#include "engine/game/GameCore.h"
#include <cmath>

namespace aiverse::composerdemo {
namespace {
constexpr double kRest = 1.6;                          // the last picture stays, then both matches start again
float f(Real v) { return float(v.toDouble()); }
}
const Json& Arena::rules() {
    static const Json r = Json::parse(R"({"resources":{"gold":{"start":100}},"types":{
 "archer":{"name":"Лучник","nameEn":"Archer","health":{"max":120},"move":{"speed":3,"radius":0.35},"sight":9,"weapons":[{"id":"bow","range":5,"damage":6,"cooldown":1,"projectileSpeed":11}]},
 "knight":{"name":"Рыцарь","nameEn":"Knight","health":{"max":240},"move":{"speed":2.6,"radius":0.4},"sight":8,"weapons":[{"id":"sword","range":1.3,"damage":14,"cooldown":1}]},
 "mage":{"name":"Маг","nameEn":"Mage","health":{"max":90},"move":{"speed":2.6,"radius":0.35},"sight":9},
 "wolf":{"name":"Волк","nameEn":"Wolf","health":{"max":60},"move":{"speed":4,"radius":0.3},"sight":7,"weapons":[{"id":"bite","range":1,"damage":7,"cooldown":0.8}]},
 "tower":{"name":"Башня","nameEn":"Tower","health":{"max":600},"sight":10,"structure":{"footprint":[2,2]}}}})");
    return r;
}
Arena::Arena() { compose("The archer slows enemies by 50 % for 3 seconds on a hit"); }

bool Arena::compose(const std::string& text) {
    try {
        const auto read = playtest::readMechanic(text, rules());
        if (read.parts.empty()) throw std::runtime_error("nothing");
        auto plan = playtest::planMechanic(rules(), read.parts);
        Json s = game::mechanicTrial(rules(), plan), unknown = Json::array();
        for (const auto& u : read.unknown) unknown.push(Json::string(u));
        s.set("ok", Json::fromBool(true)); s.set("changes", playtest::mechanicChangesJson(plan.changes)); s.set("unknown", std::move(unknown));
        plan_ = std::move(plan); status_ = std::move(s);
        show(0);
        return true;
    } catch (const std::exception& e) {
        status_ = Json::object();
        status_.set("ok", Json::fromBool(false)); status_.set("error", Json::string(e.what()));
        return false;
    }
}
void Arena::show(int part) {
    shown_ = std::clamp(part, 0, int(plan_.parts.size()) - 1);
    auto others = plan_.parts;
    others.erase(others.begin() + shown_);
    others_ = others.empty() ? rules() : playtest::planMechanic(rules(), others).rules;
    restart();
}
void Arena::restart() {
    for (int i = 0; i < 2; ++i) {
        sides_[size_t(i)] = {std::make_unique<game::MechanicStage>(i ? plan_.rules : others_, part()), {}};
        matches_[size_t(i)] = {};
        tick(i);
    }
    clock_ = rest_ = 0;
}
void Arena::tick(int side) {
    auto& s = sides_[size_t(side)];
    auto& m = matches_[size_t(side)];
    const uint32_t rate = s.stage->sim().tickRate(), t = s.stage->sim().tick();
    World& w = s.stage->sim().world();
    if (side) {                                        // what set the part off just now
        const auto& p = part();
        const uint32_t every = std::max(1u, uint32_t(p.every * rate));
        const bool now = p.trigger == "death" ? t == rate : p.trigger == "pulse" ? t % every == 0 : p.trigger == "cast" && t >= rate / 2 && (t - rate / 2) % (every + 2) == 0;
        if (now && w.alive(s.stage->self())) {
            const Entity at = p.trigger == "cast" && p.target == "enemies" && s.stage->foe().valid() && w.alive(s.stage->foe()) ? s.stage->foe() : s.stage->self();
            const Vec3 q = w.get<Transform>(at).pos;
            m.burst = 0; m.burstRadius = float(p.radius > 0 ? p.radius : 1); m.burstAt = {f(q.x) - 20, 0, f(q.z) - 20};
        }
    }
    s.stage->step();
    m.value = s.stage->measure(playtest::mechanicSign(part()).measure);
    std::map<uint64_t, Track> next;
    w.each<game::Unit, Transform>([&](Entity e, game::Unit&, Transform& tr) {
        const auto old = s.tracks.find(e.packed());
        Track k = old == s.tracks.end() ? Track{tr.pos, tr.pos, 0, 0} : old->second;
        k.before = k.now; k.now = tr.pos;
        const float dx = f(k.now.x - k.before.x), dz = f(k.now.z - k.before.z), d = std::hypot(dx, dz);
        k.stride = d > .01f && d < .5f ? k.stride + d * 4.2f : 0;
        next[e.packed()] = k;
    });
    s.tracks = std::move(next);
}
void Arena::update(double seconds) {
    seconds = std::min(seconds, .1);
    for (auto& m : matches_) if (m.burst >= 0) { m.burst += float(seconds); if (m.burst > .9f) m.burst = -1; }
    if (sides_[0].stage->done()) { if ((rest_ += seconds) > kRest) restart(); }
    else {
        const double step = 1. / sides_[0].stage->sim().tickRate();
        for (clock_ += seconds; clock_ >= step && !sides_[0].stage->done(); clock_ -= step) { tick(0); tick(1); }
    }
    for (int i = 0; i < 2; ++i) picture(i, std::clamp(float(clock_ * sides_[0].stage->sim().tickRate()), 0.f, 1.f));
}
void Arena::picture(int side, float part01) {
    auto& s = sides_[size_t(side)];
    auto& m = matches_[size_t(side)];
    m.bodies.clear(); m.shots.clear();
    const auto& core = *s.stage->sim().module().getIf<game::GameCore>();
    const auto& r = core.rules();
    World& w = s.stage->sim().world();
    w.each<game::Unit, Owner, Transform>([&](Entity e, game::Unit& u, Owner& o, Transform&) {
        auto& k = s.tracks[e.packed()];
        Body b;
        b.type = r.types[u.type].id;
        const auto mix = [&](Real x, Real y) { return f(x) + (f(y) - f(x)) * part01 - 20; };
        b.at = {mix(k.before.x, k.now.x), 0, mix(k.before.z, k.now.z)};
        const float want = std::atan2(f(u.facing.x), f(u.facing.z));
        k.yaw += std::remainder(want - k.yaw, 2 * demo::kPi) * .2f;
        b.yaw = k.yaw; b.stride = k.stride; b.player = o.player;
        b.health = std::clamp(f(u.hp) / std::max(1.f, f(r.types[u.type].maxHp)), 0.f, 1.f);
        if (const auto* st = w.tryGet<game::Statuses>(e)) for (const auto& i : st->list) {
            const auto& d = r.statuses[i.def];
            for (const char* name : {"slow", "poison", "root", "weaken", "shield", "haste", "strengthen", "protect", "invisible", "lifesteal", "regen"})
                if (d.id.find(std::string("_") + name) != std::string::npos && d.id.find("_around") == std::string::npos) b.effects.push_back(name);
            if (i.shield > Real{}) b.shield = f(i.shield);
            if (d.id.find("invisible") != std::string::npos) b.hidden = true;
        }
        if (const auto* bf = w.tryGet<game::Buffs>(e); bf && bf->stunUntil > s.stage->sim().tick()) b.effects.push_back("stun");
        m.bodies.push_back(std::move(b));
    });
    w.each<game::Projectile, Transform>([&](Entity, game::Projectile&, Transform& t) { m.shots.push_back({f(t.pos.x) - 20, f(t.pos.y), f(t.pos.z) - 20}); });
}
} // namespace aiverse::composerdemo
