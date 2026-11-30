// Recipe "terra": TerraWeave forest (individual Arbor trees, LOD + impostors) and Horizon HLOD (far terrain and
// forest canopy out to ~6 km) around an authored scene, from the engine's own manifest factories
// (world::forestSceneFromManifest / horizonSceneFromManifest, the same blocks a WorldScene reads). No genre
// or museum code: the host only supplies the landscape the two engine scenes stand on.
//
//   "terra": {
//     "nearGround": {"file": "terra-near.bin", "rings": R, "angles": A, "stepM": s},   // authored ground, polar
//     "terrain": {"seed", "baseHeightCm", "reliefCm", "basePeriodCm", "octaves"},       // engine heightAtCm
//     "peaks": [{"xCm","zCm","radiusXcm","radiusZcm","heightCm","shearPermille","morphology"}],  // TerraWeaveAlpine
//     "blendM": 600,                       // authored rim -> mountains transition width
//     "terraweaveForest": {...}, "terraweaveHorizon": {...}                       // engine manifest blocks
//   }
//
// The authored ground (a polar height grid around the origin, float32 metres, ring-major) owns the near terrain:
// Horizon removes its proxy ground there and welds to it; beyond the last ring the height blends into the
// engine's alpine massifs. AIVERSE_TERRA=0 disables (before/after captures).
#pragma once
#ifdef AIVERSE_BENCH_TERRA
#include "engine/world/TerraWeaveForestManifest.h"
#include "engine/world/TerraWeaveHorizonManifest.h"
#include "engine/world/TerraWeaveAlpine.h"
#include "engine/world/TerraWeaveExclusions.h"
#include "engine/data/Json.h"
#include "engine/render/Renderer3D.h"
#include <chrono>
#include <cmath>
#include <thread>
#include <cstdio>
#include <cstring>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace aiverse::bench {

struct BenchTerra {
    bool enabled = false;
    std::unique_ptr<terraweave::TerraWeaveForestScene> forest;
    std::unique_ptr<terraweave::TerraWeaveHorizonScene> horizon;
    bool forestUploaded = false;
    std::shared_ptr<const terraweave::HorizonSurfaceSources> surface;   // what Horizon bakes from (diagnostics)
    std::optional<std::chrono::steady_clock::time_point> started;
    bool horizonLogged = false, forestLogged = false, timeoutLogged = false;

    // CPU, owner thread, before the first update. read: content file reader of the scene.
    void configure(const Json& config, const std::function<bool(const std::string&, std::string&)>& read) {
        const Json& t = config["terra"];
        if(!t.isObject()) return;
        if(const char* e = std::getenv("AIVERSE_TERRA"); e && std::string(e) == "0") return;
        auto land = std::make_shared<Land>();
        const Json& near = t["nearGround"];
        if(near.isObject()) {
            std::string bytes;
            if(!read(near.getStr("file"), bytes)) throw std::runtime_error("terra: cannot read nearGround " + near.getStr("file"));
            land->rings = int(near.getInt("rings")); land->angles = int(near.getInt("angles"));
            land->stepM = float(near["stepM"].toDouble(2));
            if(land->rings < 2 || land->angles < 8 || bytes.size() != size_t(land->rings) * size_t(land->angles) * 4)
                throw std::runtime_error("terra: nearGround size mismatch");
            land->h.resize(size_t(land->rings) * size_t(land->angles));
            std::memcpy(land->h.data(), bytes.data(), bytes.size());
        }
        const Json& tr = t["terrain"];
        land->terrain.seed = uint64_t(tr.getInt("seed", 7));
        land->terrain.baseHeightCm = int32_t(tr.getInt("baseHeightCm", 0));
        land->terrain.reliefCm = int32_t(tr.getInt("reliefCm", 4000));
        land->terrain.basePeriodCm = int32_t(tr.getInt("basePeriodCm", 64000));
        land->terrain.octaves = uint32_t(tr.getInt("octaves", 6));
        for(const auto& p : t["peaks"].items()) {
            terraweave::AlpinePeak k{p.getInt("xCm"), p.getInt("zCm"), int32_t(p.getInt("radiusXcm", 60000)),
                                     int32_t(p.getInt("radiusZcm", 80000)), int32_t(p.getInt("heightCm", 80000)),
                                     int32_t(p.getInt("shearPermille", 0))};
            const auto m = p.getStr("morphology", "cragged_massif");
            k.morphology = m == "ridged_massif" ? terraweave::AlpineMorphology::RidgedMassif
                         : m == "legacy" ? terraweave::AlpineMorphology::LegacyCone : terraweave::AlpineMorphology::CraggedMassif;
            land->peaks.push_back(k);
        }
        land->blendM = float(t["blendM"].toDouble(600));
        try { for(int64_t r : {0LL, 40000LL, 200000LL, 600000LL}) (void)land->heightCm(r, -r / 2); }   // engine limits fail here,
        catch(const std::exception& e) { throw std::runtime_error(std::string("terra: invalid landscape: ") + e.what()); }   // not in a worker
        forest = world::forestSceneFromManifest(t, read);
        horizon = world::horizonSceneFromManifest(t, forest.get(), read);
        const auto height = [land](int64_t x, int64_t z) { return land->heightCm(x, z); };
        if(forest) forest->setLandscapeSources(height, nullptr);
        if(horizon) {
            auto s = std::make_shared<terraweave::HorizonSurfaceSources>();
            s->heightAtCm = height;
            const double ownR = land->ownedRadiusM() * 100.0;
            s->ownsNearTerrainRect = [ownR](int64_t x0, int64_t z0, int64_t x1, int64_t z1) {
                const double ax = double(std::max(std::llabs(x0), std::llabs(x1))), az = double(std::max(std::llabs(z0), std::llabs(z1)));
                return ownR > 0 && std::hypot(ax, az) < ownR;   // every corner inside the authored ground
            };
            s->nearGroundHeightAtCm = [land](int64_t x, int64_t z) -> std::optional<int32_t> {
                if(!land->inside(x, z)) return std::nullopt;
                return land->heightCm(x, z);
            };
            surface = s;
            horizon->setSurfaceSources(std::move(s));
        }
        enabled = forest || horizon;
        if(enabled) std::fprintf(stderr, "[terra] forest %s, horizon %s, %zu peaks, authored ground %.0f m\n",
                                 forest ? "on" : "off", horizon ? "on" : "off", land->peaks.size(), land->ownedRadiusM());
    }

