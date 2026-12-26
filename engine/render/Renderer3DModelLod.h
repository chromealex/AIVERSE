// Model LOD selection settings of the forward renderer and their opt-in reports.
#pragma once
#include <array>
#include <cstdint>
#include <vector>

namespace aiverse::render {
class Renderer3D;

class ModelLodSettings {
public:
    // Debug exactly one selected editor model instance, not every entity.
    // This keeps the runtime default free of per-entity trace allocations.
    struct LodDebugSample {
        bool matched = false;
        uint64_t visibleNodes = 0, withChain = 0, withoutChain = 0;
        uint64_t shadowLimited = 0;
        std::array<uint64_t,4> levels{};
    };
    // Opt-in per-draw LOD report for every ModelDraw with a nonzero
    // persistentId (main camera, reset at beginScene): visible nodes per
    // selected level, nodes in a dithered transition and the triangles the
    // main camera pass submits for that draw (both meshes while fading).
    // Disables static render packet replay while on, like LOD diagnostics.
    struct ModelLodReportEntry {
        uint64_t persistentId = 0;
        uint32_t visibleNodes = 0, transitions = 0, withChain = 0;
        uint32_t maxChainLevels = 0;   // longest MeshDef::lods chain among the draw's nodes
        std::array<uint32_t,4> levels{};
        uint64_t cameraTriangles = 0;
    };
    bool modelLodEnabled() const { return modelLodEnabled_; }
    float modelLodScale() const { return modelLodScale_; }

private:
    friend class Renderer3D;   // the frame schedule and the public API
    uint64_t rigidHeroTriangleBudget_=0;
    float rigidHeroRadius_=0;
    bool modelLodEnabled_=true;
    uint64_t lodDebugTarget_ = 0;
    bool modelLodReportEnabled_ = false;
    std::vector<ModelLodReportEntry> modelLodReport_;
    bool lodDiagnosticsEnabled_ = false;
    LodDebugSample lodDebugSample_;
    float modelLodFadeWidth_=.15f;
    float modelLodScale_=1.f, shadowLodScale_=1.f, reflectionCullPixels_=0.f;
};

} // namespace aiverse::render
