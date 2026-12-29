#pragma once
// Unified Schism Ballistics & Plane-Slicer dispatch across ALL 5 weapons
// (5.56 Carbine, SPAS-12 Buckshot, SPAS-12 Slug, M67 Frag Grenade, Schism Slicer)
// and ALL 5 range target archetypes (Humanoid VIVID, Combat Mech, 8-Legged Spider,
// Tempered Glass Pane, Destructible Concrete Wall).

#include "SpasProjectileSim.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace nemi::demo::anatomy_fps {

struct BallisticLoadout {
    AnatomyShot shot{};
    int weapon = 0;
    uint32_t penetrations = 1u;
    bool isArcade = false;

    bool isCarbine() const { return weapon == static_cast<int>(ArmoryWeaponKind::TacticalCarbine); }
    bool isSlug() const { return weapon == static_cast<int>(ArmoryWeaponKind::SpasSlug); }
    bool isBuckshot() const { return !isCarbine() && !isSlug(); }
};

struct PelletRay {
    render::float3 dir{};
    float maxDist = 36.0f;
    RaySolidHit solidHit{};
};

struct ShotOutcomeAccumulator {
    int zonesHit = 0;
    int wounds = 0;
    int fractures = 0;
    int severed = 0;
    int gibs = 0;
    int propShardsNew = 0;
    int boxShardsKicked = 0;
    int floorLimbsShredded = 0;
    int floorChunksKicked = 0;
    bool anyArmorShattered = false;
    std::string hitZoneNames;
    std::string exposedLayerLabel;
    std::string propSummary;
};

struct SpasBallistics final {
    static constexpr float kPlayerEyeHeight = 1.62f;
    static constexpr float kMaxBallisticRange = 36.0f;

    static void spawnSparks(std::vector<SparkParticle>& sparks, Random& rng,
                            const render::float3& pos, const render::float3& normal, int count) {
        SpasProjectileSim::spawnSparks(sparks, rng, pos, normal, count);
    }
    static void detonateGrenade(SpasBallisticsWorld& w, const render::float3& center) {
        SpasProjectileSim::detonateGrenade(w, center);
    }
    static void updateGrenades(SpasBallisticsWorld& w, float dt) {
        SpasProjectileSim::updateGrenades(w, dt);
    }
    static void updatePiecesAndParticles(SpasBallisticsWorld& w, float dt) {
        SpasProjectileSim::updatePiecesAndParticles(w, dt);
    }

    static const char* layerKindName(lib::mechanics::AnatomyLayerKind k) noexcept {
        using namespace lib::mechanics;
        switch (k) {
            case AnatomyLayerKind::Armor:      return "Armor";
            case AnatomyLayerKind::Skin:       return "Skin";
            case AnatomyLayerKind::Flesh:      return "Flesh";
            case AnatomyLayerKind::Bone:       return "Bone";
            case AnatomyLayerKind::Internal:   return "Internal";
            case AnatomyLayerKind::Shell:      return "Shell";
            case AnatomyLayerKind::Mechanical: return "Mech";
        }
        return "Tissue";
    }

