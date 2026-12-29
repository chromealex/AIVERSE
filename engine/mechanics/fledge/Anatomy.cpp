// Bodies in layers: the C++ side of anatomy.fdg, anatomy_hits.fdg and anatomy_file.fdg.
#include "engine/mechanics/fledge/Anatomy.h"
#include "engine/data/Json.h"
#include "engine/fledge/Call.h"
#include <bit>
#include <algorithm>
#include <memory>

namespace nemi::lib::mechanics {
namespace {

using namespace fledge::detail;

constexpr int32_t kLayerNumbers = 27; // LAYER
constexpr size_t kShapeNumbers = 12;  // combat.SHAPE
static_assert(sizeof(AnatomyLayerDef) == kLayerNumbers * sizeof(int32_t) && offsetof(AnatomyLayerDef, damageMultMilli) == 20);
static_assert(sizeof(AnatomyAbility) == sizeof(AnatomyCapabilityContribution) && offsetof(AnatomyAbility, gone) == offsetof(AnatomyCapabilityContribution, severedMilli));
static_assert(sizeof(AnatomyPiece) == sizeof(AnatomyActiveFragment) && offsetof(AnatomyPiece, tick) == offsetof(AnatomyActiveFragment, spawnTick) &&
              offsetof(AnatomyPiece, gib) == offsetof(AnatomyActiveFragment, isGib));
static_assert(sizeof(AnatomyFix) == sizeof(AnatomyRepairCommand) && offsetof(AnatomyFix, zone) == offsetof(AnatomyRepairCommand, zoneId) &&
              offsetof(AnatomyFix, amount) == offsetof(AnatomyRepairCommand, amount));

Fix fix(Real x) { return {q16(x)}; }
::AnatomyVec vec(const Vec3& v) { return {fix(v.x), fix(v.y), fix(v.z)}; }
Real real(Fix x) { return fromQ16(std::bit_cast<int64_t>(x)); }
Vec3 vec(const ::AnatomyVec& v) { return {real(v.x), real(v.y), real(v.z)}; }
int32_t few(uint32_t n) { return int32_t(std::min(n, 1u << 30)); }

::AnatomyWound wound(const AnatomyWoundRecord& w) {
    ::AnatomyWound out;
    out.id = w.woundId;
    out.zone = w.zoneId;
    out.at = vec(w.localPoint);
    out.normal = vec(w.localNormal);
    out.out = vec(w.exitLocalPoint);
    out.tick = w.spawnTick;
    out.radius = w.radiusMilli;
    out.depth = w.depthMilli;
    out.weight = w.severityMilli;
    out.kind = uint8_t(w.kind);
    out.harm = uint8_t(w.damageType);
    out.layer = uint8_t(w.exposedKind);
    out.leaves = w.hasExit;
    return out;
}

// One more of everything than is allowed, so that too many are seen as such.
constexpr size_t kZones = kAnatomyMaxZones + 1, kLayers = kAnatomyMaxLayersPerZone, kParts = kAnatomyMaxCapabilitySlots;

// A profile and a body as anatomy.fdg has them.
struct Room {
    AnatomyLaws laws;
    AnatomyZone zones[kZones];
    int32_t layers[kZones * kLayers * kLayerNumbers];
    AnatomyAbility parts[kZones * kParts];
    int32_t disarm[kParts];
    Fix shapes[kZones * kShapeNumbers];
    int64_t head[9];
    AnatomyZoneNow now[kZones];
    int32_t left[kZones * kLayers];
    ::AnatomyWound wounds[kAnatomyMaxPersistentWounds + 1];
    std::vector<AnatomyBasis> bases;

    size_t zoneCount, layerCount, partCount, disarmCount, nowCount, leftCount, woundCount;
    int32_t bodyZones; // of the body, which may have more than there is room for
    fl_arr_AnatomyPiece pieces;

    void clear() {
        zoneCount = layerCount = partCount = disarmCount = nowCount = leftCount = woundCount = 0;
        bodyZones = 0;
        pieces = {};
        std::fill(std::begin(head), std::end(head), 0);
    }

    void add(const AnatomyLayerDef& layer) { std::memcpy(layers + kLayerNumbers * layerCount++, &layer, sizeof layer); }

