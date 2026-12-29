#pragma once
// 5-Weapon Schism Armory controller (how the weapons work and are held is in fledge/armoury.fdg):
//   - Independent per-weapon ammo pools (30-rd 5.56 mag, 8-shell 12ga tube, 6 M67 grenades, unlimited Slicer)
//   - Articulated multi-node PBR viewmodels (real sliding SPAS-12 pump forend, reciprocating Carbine bolt &
//     dropping mag, animated M67 pull-pin, rotating twin-prong Schism Slicer head)
//   - Live worldMuzzlePosition() computed from exact current camera + weaponLocal transform
//   - Ejected 12ga red/green hulls & 5.56 brass casings + translucent 3D laser cut-plane preview.

#include "Called.h"
#include "SpasArmoryTypes.h"
#include "WeaponMeshFactory.h"
#include <cmath>
#include <cstddef>
#include <string>
#include <vector>

namespace nemi::demo::anatomy_fps {

class SpasArmoryController final {
public:
    void init(gfx::Device& device,
              const std::string& externalSpasPath = {},
              bool preferExternalSpas = false) {
        spas_ = WeaponMeshFactory::buildSpas12(device);
        carbine_ = WeaponMeshFactory::buildCarbine(device);
        grenade_ = WeaponMeshFactory::buildGrenade(device);
        slicer_ = WeaponMeshFactory::buildSlicer(device);
        if (preferExternalSpas && !externalSpasPath.empty()) {
            externalSpas_ = WeaponMeshFactory::tryLoadExternalGlb(device, externalSpasPath);
        }
        flashMesh_ = drawn::marks(device, "flash");
        shellMesh_ = drawn::marks(device, "casing");
        slicerBeamMesh_ = drawn::marks(device, "beam");
        resetAmmo();
    }

    void shutdown(gfx::Device& device) {
        auto relModel = [&](std::unique_ptr<render::Model>& m) {
            if (m) {
                render::releaseModel(device, *m);
                m.reset();
            }
        };
        relModel(spas_.model);
        relModel(carbine_.model);
        relModel(grenade_.model);
        relModel(slicer_.model);
        relModel(externalSpas_.model);
        auto relMesh = [&](render::Mesh& mesh) {
            if (mesh.vb.valid()) device.destroyBuffer(mesh.vb);
            if (mesh.ib.valid()) device.destroyBuffer(mesh.ib);
            mesh = {};
        };
        relMesh(flashMesh_);
        relMesh(shellMesh_);
        relMesh(slicerBeamMesh_);
        ejectedShells_.clear();
    }

    void resetAmmo() noexcept {
        const AnatomyGun full = nemi_anatomy_gun();
        gun_.carbine = full.carbine;
        gun_.shells = full.shells;
        gun_.grenades = full.grenades;
    }

    bool hasPbrModels() const noexcept {
        return spas_.model != nullptr && carbine_.model != nullptr &&
               grenade_.model != nullptr && slicer_.model != nullptr;
    }

    void collectWarmupModels(std::vector<const render::Model*>& out) const {
        if (spas_.model) out.push_back(spas_.model.get());
        if (carbine_.model) out.push_back(carbine_.model.get());
        if (grenade_.model) out.push_back(grenade_.model.get());
        if (slicer_.model) out.push_back(slicer_.model.get());
        if (externalSpas_.model) out.push_back(externalSpas_.model.get());
    }

    bool hasExternalSpas() const noexcept { return externalSpas_.model != nullptr; }

    ArmoryWeaponKind activeWeapon() const noexcept { return static_cast<ArmoryWeaponKind>(gun_.weapon); }

    bool selectWeapon(ArmoryWeaponKind next) noexcept {
        const auto before = gun_.weapon;
        gun_ = nemi_anatomy_gun_take(gun_, static_cast<int>(next));
        return gun_.weapon != before;
    }

    void cycleWeapon(int delta) noexcept {
        const int idx = (static_cast<int>(gun_.weapon) + delta) % kArmoryWeaponCount;
        (void)selectWeapon(static_cast<ArmoryWeaponKind>(idx < 0 ? idx + kArmoryWeaponCount : idx));
    }

    void setAdsActive(bool active) noexcept { gun_ = nemi_anatomy_gun_aim(gun_, active); }

    bool adsActive() const noexcept { return gun_.aims; }
    float adsWeight() const noexcept { return gun_.aim; }

    void rotateSlicerAngleDeg(float deltaDeg) noexcept { gun_ = nemi_anatomy_gun_turn(gun_, deltaDeg); }
    void snapSlicerAngle45() noexcept { gun_ = nemi_anatomy_gun_turn_on(gun_); }

