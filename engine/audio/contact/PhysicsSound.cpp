// The rules are Fledge (engine/fledge/physics_sound.fdg); here are the bodies, the kept sounds and the streams.
// GPU-TWIN: exempt — chooses a few blows per tick and hands them to the mixer; the sound itself is ContactSound.h.
#include "PhysicsSound.h"
#include "engine/audio/AudioFeed.h"
#include "engine/data/Json.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cstddef>
#include <list>
#include <map>
#include <tuple>

namespace nemi::audio::contact {
using physics::BodyHandle;
using physics::kNoBody;
namespace fc = fledge::detail;
namespace {
static_assert(sizeof(RubTouch) == sizeof(physics::TouchPoint) && offsetof(RubTouch, nx) == offsetof(physics::TouchPoint, normal) && offsetof(RubTouch, sx) == offsetof(physics::TouchPoint, slip) &&
              offsetof(RubTouch, force) == offsetof(physics::TouchPoint, force));
template <class T> fc::Items all(std::vector<T>& list) { return fc::items(std::span<T>(list)); }

BangPlace place(const physics::Scene& s, BodyHandle h, const Body& b) {
    const auto p = s.position(h);
    const auto q = s.rotation(h);
    const Vec e = b.endless() ? Vec{1, 1, 1} : b.shape().extents();
    return {p.x, p.y, p.z, q.v.x, q.v.y, q.v.z, q.s, e[0], e[1], e[2], b.endless()};
}
} // namespace

struct PhysicsSound::Impl {
    struct Bound { std::shared_ptr<const Body> body; uint32_t kind = 0; };
    struct Stream { Friction friction; std::shared_ptr<PcmFeed> feed; VoiceId voice{}; float gain = 0; int quiet = 0; BodyHandle other = kNoBody; };
    using Key = std::tuple<uint32_t, uint32_t, int, int, int>;
    struct Cached { std::shared_ptr<const Clip> clip; float volume, decibels; std::list<Key>::iterator age; };

    AudioEngine& audio;
    PhysicsSoundConfig config;
    Body floor;
    std::map<BodyHandle, Bound> bodies;
    std::vector<Bound> kinds;                       // bodies of the same material and shape share sounds
    std::map<Key, Cached> cache;
    std::list<Key> ages;
    std::map<BodyHandle, Stream> streams;
    std::map<std::pair<BodyHandle, BodyHandle>, uint64_t> recent;
    std::vector<Played> played;
    std::vector<physics::TouchPoint> touches, allTouches;
    std::vector<physics::HitEvent> hits;
    std::vector<BangHit> weights;
    std::vector<int32_t> order;
    std::vector<RubBody> moving;
    std::vector<RubFound> rubs;
    std::vector<float> block;
    Stats stats;
    uint32_t turn = 1;

    Impl(AudioEngine& a, const PhysicsSoundConfig& c) : audio(a), config(c), floor(Body::ground(*findMaterial("concrete"))) {}

