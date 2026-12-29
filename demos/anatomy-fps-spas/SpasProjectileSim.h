#pragma once
// Thrown M67 frag grenade simulation, radial blast shockwaves across all 5 target archetypes,
// Box3D debris contact audio, severed limb floor settling, and blood/spark particle simulation.

#include "CombatMechActor.h"
#include "DemoSceneState.h"
#include "DestructiblePropActor.h"
#include "SchismPhysicsWorld.h"
#include "SofArenaLevel.h"
#include "SpasArmoryTypes.h"
#include "SpasAudioSystem.h"
#include "SpiderArachnidActor.h"
#include "VividEnemyActor.h"
#include <algorithm>
#include <cmath>
#include <cassert>
#include <cstdint>
#include <memory>
#include <set>
#include <string>
#include <vector>

namespace nemi::demo::anatomy_fps {

namespace proj_tuning {
constexpr float kBloodGravity = 13.5f;
constexpr float kSparkGravity = 9.5f;
constexpr float kBlastPhysicsRadius = 4.8f;
constexpr float kBlastPropRadius = 4.4f;
constexpr std::size_t kMaxSparks = 160u;
} // namespace proj_tuning

struct ThrownGrenade {
    render::float3 pos{};
    render::float3 vel{};
    float fuseSec = 1.15f;
};

struct SparkParticle {
    render::float3 pos{};
    render::float3 vel{};
    float age = 0.0f;
    float maxAge = 0.28f;
};

struct BlastFlash {
    render::float3 pos{};
    float age = 0.0f;
    float maxAge = 0.32f;
};

struct SpasBallisticsWorld {
    gfx::Device& device;
    render::Renderer3D* renderer;
    const SchismMaterialBank& materialBank;
    SchismGpuRetirementManager& retirement;
    const SchismProfileSet& profiles;
    const DemoGoreSettings& goreSettings;
    SchismPhysicsWorld& physWorld;
    const SofArenaLevel& level;
    SpasAudioSystem& audio;
    ProjectedSplatterBuffer& splatters;
    std::vector<std::unique_ptr<VividEnemyActor>>& humanoids;
    std::vector<std::unique_ptr<CombatMechActor>>& mechs;
    std::vector<std::unique_ptr<SpiderArachnidActor>>& spiders;
    std::vector<std::unique_ptr<DestructiblePropActor>>& props;
    std::vector<SeveredLimbPiece>& pieces;
    std::vector<BloodParticle>& particles;
    std::vector<BloodPool>& bloodPools;
    std::vector<SparkParticle>& sparks;
    std::vector<ThrownGrenade>& grenades;
    std::vector<BlastFlash>& blastFlashes;
    Random& rng;
    DemoRuntimeTelemetry& telemetry;
};

struct SpasProjectileSim final {
    static void spawnSparks(std::vector<SparkParticle>& sparks,
                            Random& rng,
                            const render::float3& pos,
                            const render::float3& normal,
                            int count) {
        called::Dice dice(rng);
        const fl_arr_f32 made = nemi_anatomy_sparks(dice, pos.x, pos.y, pos.z, normal.x, normal.y, normal.z, count);
        for (int64_t at = 0; at < made.len; at += called::kNumbers<SparkParticle>) {
            const float* row = made.ptr + at;
            sparks.push_back({called::vec(row), called::vec(row + 3), row[6], row[7]});
        }
        if (sparks.size() > proj_tuning::kMaxSparks) {
            sparks.erase(sparks.begin(), sparks.end() - static_cast<std::ptrdiff_t>(proj_tuning::kMaxSparks));
        }
    }