    float slicerRollDeg() const noexcept { return gun_.roll; }
    float slicerRollRad() const noexcept { return gun_.roll * (WeaponMeshFactory::kPi / 180.0f); }

    SlicerPlaneQuery buildSlicerQuery(const render::float3& eyePos,
                                      const render::quat& camRot) const noexcept {
        using namespace render;
        const float roll = slicerRollRad();
        const float3 fwd = normalize(camRot.rotate({0.0f, 0.0f, -1.0f}));
        const float3 right = normalize(camRot.rotate({1.0f, 0.0f, 0.0f}));
        const float3 up = normalize(camRot.rotate({0.0f, 1.0f, 0.0f}));
        const fl_arr_f32 made = nemi_anatomy_slice(right.x, right.y, right.z, up.x, up.y, up.z, roll);
        SlicerPlaneQuery q;
        q.origin = eyePos;
        q.aimDir = fwd;
        q.planeTangent = called::vec(made.ptr);
        q.planeNormal = called::vec(made.ptr + 3);
        q.rollRad = roll;
        q.maxRangeMeters = 18.0f;
        q.impulseScale = 2.6f;
        return q;
    }

    void forceReadyForSmoke(ArmoryWeaponKind weapon) noexcept { gun_ = nemi_anatomy_gun_ready(gun_, static_cast<int>(weapon)); }

    int currentAmmo() const noexcept { return static_cast<int>(nemi_anatomy_gun_left(gun_, gun_.weapon)); } // -1: unlimited
    int currentMagCapacity() const noexcept { return static_cast<int>(nemi_anatomy_gun_holds(gun_.weapon)); }
    bool reloading() const noexcept { return gun_.load > 0.0f; }

    bool canFire(ArmoryWeaponKind weapon, bool infiniteAmmo) const noexcept {
        return nemi_anatomy_gun_can_shoot(gun_, static_cast<int>(weapon), infiniteAmmo);
    }

    bool tryFire(ArmoryWeaponKind weapon,
                 bool infiniteAmmo,
                 const render::float3& cameraPos,
                 const render::quat& cameraRot) {
        if (!canFire(weapon, infiniteAmmo)) return false;
        gun_ = nemi_anatomy_gun_shoot(gun_, static_cast<int>(weapon), infiniteAmmo);
        if (weapon == ArmoryWeaponKind::TacticalCarbine) spawnEjectedShell(cameraPos, cameraRot, 2u, gun_);
        return true;
    }

    bool startReload() noexcept {
        if (!nemi_anatomy_gun_can_load(gun_)) return false;
        gun_ = nemi_anatomy_gun_load(gun_);
        return true;
    }

    ArmoryAudioCues update(float dt,
                           float walkSpeedRatio,
                           const render::float3& cameraPos,
                           const render::quat& cameraRot) {
        const AnatomyGun before = gun_;
        gun_ = nemi_anatomy_gun_go(gun_, dt, walkSpeedRatio);
        const auto events = gun_.events;
        if (events & 8) spawnEjectedShell(cameraPos, cameraRot, static_cast<uint8_t>(gun_.case_kind), nemi_anatomy_gun_step(before, dt));
        ArmoryAudioCues cues;
        cues.playPumpRack = (events & 1) != 0;
        cues.playReloadShell = (events & 2) != 0;
        cues.playMagReload = (events & 4) != 0;

        static_assert(offsetof(EjectedShellVisual, age) == 12 * sizeof(float));
        if (!ejectedShells_.empty()) nemi_anatomy_cases(called::rows(ejectedShells_), called::kNumbers<EjectedShellVisual>, dt);
        std::erase_if(ejectedShells_, [](const EjectedShellVisual& s) { return s.age >= s.maxAge; });
        return cues;
    }

    float muzzleLightStrength() const noexcept {
        return nemi_anatomy_gun_hold(gun_).light;
    }

    render::float3 worldMuzzlePosition(const render::float3& cameraPos,
                                       const render::quat& cameraRot) const noexcept {
        using namespace render;
        const mat4 camWorld = mat4::translate(cameraPos) * mat4::rotate(cameraRot);
        const mat4 wLocal = weaponLocalMatrix(nemi_anatomy_gun_hold(gun_));
        return (camWorld * wLocal).transformPoint(activeMuzzleLocal());
    }

    float fovMultiplier() const noexcept {
        return 1.0f - gun_.aim * 0.22f;
    }