    // Device thread, every frame before scene submission. eye in metres.
    void update(gfx::Device& d, render::float3 eye) {
        if(!enabled) return;
        const terraweave::ForestCameraCm cam{int64_t(std::llround(double(eye.x) * 100.0)), int64_t(std::llround(double(eye.z) * 100.0))};
        if(forest) {
            forest->streamAt(cam);
            if(!forestUploaded || forest->pendingRootUploads()) {
                if(!forest->uploadModels(d)) throw std::runtime_error("terra: forest model upload failed");
                forestUploaded = true;
            }
        }
        if(horizon) horizon->update(d, cam);
        if(!started) started = std::chrono::steady_clock::now();
        const double t = std::chrono::duration<double>(std::chrono::steady_clock::now() - *started).count();
        if(horizon && !horizonLogged && horizon->ready()) { horizonLogged = true; std::fprintf(stderr, "[terra] horizon ready after %.1f s\n", t); }
        if(forest && !forestLogged && forest->stats().instances > 0) {
            forestLogged = true; std::fprintf(stderr, "[terra] forest: %zu trees after %.1f s\n", forest->stats().instances, t); }
        if(!timeoutLogged && t > 60 && (!horizonLogged || !forestLogged)) {
            timeoutLogged = true;
            std::fprintf(stderr, "[terra] after 60 s: horizon %s (preparing %zu), forest %zu trees (preparing %zu, chunks %zu)\n",
                         horizon && horizon->ready() ? "ready" : "not ready", horizon ? horizon->runtimeStats().preparing : size_t(0),
                         forest ? forest->stats().instances : size_t(0), forest ? forest->stats().preparing : size_t(0),
                         forest ? forest->stats().chunks : size_t(0));
        }
    }

    void draw(render::Renderer3D& r) const {
        if(!enabled) return;
        if(forest && forestUploaded) forest->submit(r, {});
        if(horizon && horizon->ready()) horizon->submit(r, {});
    }

    void release(gfx::Device& d) {
        if(forest) { forest->shutdownAsync(); if(forestUploaded) forest->releaseModels(d); }
        if(horizon) horizon->shutdown(d);
        forest.reset(); horizon.reset(); forestUploaded = false; enabled = false;
    }

private:
    struct Land {
        int rings = 0, angles = 0; float stepM = 2, blendM = 600;
        std::vector<float> h;                       // ring-major: h[ring * angles + angle], metres
        terraweave::TerrainSettings terrain;
        std::vector<terraweave::AlpinePeak> peaks;
        double ownedRadiusM() const { return rings > 1 ? double(rings - 1) * stepM : 0.0; }
        bool inside(int64_t x, int64_t z) const { return rings > 1 && std::hypot(double(x), double(z)) * 0.01 <= ownedRadiusM(); }
        float polar(double r, double a) const {     // bilinear in (ring, angle), angle wraps
            const double fr = std::clamp(r / stepM, 0.0, double(rings - 1)), fa = a / (2 * M_PI) * angles;
            const int r0 = std::min(int(fr), rings - 2); const double tr = fr - r0;
            const int a0 = int(std::floor(fa)); const double ta = fa - a0;
            auto at = [&](int ri, int ai) { ai %= angles; if(ai < 0) ai += angles; return double(h[size_t(ri) * size_t(angles) + size_t(ai)]); };
            const double lo = at(r0, a0) * (1 - ta) + at(r0, a0 + 1) * ta, hi = at(r0 + 1, a0) * (1 - ta) + at(r0 + 1, a0 + 1) * ta;
            return float(lo * (1 - tr) + hi * tr);
        }
        int32_t heightCm(int64_t x, int64_t z) const {
            const double xm = double(x) * 0.01, zm = double(z) * 0.01, r = std::hypot(xm, zm);
            double a = std::atan2(zm, xm); if(a < 0) a += 2 * M_PI;
            const double far = double(terraweave::alpineHeightCm(terrain, peaks, x, z)) * 0.01;
            if(rings < 2) return int32_t(std::llround(far * 100.0));
            const double own = ownedRadiusM();
            if(r <= own) return int32_t(std::llround(double(polar(r, a)) * 100.0));
            double s = std::clamp((r - own) / std::max(1.0, double(blendM)), 0.0, 1.0); s = s * s * (3 - 2 * s);
            return int32_t(std::llround((double(polar(own, a)) * (1 - s) + far * s) * 100.0));
        }
    };
};

}  // namespace aiverse::bench
#endif