    void add(BodyHandle h, std::shared_ptr<const Body> body) {
        for (size_t i = 0; i < kinds.size(); ++i) {
            const auto &m = kinds[i].body->material(), &n = body->material();
            const auto &s = kinds[i].body->shape(), &t = body->shape();
            if (m.name == n.name && m.young == n.young && m.density == n.density && m.loss == n.loss && body->endless() == kinds[i].body->endless() &&
                s.kind == t.kind && s.kind != Shape::Kind::Mesh && s.size == t.size && s.radius == t.radius && s.height == t.height && s.wall == t.wall) { bodies[h] = kinds[i]; stats.bodies = bodies.size(); return; }
        }
        kinds.push_back({std::move(body), uint32_t(kinds.size() + 1)});
        bodies[h] = kinds.back();
        stats.bodies = bodies.size();
    }
    const Body& of(BodyHandle h) const { const auto it = bodies.find(h); return it == bodies.end() ? floor : *it->second.body; }
    uint32_t kind(BodyHandle h) const { const auto it = bodies.find(h); return it == bodies.end() ? 0 : it->second.kind; }
    void impacts(const physics::Scene& scene) {
        hits.clear();
        weights.clear();
        for (auto h : scene.hits()) {
            if (!bodies.count(h.a) || (bodies.count(h.b) && scene.motion(h.a) == physics::Motion::Static)) { std::swap(h.a, h.b); h.normal = b3Neg(h.normal); }
            if (!bodies.count(h.a) || !scene.valid(h.a) || !scene.valid(h.b)) continue;
            hits.push_back(h);
            weights.push_back({h.speed * std::min(of(h.a).mass(), of(h.b).mass()), h.a, h.b});
        }
        order.resize(hits.size());
        const fc::SmallMemory memory;
        nemi_fdg_bang_order(all(weights), all(order));
        const uint64_t now = scene.tick(), pause = uint64_t(std::max(1, scene.tickRate() / 16));
        int made = 0, count = 0;
        for (const int32_t at : order) {
            const auto& h = hits[size_t(at)];
            auto& last = recent[std::minmax(h.a, h.b)];
            if (last && now - last < pause) continue;
            if (count == config.impactsPerTick) { ++stats.skipped; continue; }
            scene.touches(h.a, touches);
            int resting = 0;
            for (const auto& t : touches) resting += t.other != h.b;
            const Body &a = of(h.a), &b = of(h.b);
            const BangBlow blow = nemi_fdg_bang_blow(place(scene, h.a, a), place(scene, h.b, b), h.point.x, h.point.y, h.point.z, h.normal.x, h.normal.y, h.normal.z, h.speed, resting);
            const Key key{kind(h.a), kind(h.b), blow.step, blow.cell, blow.grip};
            auto it = cache.find(key);
            if (it == cache.end()) {
                if (++made > 3) { ++stats.skipped; continue; }      // a pile that falls at once must not stall the frame
                Touch t;
                t.speed = blow.speed;
                t.point = {blow.x, blow.y, blow.z}; t.normal = {blow.nx, blow.ny, blow.nz};
                t.otherPoint = {blow.ox, blow.oy, blow.oz}; t.otherNormal = {blow.onx, blow.ony, blow.onz};
                const Sound sound = impact(a, b, t, config.rate, 2.5f);
                Cached c;
                c.clip = toClip(sound, &c.volume);
                c.decibels = sound.decibels();
                ages.push_front(key);
                c.age = ages.begin();
                it = cache.emplace(key, std::move(c)).first;
                ++stats.computed;
                if (cache.size() > config.cache) { cache.erase(ages.back()); ages.pop_back(); }
            } else { ages.splice(ages.begin(), ages, it->second.age); ++stats.cached; }
            last = now;
            ++count;
            if (it->second.volume <= .002f) continue;
            PlayParams p;
            p.volume = config.volume * it->second.volume * blow.loud;
            turn = turn * 1664525u + 1013904223u;
            p.pitch = 1 + (float(turn >> 8) / 16777216.f - .5f) * .03f;
            p.positional = true;
            p.x = h.point.x; p.y = h.point.y; p.z = h.point.z;
            audio.playClip(it->second.clip, p, config.bus, config.distance);
            ++stats.impacts;
            played.push_back({h.a, h.b, h.speed, it->second.decibels, it->second.clip});
        }
        if (recent.size() > 4096) std::erase_if(recent, [&](const auto& e) { return now - e.second >= pause; });
    }
    void rubbing(const physics::Scene& scene) {
        moving.clear();
        allTouches.clear();
        for (const auto& [h, bound] : bodies) {
            if (scene.motion(h) != physics::Motion::Dynamic || !scene.awake(h)) continue;
            scene.touches(h, touches);
            if (touches.empty()) continue;
            allTouches.insert(allTouches.end(), touches.begin(), touches.end());
            const auto v = scene.linearVelocity(h);
            moving.push_back({v.x, v.y, v.z, h, int32_t(allTouches.size())});
        }
        rubs.resize(size_t(std::max(0, config.streams)));
        const int heard = moving.empty() ? 0 : nemi_fdg_rub_order(all(moving), all(allTouches), all(rubs));
        for (auto& [h, s] : streams) s.friction.set(0, 0);
        for (int i = 0; i < heard; ++i) {
            const RubFound& r = rubs[size_t(i)];
            static const physics::TouchPoint none;
            const physics::TouchPoint& at = r.touch < 0 ? none : allTouches[size_t(r.touch)];
            auto it = streams.find(r.body);
            if (it == streams.end()) {
                if (streams.size() >= size_t(config.streams)) continue;     // the quiet one of before still fades
                const Body &a = of(r.body), &b = of(at.other);
                const BangBlow where = nemi_fdg_bang_blow(place(scene, r.body, a), place(scene, at.other, b), at.point.x, at.point.y, at.point.z, -at.normal.x, -at.normal.y, -at.normal.z, 1, 0);
                Touch t;
                t.point = {where.x, where.y, where.z}; t.normal = {where.nx, where.ny, where.nz};
                t.otherPoint = {where.ox, where.oy, where.oz}; t.otherNormal = {where.onx, where.ony, where.onz};
                t.held = .3f; t.seed = r.body * 2654435761u;
                Stream s{Friction(a, b, t, config.rate), std::make_shared<PcmFeed>(config.rate, size_t(config.rate) / 4), {}, 0, 0, at.other};
                PlayParams p;
                p.volume = config.volume; p.positional = true; p.x = at.point.x; p.y = at.point.y; p.z = at.point.z;
                s.voice = audio.playFeed(s.feed, config.bus, p, &config.distance, 0);
                it = streams.emplace(r.body, std::move(s)).first;
            }
            it->second.friction.set(r.speed, r.force, r.rolling);
            audio.setVoicePosition(it->second.voice, at.point.x, at.point.y, at.point.z);
        }
        const size_t ahead = size_t(config.rate / 12), tick = size_t(config.rate / scene.tickRate());
        for (auto it = streams.begin(); it != streams.end();) {
            Stream& s = it->second;
            const size_t queued = s.feed->available(), want = size_t(nemi_fdg_rub_wanted(int(queued), int(ahead), int(tick)));
            if (want) {
                block.resize(want);
                s.friction.render(block.data(), int(want));
                const float level = s.friction.level();
                s.gain = nemi_fdg_rub_block(all(block), level, s.gain);
                s.feed->write(block.data(), want);
                s.quiet = level < 2e-5f ? s.quiet + 1 : 0;
            }
            if (s.quiet > scene.tickRate() / 4 || !scene.valid(it->first)) { audio.stop(s.voice, .05f); it = streams.erase(it); }
            else ++it;
        }
        stats.streams = streams.size();
    }
};

PhysicsSound::PhysicsSound(AudioEngine& audio, const PhysicsSoundConfig& config) : impl_(std::make_unique<Impl>(audio, config)) {}
PhysicsSound::~PhysicsSound() { stop(); }

bool PhysicsSound::bind(const physics::Scene& scene, BodyHandle h, const Material& material, const Shape& shape) {
    if (!scene.valid(h)) return false;
    try {
        impl_->add(h, std::make_shared<Body>(Body::make(material, shape)));
    } catch (const std::exception&) { return false; }
    return true;
}
bool PhysicsSound::bind(const physics::Scene& scene, BodyHandle h, const Material& material, float wall) {
    Shape s;
    s.wall = wall;
    const auto id = scene.native(h);
    b3ShapeId shape = b3_nullShapeId;
    if (!scene.valid(h) || b3Body_GetShapes(id, &shape, 1) != 1) return false;
    if (scene.motion(h) == physics::Motion::Static) { impl_->add(h, std::make_shared<Body>(Body::ground(material))); return true; }
    switch (b3Shape_GetType(shape)) {
    case b3_sphereShape: s.kind = Shape::Kind::Sphere; s.radius = b3Shape_GetSphere(shape).radius; break;
    case b3_capsuleShape: {
        const auto c = b3Shape_GetCapsule(shape);
        s.kind = Shape::Kind::Capsule; s.radius = c.radius; s.height = b3Length(b3Sub(c.center2, c.center1)) + 2 * c.radius;
        break;
    }
    case b3_hullShape: case b3_meshShape: {              // a box, or the box around a mesh
        const auto box = b3Shape_GetType(shape) == b3_hullShape ? b3Shape_GetHull(shape)->aabb : b3Shape_GetMesh(shape).data->bounds;
        const auto e = b3Sub(box.upperBound, box.lowerBound);
        s.kind = Shape::Kind::Box;
        s.size = {std::max(e.x, .001f), std::max(e.y, .001f), std::max(e.z, .001f)};
        break;
    }
    default: return false;
    }
    return bind(scene, h, material, s);
}
int PhysicsSound::bind(const physics::Scene& scene, const Json& json) {
    int count = 0;
    for (const auto& b : json["bodies"].items()) {
        const Json& s = b["sound"];
        const auto h = scene.find(b.getStr("id"));
        if (s.isNull() || h == kNoBody) continue;
        const std::string where = "body '" + b.getStr("id") + "': sound";
        const bool full = s.isObject() && s.has("material");
        const Material m = materialFromJson(full ? s["material"] : s, where);
        count += full && s.has("shape") ? bind(scene, h, m, shapeFromJson(s["shape"], where + ".shape")) : bind(scene, h, m, full ? float(s["wall"].isNumber() ? s["wall"].toDouble() : 0.) : 0.f);
    }
    return count;
}
void PhysicsSound::unbind(BodyHandle h) {
    impl_->bodies.erase(h);
    impl_->stats.bodies = impl_->bodies.size();
    if (const auto it = impl_->streams.find(h); it != impl_->streams.end()) { impl_->audio.stop(it->second.voice); impl_->streams.erase(it); }
}
void PhysicsSound::ground(const Material& m) { impl_->floor = Body::ground(m); impl_->cache.clear(); impl_->ages.clear(); }
void PhysicsSound::update(const physics::Scene& scene) {
    impl_->played.clear();
    std::vector<BodyHandle> gone;
    for (const auto& [h, b] : impl_->bodies) if (!scene.valid(h)) gone.push_back(h);
    for (auto h : gone) unbind(h);
    impl_->impacts(scene);
    impl_->rubbing(scene);
}
void PhysicsSound::stop() {
    for (auto& [h, s] : impl_->streams) impl_->audio.stop(s.voice);
    impl_->streams.clear();
    impl_->stats.streams = 0;
}
const std::vector<PhysicsSound::Played>& PhysicsSound::played() const { return impl_->played; }
const PhysicsSound::Stats& PhysicsSound::stats() const { return impl_->stats; }

} // namespace nemi::audio::contact
