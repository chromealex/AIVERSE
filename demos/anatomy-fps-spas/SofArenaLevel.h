#pragma once
// 4-bay tactical showcase yard for the Schism anatomy & mesh-split FPS demo.
// Runtime lighting/atmosphere, static-packet-cached rendering, pipeline-warmup model
// collection, solid AABB collision, and raycast queries.

#include "Called.h"
#include "SofArenaBuilder.h"
#include "VividEnemyTypes.h"
#include "engine/render/Prisma.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace nemi::demo::anatomy_fps {

enum class YardAtmosphere : int {
    Daylight = 0,
    GoldenDusk = 1,
    NightFloodlights = 2
};

struct RaySolidHit {
    bool hit = false;
    float distance = 0.0f;
    render::float3 point{};
    render::float3 normal{0.0f, 1.0f, 0.0f};
    bool metallic = false;
};

class SofArenaLevel final {
public:
    bool init(gfx::Device& device, const std::string& stylesDir) {
        SofArenaBuilder::buildAll(device, stylesDir, scene_);
        return true;
    }

    void shutdown(gfx::Device& device) {
        if (scene_.groundModel) {
            render::releaseModel(device, *scene_.groundModel);
            scene_.groundModel.reset();
        }
        if (scene_.propsModel) {
            render::releaseModel(device, *scene_.propsModel);
            scene_.propsModel.reset();
        }
        for (auto& b : scene_.buildings) {
            if (b.model) {
                render::releaseModel(device, *b.model);
            }
        }
        scene_.buildings.clear();
        for (auto& tm : scene_.treeModels) {
            if (tm) {
                render::releaseModel(device, *tm);
            }
        }
        scene_.treeModels.clear();
        scene_.treePlacements.clear();
        destroyMesh(scene_.lampFixturesMesh, device);
        destroyMesh(scene_.lampBulbsMesh, device);
        destroyMesh(scene_.markingsMesh, device);
        scene_.solids.clear();
    }

    void collectWarmupModels(std::vector<const render::Model*>& out) const {
        if (scene_.groundModel) out.push_back(scene_.groundModel.get());
        if (scene_.propsModel) out.push_back(scene_.propsModel.get());
        for (const auto& b : scene_.buildings) {
            if (b.model) out.push_back(b.model.get());
        }
        for (const auto& tm : scene_.treeModels) {
            if (tm) out.push_back(tm.get());
        }
    }

    void applyLighting(render::Renderer3D& renderer,
                       render::Prisma* prisma,
                       YardAtmosphere atmosphere,
                       double elapsedSec,
                       const render::float3& muzzleLightPos,
                       float muzzleLightStrength) const {
        using namespace render;
        Lighting& l = renderer.lighting;
        l = Lighting{};
        l.tonemap = true;
        l.shadowContactHardening = false;
        l.shadowSoftness = 0.055f;

        const AnatomyAir air = nemi_anatomy_air(static_cast<int>(atmosphere));
        l.sunDir = normalize({air.to_x, air.to_y, air.to_z});
        l.sunColor = {air.sun_r, air.sun_g, air.sun_b};
        l.sunIntensity = air.sun;
        l.skyColor = {air.sky_r, air.sky_g, air.sky_b};
        l.groundColor = {air.ground_r, air.ground_g, air.ground_b};
        l.fogColor = {air.fog_r, air.fog_g, air.fog_b};
        l.fogDensity = air.fog;

        if (prisma) {
            PhysicalSkySettings sky;
            sky.enabled = true;
            sky.clouds = true;
            sky.godRays = true;
            sky.coverage = air.cover;
            sky.cloudBase = air.base;
            sky.cloudThickness = air.thick;
            sky.cloudScale = air.scale;
            sky.rayleigh = air.blue;
            sky.mie = air.dust;
            sky.sunRadiance = air.shine;
            sky.haze = air.haze;
            sky.moonPhase = air.phase;
            sky.moonSize = air.wide;
            sky.moonBrightness = air.moon;
            sky.starBrightness = air.stars;
            sky.nightGlow = air.glow;
            prisma->setPhysicalSky(sky);
            prisma->setPhysicalSkyTime(elapsedSec * 0.35 + 18.0);
        }

        renderer.setShadowBounds({-22.0f, -0.5f, -18.0f}, {22.0f, 16.0f, 24.0f});
        renderer.lights.setQuality(LightQuality::High);

        const fl_arr_f32 lamps = nemi_anatomy_lamps(
            static_cast<int>(atmosphere), muzzleLightPos.x, muzzleLightPos.y, muzzleLightPos.z, muzzleLightStrength);
        static constexpr uint32_t kKeys[] = {0xA100, 0xA101, 0xA102, 0xA103, 0xA110, 0xA120};
        for (int64_t i = 0; i * 8 < lamps.len; ++i) {
            const float* row = lamps.ptr + i * 8;
            PointLight lamp;
            lamp.pos = called::vec(row);
            lamp.radius = row[3];
            lamp.color = called::vec(row + 4);
            lamp.intensity = row[7];
            lamp.key = kKeys[i];
            renderer.lights.add(lamp);
        }
    }

