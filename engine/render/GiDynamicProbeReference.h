// Bounded CPU reference for *dynamic bounced diffuse* GI.
// This is a lighting-only overlay; direct light and baked GI remain independent.
// Do not run a full-world bake on the render thread. The code is Fledge: engine/fledge/gi_bounce.fdg.
#pragma once
#include "GiUpdateScheduler.h"
#include "StaticDiffuseField.h"
#include "GiTraceGeometry.h"
#include "GiEnvironmentLight.h"
#include <functional>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace nemi::render {

struct GiMovingLight {
    uint64_t key = 0;     // stable external ID; does not change when light moves
    float3 position{};
    float3 color{1, 1, 1}; // linear RGB, never packed sRGB
    float radius = 4;
    float intensity = 1;
    // Optional spot cone. cosOuter <= -1.5 denotes omnidirectional point light.
    // Direction runs FROM the emitter toward illuminated surfaces, normalized.
    float3 direction{0,-1,0};
    float cosInner=-2, cosOuter=-2;
    bool spot() const { return cosOuter > -1.5f; }
};

struct GiDynamicCoefficient {
    // Each RGB row: {constant, x, y, z}; same L1 convention as StaticDiffuseProbe.
    std::array<float4, 3> irradiance{};
    float3 evaluate(float3 normal) const {
        const auto value = [&](const float4& c) {
            return std::max(0.0f, c.x + c.y * normal.x + c.z * normal.y + c.w * normal.z);
        };
        return {value(irradiance[0]), value(irradiance[1]), value(irradiance[2])};
    }
};

// CPU correctness reference and fallback for small volumes only. Single-threaded.
// Caller owns immutable BVH; rebake/rebuild it before publishing a new revision.
// Dynamic meshes require their own updated geometry snapshot (not handled here).
// In a production GPU path, the same scheduler tickets select bounded compute work.
class GiDynamicProbeReference {
public:
    struct Stats { size_t claimed=0, published=0, stale=0, primaryRays=0, visibilityRays=0; };

    void configure(float3 origin, float spacing, int nx, int ny, int nz,
                   int samples=32, float traceDistance=12) {
        if (samples < 8 || samples > 128 ||
            !std::isfinite(traceDistance) || traceDistance <= 0 || traceDistance > 1000)
            throw std::invalid_argument("invalid dynamic GI settings");
        scheduler_.configure(origin, spacing, nx, ny, nz);
        coeffs_.assign(scheduler_.size(), GiDynamicCoefficient{});
        sampleCount_ = samples;
        traceDistance_ = traceDistance;
        lights_.clear();
        environment_ = {};
        geometry_ = {};
        geometryRevision_ = 0;
    }

    GiUpdateScheduler& scheduler() { return scheduler_; }
    const GiUpdateScheduler& scheduler() const { return scheduler_; }
    const std::vector<GiDynamicCoefficient>& coefficients() const { return coeffs_; }
    const GiDynamicCoefficient& coefficient(uint32_t index) const { return coeffs_.at(index); }

    // Clear transport invalidated by world changes before shader sampling.
    // The caller first invalidates the corresponding scheduler tickets and
    // uploads these zero coefficients before rendering (including budget=0).
    void clearCoefficients(const std::vector<uint32_t>& ids) {
        for (uint32_t id:ids) coeffs_.at(id) = {};
    }
    void clearAllCoefficients() {
        std::fill(coeffs_.begin(), coeffs_.end(), GiDynamicCoefficient{});
    }

    const GiEnvironmentLight& environment() const { return environment_; }
    // Changes to distant sunlight or sky affect all probes, not only the
    // volume of one point/spot lamp. Dirty revisions retire in-flight tickets.
    // A caller must flush cleared coefficients to the GPU before sampling.
    bool setEnvironment(GiEnvironmentLight next,
                        std::vector<uint32_t>* cleared = nullptr) {
        if (!next.valid()) throw std::invalid_argument("invalid dynamic GI environment");
        if (next==environment_) return false;
        environment_=next;
        clearAllCoefficients();
        scheduler_.invalidateAll(GiDirtyReason::Environment);
        if (cleared)
            for (uint32_t i=0;i<coeffs_.size();++i) cleared->push_back(i);
        return true;
    }