    static void fireSlicer(SpasBallisticsWorld& w, const SlicerPlaneQuery& query) {
        using namespace lib::mechanics;
        ++w.telemetry.simTick;
        w.audio.play2D("slicer_cut", 0.90f);
        if (trySliceNearestProp(w, query)) return;

        const render::float3 rayEnd = query.origin + query.aimDir * query.maxRangeMeters;
        int totalSevered = 0;
        std::string hitSummary;

        applySlashCut(w, w.humanoids, w.profiles.humanoidEffective, query, rayEnd, totalSevered, hitSummary,
            [&](VividEnemyActor& a, const AnatomyStepResult& r) {
                const auto o = a.applyAnatomyOutcome(
                    w.profiles.humanoidEffective, r, w.goreSettings, &w.physWorld, w.level,
                    w.splatters, w.pieces, w.particles, w.bloodPools, w.rng);
                w.audio.play3D((o.anyCleanSever || o.anyGib) ? "dismember" : "flesh_hit", o.mainImpactWorld, 0.95f);
            });
        applySlashCut(w, w.mechs, w.profiles.combatMech, query, rayEnd, totalSevered, hitSummary,
            [&](CombatMechActor& a, const AnatomyStepResult& r) {
                const auto o = a.applyAnatomyOutcome(
                    r, w.device, w.materialBank, &w.physWorld, &w.retirement, w.level, w.splatters, w.rng);
                spawnSparks(w.sparks, w.rng, o.mainImpactWorld, query.aimDir * -1.0f, 16);
                w.audio.play3D((o.anyCleanSever || o.anyArmorBroken) ? "mech_hydraulic_snap" : "armor_hit", o.mainImpactWorld, 1.0f);
            });
        applySlashCut(w, w.spiders, w.profiles.spiderArachnid, query, rayEnd, totalSevered, hitSummary,
            [&](SpiderArachnidActor& a, const AnatomyStepResult& r) {
                const auto o = a.applyAnatomyOutcome(r, &w.physWorld, w.level, w.splatters, w.rng);
                w.audio.play3D(o.anyCleanSever ? "chitin_crack" : "flesh_hit", o.mainImpactWorld, 0.95f);
            });

        w.telemetry.totalSevered += totalSevered;
        w.telemetry.peakPieces = std::max(w.telemetry.peakPieces, w.pieces.size() + w.physWorld.dynamicShardCount());
        w.telemetry.lastHitSummary = hitSummary.empty() ? "Schism Slicer: no target in cut beam" : hitSummary;
    }

    static void fireBallisticWeapon(SpasBallisticsWorld& w,
                                    const render::float3& playerPos,
                                    const render::quat& camRot,
                                    ArmoryWeaponKind weapon) {
        ++w.telemetry.simTick;
        w.audio.play2D(called::text(nemi_anatomy_gun_sound(static_cast<int>(weapon))), 1.0f);

        const BallisticLoadout lo = makeLoadout(weapon, w.goreSettings.preset);
        const render::float3 eyePos{playerPos.x, playerPos.y + kPlayerEyeHeight, playerPos.z};
        const render::float3 forward = camRot.rotate({0, 0, -1});
        const std::vector<PelletRay> pellets = buildPelletRays(w, eyePos, camRot, lo);

        ShotOutcomeAccumulator acc;
        resolveHumanoidHits(w, playerPos, eyePos, forward, pellets, lo, acc);
        resolveMechHits(w, eyePos, forward, pellets, lo, acc);
        resolveSpiderHits(w, eyePos, pellets, lo, acc);
        if (acc.zonesHit == 0) resolvePropsAndBoxShards(w, eyePos, forward, pellets[0].maxDist, lo, acc);
        resolveFloorLimbHits(w, eyePos, forward, pellets, lo, acc);

        w.telemetry.peakPieces = std::max(w.telemetry.peakPieces, w.pieces.size() + w.physWorld.dynamicShardCount());
        finalizeShotSummary(w, weapon, pellets, lo, acc);
    }

private:
    static BallisticLoadout makeLoadout(ArmoryWeaponKind weapon, DamageRealismPreset preset) noexcept {
        BallisticLoadout lo;
        lo.weapon = static_cast<int>(weapon);
        lo.shot = nemi_anatomy_shot(lo.weapon, static_cast<int>(preset));
        lo.isArcade = (preset == DamageRealismPreset::ArcadeSof);
        return lo;
    }

    static std::vector<PelletRay> buildPelletRays(SpasBallisticsWorld& w,
                                                  const render::float3& eyePos,
                                                  const render::quat& camRot,
                                                  const BallisticLoadout& lo) {
        const render::float3 fwd = camRot.rotate({0, 0, -1});
        const render::float3 right = camRot.rotate({1, 0, 0});
        const render::float3 up = camRot.rotate({0, 1, 0});
        called::Dice dice(w.rng);
        const fl_arr_f32 made = nemi_anatomy_pellets(dice, fwd.x, fwd.y, fwd.z, right.x, right.y, right.z, up.x, up.y, up.z,
                                                     lo.shot.pellets, lo.shot.spread);
        std::vector<PelletRay> pellets;
        for (int64_t at = 0; at < made.len; at += 3) pellets.push_back({called::vec(made.ptr + at)});
        for (PelletRay& pellet : pellets) {
            pellet.solidHit = w.level.raycastSolids(eyePos, pellet.dir, kMaxBallisticRange);
            pellet.maxDist = pellet.solidHit.distance;
        }
        return pellets;
    }

