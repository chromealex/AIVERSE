// Ray tracing side of the forward renderer: collects the frame's sources and poses into RtScene and publishes the tables
// the reflection rays read.
#pragma once
#include "Renderer3DItems.h"
#include "../gfx/Gfx.h"
#include <cstdint>
#include <functional>
#include <memory>
#include <vector>
#include <map>
#include <string>
#include <unordered_map>

namespace aiverse::render {
class Renderer3D;

class RayTracingPass {
public:
    // Every TLAS instance of the last render() with its source (rt/phantoms diagnostics): row (TLAS custom index =
    // RtScene userId; the RT debug views colour row r with rtDebugInstanceColor(r)), model path / node / mesh /
    // material names, why it was added (RtSourceOrigin), mask and world bounds. Valid while the drawn models live.
    struct RtInstanceInfo {
        uint32_t row = 0;
        uint64_t objectId = 0;
        std::string origin, model, node, mesh, material;
        uint8_t mask = 0;
        bool deforming = false, transparent = false;
        float boundsMin[3] = {0, 0, 0}, boundsMax[3] = {0, 0, 0};   // world, from the object-space source bounds
        uint32_t triangles = 0;
    };
    // Custom renderers (terrain, voxel chunks, planets...): a provider is called once per frame,
    // only while the RT scene is on, right before the TLAS build; it adds its sources with
    // addRayTracingSource (frame-scoped). Registered once; removeRayTracingProvider before the
    // provider's owner dies. Zero cost while RT is off. See docs/rt-dynamic-geometry.md.
    using RtSourceProvider = std::function<void(Renderer3D&)>;
    struct RtRegisteredObject { const Model* model = nullptr; const Mesh* mesh = nullptr; mat4 world; };
    void drawObjects(std::vector<rt::RtDrawObject>& out) const;
    std::vector<RtInstanceInfo> instanceInfo() const;
    bool setScene(Renderer3D& r, bool enabled);
    void addSource(Renderer3D& r, const RtSourceItem& item,bool includeAutomatic=true);
    void registerModel(uint64_t objectId, const Model* model, const mat4& world);
    void registerMesh(uint64_t objectId, const Mesh* mesh, const mat4& world);
    void updateScene(Renderer3D& r);
    bool prepareReflections(Renderer3D& r, PostProcess* post);
    bool publishReflections(Renderer3D& r, PostProcess* post);   // true = a traced scene was published
    void releaseReflections(Renderer3D& r);
    void refreshReflectionLights(Renderer3D& r, PostProcess* post);
    bool updatePose(Renderer3D& r, RtSourceItem& item);
    void beginFrame();        // beginScene: RT sources + pose jobs of this scene
    void releaseDeform(Renderer3D& r);     // shutdown / scene off: pose buffers and the deform kernel
    void collectModel(Renderer3D& r, const ModelDraw& d, bool deformableStream, bool transient = false, bool automatic = false);
    void collectMesh(Renderer3D& r, const Mesh& mesh, const mat4& world, uint64_t objectId, bool transparent, float4 tint, bool automatic = false);
    void applyEnvironment(Renderer3D& r);   // AIVERSE_RT_SCENE / AIVERSE_RT_DEBUG (any app, at init)
    void drawDebug(gfx::Device& dev, int width, int height);
    const std::shared_ptr<RtScene>& scene() const { return rtScene_; }
    const std::map<uint64_t, RtSourceProvider>& providers() const { return rtProviders_; }
    const std::unordered_map<uint64_t, RtRegisteredObject>& registeredObjects() const { return rtRegistered_; }
    const bool& providersCalled() const { return rtProvidersCalled_; }
    void noteProvidersCalled() { rtProvidersCalled_ = true; }
    bool rtReflectionsFrame() const { return rtReflectionsFrame_; }

private:
    friend class Renderer3D;   // the frame schedule and the public API
    // Opt-in ray tracing scene (RtScene.cpp); null = off, zero cost.
    std::shared_ptr<RtScene> rtScene_;
    RtDebugView rtDebugView_{};
    // RT reflections (RtReflections.h): scene switched on for the post chain, tables, frame resources.
    bool rtSceneForReflections_ = false;
    bool rtReflectionsFrame_ = false;   // this frame publishes a traced scene to the post chain
    std::shared_ptr<rt::RtSceneTables> rtTables_;   // shared_ptr: complete type only in Renderer3DRayTracing.cpp
    std::shared_ptr<RtFrameResources> rtFrame_;
    std::unordered_map<uint64_t, RtRegisteredObject> rtRegistered_;
    float rtDistance_ = 64.0f;
    bool rtWholeScene_ = false;
    bool rtFoliage_ = false;
    uint32_t rtMaxRefits_ = 32, rtRefitInterval_ = 8, rtRebuildAfter_ = 120;
    float rtRefitDistance_ = 16.0f;
    std::shared_ptr<RtDeform> rtDeform_;                 // created with the RT scene
    std::map<uint64_t, RtSourceProvider> rtProviders_;
    bool rtProvidersCalled_ = false;                     // once per scene (render() may run twice)
    std::unordered_map<const Model*, uint32_t> rtPoseOrdinals_;   // per frame: draws without persistentId
};

} // namespace aiverse::render
