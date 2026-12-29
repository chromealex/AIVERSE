#include "engine/fx/fledge/EffectFile.h"
#include "engine/fledge/Call.h"
#include <stdexcept>

namespace nemi::fledge {
namespace {

using namespace fx;

// The binary form of `reflect`: numbers of 4 bytes with the lowest first, bool as a byte, a count before texts and lists.
struct Reading {
    const uint8_t* at;
    const uint8_t* end;
    std::vector<EffectLink> links;

    void block(void* to, size_t size) {
        if (size > size_t(end - at)) throw std::runtime_error("effect: the binary form has another layout");
        if (size) std::memcpy(to, at, size);
        at += size;
    }
    void count(auto& list) {
        uint32_t n = 0;
        block(&n, 4);
        if (n > size_t(end - at)) throw std::runtime_error("effect: the binary form has another layout");
        list.resize(n);
    }
    void enumeration(auto& v) {
        int32_t n = 0;
        block(&n, 4);
        v = static_cast<std::remove_reference_t<decltype(v)>>(n);
    }
    void link() {
        EffectLink l{};
        block(&l.index, 4);
        block(&l.inputs, 1);
        block(&l.compiled, 1);
        links.push_back(l);
    }
};

struct Writing {
    std::vector<uint8_t> bytes;
    bool distances;
    bool whole = false;   // large volumes too, not the name of their file