    // Those of `hits` that count: how 0 at most four of a zone, 1 joined by zone and kind, 2 joined by zone.
    static std::vector<lib::mechanics::AnatomyHitInput> joinHits(const std::vector<lib::mechanics::AnatomyHitInput>& hits, int how) {
        std::vector<int32_t> rows;
        rows.reserve(hits.size() * 6);
        for (const auto& h : hits) {
            for (const int64_t x : {int64_t(h.zoneId), int64_t(h.damageType), int64_t(h.amount), int64_t(h.caliberRadiusMilli),
                                    int64_t(h.impulseScaleMilli), int64_t(h.traumaAmountMilli)}) rows.push_back(static_cast<int32_t>(x));
        }
        const fl_arr_int made = nemi_anatomy_joined({rows.data(), static_cast<int64_t>(rows.size())}, how,
                                                    static_cast<int32_t>(lib::mechanics::kAnatomyMaxLayerIntegrity));
        std::vector<lib::mechanics::AnatomyHitInput> out;
        for (int64_t at = 0; at < made.len; at += 5) {
            auto& hit = out.emplace_back(hits[static_cast<std::size_t>(made.ptr[at])]);
            hit.amount = made.ptr[at + 1];
            hit.caliberRadiusMilli = made.ptr[at + 2];
            hit.impulseScaleMilli = made.ptr[at + 3];
            hit.traumaAmountMilli = made.ptr[at + 4];
        }
        return out;
    }

    static void appendHitZoneNames(const lib::mechanics::AnatomyProfileDef& prof,
                                   const std::vector<lib::mechanics::AnatomyHitInput>& hits,
                                   std::string& out) {
        std::string names;
        for (const auto& h : hits) {
            const auto zone = prof.zones.find(h.zoneId);
            if (zone == prof.zones.end()) continue;
            if (!names.empty()) names += '\n';
            names += zone->second.name;
        }
        if (!names.empty()) out = called::text(nemi_anatomy_zones_said(called::given(out), called::given(names)));
    }

    static bool trySliceNearestProp(SpasBallisticsWorld& w, const SlicerPlaneQuery& query) {
        DestructiblePropActor* bestProp = nullptr;
        float bestDist = query.maxRangeMeters;
        for (auto& prop : w.props) {
            if (!prop || prop->isObliterated()) continue;
            const PropRayHit ph = prop->raycastAnchored(query.origin, query.aimDir, bestDist);
            if (ph.hit && ph.distance < bestDist) { bestDist = ph.distance; bestProp = prop.get(); }
        }
        if (!bestProp) return false;
        const RangePlaneSliceResult sr = bestProp->applyPlaneSliceWithRenderer(query, w.device, w.renderer, w.rng);
        if (!sr.sliced) return false;
        ++w.telemetry.totalHits;
        w.telemetry.totalPropShards += sr.shardsCreated;
        if (bestProp->targetKind() == RangeTargetKind::GlassPaneProp) {
            ++w.telemetry.totalGlassShatters;
            w.audio.play3D("glass_shatter", sr.impactWorld, 0.92f);
        } else {
            ++w.telemetry.totalWallSlices;
            w.audio.play3D("concrete_fracture", sr.impactWorld, 0.92f);
        }
        spawnSparks(w.sparks, w.rng, sr.impactWorld, query.aimDir * -1.0f, 12);
        w.telemetry.lastHitSummary = sr.summary;
        return true;
    }