    void add(int64_t key, const AnatomyZoneDef& from) {
        const CombatShape& shape = from.localShape;
        if (from.hasLocalShape) {
            Fix* to = shapes + zoneCount * kShapeNumbers;
            for (const Vec3* v : {&shape.a, &shape.b, &shape.half}) {
                *++to = fix(v->x);
                *++to = fix(v->y);
                *++to = fix(v->z);
            }
            to[1] = fix(shape.radius);
            to[2] = fix(shape.yaw);
        }
        AnatomyZone& z = zones[zoneCount++];
        z.key = key;
        z.id = from.id;
        z.parent = from.parentId;
        z.cut_wound = from.cutWoundType;
        z.fracture_wound = from.fractureWoundType;
        z.sever_wound = from.severWoundType;
        z.axis = vec(from.localBoneAxis);
        z.stump = from.stumpCapId;
        z.mass = from.massMilli;
        z.body_scale = from.bodyDamageScaleMilli;
        z.fracture_at = from.fractureBoneRatioMilli;
        z.sever_at = from.severIntegrityThresholdMilli;
        z.gib_times = from.gibOverkillMultiplierMilli;
        z.cut_cos = from.cutAngleCosMaxMilli;
        z.sever_bonus = from.severAngleBonusMilli;
        z.shape = from.hasLocalShape ? int32_t(shape.kind) : -1;
        z.role = int32_t(from.supportRole);
        z.style = int32_t(from.fractureStyle);
        z.cap_tag = from.capSurfaceTag;
        z.vital = from.vital;
        z.severable = from.severable;
        z.gibable = from.gibable;
        z.regrows = from.regrowable;
        z.first = int32_t(layerCount);
        z.layers = few(uint32_t(from.layers.size()));
        for (size_t i = 0; i < std::min(from.layers.size(), kLayers); ++i) add(from.layers[i]);
        z.first_part = int32_t(partCount);
        z.parts = few(uint32_t(from.capabilities.size()));
        const size_t many = std::min(from.capabilities.size(), kParts);
        if (many) std::memcpy(static_cast<void*>(parts + partCount), from.capabilities.data(), many * sizeof(AnatomyAbility));
        partCount += many;
    }

    void put(const AnatomyProfileDef& p) {
        clear();
        const AnatomyCapabilityRules& r = p.rules;
        const AnatomyDamageConfig& c = p.damageConfig;
        laws.id = p.id;
        laws.version = p.version;
        laws.zones = few(uint32_t(p.zones.size()));
        laws.disarm = few(uint32_t(r.disarmSlotIds.size()));
        laws.fragments = few(p.maxActiveFragments);
        laws.gibs = few(p.maxGibsPerSever);
        laws.wounds = few(p.maxPersistentWounds);
        laws.crawl_slot = r.crawlSlotId;
        laws.crawl_at = r.crawlThresholdMilli;
        laws.fall_slot = r.knockdownSlotId;
        laws.fall_drop = r.knockdownDropMilli;
        laws.disarm_at = r.disarmThresholdMilli;
        laws.stagger_at = r.staggerTraumaThresholdMilli;
        laws.sever_scale = c.severThresholdScaleMilli;
        laws.gib_scale = c.gibThresholdScaleMilli;
        laws.wound_scale = c.woundRadiusScaleMilli;
        laws.chunks = few(c.maxGibChunksPerZone);
        laws.severs = c.allowDismemberment;
        laws.gibs_allowed = c.allowGibbing;
        laws.exits = c.allowExitWounds;
        laws.cavities = c.allowCavityWounds;
        disarmCount = std::min(r.disarmSlotIds.size(), kParts);
        std::copy_n(r.disarmSlotIds.begin(), disarmCount, disarm);
        for (const auto& [key, zone] : p.zones) {
            if (zoneCount == kZones) break;
            add(key, zone);
        }
        leftCount = layerCount;
    }

    void put(const AnatomyBodyState& s) {
        const int64_t values[] = {s.profileId, s.profileVersion, s.lastTick, s.initialized, s.dead, int64_t(s.nextFragmentId),
                                  int64_t(s.rngState), int64_t(s.rngInc), int64_t(s.nextWoundId)};
        std::copy(std::begin(values), std::end(values), head);
        bodyZones = few(uint32_t(s.zones.size()));
        const bool alone = zoneCount == 0;
        for (const auto& [key, zone] : s.zones) {
            if (nowCount == kZones || (!alone && nowCount == zoneCount)) break;
            const size_t many = zone.layerIntegrity.size();
            // The strengths stand where the layers of the profile do; one after the other when there is none.
            const size_t first = alone ? leftCount : size_t(zones[nowCount].first);
            const size_t room = alone ? kLayers : std::min(size_t(zones[nowCount].layers), kLayers);
            std::copy_n(zone.layerIntegrity.begin(), std::min(many, room), left + first);
            if (alone) leftCount += std::min(many, room);
            now[nowCount++] = {key, zone.accumulatedTraumaMilli, few(uint32_t(many)), zone.exposedLayerIndex, zone.detached, zone.gibbed, zone.fractured};
        }
        pieces = {reinterpret_cast<AnatomyPiece*>(const_cast<AnatomyActiveFragment*>(s.activeFragments.data())),
                  int64_t(std::min(s.activeFragments.size(), kAnatomyMaxActiveFragments + 1))};
        for (const AnatomyWoundRecord& w : s.wounds) {
            if (woundCount > kAnatomyMaxPersistentWounds) break;
            wounds[woundCount++] = wound(w);
        }
    }