    static void detonateGrenade(SpasBallisticsWorld& w, const render::float3& center) {
        using namespace lib::mechanics;
        ++w.telemetry.simTick;
        w.audio.play3D("blast_boom", center, 1.0f);
        w.blastFlashes.push_back({center, 0.0f, 0.34f});
        spawnSparks(w.sparks, w.rng, center + render::float3{0, 0.2f, 0}, {0, 1, 0}, 22);
        w.physWorld.applyExplosion(center, proj_tuning::kBlastPhysicsRadius, 1.8f, 18.0f);

        int totalSev = 0;
        int totalGib = 0;
        applyBlastToHumanoids(w, center, totalSev, totalGib);
        applyBlastToActors(w, w.mechs, w.profiles.combatMech, center, 5.5f, 4500, 1800, 2200,
            totalSev, totalGib, [&](CombatMechActor& m, const AnatomyStepResult& r) {
                (void)m.applyAnatomyOutcome(r, w.device, w.materialBank, &w.physWorld, &w.retirement, w.level, w.splatters, w.rng);
            });
        applyBlastToActors(w, w.spiders, w.profiles.spiderArachnid, center, 5.0f, 4200, 1450, 1600,
            totalSev, totalGib, [&](SpiderArachnidActor& s, const AnatomyStepResult& r) {
                (void)s.applyAnatomyOutcome(r, &w.physWorld, w.level, w.splatters, w.rng);
            });

        int totalPropBlast = 0;
        for (auto& prop : w.props) {
            if (prop && !prop->isObliterated()) {
                totalPropBlast += prop->applyBlastImpact(center, proj_tuning::kBlastPropRadius, w.device, w.renderer, w.rng);
            }
        }
        pushFloorPiecesFromBlast(w.pieces, center);

        w.telemetry.totalPropShards += totalPropBlast;
        w.telemetry.totalSevered += totalSev + totalGib;
        w.telemetry.lastHitSummary = called::text(nemi_anatomy_told_blast(totalSev, totalGib, totalPropBlast));
    }

    static void updateGrenades(SpasBallisticsWorld& w, float dt) {
        for (auto it = w.grenades.begin(); it != w.grenades.end();) {
            const int events = nemi_anatomy_grenade(w.level.boxes(), called::row(&*it, 1), dt);
            if (events & 1) w.audio.play3D("ricochet", it->pos, 0.45f, 0.8f);
            if (events & 2) {
                const render::float3 c = it->pos;
                it = w.grenades.erase(it);
                detonateGrenade(w, c);
            } else {
                ++it;
            }
        }
        for (auto& bf : w.blastFlashes) bf.age += dt;
        std::erase_if(w.blastFlashes, [](const BlastFlash& b) { return b.age >= b.maxAge; });
    }

    static void updatePiecesAndParticles(SpasBallisticsWorld& w, float dt) {
        dispatchPhysicsContactAudio(w);
        stepSeveredPieces(w, dt);
        stepPoolsAndParticles(w, dt);
    }

private:
    static void applyBlastToHumanoids(SpasBallisticsWorld& w,
                                      const render::float3& center,
                                      int& totalSev,
                                      int& totalGib) {
        using namespace lib::mechanics;
        for (auto& enemy : w.humanoids) {
            if (!enemy || render::length(enemy->worldPos() - center) > 5.0f) continue;
            const auto hits = enemy->hitboxSync().resolveBlastHits(
                *enemy->anatomyState(), enemy->inverseBodyFrameMatrix(),
                center, policyMilli(4200), AnatomyDamageType::Explosive, 1650, 1800);
            if (!hits || hits->empty()) continue;
            auto blastHits = *hits;
            for (auto& bh : blastHits) bh.caliberRadiusMilli = 48;
            const auto res = stepAnatomy(w.profiles.humanoidEffective, *enemy->anatomyState(), w.telemetry.simTick, blastHits);
            if (!res) continue;
            const auto outcome = enemy->applyAnatomyOutcome(
                w.profiles.humanoidEffective, *res, w.goreSettings, &w.physWorld, w.level,
                w.splatters, w.pieces, w.particles, w.bloodPools, w.rng);
            if (outcome.anyGib) w.audio.play3D("gib_splat", outcome.mainImpactWorld, 1.0f);
            else if (outcome.anyCleanSever) w.audio.play3D("dismember", outcome.mainImpactWorld, 0.95f);
            std::set<int64_t> gibZones;
            for (const auto& f : res->severedFragments) {
                if (f.isGib) { if (gibZones.insert(f.rootZoneId).second) ++totalGib; }
                else ++totalSev;
            }
        }
    }