    void draw(render::Renderer3D& renderer,
              const render::float3& cameraPos,
              const render::quat& cameraRot) const {
        using namespace render;
        const mat4 camWorld = mat4::translate(cameraPos) * mat4::rotate(cameraRot);
        const AnatomyHold held = nemi_anatomy_gun_hold(gun_);
        const ArmoryWeaponKind activeWeapon_ = activeWeapon();
        const mat4 weaponWorld = camWorld * weaponLocalMatrix(held);

        if (activeWeapon_ == ArmoryWeaponKind::TacticalCarbine && carbine_.model) {
            drawNodeWorld_.assign(carbine_.model->nodes.size(), mat4::identity());
            drawNodeWorld_[static_cast<std::size_t>(carbine_.boltNode)] = mat4::translate({0.0f, 0.0f, gun_.bolt * 0.052f});
            drawNodeWorld_[static_cast<std::size_t>(carbine_.magNode)] = mat4::translate({0.0f, -held.drop, 0.0f});
            ModelDraw md;
            md.model = carbine_.model.get();
            md.world = weaponWorld;
            md.nodeWorld = &drawNodeWorld_;
            renderer.drawModel(md);
        } else if ((activeWeapon_ == ArmoryWeaponKind::SpasBuckshot || activeWeapon_ == ArmoryWeaponKind::SpasSlug)) {
            if (externalSpas_.model) {
                ModelDraw md;
                md.model = externalSpas_.model.get();
                md.world = weaponWorld * mat4::rotateZ(-held.pump * 0.06f) * externalSpas_.normalizeXf;
                renderer.drawModel(md);
            } else if (spas_.model) {
                // Real independently sliding forend + bolt + mode-colored chambered shell!
                drawNodeWorld_.assign(spas_.model->nodes.size(), mat4::identity());
                drawNodeWorld_[static_cast<std::size_t>(spas_.forendNode)] = mat4::translate({0.0f, 0.0f, held.pump * 0.095f});
                drawNodeWorld_[static_cast<std::size_t>(spas_.boltNode)] = mat4::translate({0.0f, 0.0f, held.pump * 0.058f});
                drawNodeMask_.assign(spas_.model->nodes.size(), 1u);
                const bool isSlug = (activeWeapon_ == ArmoryWeaponKind::SpasSlug);
                drawNodeMask_[static_cast<std::size_t>(spas_.buckShellNode)] = isSlug ? 0u : 1u;
                drawNodeMask_[static_cast<std::size_t>(spas_.slugShellNode)] = isSlug ? 1u : 0u;
                ModelDraw md;
                md.model = spas_.model.get();
                md.world = weaponWorld;
                md.nodeWorld = &drawNodeWorld_;
                md.nodeMask = &drawNodeMask_;
                renderer.drawModel(md);
            }
        } else if (activeWeapon_ == ArmoryWeaponKind::FragGrenade && grenade_.model) {
            drawNodeWorld_.assign(grenade_.model->nodes.size(), mat4::identity());
            drawNodeWorld_[static_cast<std::size_t>(grenade_.pinNode)] =
                mat4::translate({-held.pull * 0.06f, held.pull * 0.018f, 0.0f}) * mat4::rotateZ(held.pull * 0.6f);
            ModelDraw md;
            md.model = grenade_.model.get();
            md.world = weaponWorld;
            md.nodeWorld = &drawNodeWorld_;
            renderer.drawModel(md);
        } else if (activeWeapon_ == ArmoryWeaponKind::SchismSlicer && slicer_.model) {
            const float roll = slicerRollRad();
            drawNodeWorld_.assign(slicer_.model->nodes.size(), mat4::identity());
            // Rotate twin emitter prongs around the -Z cutting axis to reflect exact cut-plane roll!
            drawNodeWorld_[static_cast<std::size_t>(slicer_.emitterHeadNode)] =
                mat4::translate({0.0f, 0.012f, 0.0f}) *
                mat4::rotateZ(roll) *
                mat4::translate({0.0f, -0.012f, 0.0f});
            ModelDraw md;
            md.model = slicer_.model.get();
            md.world = weaponWorld;
            md.nodeWorld = &drawNodeWorld_;
            renderer.drawModel(md);

            // Live 3D laser cut-plane preview ribbon aligned to center aim axis & current roll angle.
            const float pulse = gun_.cut_flash > 0.0f ? 4.8f : 1.65f;
            const mat4 beamWorld = camWorld *
                mat4::translate({0.0f, -0.02f, -0.35f}) *
                mat4::rotateZ(roll);
            renderer.drawMesh(slicerBeamMesh_, beamWorld, {0.18f, 0.92f, 1.0f, 0.34f},
                              kDrawTransparent | kDrawUnlit, 0.0f, pulse);
        }

        if (gun_.flash > 0.0f && activeWeapon_ != ArmoryWeaponKind::FragGrenade &&
            activeWeapon_ != ArmoryWeaponKind::SchismSlicer) {
            const float flashScale = (activeWeapon_ == ArmoryWeaponKind::TacticalCarbine) ? 0.72f : 1.0f;
            const mat4 flashXf = weaponWorld *
                mat4::translate(activeMuzzleLocal()) *
                mat4::scale({flashScale, flashScale, flashScale});
            renderer.drawMesh(flashMesh_, flashXf, {1.0f, 0.86f, 0.44f, 1.0f},
                              kDrawNoCastShadow | kDrawUnlit, 0.0f, 3.2f);
        }

        // Draw live ejected 12ga red/green hulls and 5.56 brass casings.
        for (const auto& sh : ejectedShells_) {
            const mat4 sxf = mat4::translate(sh.pos) *
                             mat4::rotateY(sh.rot.y) *
                             mat4::rotateX(sh.rot.x) *
                             mat4::rotateZ(sh.rot.z);
            float4 col{0.78f, 0.10f, 0.08f, 1.0f};
            float scale = 1.0f;
            if (sh.shellKind == 1u) {
                col = {0.14f, 0.48f, 0.16f, 1.0f}; // green heavy slug hull
            } else if (sh.shellKind == 2u) {
                col = {0.82f, 0.66f, 0.24f, 1.0f}; // 5.56 brass casing
                scale = 0.65f;
            }
            renderer.drawMesh(shellMesh_, sxf * mat4::scale({scale, scale, scale}), col,
                              kDrawNoCastShadow, 0.32f, 0.0f);
        }
    }

private:
    render::float3 activeMuzzleLocal() const noexcept {
        if (activeWeapon() == ArmoryWeaponKind::TacticalCarbine) return carbine_.muzzleLocal;
        if (activeWeapon() == ArmoryWeaponKind::SchismSlicer) return slicer_.muzzleLocal;
        if (externalSpas_.model) return externalSpas_.muzzleLocal;
        return spas_.muzzleLocal;
    }

