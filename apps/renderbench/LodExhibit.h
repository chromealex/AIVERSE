// LOD gallery exhibit for renderbench recipes (museum hall 5, tools/renderbench/museum_rooms/lod_gallery.py):
// rows of identical high-poly models with autoLOD chains (offline tools/models/autolod.py or the
// renderer's runtime autoLOD), one without LOD for comparison, and STRATA copies drawn by the
// recipe's GeometryScene. Presentation only: loads each asset once, draws one ModelDraw per object
// (persistentId = object index + kIdBase) and reports, per frame, what the renderer selected:
// Renderer3D::modelLodReport (levels, dithered transitions, main-camera triangles) and
// GeometryScene::instanceFrames (STRATA cluster frontier). The LOD-levels view is the shared
// renderer debug view (Renderer3D::kStudioDebugLodLevels); key L toggles it in --walk, cameras
// listed in "levelsCameras" use it for stills. A small swatch legend is drawn in front of the camera.
// Data: recipe "lodExhibit" or museum.halls[].data.lodExhibit.
#pragma once
#include "engine/render/GeometryScene.h"
#include "engine/render/Renderer3D.h"
#include "engine/platform/Platform.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <cmath>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace aiverse::bench {
struct LodExhibit {
    static constexpr uint64_t kIdBase = 0x4C4F4400000000ull;   // "LOD" + object index
    struct Object {
        std::string id, kind, column, path;
        double distance = 0;
        render::mat4 world;
        const render::Model* model = nullptr;
        uint64_t persistentId = 0, sourceTriangles = 0;
    };
    std::map<std::string,std::unique_ptr<render::Model>> models;
    std::vector<Object> objects;
    std::vector<std::string> strataIds, levelsCameras;
    Json assets = Json::object(), samples = Json::array();
    std::string source;
    bool enabled = false, levelsView = false, cameraLevels = false;
    int sampleFrame = 0;

    static const Json* find(const Json& config) {
        if (config.has("lodExhibit")) return &config["lodExhibit"];
        for (const auto& hall : config["museum"]["halls"].items())
            if (hall["data"].has("lodExhibit")) return &hall["data"]["lodExhibit"];
        return nullptr;
    }
    static uint64_t nodeTriangles(const render::Model& m) {
        uint64_t n = 0;
        for (const auto& node : m.nodes) if (node.mesh >= 0)
            for (const auto& p : m.meshes[size_t(node.mesh)].primitives) n += p.indexCount / 3;
        return n;
    }
    // Triangles per LOD level (0 = base meshes, k = every node's lods[k-1], or its last level).
    static Json chainTriangles(const render::Model& m) {
        size_t levels = 0;
        for (const auto& node : m.nodes) if (node.mesh >= 0) levels = std::max(levels, m.meshes[size_t(node.mesh)].lods.size());
        Json out = Json::array();
        for (size_t level = 0; level <= levels; ++level) {
            uint64_t n = 0;
            for (const auto& node : m.nodes) {
                if (node.mesh < 0) continue;
                const auto& base = m.meshes[size_t(node.mesh)];
                int mesh = node.mesh;
                if (level > 0 && !base.lods.empty()) mesh = base.lods[std::min(level, base.lods.size()) - 1].mesh;
                for (const auto& p : m.meshes[size_t(mesh)].primitives) n += p.indexCount / 3;
            }
            out.push(Json::number(int64_t(n)));
        }
        return out;
    }