    template <typename ActorVec, typename OutcomeFn>
    static void applySlashCut(SpasBallisticsWorld& w,
                              ActorVec& actors,
                              const lib::mechanics::AnatomyProfileDef& prof,
                              const SlicerPlaneQuery& query,
                              const render::float3& rayEnd,
                              int& totalSevered,
                              std::string& hitSummary,
                              OutcomeFn&& handleOutcome) {
        using namespace lib::mechanics;
        for (auto& actor : actors) {
            if (!actor || actor->isObliterated()) continue;
            const auto resolved = actor->hitboxSync().resolveRayHits(
                *actor->anatomyState(), actor->inverseBodyFrameMatrix(),
                query.origin, rayEnd, AnatomyDamageType::Slash, 1900, 1u, 150, 1400);
            if (!resolved || resolved->empty()) continue;
            auto hits = *resolved;
            const render::float3 localCutN = render::normalize(actor->inverseBodyFrameMatrix().transformDir(query.planeNormal));
            for (auto& h : hits) { h.cutNormal = ActorHitboxSync::toFixedMillimeters(localCutN); h.caliberRadiusMilli = 32; }
            const auto stepRes = stepAnatomy(prof, *actor->anatomyState(), w.telemetry.simTick, hits);
            if (!stepRes) continue;
            handleOutcome(*actor, *stepRes);
            ++w.telemetry.totalHits;
            w.telemetry.totalWoundsRecorded += static_cast<int>(stepRes->wounds.size());
            for (const auto& f : stepRes->severedFragments) if (!f.isGib) ++totalSevered;
            if (hitSummary.empty()) {
                hitSummary = "Schism Slicer | " + actor->hudStatus().displayName +
                             " | sever=" + std::to_string(stepRes->severedFragments.size());
            }
        }
    }

    static void resolveHumanoidHits(SpasBallisticsWorld& w,
                                    const render::float3& playerPos,
                                    const render::float3& eyePos,
                                    const render::float3& forward,
                                    const std::vector<PelletRay>& pellets,
                                    const BallisticLoadout& lo,
                                    ShotOutcomeAccumulator& acc) {
        using namespace lib::mechanics;
        for (auto& enemy : w.humanoids) {
            if (!enemy || enemy->isObliterated()) continue;
            const float targetDist = render::length(enemy->worldPos() - playerPos);
            const int32_t distPower = (lo.isBuckshot() && !lo.isArcade && targetDist < 3.2f) ? (lo.shot.power + 55) : lo.shot.power;

            std::vector<AnatomyHitInput> rawHits;
            for (const auto& pr : pellets) {
                if (const auto res = enemy->hitboxSync().resolveRayHits(
                        *enemy->anatomyState(), enemy->inverseBodyFrameMatrix(),
                        eyePos, eyePos + pr.dir * pr.maxDist, AnatomyDamageType::Ballistic,
                        distPower, lo.penetrations, 300, lo.shot.push)) {
                    for (auto h : *res) { h.caliberRadiusMilli = lo.shot.calibre; rawHits.push_back(h); }
                }
            }
            std::vector<AnatomyHitInput> hits = joinHits(rawHits, lo.isBuckshot() && !lo.isArcade && targetDist >= 3.2f ? 0 : 1);
            if (w.goreSettings.pointBlankBlast && lo.isBuckshot() && !hits.empty() && targetDist < 3.5f) {
                if (const auto blast = enemy->hitboxSync().resolveBlastHits(
                        *enemy->anatomyState(), enemy->inverseBodyFrameMatrix(),
                        eyePos + forward * (targetDist * 0.92f), policyMilli(450), AnatomyDamageType::Explosive, 920, 1500)) {
                    for (auto bh : *blast) { bh.caliberRadiusMilli = 44; hits.push_back(bh); }
                }
            }
            if (hits.empty()) continue;
            const auto res = stepAnatomy(w.profiles.humanoidEffective, *enemy->anatomyState(), w.telemetry.simTick, hits);
            if (!res) continue;

            const auto o = enemy->applyAnatomyOutcome(
                w.profiles.humanoidEffective, *res, w.goreSettings, &w.physWorld, w.level,
                w.splatters, w.pieces, w.particles, w.bloodPools, w.rng);
            if (o.armorShattered) {
                acc.anyArmorShattered = true;
                w.audio.play3D("armor_hit", o.mainImpactWorld, 1.0f);
                spawnSparks(w.sparks, w.rng, o.mainImpactWorld, forward * -1.0f, 12);
            }
            if (o.anyGib) w.audio.play3D("gib_splat", o.mainImpactWorld, 1.0f);
            else if (o.anyCleanSever) w.audio.play3D("dismember", o.mainImpactWorld, 1.0f);
            else if (o.anyFracture) w.audio.play3D("bone_crack", o.mainImpactWorld, 0.95f);
            else if (o.hitArmorOnly) {
                w.audio.play3D("armor_hit", o.mainImpactWorld, 0.90f);
                spawnSparks(w.sparks, w.rng, o.mainImpactWorld, forward * -1.0f, 6);
            } else if (!o.armorShattered) {
                w.audio.play3D("flesh_hit", o.mainImpactWorld, 0.85f);
            }

            acc.zonesHit += static_cast<int>(rawHits.size());
            acc.wounds += static_cast<int>(res->wounds.size());
            acc.fractures += static_cast<int>(res->fractures.size());
            if (!res->surfaceCues.empty()) acc.exposedLayerLabel = layerKindName(res->surfaceCues.back().exposedKind);
            std::set<int64_t> gibZones;
            for (const auto& f : res->severedFragments) {
                if (f.isGib) { if (gibZones.insert(f.rootZoneId).second) ++acc.gibs; }
                else ++acc.severed;
            }
            appendHitZoneNames(w.profiles.humanoidEffective, hits, acc.hitZoneNames);
        }
    }

