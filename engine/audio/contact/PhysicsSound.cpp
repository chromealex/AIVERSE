// GPU-TWIN: exempt — chooses a few blows per tick and hands them to the mixer; the sound itself is ContactSound.h.
#include "PhysicsSound.h"
#include "engine/audio/AudioFeed.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <cmath>
#include <list>
#include <map>
#include <tuple>

namespace aiverse::audio::contact {
using physics::BodyHandle;
using physics::kNoBody;
namespace {
float size(b3Vec3 v) { return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z); }
Vec vec(b3Vec3 v) { return {v.x, v.y, v.z}; }
// Loudness on the scale of toClip().
float loudness(float peak) { return peak > 0 ? std::pow(std::clamp((20 * std::log10(peak / 2e-5f) - 35) / 85, 0.f, 1.f), 1.6f) : 0; }
} // namespace

struct PhysicsSound::Impl {
    struct Bound { std::shared_ptr<const Body> body; uint32_t kind = 0; };
    struct Stream { Friction friction; std::shared_ptr<PcmFeed> feed; VoiceId voice{}; float gain = 0; int quiet = 0; BodyHandle other = kNoBody; };
    struct Rub { BodyHandle body, other; b3Vec3 point, normal; float speed, force; bool rolling; };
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
    std::vector<physics::TouchPoint> touches;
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
    static Vec local(const physics::Scene& s, BodyHandle h, b3Vec3 p) { return vec(b3InvRotateVector(s.rotation(h), b3Sub(p, s.position(h)))); }
    static Vec turned(const physics::Scene& s, BodyHandle h, b3Vec3 d) { return vec(b3InvRotateVector(s.rotation(h), d)); }
    // A body resting on others cannot ring freely.
    float held(const physics::Scene& s, BodyHandle h, BodyHandle other) {
        s.touches(h, touches);
        int n = 0;
        for (const auto& t : touches) n += t.other != other;
        return std::min(.8f, .2f * float(n));
    }
    void impacts(const physics::Scene& scene) {
        std::vector<physics::HitEvent> hits;
        for (auto h : scene.hits()) {
            if (!bodies.count(h.a) || (bodies.count(h.b) && scene.motion(h.a) == physics::Motion::Static)) { std::swap(h.a, h.b); h.normal = b3Neg(h.normal); }
            if (!bodies.count(h.a) || !scene.valid(h.a) || !scene.valid(h.b)) continue;
            hits.push_back(h);
        }
        const auto weight = [&](const physics::HitEvent& h) { return h.speed * std::min(of(h.a).mass(), of(h.b).mass()); };
        std::sort(hits.begin(), hits.end(), [&](const auto& x, const auto& y) { const float a = weight(x), b = weight(y); return a != b ? a > b : std::tie(x.a, x.b) < std::tie(y.a, y.b); });
        const uint64_t now = scene.tick(), pause = uint64_t(std::max(1, scene.tickRate() / 16));
        int made = 0, count = 0;
        for (const auto& h : hits) {
            auto& last = recent[std::minmax(h.a, h.b)];
            if (last && now - last < pause) continue;
            if (count == config.impactsPerTick) { ++stats.skipped; continue; }
            Touch t;
            const int step = int(std::lround(std::log2(std::max(h.speed, .05f)) * 2));   // half a doubling of the speed
            t.speed = std::exp2(float(step) / 2);
            t.point = local(scene, h.a, h.point); t.normal = turned(scene, h.a, b3Neg(h.normal));
            t.otherPoint = local(scene, h.b, h.point); t.otherNormal = turned(scene, h.b, h.normal);
            const float grip = held(scene, h.a, h.b);
            const auto place = [](const Body& b, Vec p) {
                if (b.endless()) return 0;
                const Vec e = b.shape().extents();
                int cell = 0;
                for (size_t i = 0; i < 3; ++i) cell = cell * 5 + std::clamp(int((p[i] / e[i] + .5f) * 5), 0, 4);
                return cell;
            };
            const Body &a = of(h.a), &b = of(h.b);
            const Key key{kind(h.a), kind(h.b), step, place(a, t.point) * 125 + place(b, t.otherPoint), int(grip * 5)};
            auto it = cache.find(key);
            if (it == cache.end()) {
                if (++made > 3) { ++stats.skipped; continue; }      // a pile that falls at once must not stall the frame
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
            p.volume = config.volume * it->second.volume * std::pow(h.speed / t.speed, .5f);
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
        std::vector<Rub> rubs;
        for (const auto& [h, bound] : bodies) {
            if (scene.motion(h) != physics::Motion::Dynamic || !scene.awake(h)) continue;
            scene.touches(h, touches);
            Rub r{h, kNoBody, {}, {}, 0, 0, false};
            float roll = 0, slide = 0, most = 0;
            for (const auto& t : touches) {
                const auto v = scene.linearVelocity(h);
                const float pass = size(b3Sub(v, b3MulSV(b3Dot(v, t.normal), t.normal)));
                r.force += t.force; slide += t.force * size(t.slip); roll += t.force * pass;
                if (t.force > most) { most = t.force; r.other = t.other; r.point = t.point; r.normal = t.normal; }
            }
            if (r.force <= 0) continue;
            slide /= r.force; roll /= r.force;
            r.rolling = slide < .25f * roll;
            r.speed = r.rolling ? roll : slide;
            if (r.speed > .04f) rubs.push_back(r);
        }
        std::sort(rubs.begin(), rubs.end(), [](const Rub& a, const Rub& b) { const float x = a.speed * a.force, y = b.speed * b.force; return x != y ? x > y : a.body < b.body; });
        if (rubs.size() > size_t(std::max(0, config.streams))) rubs.resize(size_t(std::max(0, config.streams)));
        for (auto& [h, s] : streams) s.friction.set(0, 0);
        for (const auto& r : rubs) {
            auto it = streams.find(r.body);
            if (it == streams.end()) {
                if (streams.size() >= size_t(config.streams)) continue;     // the quiet one of before still fades
                Touch t;
                t.point = local(scene, r.body, r.point); t.normal = turned(scene, r.body, r.normal);
                t.otherPoint = local(scene, r.other, r.point); t.otherNormal = turned(scene, r.other, b3Neg(r.normal));
                t.held = .3f; t.seed = r.body * 2654435761u;
                Stream s{Friction(of(r.body), of(r.other), t, config.rate), std::make_shared<PcmFeed>(config.rate, size_t(config.rate) / 4), {}, 0, 0, r.other};
                PlayParams p;
                p.volume = config.volume; p.positional = true; p.x = r.point.x; p.y = r.point.y; p.z = r.point.z;
                s.voice = audio.playFeed(s.feed, config.bus, p, &config.distance, 0);
                it = streams.emplace(r.body, std::move(s)).first;
            }
            it->second.friction.set(r.speed, r.force, r.rolling);
            audio.setVoicePosition(it->second.voice, r.point.x, r.point.y, r.point.z);
        }
        const size_t ahead = size_t(config.rate / 12), tick = size_t(config.rate / scene.tickRate());
        std::vector<float> block;
        for (auto it = streams.begin(); it != streams.end();) {
            Stream& s = it->second;
            const size_t queued = s.feed->available(), want = queued == 0 ? ahead : queued < ahead ? tick + tick / 4 : queued < 2 * ahead ? tick - tick / 4 : 0;
            if (want) {
                block.resize(want);
                s.friction.render(block.data(), int(want));
                const float level = s.friction.level(), target = level > 1e-7f ? loudness(level) / level : 0, from = s.gain;
                const float to = from == 0 ? target : target < from ? target : from + (target - from) * .1f;   // never above full scale
                for (size_t i = 0; i < want; ++i) block[i] = std::clamp(block[i] * (from + (to - from) * float(i + 1) / float(want)), -1.f, 1.f);
                s.gain = to;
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
        s.kind = Shape::Kind::Capsule; s.radius = c.radius; s.height = size(b3Sub(c.center2, c.center1)) + 2 * c.radius;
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

} // namespace aiverse::audio::contact