    void load(gfx::Device& d, const Json& config, Json& report) {
        const Json* ex = find(config);
        if (!ex) return;
        source = ex->getStr("lodSource", "runtime");
        for (const auto& id : (*ex)["strataIds"].items()) strataIds.push_back(id.str());
        for (const auto& c : (*ex)["levelsCameras"].items()) levelsCameras.push_back(c.str());
        constexpr float deg = 0.0174532925199433f;
        for (const auto& o : (*ex)["objects"].items()) {
            Object obj;
            obj.id = o.getStr("id"); obj.kind = o.getStr("kind"); obj.column = o.getStr("column");
            obj.path = o.getStr("model"); obj.distance = o["distance"].toDouble(0);
            const auto& p = o["position"];
            if (!p.isArray() || p.size() != 3 || obj.path.empty()) throw std::runtime_error("lodExhibit: object needs model and position");
            obj.world = render::mat4::translate({float(p[0].toDouble()), float(p[1].toDouble()), float(p[2].toDouble())}) *
                        render::mat4::rotateY(float(o["yawDegrees"].toDouble(0)) * deg);
            auto& model = models[obj.path];
            if (!model) {
                std::vector<std::string> warnings;
                model = render::loadModel(obj.path, platform::readContentFile, &warnings);
                for (const auto& w : warnings) std::fprintf(stderr, "lodExhibit %s: %s\n", obj.path.c_str(), w.c_str());
                if (!render::uploadModel(d, *model)) throw std::runtime_error("lodExhibit: upload failed: " + obj.path);
                Json a = Json::object();
                a.set("triangles", Json::number(int64_t(nodeTriangles(*model))));
                a.set("lodTriangles", chainTriangles(*model));   // after upload: includes runtime autoLOD
                assets.set(obj.path, a);
            }
            obj.model = model.get();
            obj.sourceTriangles = nodeTriangles(*model);
            obj.persistentId = kIdBase + objects.size();
            objects.push_back(std::move(obj));
        }
        enabled = !objects.empty() || !strataIds.empty();
        Json r = Json::object();
        r.set("objects", Json::number(int64_t(objects.size())));
        r.set("strataObjects", Json::number(int64_t(strataIds.size())));
        r.set("lodSource", Json::string(source));
        r.set("assets", assets);
        report.set("lodExhibit", r);
    }
    void toggle() { levelsView = !levelsView; }
    // Before beginScene: the shared LOD-levels view for L / listed still cameras.
    void apply(render::Renderer3D& r, const std::string& cameraName) {
        if (!enabled) return;
        cameraLevels = std::find(levelsCameras.begin(), levelsCameras.end(), cameraName) != levelsCameras.end();
        const bool on = levelsView || cameraLevels;
        if (on) r.setStudioDebugMode(render::Renderer3D::kStudioDebugLodLevels);
        else if (r.studioDebugMode() == render::Renderer3D::kStudioDebugLodLevels) r.setStudioDebugMode(0);
    }
    void draw(render::Renderer3D& r) const {
        for (const auto& o : objects) {
            render::ModelDraw md; md.model = o.model; md.world = o.world; md.persistentId = o.persistentId;
            r.drawModel(md);
        }
    }
    // Swatch legend (LOD0..LOD4+) at the lower left of the view, while the levels view is on.
    void overlay(render::Renderer3D& r, const render::Camera& cam, int width, int height) const {
        if (!enabled || !(levelsView || cameraLevels) || width <= 0 || height <= 0) return;
        const render::float3 eye = cam.eye();
        const render::float3 fwd = render::normalize(cam.target - eye);
        render::float3 right = render::cross(fwd, render::float3{0, 1, 0});
        if (render::dot(right, right) < 1e-8f) return;
        right = render::normalize(right);
        const render::float3 up = render::cross(right, fwd);
        const float dist = std::max(cam.zNear * 4.f, 0.25f);
        const float halfH = dist * std::tan(cam.fovY * 0.5f), halfW = halfH * float(width) / float(height);
        const float s = halfH * 0.05f;
        for (int k = 0; k < 5; ++k) {
            const render::float3 c = render::Renderer3D::lodDebugColor(float(k));
            const auto q = [](float v) { return uint32_t(std::lround(std::clamp(v, 0.f, 1.f) * 255.f)); };
            const uint32_t rgba = q(c.x) | (q(c.y) << 8) | (q(c.z) << 16) | (255u << 24);
            const render::float3 o = eye + fwd * dist + right * (-halfW + s * 1.2f) + up * (-halfH + s * (1.2f + 1.4f * float(4 - k)));
            const render::float3 a = o, b = o + right * (s * 2.2f), cc = o + right * (s * 2.2f) + up * s, dd = o + up * s;
            r.triangle(a, b, cc, rgba); r.triangle(a, cc, dd, rgba);
        }
    }
    // Per-frame LOD state of every exhibit object (call after the scene was drawn).
    Json frame(const render::Renderer3D& r, const render::GeometryScene* scene) const {
        Json out = Json::array();
        const auto& report = r.modelLodReport();
        for (const auto& o : objects) {
            Json j = Json::object();
            j.set("id", Json::string(o.id)); j.set("kind", Json::string(o.kind));
            j.set("sourceTriangles", Json::number(int64_t(o.sourceTriangles)));
            const render::Renderer3D::ModelLodReportEntry* e = nullptr;
            for (const auto& entry : report) if (entry.persistentId == o.persistentId) { e = &entry; break; }
            j.set("visible", Json::fromBool(e && e->visibleNodes > 0));
            if (e && e->visibleNodes > 0) {
                int level = 0;
                for (int k = 3; k >= 0; --k) if (e->levels[size_t(k)]) { level = k; break; }
                Json levels = Json::array(); for (auto n : e->levels) levels.push(Json::number(int64_t(n)));
                j.set("level", Json::number(int64_t(level)));
                j.set("levels", levels);
                j.set("transition", Json::fromBool(e->transitions > 0));
                j.set("chainLevels", Json::number(int64_t(e->maxChainLevels)));
                j.set("triangles", Json::number(int64_t(e->cameraTriangles)));
            } else j.set("triangles", Json::number(int64_t(0)));
            out.push(std::move(j));
        }
        if (scene) for (const auto& f : scene->instanceFrames()) {
            if (std::find(strataIds.begin(), strataIds.end(), f.id) == strataIds.end()) continue;
            Json j = Json::object();
            j.set("id", Json::string(f.id)); j.set("kind", Json::string("strata"));
            j.set("strataRoute", Json::fromBool(f.strata));
            j.set("triangles", Json::number(int64_t(f.triangles)));
            j.set("sourceTriangles", Json::number(int64_t(f.sourceTriangles)));
            j.set("clusters", Json::number(int64_t(f.depth.clusters)));
            j.set("level", Json::number(f.depth.meanCoarseness, 3));       // 0 = finest clusters
            j.set("maxCoarseness", Json::number(int64_t(f.depth.maxCoarseness)));
            j.set("minDepth", Json::number(int64_t(f.depth.minDepth)));
            j.set("maxDepth", Json::number(int64_t(f.depth.maxDepth)));
            j.set("hierarchyDepth", Json::number(int64_t(f.depth.hierarchyDepth)));
            out.push(std::move(j));
        }
        return out;
    }
    // Walk / tour / preview: a bounded timeline (every 30th frame) instead of per-frame rows.
    void sample(const render::Renderer3D& r, const render::GeometryScene* scene, render::float3 eye, double seconds) {
        if (!enabled || (sampleFrame++ % 30) != 0 || samples.size() >= 2000) return;
        Json s = Json::object();
        s.set("seconds", Json::number(seconds, 3));
        Json e = Json::array(); for (float v : {eye.x, eye.y, eye.z}) e.push(Json::number(double(v), 3));
        s.set("eye", e);
        s.set("levelsView", Json::fromBool(levelsView));
        s.set("objects", frame(r, scene));
        samples.push(std::move(s));
    }
    void release(gfx::Device& d) {
        for (auto& [path, model] : models) if (model) render::releaseModel(d, *model);
        models.clear(); objects.clear();
    }
};
}