    fl_arr_AnatomyBasis put(const AnatomyBoxBases* from) {
        bases.clear();
        if (from)
            for (const auto& [zone, b] : *from)
                if (b.enabled) bases.push_back({zone, vec(b.right), vec(b.up), vec(b.forward), true});
        return {bases.data(), int64_t(bases.size())};
    }

    // Calls a function of anatomy.fdg with this and `more`.
    template <class Call, class... More> auto call(Call to, More... more) {
        return to(laws, {zones, int64_t(zoneCount)}, {layers, int64_t(layerCount * kLayerNumbers)}, {parts, int64_t(partCount)}, {disarm, int64_t(disarmCount)},
                  {shapes, int64_t(zoneCount * kShapeNumbers)}, {head, 9}, bodyZones, {now, int64_t(nowCount)}, {left, int64_t(leftCount)}, pieces,
                  {wounds, int64_t(woundCount)}, more...);
    }
};

Room& room() {
    static thread_local const std::unique_ptr<Room> mine = std::make_unique<Room>();
    return *mine;
}

enum What { ProfileOnly, WithBody, OneZone, OneLayer, BodyAlone };

bool sound(Room& r, What what, std::string* error) {
    const fl_str fault = r.call(nemi_fdg_anatomy_fault, int32_t(what));
    if (fault.len && error) *error = text(fault);
    return fault.len == 0;
}

// ---- What a step told, number after number.
struct Reader {
    const int64_t* at;