    template <typename ActorVec, typename OutcomeFn>
    static void resolveAggregateTargetHits(SpasBallisticsWorld& w,
                                           ActorVec& actors,
                                           const lib::mechanics::AnatomyProfileDef& prof,
                                           const render::float3& eyePos,
                                           const std::vector<PelletRay>& pellets,
                                           const BallisticLoadout& lo,
                                           int32_t traumaMilli,
                                           ShotOutcomeAccumulator& acc,
                                           OutcomeFn&& onOutcome) {
        using namespace lib::mechanics;
        for (auto& actor : actors) {
            if (!actor || actor->isObliterated()) continue;
            std::vector<AnatomyHitInput> hits;
            for (const auto& pr : pellets) {
                if (const auto res = actor->hitboxSync().resolveRayHits(
                        *actor->anatomyState(), actor->inverseBodyFrameMatrix(),
                        eyePos, eyePos + pr.dir * pr.maxDist, AnatomyDamageType::Ballistic,
                        lo.shot.power, lo.penetrations, traumaMilli, lo.shot.push)) {
                    hits.insert(hits.end(), res->begin(), res->end());
                }
            }
            hits = joinHits(hits, 2);
            if (hits.empty()) continue;
            const auto res = stepAnatomy(prof, *actor->anatomyState(), w.telemetry.simTick, hits);
            if (!res) continue;
            onOutcome(*actor, *res);
            acc.zonesHit += static_cast<int>(hits.size());
            acc.wounds += static_cast<int>(res->wounds.size());
            acc.fractures += static_cast<int>(res->fractures.size());
            for (const auto& f : res->severedFragments) if (f.isGib) ++acc.gibs; else ++acc.severed;
            appendHitZoneNames(prof, hits, acc.hitZoneNames);
        }
    }

    static void resolveMechHits(SpasBallisticsWorld& w, const render::float3& eyePos,
                                const render::float3& forward, const std::vector<PelletRay>& pellets,
                                const BallisticLoadout& lo, ShotOutcomeAccumulator& acc) {
        resolveAggregateTargetHits(w, w.mechs, w.profiles.combatMech, eyePos, pellets, lo, 220, acc,
            [&](CombatMechActor& m, const lib::mechanics::AnatomyStepResult& r) {
                const auto o = m.applyAnatomyOutcome(
                    r, w.device, w.materialBank, &w.physWorld, &w.retirement, w.level, w.splatters, w.rng);
                spawnSparks(w.sparks, w.rng, o.mainImpactWorld, forward * -1.0f, o.anyArmorBroken ? 18 : 10);
                if (o.anyArmorBroken) acc.anyArmorShattered = true;
                w.audio.play3D((o.anyCleanSever || o.anyGib || o.anyArmorBroken) ? "mech_hydraulic_snap" : "armor_hit",
                               o.mainImpactWorld, 0.98f);
            });
    }

    static void resolveSpiderHits(SpasBallisticsWorld& w, const render::float3& eyePos,
                                  const std::vector<PelletRay>& pellets, const BallisticLoadout& lo,
                                  ShotOutcomeAccumulator& acc) {
        resolveAggregateTargetHits(w, w.spiders, w.profiles.spiderArachnid, eyePos, pellets, lo, 260, acc,
            [&](SpiderArachnidActor& s, const lib::mechanics::AnatomyStepResult& r) {
                const auto o = s.applyAnatomyOutcome(r, &w.physWorld, w.level, w.splatters, w.rng);
                w.audio.play3D((o.anyCleanSever || o.anyGib || o.anyFracture) ? "chitin_crack" : "flesh_hit",
                               o.mainImpactWorld, 0.92f);
            });
    }