    template <typename ActorVec, typename ApplyFn>
    static void applyBlastToActors(SpasBallisticsWorld& w,
                                   ActorVec& actors,
                                   const lib::mechanics::AnatomyProfileDef& prof,
                                   const render::float3& center,
                                   float maxRange,
                                   int32_t radiusMilli,
                                   int32_t power,
                                   int32_t impulseMilli,
                                   int& totalSev,
                                   int& totalGib,
                                   ApplyFn&& applyOutcome) {
        using namespace lib::mechanics;
        for (auto& actor : actors) {
            if (!actor || render::length(actor->worldPos() - center) > maxRange) continue;
            const auto hits = actor->hitboxSync().resolveBlastHits(
                *actor->anatomyState(), actor->inverseBodyFrameMatrix(),
                center, policyMilli(radiusMilli), AnatomyDamageType::Explosive, power, impulseMilli);
            if (!hits || hits->empty()) continue;
            const auto res = stepAnatomy(prof, *actor->anatomyState(), w.telemetry.simTick, *hits);
            if (!res) continue;
            applyOutcome(*actor, *res);
            for (const auto& f : res->severedFragments) {
                if (f.isGib) ++totalGib; else ++totalSev;
            }
        }
    }

    static void pushFloorPiecesFromBlast(std::vector<SeveredLimbPiece>& pieces, const render::float3& center) {
        for (auto& piece : pieces) {
            if (nemi_anatomy_blown(numbers(piece), center.x, center.y, center.z)) piece.settled = false;
        }
    }

    static void dispatchPhysicsContactAudio(SpasBallisticsWorld& w) {
        for (const auto& ch : w.physWorld.contactHits()) {
            const float vol = std::clamp(ch.approachSpeed * 0.14f, 0.28f, 0.88f);
            if (ch.material == SchismPhysicsMaterial::Glass) {
                w.audio.play3D("glass_shatter", ch.point, vol * 0.65f, 1.22f);
            } else if (ch.material == SchismPhysicsMaterial::Metal) {
                w.audio.play3D("ricochet", ch.point, vol * 0.75f, 0.85f);
            } else if (ch.material == SchismPhysicsMaterial::Concrete) {
                w.audio.play3D("concrete_fracture", ch.point, vol * 0.60f, 1.05f);
            } else {
                w.audio.play3D("limb_thud", ch.point, vol * 0.70f);
            }
        }
        w.physWorld.clearContactHits();
    }

    static void stepSeveredPieces(SpasBallisticsWorld& w, float dt) {
        for (auto& piece : w.pieces) {
            piece.age += dt;
            if (piece.settled) continue;
            const AnatomyLanding landing = nemi_anatomy_piece(w.level.boxes(), numbers(piece), dt);
            if (landing.events & 1) w.audio.play3D("limb_thud", piece.pos, 0.65f);
            if (!(landing.events & 4)) continue;
            if (!piece.playedImpactSound && landing.fall > 0.6f) {
                piece.playedImpactSound = true;
                w.audio.play3D("limb_thud", piece.pos, std::clamp(landing.fall * 0.22f, 0.35f, 1.0f));
            }
            if (!piece.spawnedPool) {
                piece.spawnedPool = true;
                if (piece.pieceKind != 2) {
                    VividGoreSpawner::spawnBloodPool(
                        w.bloodPools, {piece.pos.x, 0.018f, piece.pos.z},
                        piece.pieceKind == 1 ? 0.24f : 0.36f, w.rng);
                }
            }
            piece.settled = (landing.events & 2) != 0;
        }
    }

    // Place, speed, how it is turned, how it turns, and how high it lies: the row of fledge/loose.fdg.
    static fl_arr_f32 numbers(SeveredLimbPiece& piece) {
        assert(&piece.restRadius - &piece.pos.x == 12);
        return {&piece.pos.x, 13};
    }

    static void stepPoolsAndParticles(SpasBallisticsWorld& w, float dt) {
        if (!w.bloodPools.empty()) nemi_anatomy_grow(called::rows(w.bloodPools), called::kNumbers<BloodPool>, dt);
        if (!w.particles.empty()) nemi_anatomy_drift(called::rows(w.particles), called::kNumbers<BloodParticle>, 7, proj_tuning::kBloodGravity, dt, true);
        std::erase_if(w.particles, [](const BloodParticle& p) { return p.age >= p.maxAge; });

        if (!w.sparks.empty()) nemi_anatomy_drift(called::rows(w.sparks), called::kNumbers<SparkParticle>, 6, proj_tuning::kSparkGravity, dt, false);
        std::erase_if(w.sparks, [](const SparkParticle& s) { return s.age >= s.maxAge; });
    }
};

} // namespace nemi::demo::anatomy_fps