    // Uses kDrawStatic + stable persistentId + staticPacketRevision so Renderer3D caches static packets.
    void draw(render::Renderer3D& renderer) const {
        using namespace render;
        if (scene_.groundModel) {
            ModelDraw md;
            md.model = scene_.groundModel.get();
            md.world = mat4::identity();
            md.flags = kDrawStatic;
            md.persistentId = 0x50F001ull;
            md.staticPacketRevision = 1u;
            renderer.drawModel(md);
        }
        if (scene_.propsModel) {
            ModelDraw md;
            md.model = scene_.propsModel.get();
            md.world = mat4::identity();
            md.flags = kDrawStatic;
            md.persistentId = 0x50F002ull;
            md.staticPacketRevision = 1u;
            renderer.drawModel(md);
        }
        for (std::size_t i = 0; i < scene_.buildings.size(); ++i) {
            const auto& b = scene_.buildings[i];
            if (!b.model) {
                continue;
            }
            ModelDraw md;
            md.model = b.model.get();
            md.world = b.world;
            md.flags = kDrawStatic;
            md.persistentId = 0x50F100ull + static_cast<uint64_t>(i);
            md.staticPacketRevision = 1u;
            renderer.drawModel(md);
        }
        for (std::size_t i = 0; i < scene_.treePlacements.size(); ++i) {
            const auto& tp = scene_.treePlacements[i];
            if (tp.modelIndex >= scene_.treeModels.size() || !scene_.treeModels[tp.modelIndex]) {
                continue;
            }
            ModelDraw md;
            md.model = scene_.treeModels[tp.modelIndex].get();
            md.world = tp.world;
            md.flags = kDrawStatic;
            md.persistentId = 0x50F200ull + static_cast<uint64_t>(i);
            md.staticPacketRevision = 1u;
            renderer.drawModel(md);
        }

        renderer.drawMesh(scene_.markingsMesh, mat4::identity(), {1, 1, 1, 1},
                          kDrawStatic | kDrawNoCastShadow, 0.1f, 0.0f);
        renderer.drawMesh(scene_.lampFixturesMesh, mat4::identity(), {1, 1, 1, 1},
                          kDrawStatic, 0.45f, 0.0f);
        renderer.drawMesh(scene_.lampBulbsMesh, mat4::identity(), {1.0f, 0.94f, 0.78f, 1.0f},
                          kDrawStatic | kDrawUnlit | kDrawNoCastShadow, 0.0f, 2.2f);
    }

    render::float3 clampAndSlideXZ(render::float3 pos, float radius) const noexcept {
        const AnatomySpot spot = nemi_anatomy_stand(boxes(), pos.x, pos.z, radius);
        return {spot.x, pos.y, spot.z};
    }

    // One step of who walks in the yard (0 a person, 1 the machine, 2 the spider), see fledge/walking.fdg; true when they walked.
    bool walk(int who, EnemyBehaviorMode behavior, render::float3 player, render::float3 home, float speed, float ease, float dt,
              render::float3& pos, float& yaw, float& phase) const noexcept {
        const AnatomyWalk to = nemi_anatomy_walk(boxes(), who, static_cast<int>(behavior), {pos.x, pos.z, yaw, phase, 0}, {home.x, home.z},
            {player.x, player.z}, speed, ease, dt);
        if (to.going) pos = {to.x, who == 0 ? pos.y : 0.0f, to.z};
        yaw = to.yaw;
        phase = to.phase;
        return to.going != 0;
    }

    RaySolidHit raycastSolids(const render::float3& origin, const render::float3& dir, float maxDist) const noexcept {
        const AnatomyEnd end = nemi_anatomy_ray(boxes(), origin.x, origin.y, origin.z, dir.x, dir.y, dir.z, maxDist);
        RaySolidHit hit;
        hit.distance = end.way;
        if (end.solid < -1) return hit;
        hit.hit = true;
        hit.point = origin + dir * end.way;
        hit.normal = {end.x, end.y, end.z};
        hit.metallic = end.solid >= 0 && scene_.solids[static_cast<std::size_t>(end.solid)].metallic;
        return hit;
    }

    // The solids for calls into Fledge.
    fl_arr_AnatomySolid boxes() const noexcept {
        static_assert(sizeof(SolidBox) == sizeof(AnatomySolid) && offsetof(SolidBox, maxPt) == offsetof(AnatomySolid, to_x));
        auto* first = const_cast<SolidBox*>(scene_.solids.data());
        return {reinterpret_cast<AnatomySolid*>(first), static_cast<int64_t>(scene_.solids.size())};
    }

    const std::vector<SolidBox>& solids() const noexcept { return scene_.solids; }

private:
    static void destroyMesh(render::Mesh& m, gfx::Device& dev) {
        if (m.vb.valid()) dev.destroyBuffer(m.vb);
        if (m.ib.valid()) dev.destroyBuffer(m.ib);
        m = {};
    }

    SofArenaSceneData scene_;
};

} // namespace nemi::demo::anatomy_fps