    void block(const void* from, size_t size) {
        const auto* b = static_cast<const uint8_t*>(from);
        bytes.insert(bytes.end(), b, b + size);
    }
    void count(const auto& list) {
        const uint32_t n = uint32_t(list.size());
        block(&n, 4);
    }
    void enumeration(auto& v) {
        const int32_t n = int32_t(v);
        block(&n, 4);
    }
    void link() {
        const uint8_t none[6] = {};
        block(none, 6);
    }
};

template <class T> constexpr bool kFlat = std::is_same_v<T, float> || std::is_same_v<T, int> || std::is_same_v<T, uint32_t> || std::is_same_v<T, float3> ||
                                          std::is_same_v<T, float2> || std::is_same_v<T, float4> || std::is_same_v<T, FxSizeKey> || std::is_same_v<T, FxColorKey>;
static_assert(sizeof(float3) == 12 && sizeof(FxColorKey) == 20 && sizeof(bool) == 1);

// The fields of every type in the order of fx_effect.fdg, for both ways.
template <class A, class... T> void pass(A& a, T&... values);

void fields(auto& a, FxRange& r) { pass(a, r.min, r.max, r.curve, r.curveMin); }
void fields(auto& a, FxBurst& b) { pass(a, b.time, b.count, b.cycles, b.interval, b.chance); }
void fields(auto& a, FxNoise& n) {
    pass(a, n.strength, n.axes, n.frequency, n.scroll, n.octaves, n.octaveMultiplier, n.octaveScale, n.damping, n.position, n.rotation, n.size, n.remap);
}
void fields(auto& a, FxPlane& p) { pass(a, p.point, p.normal); }
void fields(auto& a, StaticSdfVolume& v) { pass(a, v.origin, v.spacing, v.dimension, v.samples); }
void fields(auto& a, FxCollision& c) {
    pass(a, c.enabled, c.height, c.bounce, c.dampen, c.lifeLoss, c.minKillSpeed, c.maxKillSpeed, c.ground, c.planes, c.radius, c.scene, c.staticSphereRadius,
         c.staticSphereCenter);
    if constexpr (requires { a.distances; }) {
        StaticSdfVolume none;
        std::string nowhere;
        const bool filed = !a.whole && c.staticSdf.dimension > kStaticSdfInlineMaxDimension;
        if (a.distances && filed && !nemi_fdg_volume_path(detail::given(c.staticSdfAsset), detail::given(".sdfbin"))) throw std::runtime_error("High-resolution SDF requires external asset export");
        pass(a, a.distances && !filed ? c.staticSdf : none, a.distances && filed ? c.staticSdfAsset : nowhere);
    } else pass(a, c.staticSdf, c.staticSdfAsset);
}
void fields(auto& a, FxSubEmitter& s) {
    pass(a, s.on, s.effect, s.chance, s.inheritColor, s.inheritSize, s.inheritRotation, s.inheritLifetime, s.inheritDuration);
}
void fields(auto& a, FxTrail& t) {
    pass(a, t.enabled, t.time, t.lifeFraction, t.width, t.color, t.lifeColor, t.texture, t.blend, t.blendSpace, t.inheritColor, t.sizeAffectsWidth,
         t.sizeAffectsLifetime, t.ribbon, t.ribbons, t.ratio, t.minDistance, t.textureMode, t.dieWithParticles, t.minQuality);
}
void fields(auto& a, FxLight& l) {
    pass(a, l.enabled, l.color, l.radius, l.intensity, l.ratio, l.max, l.useParticleColor, l.sizeAffectsRadius, l.alphaAffectsIntensity, l.radiusOverLife,
         l.intensityOverLife);
}
void fields(auto& a, FxBySpeed& b) { pass(a, b.enabled, b.speed, b.keys); }
void fields(auto& a, FxVelocityOverLife& v) {
    pass(a, v.enabled, v.x, v.y, v.z, v.world, v.orbitalX, v.orbitalY, v.orbitalZ, v.orbitalOffset, v.radial, v.speedModifier);
}
void fields(auto& a, FxForce& f) { pass(a, f.enabled, f.x, f.y, f.z, f.world, f.randomize); }
void fields(auto& a, FxLimitAxes& l) { pass(a, l.enabled, l.x, l.y, l.z, l.world); }
void fields(auto& a, FxInherit& i) { pass(a, i.enabled, i.current, i.amount); }
void fields(auto& a, FxSphere& s) { pass(a, s.center, s.radius); }
void fields(auto& a, FxTriggerDef& t) { pass(a, t.enabled, t.volumes, t.inside, t.outside, t.enter, t.exit, t.radius); }
void fields(auto& a, EmitterDef& e) {
    a.link();
    pass(a, e.texture, e.frameCols, e.frameRows, e.fps, e.blend, e.blendSpace, e.align, e.burst, e.rate, e.perMeter, e.delay, e.duration, e.loop, e.life,
         e.speed, e.size, e.rotation, e.spin, e.direction, e.spread, e.shape, e.radius, e.gravity, e.drag, e.stretch, e.sizeOverLife, e.color, e.minQuality);
    pass(a, e.aspect, e.offset, e.bursts, e.startColor, e.startColorPair, e.startColorMin, e.startColorOverTime, e.localSpace, e.maxParticles, e.velocity,
         e.speedLimit, e.colorSpeed, e.sizeSpeed, e.colorBySpeed, e.sizeBySpeed, e.noise, e.cycles, e.startFrame, e.arc, e.thickness, e.radial, e.hidden,
         e.box, e.collision, e.subEmitters, e.trail, e.light);
    pass(a, e.prewarm, e.donutRadius, e.length, e.emitFrom, e.mesh, e.shapeRotation, e.randomDirection, e.sphericalDirection, e.randomPosition,
         e.alignToDirection, e.flipRotation, e.arcMode, e.arcSpeed, e.arcSpread, e.size3D, e.sizeY, e.sizeZ, e.rotation3D, e.rotationX, e.rotationY,
         e.gravityScale, e.colorMin, e.sizeOverLifeMin, e.sizeOverLifeY, e.sizeOverLifeZ, e.spin3D, e.spinX, e.spinY, e.spinBySpeed, e.velocityOverLife,
         e.force, e.speedLimitAxes, e.limitDampen, e.dragBySize, e.dragBySpeed, e.inheritVelocity, e.lifeBySpeed, e.externalForces, e.row,
         e.frameOverTime, e.framesBySpeed, e.flip, e.sprites, e.pivot, e.cameraStretch, e.sort, e.sortOrder, e.minScreenSize, e.maxScreenSize, e.meshes,
         e.ringBuffer, e.trigger);
}
void fields(auto& a, FxForceField& f) {
    pass(a, f.position, f.cylinder, f.radius, f.startRadius, f.length, f.direction, f.gravity, f.gravityFocus, f.rotation, f.rotationAttraction, f.drag);
}
void fields(auto& a, ModelMaterialTrack& t) { pass(a, t.material, t.color, t.uvSpeed, t.textures, t.blend); }
void fields(auto& a, AnimatedModelEffect& m) { pass(a, m.source, m.clip, m.duration, m.loop, m.castShadow, m.materials); }
void fields(auto& a, EffectDef& e) { pass(a, e.emitters, e.forceFields, e.model); }

template <class A, class T> void one(A& a, T& v) {
    if constexpr (kFlat<T> || std::is_same_v<T, bool>) a.block(&v, sizeof(T));
    else if constexpr (std::is_enum_v<T>) a.enumeration(v);
    else if constexpr (std::is_same_v<T, std::string>) {
        a.count(v);
        a.block(v.data(), v.size());
    } else if constexpr (requires { typename T::value_type; }) {
        a.count(v);
        if constexpr (kFlat<typename T::value_type>) a.block(v.data(), v.size() * sizeof(typename T::value_type));
        else for (auto& item : v) one(a, item);
    } else fields(a, v);
}
template <class A, class... T> void pass(A& a, T&... values) { (one(a, values), ...); }

} // namespace

bool readEffect(const std::string& json, const std::string& where, fx::EffectDef& out, std::vector<std::string>& errors, std::vector<EffectLink>& links) {
    const detail::SmallMemory memory;
#if NEMI_NUMERIC_FLOAT
    constexpr bool exact = true;
#else
    constexpr bool exact = false;
#endif
    const auto bytes = nemi_fdg_effect_read(detail::given(json), detail::given(where), exact);
    if (!bytes.len) return false;
    Reading r{bytes.ptr, bytes.ptr + bytes.len, {}};
    std::vector<std::string> faults;
    pass(r, faults, out);
    errors.insert(errors.end(), faults.begin(), faults.end());
    links = std::move(r.links);
    return true;
}

std::vector<unsigned char> effectBytes(const fx::EffectDef& effect, bool distances) {
    Writing w{{}, distances, true};
    one(w, const_cast<fx::EffectDef&>(effect));
    return std::move(w.bytes);
}

std::string writeEffect(const fx::EffectDef& effect, bool distances) {
    Writing w{{}, distances};
    w.bytes.reserve(2048 * effect.emitters.size());
    one(w, const_cast<fx::EffectDef&>(effect));
    const detail::SmallMemory memory;
    return detail::text(nemi_fdg_effect_write({w.bytes.data(), int64_t(w.bytes.size())}));
}

} // namespace nemi::fledge
