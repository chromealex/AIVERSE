// Bounded Metal / Vulkan compute GI for small, immutable triangle scenes.
// Independent opt-in backend; NEVER auto-enables in GiDynamicRuntime.
// Caller must invoke dispatch inside beginFrame/endFrame and OUTSIDE render passes.
// GPU BVH traversal writes the RGBA16F dynamic-only atlas. No GPU readback or CPU coefficients.
// In a real app, completion/failure must be paired with a GPU frame fence before
// claiming scheduler tickets complete; this prototype does NOT acknowledge them.
// The code is Fledge: engine/fledge/gi_card.fdg, called by engine/render/fledge/GiCard.cpp.
#pragma once
#include "GiGpuBvh.h"
#include "GiDynamicProbeTexture.h"
#include <array>
#include <cstdint>
#include <vector>

namespace nemi::render {

class GiGpuSmallScene {
public:
    static constexpr size_t kMaxTriangles = GiGpuBvh::kMaxTriangles;
    static constexpr size_t kMaxLights = 16;
    static constexpr size_t kMaxJobs = 32;
    static constexpr int kMaxSamples = 64;
#if defined(__EMSCRIPTEN__) && !defined(NEMI_WITH_WEBGPU)
    static constexpr bool kWebGpuKernel = false;
#else
    static constexpr bool kWebGpuKernel = true;
#endif

    struct DispatchResult {
        bool submitted = false;
        uint32_t probes = 0, samples = 0, triangles = 0, nodes = 0, lights = 0;
        uint64_t primaryRayBudget = 0, maximumTriangleTests = 0;
    };
    struct GeometryUploadStats {
        bool full=false;
        size_t bytes=0, regions=0;
    };
    GeometryUploadStats lastGeometryUpload() const { return geometryUpload_; }
    using GpuTri = GiGpuBvhTri;
    using GpuNode = GiGpuBvhNode;
    // Spot parameters are explicit so MSL and std430 SPIR-V see identical 64 B.
    struct GpuLamp { float4 posRadius{}, colorIntensity{}, spotDirectionOuter{}, spotInner{}; };
    struct GpuJob { uint32_t index = 0; float x = 0, y = 0, z = 0; };
    struct Uniforms {
        uint32_t triangles = 0, lights = 0, jobs = 0, samples = 0;
        float traceDistance = 0;
        uint32_t nodes = 0;
        float pad1 = 0, pad2 = 0;
        float4 sunDirectionIntensity{}; // xyz surface->sun, w intensity
        float4 sunColorSkyIntensity{};  // rgb sun radiance, w sky intensity
        float4 skyColor{};              // rgb sky radiance, w unused
    };
    static_assert(sizeof(GpuTri) == 64 && sizeof(GpuNode) == 48 && sizeof(GpuLamp) == 64 &&
                  sizeof(GpuJob) == 16 && sizeof(Uniforms) == 80);

    ~GiGpuSmallScene() { shutdown(); }
    GiGpuSmallScene() = default;
    GiGpuSmallScene(const GiGpuSmallScene&) = delete;
    GiGpuSmallScene& operator=(const GiGpuSmallScene&) = delete;

    // Backends: Metal, Vulkan and WebGPU (the GLSL text through the WGSL pack). The kernel writes
    // the atlas and is never read back, so WebGPU needs only resident compute (no ASYNCIFY).
    static bool backendSupported(const gfx::Device& device) {
        const auto backend=device.info().backend;
        if (backend==gfx::Backend::WebGPU) return kWebGpuKernel && device.supportsResidentCompute();
        return (backend==gfx::Backend::Metal || backend==gfx::Backend::Vulkan) && device.supportsCompute();
    }
    // False where there are no kernels: the CPU works the light out then (GiDynamicRuntime).
    bool initialize(gfx::Device& device, size_t probeCount);
    void shutdown();

    void collectRetirements();
    bool shutdownAfterGpuIdle();

    bool ready() const { return dev_ && compute_.valid() && atlas_.texture().valid(); }
    const GiDynamicProbeTexture& atlas() const { return atlas_; }
    uint64_t geometryRevision() const { return geometryRevision_; }
    size_t triangleCount() const { return triangleCount_; }
    size_t nodeCount() const { return nodeCount_; }
    size_t lightCount() const { return lightCount_; }
    const GiEnvironmentLight& environment() const { return environment_; }
    // CPU state only: the next dispatch snapshots the parameters as uniforms.
    // An in-flight GPU job keeps its old encoded values; the owning scheduler
    // invalidates its tickets independently on a changed environment.
    bool setEnvironment(GiEnvironmentLight value);

    // Publish only when a new scene geometry revision becomes visible.
    // This prototype CPU-builds a packed BVH for each bounded scene revision.
    // Large worlds still need incremental GPU chunk uploads, not full flattening.
    bool setGeometry(const GiChunkedGeometrySnapshot& snapshot, uint64_t revision);

    // Cache callers may reuse unchanged per-chunk BLAS and provide a packed
    // TLAS+BLAS packet. Must only run after the previous GPU fence completed.
    bool setPackedGeometry(const GiGpuBvh& bvh, uint64_t revision);

    bool setLights(std::vector<GiMovingLight> lights);

    DispatchResult dispatch(const std::vector<GiProbeTicket>& jobs, uint32_t samples, float traceDistance);
    // Zero the given atlas probes (recycled cells of a scrolling lattice):
    // the same kernel with zero samples writes zero coefficients. Own job
    // buffer; at most one clear per GPU frame (the buffer is rewritten).
    DispatchResult clear(const std::vector<uint32_t>& probes);

private:
    DispatchResult run(gfx::BufferHandle jobBuffer, const std::vector<GiProbeTicket>& jobs, uint32_t samples, float traceDistance);
    gfx::BufferHandle allocate(size_t size) const;
    void retireBuffer(gfx::BufferHandle& h);
    bool geometryUploadValid_=false;
    GpuResourceRetirement retirement_;
    gfx::Device* retirementDevice_=nullptr;
    gfx::Device* dev_=nullptr;
    gfx::ComputeHandle compute_{};
    gfx::BufferHandle triBuffer_{},nodeBuffer_{},lampBuffer_{},jobBuffer_{},clearBuffer_{};
    GiDynamicProbeTexture atlas_;
    size_t triangleCount_=0,nodeCount_=0,lightCount_=0;
    std::vector<GpuTri> lastTriangles_;
    std::vector<GpuNode> lastNodes_;
    GeometryUploadStats geometryUpload_{};
    size_t triCapacity_=0,nodeCapacity_=0;
    uint64_t geometryRevision_=0;
    GiEnvironmentLight environment_{};
};

} // namespace nemi::render