    // A null BVH makes dynamic bounce zero, not "unchanged/stale".
    void setGeometry(const StaticShadowGeometry* geometry, uint64_t revision) {
        setTraceGeometry(GiTraceGeometryView::fromStatic(geometry), revision);
    }

    // New chunk snapshots and old monolithic BVH both implement GiTraceGeometryView.
    void setTraceGeometry(GiTraceGeometryView geometry, uint64_t revision) {
        if (geometry == geometry_ && revision == geometryRevision_) return;
        if (bool(geometry.source) != bool(geometry.query))
            throw std::invalid_argument("incomplete GI geometry view");
        geometry_ = geometry;
        geometryRevision_ = revision;
        // Light transport from the previous obstacle layout is now invalid.
        // Prefer a temporarily dark result to ghost light leaking through a removed wall.
        std::fill(coeffs_.begin(), coeffs_.end(), GiDynamicCoefficient{});
        if (!geometry_) scheduler_.resetClean();
        else scheduler_.invalidateAll(GiDirtyReason::Geometry);
    }

    // After the host has rebuilt the entire immutable BVH snapshot, local edits can
    // invalidate only probes whose primary/secondary rays could depend on the edit.
    // An initial/no-geometry snapshot must instead use setGeometry() (full reset).
    // `influenceRadius` is an optional larger safety margin; the conservative
    // minimum includes max probe tracing distance and the widest light radius.
    // The new geometry snapshot must stay alive until the next replacement.
    size_t setGeometryRegion(const StaticShadowGeometry* geometry, uint64_t revision,
                             GiBounds changed, float influenceRadius = 0,
                             std::vector<uint32_t>* cleared = nullptr) {
        return setTraceGeometryRegion(GiTraceGeometryView::fromStatic(geometry),
                                      revision, changed, influenceRadius, cleared);
    }

    size_t setTraceGeometryRegion(GiTraceGeometryView geometry, uint64_t revision,
                                  GiBounds changed, float influenceRadius = 0,
                                  std::vector<uint32_t>* cleared = nullptr) {
        if (!geometry || !geometry_)
            throw std::logic_error("regional GI geometry requires both snapshots");
        if (geometry == geometry_ && revision == geometryRevision_) return 0;
        float radius = traceDistance_;
        for (const auto& source : lights_) radius = std::max(radius, traceDistance_ + source.radius);
        radius = std::max(radius, influenceRadius);
        std::vector<uint32_t> affected;
        // A failed invalidation must not replace the previously valid ray-query snapshot.
        scheduler_.invalidate(changed, GiDirtyReason::Geometry, radius, &affected);
        geometry_ = geometry;
        geometryRevision_ = revision;
        for (auto id : affected) {
            coeffs_[id] = {};
            if (cleared) cleared->push_back(id);
        }
        return affected.size();
    }

    // Must be called after ECS light-change barrier with a stable key per source.
    // Only changed/new/removed light volumes are invalidated, expanded by traceDistance
    // to account for light -> surface -> probe transport rather than direct light alone.
    void setLights(std::vector<GiMovingLight> current,
                   std::vector<uint32_t>* cleared = nullptr);

    // Budget controls number of probes rebuilt, not their light count or shader pixels.
    // Zero budget is a no-op. Caller must publish the independent dynamic texture after
    // receiving new coefficients; CPU publication here does not touch GPU state.
    Stats update(size_t probeBudget, float3 camera, std::vector<uint32_t>* published = nullptr,
                 const std::function<float(float3)>& attention = {});

private:
    // Probes that a light no longer reaches as before go dark at once: it must not go on shining while the budget of the next frames
    // catches up. The host uploads these ids.
    GiUpdateScheduler scheduler_;
    std::vector<GiDynamicCoefficient> coeffs_;
    std::vector<GiMovingLight> lights_;
    GiEnvironmentLight environment_{};
    GiTraceGeometryView geometry_{};
    uint64_t geometryRevision_ = 0;
    int sampleCount_ = 32;
    float traceDistance_ = 12;
};

} // namespace nemi::render