    static render::mat4 weaponLocalMatrix(const AnatomyHold& held) noexcept {
        using namespace render;
        return mat4::translate({held.x, held.y, held.z}) * mat4::rotateY(held.yaw) * mat4::rotateX(held.pitch);
    }

    void spawnEjectedShell(const render::float3& cameraPos,
                           const render::quat& cameraRot,
                           uint8_t shellKind,
                           const AnatomyGun& gun) {
        using namespace render;
        const mat4 camWorld = mat4::translate(cameraPos) * mat4::rotate(cameraRot);
        const mat4 wWorld = camWorld * weaponLocalMatrix(nemi_anatomy_gun_hold(gun));
        const float3 portLocal = (activeWeapon() == ArmoryWeaponKind::TacticalCarbine)
            ? carbine_.ejectionLocal
            : spas_.ejectionLocal;
        EjectedShellVisual sh;
        sh.pos = wWorld.transformPoint(portLocal);
        const float3 rightW = cameraRot.rotate({1.0f, 0.0f, 0.0f});
        const float3 upW = cameraRot.rotate({0.0f, 1.0f, 0.0f});
        const float3 backW = cameraRot.rotate({0.0f, 0.0f, 1.0f});
        sh.vel = rightW * 1.85f + upW * 1.35f + backW * 0.45f;
        sh.angVel = {11.0f, 7.5f, 14.0f};
        sh.shellKind = shellKind;
        ejectedShells_.push_back(sh);
        if (ejectedShells_.size() > 24u) {
            ejectedShells_.erase(ejectedShells_.begin());
        }
    }

    Spas12RigModel spas_;
    CarbineRigModel carbine_;
    GrenadeRigModel grenade_;
    SlicerRigModel slicer_;
    ExternalWeaponOverride externalSpas_;
    render::Mesh flashMesh_{};
    render::Mesh shellMesh_{};
    render::Mesh slicerBeamMesh_{};
    std::vector<EjectedShellVisual> ejectedShells_;
    // Persistent draw buffers so ModelDraw::nodeWorld / nodeMask stay valid until renderer_.render().
    mutable std::vector<render::mat4> drawNodeWorld_;
    mutable std::vector<uint8_t> drawNodeMask_;

    AnatomyGun gun_ = nemi_anatomy_gun();
};

} // namespace nemi::demo::anatomy_fps