    static void resolvePropsAndBoxShards(SpasBallisticsWorld& w, const render::float3& eyePos,
                                         const render::float3& forward, float maxDist,
                                         const BallisticLoadout& lo, ShotOutcomeAccumulator& acc) {
        const float propImpulse = nemi_anatomy_push(lo.weapon, 1);
        DestructiblePropActor* bestProp = nullptr;
        PropRayHit bestHit;
        bestHit.distance = maxDist;
        for (auto& prop : w.props) {
            if (!prop || prop->isObliterated()) continue;
            const PropRayHit ph = prop->raycastAnchored(eyePos, forward, bestHit.distance);
            if (ph.hit && ph.distance < bestHit.distance) { bestHit = ph; bestProp = prop.get(); }
        }
        if (bestProp) {
            const PropImpactResult pir = bestProp->applyBallisticImpact(bestHit, forward, propImpulse, w.device, w.renderer, w.rng);
            if (pir.fractured) {
                acc.propShardsNew += pir.newDynamicShards;
                ++w.telemetry.totalHits;
                w.telemetry.totalPropShards += pir.newDynamicShards;
                if (bestProp->targetKind() == RangeTargetKind::GlassPaneProp) {
                    ++w.telemetry.totalGlassShatters;
                    w.audio.play3D("glass_shatter", pir.impactWorld, 1.0f);
                } else {
                    ++w.telemetry.totalWallSlices;
                    w.audio.play3D("concrete_fracture", pir.impactWorld, 1.0f);
                }
                spawnSparks(w.sparks, w.rng, pir.impactWorld, bestHit.normalWorld, 8);
                acc.propSummary = pir.summary;
                return;
            }
        }
        const SchismShardRaycastHit sHit = w.physWorld.raycastShards(eyePos, forward, maxDist);
        if (!sHit.hit) return;
        const float kick = nemi_anatomy_push(lo.weapon, 2);
        (void)w.physWorld.applyShardImpulse(sHit.shardId, forward * kick + render::float3{0, 2.2f, 0}, sHit.point);
        ++acc.boxShardsKicked;
        ++w.telemetry.floorPieceHits;
        if (sHit.material == SchismPhysicsMaterial::Glass) w.audio.play3D("glass_shatter", sHit.point, 0.55f, 1.15f);
        else if (sHit.material == SchismPhysicsMaterial::Metal) {
            w.audio.play3D("ricochet", sHit.point, 0.80f);
            spawnSparks(w.sparks, w.rng, sHit.point, sHit.normal, 7);
        } else {
            w.audio.play3D("concrete_fracture", sHit.point, 0.55f);
        }
    }

