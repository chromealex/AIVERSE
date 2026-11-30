// CPU geometry of streamed static models for the start-up bakes and the walk collision (presentation only).
//
// A streamed model (BenchStreaming.h) is drawn only while its cell is resident, but the static point shadows,
// the bounce / probe fields, the dynamic GI and Luma occlusion and the walk collision are built once at start.
// A streamed entry with "bake": true (shadow / GI caster) or "collide": true (walk collision; default = bake) is
// therefore read here once on the CPU (render::loadModel, no GPU upload), its triangles are appended to the start
// geometry and the model is dropped. Draw residency is unchanged. Light-emitting surfaces are not casters
// (dropEmissiveCasters, ShadowGeometry.h: a lamp bulb around its own point light); collision takes every rigid
// triangle (glass included: you cannot walk through a glass block).
#pragma once
#include "BenchStreaming.h"
#include "ShadowGeometry.h"
#include "engine/render/Model.h"
#include "engine/data/Json.h"
#include <chrono>
#include <cstdio>
#include <stdexcept>
#include <string>

namespace aiverse::bench {

struct StreamedStaticGeometry {
    render::StaticShadowGeometry casters, collision;
    size_t casterModels = 0, collisionModels = 0, casterTriangles = 0, collisionTriangles = 0;
    double loadMs = 0;

    static bool caster(const Json& entry) { return entry.getBool("bake", true); }
    static bool collider(const Json& entry) { return entry.getBool("collide", caster(entry)); }

    // wantCasters: a bake / GI / Luma consumer exists; wantCollision: --walk.
    void load(const Json& config, const BenchStreaming& streaming, bool wantCasters, bool wantCollision) {
        if(!streaming.enabled || (!wantCasters && !wantCollision)) return;
        const auto t0 = std::chrono::steady_clock::now();
        for(const auto& entry : config["models"].items()) {
            const auto id = entry.getStr("id");
            if(!streaming.streamedModelIds.count(id)) continue;
            const bool cast = wantCasters && caster(entry), collide = wantCollision && collider(entry);
            if(!cast && !collide) continue;
            const auto it = streaming.content.find("model/" + id);
            if(it == streaming.content.end()) continue;
            const auto& item = it->second;
            auto model = render::loadModel(entry.getStr("path"), BenchStreaming::reader(streaming.root, entry.getStr("textureRoot")));
            if(!model) throw std::runtime_error("streamed geometry: cannot load " + entry.getStr("path"));
            auto each = [&](auto&& f) {
                if(item.instances.empty()) f(item.transform);
                else for(const auto& i : item.instances) f(i.world);
            };
            if(cast) dropEmissiveCasters(*model);
            if(cast) { each([&](const render::mat4& w) { appendShadowGeometry(casters, *model, w); }); ++casterModels; }
            if(collide) { each([&](const render::mat4& w) { appendCollisionGeometry(collision, *model, w); }); ++collisionModels; }
        }
        casterTriangles = casters.triangles.size(); collisionTriangles = collision.triangles.size();
        loadMs = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        if(casterModels || collisionModels)
            std::fprintf(stderr, "streamed static geometry: %zu caster models (%zu triangles), %zu collision models (%zu triangles), %.1f ms\n",
                         casterModels, casters.triangles.size(), collisionModels, collision.triangles.size(), loadMs);
    }
    // Moves the casters (their albedo surfaces re-based) into the start-up bake geometry.
    void appendCasters(render::StaticShadowGeometry& out) {
        const auto base = uint32_t(out.albedos.size());
        out.albedos.insert(out.albedos.end(), casters.albedos.begin(), casters.albedos.end());
        for(auto t : casters.triangles) { t.surface += base; out.triangles.push_back(t); }
        casters = render::StaticShadowGeometry{};
    }
    Json report() const {
        Json r = Json::object();
        r.set("casterModels", Json::number(int64_t(casterModels)));
        r.set("casterTriangles", Json::number(int64_t(casterTriangles)));
        r.set("collisionModels", Json::number(int64_t(collisionModels)));
        r.set("collisionTriangles", Json::number(int64_t(collisionTriangles)));
        r.set("loadMs", Json::number(loadMs));
        return r;
    }
};
}
