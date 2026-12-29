#include "engine/render/LumaWeaveScreenMetal.h"
#include "engine/render/LumaWeaveDdgiHost.h"
#include "engine/render/LumaWeaveHybridNativeQuery.h"
#include "engine/render/LumaWeaveHybridMaterialQuery.h"
#include "engine/render/LumaWeaveHybridEvidenceConvert.h"
#include "engine/render/LumaWeaveHybridEvidenceFusion.h"
#include "engine/render/LumaWeaveHybridCoordinator.h"
#include "engine/render/LumaWeaveHybridStreamingDepth.h"
#include "engine/render/LumaWeaveHybridDepthPass.h"
#include "engine/render/LumaWeaveHybridAtlasPack.h"
#include "engine/render/LumaWeaveHybridResolve.h"
#include "engine/render/LumaWeaveHybridComposite.h"
#include "engine/render/LumaWeaveHybridLightingDispatch.h"
#include "engine/render/LumaWeaveHybridNativeBatch.h"
#include "engine/render/LumaWeaveHybridAoAlphaGather.h"
#include "engine/render/LumaWeaveHybridAoRegionalArena.h"
#include "engine/render/LumaWeaveHybridAoInstanceBuild.h"
#include "engine/render/LumaWeaveHybridAoGpuMorton.h"
#include "engine/render/LumaWeaveHybridAoGpuBuild.h"
#include "engine/render/LumaWeaveHybridAoQuality.h"
#include "engine/render/LumaWeaveHybridAoRays.h"
#include "engine/render/LumaWeaveHybridAoReceivers.h"
#include "engine/render/LumaWeaveHybridAoWeighted.h"
#include "engine/render/LumaWeaveHybridAoTemporal.h"
#include "engine/render/LumaWeaveHybridAoPoseHistoryBounds.h"
#include "engine/render/LumaWeaveHybridAoComposite.h"
#include "engine/render/LumaWeaveHybridAoRigidMotion.h"
#include "engine/render/LumaWeaveHybridAoNativeOpaqueValidation.h"
#include "engine/render/LumaWeaveHybridAoNativeOpaqueValidity.h"
#include "engine/render/LumaWeaveHybridAoNativeOpaquePlan.h"
#include "engine/render/LumaWeaveHybridAoNativeAssist.h"
#include "engine/render/LumaWeaveHybridAoNativeDiagnostic.h"
#if __has_include("engine/fledge/x_kern_game.fdg")
#define NEW 1
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#endif
#include "engine/compute/shaders/generated/all.h"
#include "kern_names.h"
#include <random>
#include <functional>
#include "trace_device.h"
using namespace nemi;
using namespace nemi::render;
using namespace nemi::render::hybrid;
static std::mt19937 r;
static uint32_t below(uint32_t n) { return uint32_t(r() % n); }
struct Card : TraceDevice {
    bool compute = true, format = true, image = true;
    int blocks = 8, textures = 8;
    gfx::DeviceInfo own = TraceDevice::about;
    gfx::TextureTableCaps caps{};
    std::string last;
    const gfx::DeviceInfo& info() const override { return own; }
    bool supportsCompute() const override { return compute; }
    bool supports(gfx::PixelFormat) const override { return format; }
    bool supportsStorageTexture(gfx::PixelFormat, gfx::TextureDimension) const override { return image; }
    bool supportsGlesComputeResources(uint32_t b, uint32_t t) const override { return int(b) <= blocks && int(t) <= textures; }
    gfx::TextureTableCaps textureTableCaps() const override { return caps; }
    gfx::ComputeHandle createCompute(const gfx::ComputeDesc& d) override {
        std::string a = d.msl ? d.msl : "", b = d.glsl ? d.glsl : "", c;
        if (d.vulkanLayout == gfx::VulkanComputeLayout::TextureResourcesRayQuery) {
            const uint32_t n = d.textureTableCapacity;
#ifndef NEW
            if (a == hybridAoNativeOpaqueQueryMetal && b == hybridAoNativeOpaqueQueryGLSL) a = "m opaque 0", b = "g opaque 0";
            else if (a == hybridNativeMetal && b == hybridNativeGLSL) a = "m native 0", b = "g native 0";
            else if (a == hybridMaterialQueryMetal(n) && b == hybridMaterialQueryGLSL(n)) a = "m material " + std::to_string(n), b = "g material " + std::to_string(n);
#endif
        }
        c = a.size() < 40 ? a + "/" + b : std::to_string(std::hash<std::string>()(a)) + "/" + std::to_string(std::hash<std::string>()(b));
        last = c + "|" + (d.label ? d.label : "-") + "|" + std::to_string(int(d.vulkanLayout)) + " " + std::to_string(d.localSizeX) + " " + std::to_string(d.localSizeY) + " " + std::to_string(d.sampledTextureSlots) + " " + std::to_string(d.storageUniformSlots) + " " + std::to_string(d.textureTableCapacity) + " " + std::to_string(d.glesPortable) + " " + std::to_string(d.glesBufferMask) + " " + std::to_string(d.glesSampledMask) + " " + std::to_string(d.glesRgba16fOutput) + " " + std::to_string(d.writesVertexInput);
        return {good() ? ++made : 0};
    }
};
#ifndef NEW
enum { Expand = 8, Refit, ShadedState, Alpha, AlphaState, Relief, ReliefState, Land, LandState, Scan };
#include "kern_made.h"
static gfx::ComputeHandle old(gfx::Device& d, int set, int which, uint32_t t) {
    if (set == 0) switch (which) {
        case 0: return createHybridAoReceivers(d); case 1: return createHybridAoRays(d); case 8: return createHybridAoWeighted(d); case 9: return createHybridAoTemporal(d);
        case 10: return createHybridAoPoseHistoryBounds(d); case 11: return createHybridAoRigidMotion(d);
        default: return createHybridAoSoftwareTrace(d, (which - 2) & 1, (which - 2) & 6, (which - 2) & 4); }
    if (set == 1) switch (which) {
        case 0: return createHybridAoGpuBuild(d, true); case 1: return createHybridAoGpuBuild(d, false); case 2: return createHybridAoGpuAlphaGather(d); case 3: return createHybridAoGpuTop(d);
        case 4: return createHybridAoGpuInstanceLeaves(d); case 5: return createHybridAoGpuMorton(d, HybridAoGpuMortonPass::Keys); case 6: return createHybridAoGpuMorton(d, HybridAoGpuMortonPass::Merge);
        case 7: return createHybridAoGpuMorton(d, HybridAoGpuMortonPass::Scatter); case 8: return createHybridAoGpuMorton(d, HybridAoGpuMortonPass::Compact);
        case 9: return createHybridAoGpuMorton(d, HybridAoGpuMortonPass::OrdinalScatter); default: return createHybridAoGpuQuality(d); }
    if (set == 2) switch (which) {
        case 0: return createHybridAoGpuBuild(d, true); case 1: return createHybridAoNativeOpaquePack(d); case 2: return createHybridAoNativeValidityReduce(d); case 3: return createHybridAoNativeOpaqueQuery(d);
        case 4: return createHybridAoNativePrefix(d); case 5: return createHybridAoSoftwareTrace(d, true, false, false); case 6: return createHybridAoSoftwareTrace(d, true, false, false, true);
        case 7: return createHybridAoNativeAssistReduce(d); case 8: return createHybridAoNativeOpaqueCompare(d); default: return createHybridAoNativeDiagnosticReduce(d); }
    if (set == 3) switch (which) {
        case 0: return createHybridMaterialQuery(d, t); case 1: return createHybridNativePack(d); case 2: return createHybridEvidenceFusion(d); case 3: return createHybridAoReceivers(d);
        case 4: return createHybridAoRays(d); case 5: return createHybridEvidenceConvert(d); default: return createHybridAoWeighted(d); }
    if (set == 4) switch (which) {
        case 0: return createStreamingDepthPipeline(d); case 1: return createDepthPipeline(d); case 2: return createPackPipeline(d); case 3: return createFusedPipeline(d); case 4: return createResolvePipeline(d);
        case 5: return createCompositePipeline(d, true); default: return createCompositePipeline(d); }
    if (set == 5) switch (which) {
        case 0: return createDdgiIrradiancePipeline(d); case 1: return createDdgiVisibilityPipeline(d); case 2: return createDdgiTemporalPipeline(d); case 3: return createDdgiScrollPipeline(d);
        case 4: return createDdgiSamplePipeline(d); case 5: return createDdgiComposePipeline(d); default: return createDdgiPbrPipeline(d); }
    if (set == 6) return made(d, which);
    switch (which) {
        case 0: return createHybridAoRigidMotion(d); case 1: return createHybridAoComposite(d); case 2: return createHybridNativeQuery(d); case 3: return createHybridLightingResolve(d, false);
        case 4: return createHybridLightingResolve(d, true); default: return createFusedPipeline(d, true); }
}
#endif
int main() {
    const int counts[8] = {12, 11, 10, 7, 7, 7, 19, 6};
    size_t made = 0, none = 0;
#ifdef NEW
    std::vector<const compute::Kernel*> all;
    std::vector<fl_str> names;
#define X(file, name) all.push_back(new compute::Kernel(compute::file::name())); names.push_back(fledge::detail::given(#file "." #name));
    NAMES
#endif
    std::hash<std::string> h;
    size_t sum = 0;
    for (int game = 0; game < 4000; ++game) {
        r.seed(uint32_t(game));
        Card c;
        c.fails = game % 5 ? 0 : 200, c.dice = uint32_t(game);
        c.healthy = below(12), c.compute = below(12), c.format = below(4), c.targets = below(4), c.image = below(4), c.blocks = int(below(10)), c.textures = int(below(8));
        c.own.backend = gfx::Backend(below(5)), c.own.rayTracing = below(4), c.own.rayTracingHardware = below(3);
        c.caps.supported = below(4), c.caps.maxTextures = 1 + below(64);
        const uint32_t t = below(70);
        for (int set = 0; set < 8; ++set) for (int which = 0; which < counts[set]; ++which) {
            c.last.clear();
#ifdef NEW
            const fledge::detail::ThreadMemory memory;
            gfx::DeviceDoor door(c);
            const int got = nemi_fdg_kern_game(door.door(), {[](void* p, int32_t i) { return static_cast<void*>(const_cast<compute::Kernel*>(static_cast<const compute::Kernel* const*>(p)[i])); }, all.data()}, {names.data(), int64_t(names.size())}, set, which, int32_t(t));
#else
            const int got = int(old(c, set, which, t).id);
#endif
            got ? ++made : ++none;
            const std::string line = std::to_string(got != 0) + c.last;
            sum = sum * 1099511628211ull + h(line);
            if (game % 400 == 0) printf("%d %d %d %s\n", game, set, which, line.c_str());
        }
    }
    printf("%zu made, %zu not: %zx\n", made, none, sum);
    fflush(stdout);
    std::_Exit(0);
}
