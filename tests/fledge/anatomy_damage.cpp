// Bodies in layers: random profiles take blows, shots, blasts and repairs, and a file is spoiled at random. The digests are those of the C++ before the move.
#include "nemilib/mechanics/anatomy/Anatomy.h"

#include <cstdio>

using namespace nemi;
using namespace nemi::lib::mechanics;

namespace {

struct Digest {
    uint64_t h = 1469598103934665603ull;
    void put(int64_t x) {
        h = (h ^ uint64_t(x)) * 1099511628211ull;
        h ^= h >> 29;
    }
    void put(const Vec3& v) { (*this)(q16(v.x), q16(v.y), q16(v.z)); }
    void put(const std::string& s) {
        for (const char c : s) put(int64_t(c));
    }
    template <class T> void put(const T& x) { put(int64_t(x)); }
    template <class T> void put(const std::vector<T>& all) {
        put(all.size());
        for (const T& x : all) put(x);
    }
    template <class... T> void operator()(const T&... x) { (put(x), ...); }

    void put(const AnatomyWoundRecord& w) {
        (*this)(w.woundId, w.zoneId, w.spawnTick, w.kind, w.damageType, w.exposedKind, w.localPoint, w.localNormal, w.exitLocalPoint, w.hasExit,
                w.radiusMilli, w.depthMilli, w.severityMilli);
    }
    void put(const AnatomyActiveFragment& f) { (*this)(f.fragmentId, f.rootZoneId, f.spawnTick, f.isGib); }
    void put(const AnatomyHitInput& h) {
        (*this)(h.zoneId, h.damageType, h.amount, h.localPoint, h.direction, h.cutNormal, h.impulseScaleMilli, h.traumaAmountMilli, h.caliberRadiusMilli);
    }
    void put(const AnatomySurfaceDamageCue& c) {
        (*this)(c.zoneId, c.layerIndex, c.exposedKind, c.surfaceCueTag, c.damageType, c.localPoint, c.normal, c.intensityMilli);
    }
    void put(const AnatomyFractureEvent& f) { (*this)(f.zoneId, f.boneLayerIndex); }
    void put(const AnatomyStumpCapEvent& c) {
        (*this)(c.parentZoneId, c.detachedZoneId, c.stumpCapId, c.localPoint, c.axis, c.cutOrigin, c.cutNormal, c.fractureSeed, c.capSurfaceTag);
    }
    void put(const AnatomySeveredFragmentEvent& f) {
        (*this)(f.fragmentId, f.rootZoneId, f.includedZones, f.totalMassMilli, f.localOrigin, f.linearImpulse, f.angularImpulse, f.isGib, f.cutOrigin,
                f.cutNormal, f.fractureSeed, f.fractureStyle, f.capSurfaceTag);
    }
    void put(const AnatomyFragmentRetiredEvent& f) { (*this)(f.fragmentId, f.rootZoneId); }
    void put(const AnatomyBodyState& s) {
        (*this)(s.profileId, s.profileVersion, s.lastTick, s.initialized, s.dead, s.nextFragmentId, s.rngState, s.rngInc, s.nextWoundId);
        for (const auto& [id, z] : s.zones) (*this)(id, z.detached, z.gibbed, z.fractured, z.exposedLayerIndex, z.accumulatedTraumaMilli, z.layerIntegrity);
        (*this)(s.activeFragments, s.wounds);
    }
    void put(const AnatomyStepResult& r) {
        const auto& c = r.capabilities;
        const auto& s = c.support;
        (*this)(r.totalBodyDamage, r.fatal, c.crawling, c.knockedDown, c.staggered, c.disarmedSlots, r.hiddenZoneIds, r.surfaceCues, r.fractures, r.stumpCaps,
                r.severedFragments, r.retiredFragments, r.repairedZones, r.rejectedRepairs, r.wounds, r.retiredWoundIds);
        for (const auto& [slot, left] : c.slotsMilli) (*this)(slot, left);
        (*this)(s.totalSupportZones, s.intactSupportZones, s.fracturedSupportZones, s.severedSupportZones, s.balanceShiftMilli, s.limpFactorMilli,
                s.collapseReason, s.lastImpactZoneId, s.lastImpactLocalPoint, s.lastImpactDirection, s.lastImpactImpulseMilli, s.disabledSupportZoneIds);
    }
    void put(const AnatomyProfileDef& p) {
        (*this)(p.id, p.version, p.maxActiveFragments, p.maxGibsPerSever, p.maxPersistentWounds, p.rules.disarmSlotIds, p.damageConfig.gibThresholdScaleMilli);
        for (const auto& [id, z] : p.zones) {
            (*this)(id, z.parentId, z.name, z.massMilli, z.vital, z.localBoneAxis, z.hasLocalShape, z.localShape.a, z.localShape.b, z.localShape.half,
                    q16(z.localShape.radius), q16(z.localShape.yaw), z.supportRole, z.fractureStyle, z.capSurfaceTag);
            for (const auto& l : z.layers) {
                (*this)(l.id, l.kind, l.maxIntegrity, l.repairable);
                for (const int32_t x : l.damageMultMilli) put(x);
                for (const int32_t x : l.passThroughMilli) put(x);
            }
            for (const auto& c : z.capabilities) (*this)(c.slotId, c.intactMilli, c.fracturedMilli, c.severedMilli);
        }
    }
};

struct Dice {
    uint64_t x;
    int below(int n) {
        x = x * 6364136223846793005ull + 1442695040888963407ull;
        return int(uint32_t(x >> 33) % uint32_t(n));
    }
    Real metres(int millimetres) { return Real::fromRatio(below(2 * millimetres + 1) - millimetres, 1000); }
    Vec3 vec(int millimetres) {
        const Real a = metres(millimetres), b = metres(millimetres), c = metres(millimetres);
        return {a, b, c};
    }
};

AnatomyLayerDef layer(Dice& r, int32_t id) {
    const int32_t strength = 20 + r.below(1500);
    switch (r.below(7)) {
    case 0: return AnatomyLayerFactory::makeArmor(id, strength);
    case 1: return AnatomyLayerFactory::makeSkin(id, strength);
    case 2: return AnatomyLayerFactory::makeFlesh(id, strength);
    case 3: return AnatomyLayerFactory::makeBone(id, strength);
    case 4: return AnatomyLayerFactory::makeMechanical(id, strength);
    case 5: return AnatomyLayerFactory::makeSingleZone(id, strength);
    default: break;
    }
    AnatomyLayerDef l;
    l.id = id;
    l.kind = AnatomyLayerKind(r.below(7));
    l.maxIntegrity = strength;
    l.repairable = r.below(2) != 0;
    for (int32_t& x : l.damageMultMilli) x = r.below(3000);
    for (int32_t& x : l.passThroughMilli) x = r.below(1001);
    return l;
}

AnatomyProfileDef profile(Dice& r) {
    AnatomyProfileDef p;
    p.id = 1 + r.below(9);
    p.maxActiveFragments = uint32_t(1 + r.below(20));
    p.maxGibsPerSever = uint32_t(1 + r.below(8));
    p.maxPersistentWounds = uint32_t(r.below(12));
    p.damageConfig.severThresholdScaleMilli = r.below(2000);
    p.damageConfig.gibThresholdScaleMilli = r.below(2000);
    p.rules = {r.below(4), r.below(1001), r.below(4), r.below(1001), {1, 3}, r.below(1001), r.below(2000)};
    const int zones = 1 + r.below(12);
    std::vector<int64_t> ids;
    for (int i = 0; i < zones; ++i) {
        AnatomyZoneDef z;
        z.id = i ? ids.back() + 1 + r.below(3) : 1;
        z.parentId = i && r.below(12) ? ids[size_t(r.below(i))] : 0;
        ids.push_back(z.id);
        z.massMilli = 1 + r.below(30000);
        z.vital = r.below(5) == 0;
        z.severable = r.below(5) != 0;
        z.gibable = r.below(3) != 0;
        z.regrowable = r.below(3) == 0;
        z.bodyDamageScaleMilli = r.below(2500);
        z.fractureBoneRatioMilli = r.below(1001);
        z.gibOverkillMultiplierMilli = r.below(4000);
        z.localBoneAxis = r.vec(1500);
        z.hasLocalShape = r.below(8) != 0;
        CombatShape& s = z.localShape;
        s.kind = ShapeKind(r.below(3));
        s.a = r.vec(1500);
        if (s.kind == ShapeKind::Box) {
            const Vec3 half = r.vec(400);
            s.half = {fxAbs(half.x) + 1_fx, fxAbs(half.y) + 1_fx, fxAbs(half.z) + 1_fx};
            s.yaw = r.metres(1000);
        } else {
            if (s.kind == ShapeKind::Capsule) s.b = r.vec(1500);
            s.radius = Real::fromRatio(20 + r.below(400), 1000);
        }
        for (int k = 1 + r.below(5); k > 0; --k) z.layers.push_back(layer(r, k));
        for (int slot = 1; slot < 4; ++slot) {
            const int whole = r.below(1001), broken = r.below(1001), gone = r.below(300);
            if (r.below(2)) z.capabilities.push_back({slot, whole, broken, gone});
        }
        z.cutWoundType = r.below(3);
        z.fractureWoundType = r.below(3);
        z.severWoundType = r.below(3);
        z.supportRole = AnatomySupportRole(r.below(6));
        z.fractureStyle = AnatomyFractureStyle(r.below(4));
        z.capSurfaceTag = r.below(50);
        p.zones.emplace(z.id, z);
    }
    return p;
}

int64_t zoneOf(const AnatomyProfileDef& p, Dice& r) { return std::next(p.zones.begin(), r.below(int(p.zones.size())))->first; }

AnatomyHitInput blow(const AnatomyProfileDef& p, Dice& r) {
    AnatomyHitInput h;
    h.zoneId = zoneOf(p, r);
    h.damageType = AnatomyDamageType(r.below(11));
    h.amount = 1 + r.below(r.below(3) ? 400 : 6000);
    h.localPoint = r.vec(1500);
    h.direction = r.vec(1000);
    h.cutNormal = r.vec(1000);
    h.impulseScaleMilli = r.below(3000);
    h.traumaAmountMilli = r.below(2) ? 0 : r.below(3000);
    h.caliberRadiusMilli = r.below(60);
    return h;
}

uint64_t bodies() {
    Dice r{2026};
    Digest d;
    for (int run = 0; run < 400; ++run) {
        const AnatomyProfileDef p = profile(r);
        std::string fault;
        const bool sound = AnatomyProfileValidator::validate(p, &fault);
        d(sound, fault);
        auto body = makeAnatomyBodyState(p, uint64_t(run));
        if (!body) continue;
        for (uint32_t tick = 1; tick < 12; ++tick) {
            std::vector<AnatomyHitInput> hits;
            std::vector<AnatomyRepairCommand> repairs;
            for (int n = r.below(4); n > 0; --n) hits.push_back(blow(p, r));
            for (int n = r.below(3); n > 0; --n) {
                AnatomyRepairCommand c;
                c.kind = AnatomyRepairKind(r.below(3));
                c.zoneId = zoneOf(p, r);
                c.layerIndex = r.below(5) - 1;
                c.amount = r.below(1500);
                repairs.push_back(c);
            }
            const auto told = stepAnatomy(p, *body, tick * 2, hits, repairs);
            d(told.has_value(), *body);
            if (told) {
                d(*told);
                for (const NewWound& w : AnatomyWoundsBridge::buildRequests(p, 5, *told)) d(w.body, w.type, w.part, w.severity);
            }

            CombatPose pose;
            pose.position = r.vec(3000);
            pose.yaw = r.metres(1000);
            std::map<int64_t, AnatomyOrientedBoxBasis> bases;
            AnatomyOrientedBoxBasis& b = bases[zoneOf(p, r)];
            b.right = r.vec(1000);
            b.up = r.vec(1000);
            b.forward = r.vec(1000);
            b.enabled = true;
            const Vec3 from = r.vec(6000), to = pose.position + r.vec(1000);
            const int power = 1 + r.below(3000), loss = r.below(1001);
            const auto shot = AnatomyHitResolver::resolveRayHits(p, *body, pose, from, to, AnatomyDamageType::Pierce, power, 3, loss, 900, &bases);
            const auto blast = AnatomyHitResolver::resolveBlastHits(p, *body, pose, from, 5_fx, AnatomyDamageType::Explosive, power, 1500, &bases);
            d(shot.has_value(), blast.has_value());
            if (shot) d(*shot);
            if (blast) d(*blast);
            if (shot && stepAnatomy(p, *body, tick * 2 + 1, *shot)) d(*body);
            AnatomySpatialIndex::Bounds box{};
            if (AnatomySpatialIndex::computeBodyBounds({1, &p, &*body, pose, &bases}, box))
                for (size_t i = 0; i < 3; ++i) d(box.low[i], box.high[i]);
        }
        AnatomyBodyState back;
        const bool loaded = loadAnatomy(p, saveAnatomy(p, *body), back);
        d(loaded, valid(back), back);
        back.nextWoundId = 0;
        const bool fits = AnatomyProfileValidator::validateState(p, back, &fault);
        d(fits, valid(back), fault);
    }
    return d.h;
}

const char* const kFile = R"({"id":3,"version":2,"maxActiveFragments":5,"maxGibsPerSever":3,"maxPersistentWounds":7,"damageConfig":{"allowGibbing":false,
"severThresholdScaleMilli":900,"maxGibChunksPerZone":2},"rules":{"crawlSlotId":1,"knockdownSlotId":2,"disarmSlotIds":[3,4],"staggerTraumaThresholdMilli":100},
"zones":[{"id":1,"name":"pelvis","shape":{"kind":"box","aMilli":[0,1000,0],"halfMilli":[100,200,300],"yawMilliTurns":125},"layers":[{"id":1,"kind":"bone",
"maxIntegrity":100,"surfaceCueTag":4,"repairable":false,"damageMultMilli":{"slash":1100,"custom3":5},"passThroughMilli":{"blunt":300}}],"capabilities":[
{"slotId":1,"intactMilli":500,"fracturedMilli":200,"severedMilli":0}]},{"id":2,"parentId":1,"name":"leg","massMilli":5000,"vital":false,"regrowable":true,
"localBoneAxisMilli":[0,-1000,3],"shape":{"kind":"capsule","aMilli":[0,0,0],"bMilli":[0,900,1],"radiusMilli":120},"layers":[{"id":1,"kind":"armor",
"maxIntegrity":50},{"id":2,"kind":"flesh","maxIntegrity":70}],"cutWoundType":1,"supportRole":"leg","fractureStyle":"radial_glass","capSurfaceTag":7},{"id":3,
"parentId":2,"shape":{"kind":"sphere","aMilli":[1,2,3],"radiusMilli":50},"layers":[{"id":9,"kind":"shell","maxIntegrity":5}]}]})";