    template <class T> void get(T& x) {
        if constexpr (std::is_same_v<T, bool>) x = *at++ != 0;
        else x = T(*at++);
    }
    void get(Vec3& v) {
        v = {fromQ16(at[0]), fromQ16(at[1]), fromQ16(at[2])};
        at += 3;
    }
    template <class... T> void operator()(T&... x) { (get(x), ...); }
    template <class T> void list(std::vector<T>& to) {
        const int64_t many = *at++;
        to.assign(at, at + many);
        at += many;
    }
    // Lists of things: `one` reads each.
    template <class T, class One> void each(std::vector<T>& to, One&& one) {
        to.resize(size_t(*at++));
        for (T& x : to) one(x);
    }
    void wounds(std::vector<AnatomyWoundRecord>& to) {
        each(to, [&](AnatomyWoundRecord& w) {
            (*this)(w.woundId, w.zoneId, w.spawnTick, w.kind, w.damageType, w.exposedKind, w.hasExit, w.radiusMilli, w.depthMilli, w.severityMilli,
                    w.localPoint, w.localNormal, w.exitLocalPoint);
        });
    }
};

void readReport(Reader& in, AnatomyStepResult& out) {
    AnatomyCapabilityReport& c = out.capabilities;
    AnatomySupportReport& s = c.support;
    in(s.lastImpactZoneId, s.lastImpactLocalPoint, s.lastImpactDirection, s.lastImpactImpulseMilli, s.balanceShiftMilli, out.totalBodyDamage,
       s.totalSupportZones, s.intactSupportZones, s.fracturedSupportZones, s.severedSupportZones, s.limpFactorMilli, s.collapseReason, out.fatal,
       c.crawling, c.knockedDown, c.staggered);
    c.fatal = out.fatal;
    for (int64_t many = *in.at++; many > 0; --many, in.at += 2) c.slotsMilli.emplace_hint(c.slotsMilli.end(), int32_t(in.at[0]), int32_t(in.at[1]));
    in.list(c.disarmedSlots);
    in.list(s.disabledSupportZoneIds);
    in.list(out.hiddenZoneIds);
}

void readEvents(Reader& in, AnatomyStepResult& out, AnatomyBodyState& state) {
    in.list(out.repairedZones);
    in.list(out.rejectedRepairs);
    in.each(out.surfaceCues, [&](AnatomySurfaceDamageCue& c) {
        in(c.zoneId, c.layerIndex, c.exposedKind, c.surfaceCueTag, c.damageType, c.intensityMilli, c.localPoint, c.normal);
    });
    in.each(out.fractures, [&](AnatomyFractureEvent& f) { in(f.zoneId, f.boneLayerIndex); });
    in.each(out.stumpCaps, [&](AnatomyStumpCapEvent& c) {
        in(c.parentZoneId, c.detachedZoneId, c.stumpCapId, c.capSurfaceTag, c.fractureSeed, c.localPoint, c.axis, c.cutNormal);
        c.cutOrigin = c.localPoint;
    });
    const int64_t* included = in.at + 1;
    in.at += 1 + *in.at;
    in.each(out.severedFragments, [&](AnatomySeveredFragmentEvent& f) {
        int64_t many = 0;
        in(f.fragmentId, f.fractureSeed, f.rootZoneId, many, f.totalMassMilli, f.fractureStyle, f.capSurfaceTag, f.isGib, f.localOrigin, f.linearImpulse,
           f.angularImpulse, f.cutNormal);
        f.cutOrigin = f.localOrigin;
        f.includedZones.assign(included, included + many);
        included += many;
    });
    in.each(out.retiredFragments, [&](AnatomyFragmentRetiredEvent& f) { in(f.fragmentId, f.rootZoneId); });
    in.wounds(out.wounds);
    in.list(out.retiredWoundIds);
    if (*in.at < 0) ++in.at;
    else in.each(state.activeFragments, [&](AnatomyActiveFragment& f) { in(f.fragmentId, f.rootZoneId, f.spawnTick, f.isGib); });
    if (*in.at >= 0) in.wounds(state.wounds);
}

std::optional<std::vector<AnatomyHitInput>> hitsOf(const fl_arr_AnatomyHit& all, int32_t ok) {
    if (!ok) return std::nullopt;
    std::vector<AnatomyHitInput> out;
    out.reserve(size_t(all.len));
    for (const AnatomyHit& h : std::span(all.ptr, size_t(all.len)))
        out.push_back({h.zone, AnatomyDamageType(h.harm), h.amount, vec(h.at), vec(h.way), vec(h.cut), h.push, h.trauma, h.caliber});
    return out;
}

} // namespace

bool anatomySound(const AnatomyProfileDef& profile, std::string* error) {
    const SmallMemory memory;
    Room& r = room();
    r.put(profile);
    return sound(r, ProfileOnly, error);
}

bool anatomySound(const AnatomyProfileDef& profile, const AnatomyBodyState& state, std::string* error) {
    const SmallMemory memory;
    Room& r = room();
    r.put(profile);
    r.put(state);
    return sound(r, WithBody, error);
}

bool anatomySound(const AnatomyZoneDef& zone, std::string* error) {
    const SmallMemory memory;
    Room& r = room();
    r.clear();
    r.add(zone.id, zone);
    return sound(r, OneZone, error);
}

bool anatomySound(const AnatomyLayerDef& layer, std::string* error) {
    const SmallMemory memory;
    Room& r = room();
    r.clear();
    r.add(layer);
    return sound(r, OneLayer, error);
}

bool valid(const AnatomyBodyState& state) noexcept {
    const SmallMemory memory;
    Room& r = room();
    r.clear();
    r.put(state);
    return sound(r, BodyAlone, nullptr);
}

std::optional<AnatomyStepResult> stepAnatomy(const AnatomyProfileDef& profile, AnatomyBodyState& state, uint32_t tick,
                                             std::span<const AnatomyHitInput> hits, std::span<const AnatomyRepairCommand> repairs) {
    static thread_local std::vector<AnatomyHit> blows;
    if (hits.size() > 4096 || repairs.size() > 4096) return std::nullopt;
    const SmallMemory memory;
    Room& r = room();
    r.put(profile);
    r.put(state);
    blows.clear();
    for (const AnatomyHitInput& h : hits)
        blows.push_back({h.zoneId, vec(h.localPoint), vec(h.direction), vec(h.cutNormal), h.amount, h.impulseScaleMilli, h.traumaAmountMilli, h.caliberRadiusMilli,
                         uint8_t(h.damageType)});
    const fl_arr_long row = r.call(nemi_fdg_anatomy_step, int64_t(tick), fl_arr_AnatomyHit{blows.data(), int64_t(blows.size())},
                                   fl_arr_AnatomyFix{reinterpret_cast<AnatomyFix*>(const_cast<AnatomyRepairCommand*>(repairs.data())), int64_t(repairs.size())});
    if (row.len == 0) return std::nullopt;

    std::optional<AnatomyStepResult> out(std::in_place);
    Reader in{row.ptr};
    readReport(in, *out);
    state.lastTick = tick;
    state.initialized = true;
    state.dead = r.head[4] != 0;
    if (hits.empty() && repairs.empty()) return out;
    readEvents(in, *out, state);
    state.nextFragmentId = uint64_t(r.head[5]);
    state.rngState = uint64_t(r.head[6]);
    state.rngInc = uint64_t(r.head[7]);
    state.nextWoundId = uint64_t(r.head[8]);
    size_t i = 0;
    for (auto& [key, zone] : state.zones) {
        const AnatomyZoneNow& now = r.now[i];
        std::copy_n(r.left + r.zones[i++].first, zone.layerIntegrity.size(), zone.layerIntegrity.begin());
        zone.detached = now.off;
        zone.gibbed = now.gibbed;
        zone.fractured = now.broken;
        zone.exposedLayerIndex = uint8_t(now.exposed);
        zone.accumulatedTraumaMilli = now.trauma;
    }
    return out;
}

std::optional<std::vector<AnatomyHitInput>> anatomyRayHits(const AnatomyProfileDef& profile, const AnatomyBodyState& state, const CombatPose& pose,
                                                           Vec3 from, Vec3 to, AnatomyDamageType type, int32_t power, uint32_t penetrations,
                                                           int32_t lossMilli, int32_t impulseMilli, const AnatomyBoxBases* bases) {
    const SmallMemory memory;
    Room& r = room();
    r.put(profile);
    r.put(state);
    Fix stand[] = {fix(pose.position.x), fix(pose.position.y), fix(pose.position.z), fix(pose.yaw)};
    Fix way[] = {fix(from.x), fix(from.y), fix(from.z), fix(to.x), fix(to.y), fix(to.z)};
    int32_t ok = 0;
    const auto all = r.call(nemi_fdg_anatomy_shot, fl_arr_Fix{stand, 4}, fl_arr_Fix{way, 6}, AnatomyBullet{power, few(penetrations), lossMilli, impulseMilli, uint8_t(type)},
                            r.put(bases), fl_arr_int{&ok, 1});
    return hitsOf(all, ok);
}

std::optional<std::vector<AnatomyHitInput>> anatomyBlastHits(const AnatomyProfileDef& profile, const AnatomyBodyState& state, const CombatPose& pose,
                                                             Vec3 center, Real radius, AnatomyDamageType type, int32_t power, int32_t impulseMilli,
                                                             const AnatomyBoxBases* bases) {
    const SmallMemory memory;
    Room& r = room();
    r.put(profile);
    r.put(state);
    Fix stand[] = {fix(pose.position.x), fix(pose.position.y), fix(pose.position.z), fix(pose.yaw)};
    Fix ball[] = {fix(center.x), fix(center.y), fix(center.z), fix(radius)};
    int32_t ok = 0;
    const auto all = r.call(nemi_fdg_anatomy_blast, fl_arr_Fix{stand, 4}, fl_arr_Fix{ball, 4}, int32_t(type), power, impulseMilli,
                            r.put(bases), fl_arr_int{&ok, 1});
    return hitsOf(all, ok);
}

bool anatomyBounds(const AnatomyProfileDef& profile, const AnatomyBodyState& state, const CombatPose& pose, const AnatomyBoxBases* bases,
                   std::span<int64_t, 6> corners) noexcept {
    const SmallMemory memory;
    Room& r = room();
    r.put(profile);
    r.put(state);
    Fix stand[] = {fix(pose.position.x), fix(pose.position.y), fix(pose.position.z), fix(pose.yaw)};
    return r.call(nemi_fdg_anatomy_bounds, fl_arr_Fix{stand, 4}, r.put(bases), fl_arr_long{corners.data(), 6});
}

int32_t anatomyCutAlignment(Vec3 direction, Vec3 boneAxis) noexcept {
    ::AnatomyVec a = vec(direction), b = vec(boneAxis);
    return nemi_fdg_anatomy_along({&a.x, 3}, {&b.x, 3});
}

AnatomyLayerDef anatomyUsualLayer(AnatomyUsualLayer sort, int32_t id, int32_t integrity, int32_t cueTag) noexcept {
    int32_t numbers[kLayerNumbers];
    nemi_fdg_anatomy_layer(int32_t(sort), id, integrity, cueTag, {numbers, kLayerNumbers});
    AnatomyLayerDef out;
    std::memcpy(static_cast<void*>(&out), numbers, sizeof out);
    return out;
}

std::vector<AnatomyWoundRequest> anatomyWoundRequests(const AnatomyProfileDef& profile, const AnatomyStepResult& result) {
    std::vector<int64_t> zones, severed, broken, cues;
    for (const auto& [key, z] : profile.zones) zones.insert(zones.end(), {key, z.severWoundType, z.fractureWoundType, z.cutWoundType});
    for (const auto& f : result.severedFragments) severed.push_back(f.rootZoneId);
    for (const auto& f : result.fractures) broken.push_back(f.zoneId);
    for (const auto& c : result.surfaceCues) cues.insert(cues.end(), {c.zoneId, int64_t(c.exposedKind), c.intensityMilli});
    const auto row = [](std::vector<int64_t>& v) { return fl_arr_long{v.data(), int64_t(v.size())}; };
    const SmallMemory memory;
    const fl_arr_long all = nemi_fdg_anatomy_wounds(row(zones), row(severed), row(broken), row(cues));
    std::vector<AnatomyWoundRequest> out;
    for (int64_t i = 0; i < all.len; i += 3) out.push_back({all.ptr[i], all.ptr[i + 1], all.ptr[i + 2]});
    return out;
}

// ---- Profiles from files: the order of anatomy_file.fdg.

AnatomyProfileDef parseAnatomyProfile(const Json& root, const std::string& path) {
    JsonRows all;
    all.add(root);
    const ThreadMemory memory;
    fl_arr_long row{};
    if (nemi_fdg_anatomy_read({reinterpret_cast<uint8_t*>(all.texts.data()), int64_t(all.texts.size())}, items(std::span<const JsonRows::Spot>(all.rows)),
                              given(path), &row) != 0)
        throw JsonError(nemi_fdg_error());

    AnatomyProfileDef p;
    AnatomyDamageConfig& c = p.damageConfig;
    AnatomyCapabilityRules& r = p.rules;
    Reader in{row.ptr};
    in(p.id, p.version, p.maxActiveFragments, p.maxGibsPerSever, p.maxPersistentWounds);
    in(c.allowDismemberment, c.allowGibbing, c.allowExitWounds, c.allowCavityWounds, c.severThresholdScaleMilli, c.gibThresholdScaleMilli, c.woundRadiusScaleMilli,
       c.maxGibChunksPerZone);
    in(r.crawlSlotId, r.crawlThresholdMilli, r.knockdownSlotId, r.knockdownDropMilli, r.disarmThresholdMilli, r.staggerTraumaThresholdMilli);
    in.list(r.disarmSlotIds);
    for (int64_t many = *in.at++; many > 0; --many) {
        AnatomyZoneDef z;
        in(z.id, z.parentId);
        z.name.resize(size_t(*in.at++));
        for (char& letter : z.name) in(letter);
        in(z.visualBoneId, z.stumpCapId, z.massMilli, z.vital, z.severable, z.gibable, z.regrowable, z.bodyDamageScaleMilli, z.fractureBoneRatioMilli,
           z.severIntegrityThresholdMilli, z.gibOverkillMultiplierMilli, z.localBoneAxis, z.cutAngleCosMaxMilli, z.severAngleBonusMilli, z.hasLocalShape);
        if (z.hasLocalShape) {
            CombatShape& s = z.localShape;
            in(s.kind, s.a, s.b, s.half);
            s.radius = fromQ16(*in.at++);
            s.yaw = fromQ16(*in.at++);
        }
        in.each(z.layers, [&](AnatomyLayerDef& l) {
            in(l.id, l.kind, l.maxIntegrity, l.surfaceCueTag, l.repairable);
            for (int32_t& x : l.damageMultMilli) in(x);
            for (int32_t& x : l.passThroughMilli) in(x);
        });
        in.each(z.capabilities, [&](AnatomyCapabilityContribution& x) { in(x.slotId, x.intactMilli, x.fracturedMilli, x.severedMilli); });
        in(z.cutWoundType, z.fractureWoundType, z.severWoundType, z.supportRole, z.fractureStyle, z.capSurfaceTag);
        p.zones.emplace(z.id, std::move(z));
    }
    std::string fault;
    if (!anatomySound(p, &fault)) throw JsonError(path + ": " + fault);
    return p;
}

} // namespace nemi::lib::mechanics