    static void resolveFloorLimbHits(SpasBallisticsWorld& w, const render::float3& eyePos,
                                     const render::float3& forward, const std::vector<PelletRay>& pellets,
                                     const BallisticLoadout& lo, ShotOutcomeAccumulator& acc) {
        if (w.pieces.empty()) return;
        const bool allowShred = w.goreSettings.goreChunkIntensity >= 0.45f && !lo.isCarbine();
        std::vector<bool> shredLimb(w.pieces.size(), false);
        std::vector<render::float3> shredDir(w.pieces.size(), forward);
        std::vector<render::float4> balls; // what has burst gets no size, so nothing meets it again
        balls.reserve(w.pieces.size());
        for (const auto& piece : w.pieces) balls.push_back({piece.pos.x, piece.pos.y, piece.pos.z, piece.hitRadius});
        for (const auto& pr : pellets) {
            const int bestIdx = nemi_anatomy_first(called::rows(balls), eyePos.x, eyePos.y, eyePos.z, pr.dir.x, pr.dir.y, pr.dir.z, pr.maxDist);
            if (bestIdx < 0) continue;
            auto& pc = w.pieces[static_cast<std::size_t>(bestIdx)];
            if (pc.pieceKind == 0 && allowShred) {
                shredLimb[static_cast<std::size_t>(bestIdx)] = true;
                balls[static_cast<std::size_t>(bestIdx)].w = 0.0f;
                shredDir[static_cast<std::size_t>(bestIdx)] = pr.dir;
                ++acc.floorLimbsShredded;
            } else {
                {
                    called::Dice dice(w.rng);
                    const fl_arr_f32 kick = nemi_anatomy_kick(dice, pr.dir.x, pr.dir.y, pr.dir.z, nemi_anatomy_push(lo.weapon, 0));
                    pc.vel += called::vec(kick.ptr);
                    pc.angVel = called::vec(kick.ptr + 3);
                }
                pc.settled = false;
                ++acc.floorChunksKicked;
                if (pc.pieceKind == 2) {
                    spawnSparks(w.sparks, w.rng, pc.pos, {0, 1, 0}, 5);
                    w.audio.play3D("ricochet", pc.pos, 0.7f);
                } else {
                    VividGoreSpawner::spawnBloodBurst(pc.pos, pr.dir * -0.4f + render::float3{0, 0.6f, 0}, 6, w.particles, w.rng);
                    w.audio.play3D("flesh_hit", pc.pos, 0.72f);
                }
            }
        }
        if (acc.floorLimbsShredded > 0) {
            struct ShredJob { SeveredLimbPiece limb; render::float3 dir; };
            std::vector<ShredJob> jobs;
            std::vector<SeveredLimbPiece> remaining;
            remaining.reserve(w.pieces.size());
            for (std::size_t i = 0; i < w.pieces.size(); ++i) {
                if (shredLimb[i]) jobs.push_back({std::move(w.pieces[i]), shredDir[i]});
                else remaining.push_back(std::move(w.pieces[i]));
            }
            w.pieces = std::move(remaining);
            for (const auto& j : jobs) {
                VividGoreSpawner::shredWholeFloorLimb(j.limb, j.dir, w.pieces, w.rng);
                VividGoreSpawner::spawnBloodBurst(j.limb.pos, {0.0f, 1.0f, 0.0f}, 16, w.particles, w.rng);
                VividGoreSpawner::spawnBloodPool(w.bloodPools, {j.limb.pos.x, 0.018f, j.limb.pos.z}, 0.36f, w.rng);
                w.audio.play3D("gib_splat", j.limb.pos, 0.90f);
            }
        }
        w.telemetry.floorPieceHits += acc.floorLimbsShredded + acc.floorChunksKicked;
    }

    static void finalizeShotSummary(SpasBallisticsWorld& w, ArmoryWeaponKind weapon,
                                    const std::vector<PelletRay>& pellets,
                                    const BallisticLoadout& lo, const ShotOutcomeAccumulator& acc) {
        const std::string wName = armoryWeaponShortName(weapon);
        if (acc.propShardsNew > 0) {
            w.telemetry.lastHitSummary = std::string(wName) + " | " + acc.propSummary;
            return;
        }
        if (acc.zonesHit == 0 && acc.floorLimbsShredded == 0 && acc.floorChunksKicked == 0 && acc.boxShardsKicked == 0) {
            bool played = false;
            for (const auto& pr : pellets) {
                if (!pr.solidHit.hit) continue;
                spawnSparks(w.sparks, w.rng, pr.solidHit.point, pr.solidHit.normal, lo.isSlug() ? 7 : 3);
                if (!played) {
                    w.audio.play3D("ricochet", pr.solidHit.point, pr.solidHit.metallic ? 0.85f : 0.45f);
                    played = true;
                }
            }
            w.telemetry.lastHitSummary = std::string(wName) + ": cover/miss";
            return;
        }
        if (acc.zonesHit == 0) {
            w.telemetry.lastHitSummary = std::string(wName) + " | Debris hit (shred=" +
                std::to_string(acc.floorLimbsShredded) + ", kicked=" +
                std::to_string(acc.floorChunksKicked + acc.boxShardsKicked) + ")";
            return;
        }
        w.telemetry.totalHits += acc.zonesHit;
        w.telemetry.totalWoundsRecorded += acc.wounds;
        w.telemetry.totalSevered += acc.severed + acc.gibs;
        w.telemetry.lastHitSummary = called::text(nemi_anatomy_told(
            called::given(wName), called::given(acc.hitZoneNames), called::given(acc.exposedLayerLabel), acc.anyArmorShattered,
            acc.wounds, acc.fractures, acc.severed, acc.gibs));
    }
};

} // namespace nemi::demo::anatomy_fps