void walk(Json& json, std::vector<Json*>& out) {
    out.push_back(&json);
    if (json.isArray())
        for (Json& item : json.itemsMut()) walk(item, out);
    if (json.isObject())
        for (auto& member : json.membersMut()) walk(member.second, out);
}

uint64_t files() {
    Dice r{7};
    Digest d;
    const Json whole = Json::parse(kFile);
    const char* const numbers[] = {"0", "-1", "1", "65", "1001", "0.5", "1e2", "1000001", "10000001", "450"};
    const char* const words[] = {"", "bone", "leg", "sphere", "zz"};
    for (int run = 0; run < 4000; ++run) {
        Json json = whole;
        if (run) {
            std::vector<Json*> all;
            walk(json, all);
            Json& at = *all[size_t(r.below(int(all.size())))];
            const int how = r.below(8);
            if (at.isObject() && at.size() && how < 6) {
                const std::string key = at.members()[size_t(r.below(int(at.size())))].first;
                if (how < 3) at.erase(key);
                else at.set(how == 3 ? "oops" : key, Json::numberText(numbers[r.below(10)]));
            } else if (how == 6) at = Json::string(words[r.below(5)]);
            else if (how == 7) at = Json::array();
            else at = Json::numberText(numbers[r.below(10)]);
        }
        try {
            d(AnatomyJsonReader::parse(json));
        } catch (const JsonError& e) {
            d(std::string(e.what()));
        }
    }
    return d.h;
}

bool same(const char* what, uint64_t got, uint64_t want) {
    if (got != want) std::printf("%s: %016llx, not %016llx\n", what, (unsigned long long)got, (unsigned long long)want);
    return got == want;
}

} // namespace

int main() {
    const bool bodiesFine = same("bodies", bodies(), 0x592d296ba8b7ad2aull);
    const bool filesFine = same("files", files(), 0x96afea00aa5cda64ull);
    return bodiesFine && filesFine ? 0 : 1;
}
