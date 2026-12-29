// Calls engine/fledge/luma_screen.fdg for LumaWeaveScreenMetal.h.
#include "LumaWeaveScreenMetal.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/luma_denoise.h"
#include "engine/compute/shaders/generated/luma_direct.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <array>
#include <cstdlib>
#include <optional>

namespace nemi::render {
using namespace fledge::detail;

static_assert(sizeof(LumaScreenSettings) == sizeof(LumaSettings) && offsetof(LumaScreenSettings, exact) == offsetof(LumaSettings, exact));
static_assert(sizeof(LumaWeaveScreenMetal::Submission) == sizeof(LumaDone) && offsetof(LumaWeaveScreenMetal::Submission, shadowCountersQueued) == offsetof(LumaDone, counts) &&
              offsetof(LumaWeaveScreenMetal::Submission, maximumShadowRays) == offsetof(LumaDone, rays));
static_assert(sizeof(LumaWeaveScreenMetal::Completion) == sizeof(LumaEnd) && offsetof(LumaWeaveScreenMetal::Completion, gpuCasterStatus) == offsetof(LumaEnd, state));

namespace {
constexpr size_t kKernels = 19, kPictures = 7, kViews = 48;
enum Kernel : int32_t { Expand = 8, Refit, ShadedState, Alpha, AlphaState, Relief, ReliefState, Land, LandState, Scan, Clusters };
enum Tree : int32_t { Steady = 0, Made = 1, Holes = 2, Deep = 4, Ground = 8 };
enum May : int32_t { Refused, Same, Go };

int64_t most(uint64_t n) { return int64_t(std::min<uint64_t>(n, INT64_MAX)); }
int32_t id(auto handle) { return int32_t(handle.id); }
vec3 v3(float3 v) { return {v.x, v.y, v.z}; }
template<class Array, class T> Array listAs(const std::vector<T>& from) {
    static_assert(sizeof(T) == sizeof(*Array{}.ptr));
    return {reinterpret_cast<decltype(Array{}.ptr)>(const_cast<T*>(from.data())), int64_t(from.size())};
}
template<class T> fl_arr_u8 bytes(const std::vector<T>& from) { return {reinterpret_cast<uint8_t*>(const_cast<T*>(from.data())), int64_t(from.size() * sizeof(T))}; }
fl_arr_u32 words(const mat4& m) { return {reinterpret_cast<uint32_t*>(const_cast<mat4*>(&m)), 16}; }

// The order is that of the numbers in luma_screen.fdg.
gfx::ComputeHandle made(gfx::Device& d, int32_t which) {
    namespace k = compute::luma_direct;
    namespace c = compute::ray_casters;
    switch (which) {
    case 0: return compute::createPipeline(d, k::direct(), "LumaWeave screen direct");
    case 1: return compute::createPipeline(d, compute::luma_denoise::denoise(), "LumaWeave screen denoiser");
    case 2: return compute::createPipeline(d, k::directShaded(), "LumaWeave screen direct GGX");
    case 3: return compute::createPipeline(d, compute::luma_denoise::denoiseShaded(), "LumaWeave GGX surface-normal temporal resolve");
    case 4: return compute::createPipeline(d, k::directMaps(), "Luma VSM hybrid diffuse");
    case 5: return compute::createPipeline(d, k::directShadedMaps(), "Luma VSM hybrid GGX");
    case 6: return compute::createPipeline(d, k::directMapsCounted(), "Luma VSM hybrid diffuse");
    case 7: return compute::createPipeline(d, k::directShadedMapsCounted(), "Luma VSM hybrid GGX");
    case Expand: return compute::createPipeline(d, c::fromVertices(), "Luma GPU caster expansion");
    case Refit: return compute::createPipeline(d, c::refit(), "Luma GPU caster refit");
    case ShadedState: return compute::createPipeline(d, k::directShadedStatus(), "Luma GPU status-gated direct GGX");
    case Alpha: return compute::createPipeline(d, k::directAlpha(), "Luma UV-aware checked direct GGX");
    case AlphaState: return compute::createPipeline(d, k::directAlphaStatus(), "Luma UV-aware status-gated direct GGX");
    case Relief: return compute::createPipeline(d, k::directRelief(), "Luma ALR2 checked direct GGX");
    case ReliefState: return compute::createPipeline(d, k::directReliefStatus(), "Luma ALR2 status-gated direct GGX");
    case Land: return compute::createPipeline(d, k::directTerrain(), "Luma ALR3 checked direct GGX");
    case LandState: return compute::createPipeline(d, k::directTerrainStatus(), "Luma ALR3 status-gated direct GGX");
    case Scan: return compute::createPipeline(d, c::scan(), "Luma GPU cluster caster scan");
    default: return compute::createPipeline(d, c::fromClusters(), "Luma GPU cluster caster expansion");
    }
}
struct Kernels {
    gfx::Device& device;
    template<class Function> operator Function() const {
        return {[](void* d, int32_t which) { return id(made(*static_cast<gfx::Device*>(d), which)); }, &device};
    }
};

std::array<uint32_t, kViews> same() {
    std::array<uint32_t, kViews> out{};
    for (int i = 0; i < kViews; ++i) out[size_t(i)] = i % 16 % 5 ? 0u : 0x3f800000u;
    return out;
}
} // namespace

struct LumaWeaveScreenMetal::State {
    ::LumaScreen s = nemi_fdg_luma_screen_nothing(1);
    std::array<int32_t, kKernels> kernels{};
    std::array<gfx::TextureHandle, kPictures> pictures{};
    std::array<uint32_t, kViews> views = same();
    std::optional<gfx::DeviceDoor> door;

    fl_arr_LumaScreen all() { return {&s, 1}; }
    fl_arr_int k() { return items(std::span(kernels)); }
    fl_arr_u32 p() { return items(std::span(pictures)); }
    fl_arr_u32 v() { return items(std::span(views)); }
    gfx::ComputeHandle kernel(int32_t i) const { return {uint32_t(std::max(kernels[size_t(i)], 0))}; }
    bool have(std::initializer_list<int32_t> wanted, bool can) {
        std::array<int32_t, 3> list;
        std::copy(wanted.begin(), wanted.end(), list.begin());
        const ThreadMemory memory;
        return nemi_fdg_luma_screen_kernels(door->door(), s, k(), Kernels{door->device()}, items(std::span(list).first(wanted.size())), can);
    }
    int may(uint64_t scene, uint64_t revision, bool frame) { return door ? nemi_fdg_luma_screen_may_tree(door->door(), s, k(), scene, revision, frame) : Refused; }
    void paged(int32_t kind, size_t nodes, uint64_t scene, uint64_t revision) { nemi_fdg_luma_screen_paged(door->door(), all(), kind, int32_t(nodes), scene, revision); }
};

namespace {
LumaTree tree(const LumaWeavePagedGeometryUpload& p) { return {.tris = id(p.triangles()), .nodes = id(p.nodes()), .state = id(p.status()), .made = p.gpuRefitActive()}; }
} // namespace

LumaWeaveScreenMetal::LumaWeaveScreenMetal() : state_(std::make_unique<State>()) {}
LumaWeaveScreenMetal::~LumaWeaveScreenMetal() { (void)shutdown(); }

bool LumaWeaveScreenMetal::initialize(gfx::Device& dev, LumaScreenSettings settings) {
    if (!shutdown()) return false;
    auto& a = *state_;
    a.door.emplace(dev);
    // Metal: one queue, tracked resources, command buffers retain what they bind. GPU work therefore
    // runs in submission order and a later frame's dispatch may read the slot an earlier, still
    // running dispatch writes: the CPU need not wait for it (NEMI_LUMA_QUEUE_ORDERED=0: the old wait).
    const char* q = std::getenv("NEMI_LUMA_QUEUE_ORDERED");
    const ThreadMemory memory;
    if (!nemi_fdg_luma_screen_start(a.door->door(), Kernels{dev}, a.all(), a.k(), a.p(), value(settings), !(q && *q == '0'))) return a.door.reset(), false;
    dev_ = &dev, settings_ = settings;
    return true;
}

bool LumaWeaveScreenMetal::shutdown() {
    auto& a = *state_;
    if (a.s.pending || retiredTextures_.pendingCount() || !graphicsReaders_.canRelease(dev_ ? lumaWeaveCompletedFence(*dev_) : 0)) return false;
    if (!vsmShadowUpload_.canRelease() || !pagedGeometry_.shutdown() || !vsmShadowUpload_.shutdown()) return false;
    if (a.door) {
        const ThreadMemory memory;
        nemi_fdg_luma_screen_stop(a.door->door(), a.all(), a.k(), a.p());
    }
    a.door.reset(), a.views = same();
    vsmCounters_.clear(), vsmDiagnostics_ = false, dev_ = nullptr;
    sourcePacket_ = {}, settings_ = {};
    graphicsReaders_.afterGpuIdle();
    return true;
}

size_t LumaWeaveScreenMetal::collectRetiredTextures() {
    if (!dev_) return 0;
    vsmCounters_.collect(*dev_);
    vsmShadowUpload_.collect(*dev_);
    return retiredTextures_.collect(lumaWeaveCompletedFence(*dev_), [this](gfx::TextureHandle h) { dev_->destroyTexture(h); });
}
bool LumaWeaveScreenMetal::drainRetiredAfterGpuIdle() {
    if (busy()) return false;
    if (dev_) retiredTextures_.drainAfterGpuIdle([this](gfx::TextureHandle h) { dev_->destroyTexture(h); });
    graphicsReaders_.afterGpuIdle(), pagedGeometry_.afterGpuIdle();
    if (dev_) vsmShadowUpload_.collect(*dev_);
    return true;
}

bool LumaWeaveScreenMetal::ready() const { return state_->s.ready; }
bool LumaWeaveScreenMetal::pbrAvailable() const { return nemi_fdg_luma_screen_shades(state_->s, state_->k()); }
void LumaWeaveScreenMetal::setExactShadowDownsample(uint32_t factor) { state_->s.each = factor >= 2u ? 2 : 1; }
uint32_t LumaWeaveScreenMetal::exactShadowDownsample() const { return uint32_t(state_->s.each); }
bool LumaWeaveScreenMetal::confirmedShaded() const { return state_->s.history && state_->s.shaded; }
void LumaWeaveScreenMetal::invalidateHistory() noexcept { nemi_fdg_luma_screen_forget(state_->all()); }
bool LumaWeaveScreenMetal::busy() const { return state_->s.pending; }
uint64_t LumaWeaveScreenMetal::sourceRevision() const { return state_->s.source; }
uint64_t LumaWeaveScreenMetal::geometryRevision() const { return state_->s.geometry; }
bool LumaWeaveScreenMetal::pagedGeometryActive() const noexcept { return state_->s.paged; }
bool LumaWeaveScreenMetal::gpuCasterGeometrySupported() const { return pbrAvailable() && giGpuClusterCasterBackendSupported(*dev_); }
bool LumaWeaveScreenMetal::gpuCasterSourcesSupported(bool overrides, bool deformed) const {
    return gpuCasterGeometrySupported() && (!overrides || modelVertexOverrideBackendSupported(*dev_)) && (!deformed || giGpuDeformedCasterBackendSupported(*dev_));
}
bool LumaWeaveScreenMetal::gpuCasterGeometryActive() const noexcept { return nemi_fdg_luma_screen_casts(state_->s); }
bool LumaWeaveScreenMetal::alphaGeometryActive() const noexcept { return nemi_fdg_luma_screen_holes(state_->s); }
bool LumaWeaveScreenMetal::reliefGeometryActive() const noexcept { return alphaGeometryActive() && state_->s.relief; }
bool LumaWeaveScreenMetal::terrainReliefGeometryActive() const noexcept { return reliefGeometryActive() && state_->s.land; }
bool LumaWeaveScreenMetal::geometryCurrentForScene(uint64_t sceneToken) const {
    auto& a = *state_;
    return !a.door || nemi_fdg_luma_screen_current(a.door->door(), a.s, tree(pagedGeometry_), sceneToken);
}
bool LumaWeaveScreenMetal::gridBounds(float3& mn, float3& mx) const {
    const auto& g = sourcePacket_.uniforms;
    if (!state_->s.has_lamps || g.cellSize.w < .5f || !g.dims[0] || !g.dims[1] || !g.dims[2]) return false;
    mn = {g.origin.x, g.origin.y, g.origin.z};
    mx = {g.origin.x + g.cellSize.x * float(g.dims[0]), g.origin.y + g.cellSize.y * float(g.dims[1]), g.origin.z + g.cellSize.z * float(g.dims[2])};
    return true;
}
size_t LumaWeaveScreenMetal::worstCandidates() const { return size_t(state_->s.near); }
size_t LumaWeaveScreenMetal::worstShadowCasters() const { return size_t(state_->s.casters); }
uint32_t LumaWeaveScreenMetal::width() const { return uint32_t(state_->s.width); }
uint32_t LumaWeaveScreenMetal::height() const { return uint32_t(state_->s.height); }

// ---- lamps

bool LumaWeaveScreenMetal::stageVirtualShadowPacket(const LumaVsmGpuPacket& packet) {
    revokeVirtualShadowPacket();
    if (!ready() || !state_->s.has_lamps || !state_->s.has_tree || !vsmShadowUpload_.publish(*dev_, packet, sourcePacket_, geometryRevision(), vsmDiagnostics_)) return false;
    // An older ray or map result must not be composed while this view
    // waits for a new direct dispatch (including busy/resize refusal).
    invalidateHistory();
    return true;
}
LumaVsmGpuBinding LumaWeaveScreenMetal::virtualShadowBinding() const {
    if (!ready() || !state_->s.has_lamps || !state_->s.has_tree) return {};
    return vsmShadowUpload_.bindingForFrame(*dev_, sourceRevision(), sourcePacket_.clusterGeneration, geometryRevision());
}
bool LumaWeaveScreenMetal::setSources(const LumaGpuInputPacket& packet) {
    auto& a = *state_;
    if (!a.door || a.s.pending) return false;
    LumaGpuInputPacket staged = packet; // allocate before touching GPU handles
    {
        const ThreadMemory memory;
        if (!nemi_fdg_luma_screen_lamps(a.door->door(), a.all(), listAs<fl_arr_LumaRow>(packet.lights), listAs<fl_arr_LampCell>(packet.cells), listAs<fl_arr_u32>(packet.candidateIndices),
                                        {reinterpret_cast<uint32_t*>(&staged.uniforms), 16}, bytes(packet.lights), bytes(packet.cells), bytes(packet.candidateIndices),
                                        packet.sourceRevision))
            return false;
    }
    vsmShadowUpload_.revoke();
    sourcePacket_ = std::move(staged);
    return true;
}

// ---- triangles

bool LumaWeaveScreenMetal::setGeometry(const GiGpuBvh& bvh, uint64_t revision, size_t maxTriangles) {
    auto& a = *state_;
    if (!revision || !giValidateGpuBvh(bvh, maxTriangles).valid) return false;
    if (const int may = a.may(0, revision, false); may != Go) return may == Same;
    // Only the explicitly expanded packet takes the sparse path.
    // Legacy standalone callers retain the original flat upload API.
    if (maxTriangles > GiGpuBvh::kMaxTriangles) {
        if (!pagedGeometry_.publish(*dev_, bvh)) return false;
        a.paged(Steady, bvh.nodes.size(), 0, revision);
        return true;
    }
    const ThreadMemory memory;
    return nemi_fdg_luma_screen_flat(a.door->door(), a.all(), bytes(bvh.triangles), bytes(bvh.nodes), revision);
}
bool LumaWeaveScreenMetal::setGpuCasterGeometry(std::span<const GiGpuBvhTri> prefix, std::span<const GiGpuVertexCasterRange> ranges, uint64_t revision, uint64_t sceneToken,
                                                size_t maxTriangles, std::span<const GiGpuClusterCasterBatch> clusters, std::span<const GiGpuDeformedCasterBatch> deformed,
                                                const LumaGpuAlphaFixedTail* alpha) {
    return setMixedGeometry(prefix, ranges, revision, sceneToken, maxTriangles, clusters, deformed, alpha, {}, {}, {});
}
bool LumaWeaveScreenMetal::setGpuReliefCasterGeometry(std::span<const GiGpuBvhTri> prefix, std::span<const GiCpuAlphaTriangle> prefixCoverage,
                                                      std::span<const std::shared_ptr<const GiCpuAlphaImage>> images, std::span<const LumaGpuReliefBinding> bindings,
                                                      std::span<const GiGpuVertexCasterRange> ranges, uint64_t revision, uint64_t sceneToken, size_t maxTriangles,
                                                      std::span<const GiGpuClusterCasterBatch> clusters, std::span<const GiGpuDeformedCasterBatch> deformed) {
    if (bindings.empty() || prefixCoverage.size() != prefix.size()) return false;
    return setMixedGeometry(prefix, ranges, revision, sceneToken, maxTriangles, clusters, deformed, nullptr, prefixCoverage, images, bindings);
}
bool LumaWeaveScreenMetal::setTerrainReliefGeometry(const LumaGpuTerrainReliefNativePacket& terrain, uint64_t revision, uint64_t sceneToken, size_t maxTriangles,
                                                    std::span<const GiGpuVertexCasterRange> ranges, std::span<const GiGpuClusterCasterBatch> clusters,
                                                    std::span<const GiGpuDeformedCasterBatch> deformed) {
    auto& a = *state_;
    if (a.may(sceneToken, revision, true) != Go || !maxTriangles || maxTriangles > GiGpuBvh::kMaxPagedTriangles || terrain.triangleCount() > maxTriangles ||
        !terrain.current(*dev_, sceneToken, revision))
        return false;
    const bool gpu = !ranges.empty() || !clusters.empty() || !deformed.empty();
    if (gpu != terrain.fixed()) return false;
    if (gpu) return setMixedGeometry(terrain.triangles(), ranges, revision, sceneToken, maxTriangles, clusters, deformed, nullptr, {}, {}, {}, &terrain);
    if (terrain.logicalNodes() == 0) return false;
    try {
        if (!a.have({Land}, true) || !pagedGeometry_.publishTerrainRelief(*dev_, terrain, sceneToken, revision)) return false;
        a.paged(Holes | Ground, terrain.logicalNodes(), sceneToken, revision);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}
bool LumaWeaveScreenMetal::setMixedGeometry(std::span<const GiGpuBvhTri> prefix, std::span<const GiGpuVertexCasterRange> ranges, uint64_t revision, uint64_t sceneToken,
                                            size_t maxTriangles, std::span<const GiGpuClusterCasterBatch> clusters, std::span<const GiGpuDeformedCasterBatch> deformed,
                                            const LumaGpuAlphaFixedTail* alpha, std::span<const GiCpuAlphaTriangle> prefixCoverage,
                                            std::span<const std::shared_ptr<const GiCpuAlphaImage>> images, std::span<const LumaGpuReliefBinding> bindings,
                                            const LumaGpuTerrainReliefNativePacket* terrain) {
    auto& a = *state_;
    const bool relief = !bindings.empty();
    if (int(alpha != nullptr) + int(relief) + int(terrain != nullptr) > 1 || !gpuCasterSourcesSupported(!ranges.empty(), !deformed.empty()) ||
        a.may(sceneToken, revision, true) != Go || (ranges.empty() && clusters.empty() && deformed.empty()))
        return false;
    const GiGpuCasterFrameStamp stamp{dev_->frameSerial(), dev_->gpuSubmissionFence(), sceneToken, revision};
    size_t count = 0;
    if (!giGpuCasterTriangleCount(prefix.size(), ranges, clusters, maxTriangles, count, deformed)) return false;
    if (alpha && (!alpha->matchesPrefix(prefix) || alpha->triangleCount() != count || alpha->nodes().empty())) return false;
    if (terrain && (!terrain->fixed() || !terrain->matchesPrefix(prefix) || terrain->triangleCount() != count || !terrain->current(*dev_, sceneToken, revision))) return false;
    if (!giGpuMixedCasterSourcesCurrent(*dev_, prefix, ranges, clusters, deformed, sceneToken, revision)) return false;
    GiGpuCasterRefitTopology topology;
    const bool can = gpuCasterGeometrySupported();
    if (!makeGiGpuCasterRefitTopology(count, topology) || !a.have({Expand, Refit, ShadedState}, can) || (!clusters.empty() && !a.have({Scan, Clusters}, can)) ||
        (alpha && !a.have({AlphaState}, can)) || (relief && !a.have({ReliefState}, can)) || (terrain && !a.have({LandState}, can)))
        return false;
    // Rebuild from current receipts only after pipeline and topology
    // admission. No caller-supplied stale ALR2 tail can be published.
    std::optional<LumaGpuReliefFixedTail> fixedRelief;
    if (relief) {
        try {
            fixedRelief = LumaGpuReliefPacket::buildFixed(*dev_, prefixCoverage, images, count, prefix, bindings, sceneToken, revision);
            if (!fixedRelief) return false;
        } catch (const std::exception&) {
            return false;
        }
    }
    const size_t extra = terrain ? terrain->nodes().size() : relief ? fixedRelief->nodes().size() : alpha ? alpha->nodes().size() : 0;
    GiGpuCasterStatusTail tail{topology.nodes.size(), 0};
    if (!giGpuCasterStatusTail(topology.nodes.size(), sizeof(GiGpuBvhNode), offsetof(GiGpuBvhNode, meta), tail)) return false;
    const auto encode = [&](gfx::BufferHandle tri, gfx::BufferHandle nodes, gfx::BufferHandle status) {
        // The owner thread keeps these bindings frozen, but
        // recheck live revisions after inactive-slot allocation
        // as well, before any candidate writes or dispatches.
        for (const auto& binding : bindings)
            if (!binding.model || !binding.material || !binding.receipt || !binding.receipt->current(*dev_, *binding.model, *binding.material)) return false;
        if (terrain && !terrain->current(*dev_, sceneToken, revision)) return false;
        GiGpuCasterCandidateReceipt receipt;
        return encodeGiGpuMixedCasterCandidate(*dev_, {a.kernel(Expand), a.kernel(Refit), a.kernel(Scan), a.kernel(Clusters)}, prefix, ranges, clusters, sceneToken, revision,
                                               {tri, nodes, status}, receipt, maxTriangles, deformed, alpha, fixedRelief ? &*fixedRelief : nullptr, terrain) &&
               receipt.encoded && receipt.triangles == count && receipt.nodes == topology.nodes.size() &&
               stamp.matches(receipt.frameSerial, receipt.fence, receipt.sceneToken, receipt.geometryRevision) && receipt.buffers.triangles == tri && receipt.buffers.nodes == nodes &&
               receipt.buffers.status == status;
    };
    if (!pagedGeometry_.publishGpuRefit(*dev_, count, tail.physicalNodes, encode, extra)) return false;
    a.paged(Made | (alpha || relief || terrain ? Holes : 0) | (relief ? Deep : 0) | (terrain ? Ground : 0), topology.nodes.size(), sceneToken, revision);
    return true;
}
bool LumaWeaveScreenMetal::setAlphaGeometry(const GiCpuAlphaVisibility& snapshot, uint64_t revision, uint64_t sceneToken) {
    auto& a = *state_;
    if (a.may(sceneToken, revision, true) != Go) return false;
    try {
        auto packet = LumaGpuAlphaPacket::build(snapshot);
        if (!packet) return false;
        const size_t nodes = packet->logicalNodes();
        if (!a.have({Alpha}, true) || !pagedGeometry_.publishAlpha(*dev_, std::move(*packet))) return false;
        a.paged(Holes, nodes, sceneToken, revision);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}
bool LumaWeaveScreenMetal::setReliefGeometry(const GiCpuAlphaVisibility& snapshot, std::span<const LumaGpuReliefBinding> bindings, uint64_t revision, uint64_t sceneToken) {
    auto& a = *state_;
    if (a.may(sceneToken, revision, true) != Go) return false;
    try {
        if (!a.have({Relief}, true)) return false;
        auto packet = LumaGpuReliefPacket::build(*dev_, snapshot, bindings);
        if (!packet) return false;
        const size_t nodes = packet->logicalNodes();
        if (!pagedGeometry_.publishRelief(*dev_, std::move(*packet))) return false;
        a.paged(Holes | Deep, nodes, sceneToken, revision);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

// ---- frames

bool LumaWeaveScreenMetal::resize(uint32_t w, uint32_t h) {
    collectRetiredTextures();
    auto& a = *state_;
    if (!a.door) return false;
    std::array<gfx::TextureHandle, kPictures> old{};
    const int32_t room = int32_t(LumaWeaveTextureRetirement::kMaxPending - retiredTextures_.pendingCount());
    int32_t n;
    {
        const ThreadMemory memory;
        n = nemi_fdg_luma_screen_resize(a.door->door(), a.all(), a.p(), w, h, items(std::span(old)), room);
    }
    const uint64_t fence = lumaWeaveSubmittedFence(*dev_);
    for (int32_t i = 0; i < n; ++i) retiredTextures_.retire(old[size_t(i)], fence);
    return n >= 0;
}
LumaWeaveScreenMetal::Submission LumaWeaveScreenMetal::dispatch(gfx::TextureHandle sceneDepth, uint32_t sceneWidth, uint32_t sceneHeight, const mat4& inverseVP,
                                                                const mat4& currentVP, float3 eye, uint32_t samples, uint32_t frameSeed, SurfaceInputs surface,
                                                                gfx::TextureHandle objectVelocity, uint64_t checkedSceneToken) {
    auto& a = *state_;
    if (!a.door) return {};
    const auto vsm = virtualShadowBinding();
    LumaMaps maps{};
    if (vsm.valid()) maps = {.rows = id(vsm.sidecar), .atlas = id(vsm.atlas), .table = id(vsm.table), .words = int32_t(vsm.wordBase), .counts = int32_t(vsm.counterWord)};
    const LumaLook look{.scene = checkedSceneToken, .width = sceneWidth, .height = sceneHeight, .samples = samples, .seed = frameSeed, .eye = v3(eye), .depth = id(sceneDepth),
                        .material = id(surface.material), .normal = id(surface.normalRoughness), .surface_depth = id(surface.depth), .moves = id(objectVelocity)};
    Submission done;
    {
        const ThreadMemory memory;
        done = value(nemi_fdg_luma_screen_dispatch(a.door->door(), Kernels{*dev_}, a.all(), a.k(), a.p(), a.v(), {reinterpret_cast<uint32_t*>(&sourcePacket_.uniforms), 16},
                                                   words(inverseVP), words(currentVP), tree(pagedGeometry_), maps, look));
    }
    if (a.s.drew) pagedGeometry_.markRead(*dev_);
    if (done.shadowCountersQueued)
        done.shadowCountersQueued = vsmCounters_.queue(*dev_, vsm, done.serial, samples ? done.maximumShadowRays : done.maximumCandidateEvaluations);
    return done;
}

gfx::TextureHandle LumaWeaveScreenMetal::drawn(int32_t texture) const {
    // Returning an owned GPU texture is a graphics-sampling borrow.
    // The last COMPUTE fence cannot authorize destroying this output.
    if (texture) graphicsReaders_.markUsed(lumaWeaveSubmittedFence(*dev_));
    return {uint32_t(texture)};
}
gfx::TextureHandle LumaWeaveScreenMetal::encodedOutput(uint64_t serial) const {
    auto& a = *state_;
    return a.door ? drawn(nemi_fdg_luma_screen_fresh(a.door->door(), a.s, a.p(), tree(pagedGeometry_), most(serial))) : gfx::TextureHandle{};
}
gfx::TextureHandle LumaWeaveScreenMetal::confirmedOutput() const { return drawn(nemi_fdg_luma_screen_shown(state_->s, state_->p())); }
bool LumaWeaveScreenMetal::canReuseConfirmedFor(const mat4& vp, float3 camera) const {
    auto& a = *state_;
    return nemi_fdg_luma_screen_fits(a.s, a.p(), {reinterpret_cast<float*>(a.views.data()), int64_t(kViews)}, {const_cast<float*>(&vp.m[0]), 16}, v3(camera));
}
bool LumaWeaveScreenMetal::confirmExternalCompletion(uint64_t serial, bool success) { return nemi_fdg_luma_screen_told(state_->all(), most(serial), success); }
LumaWeaveScreenMetal::Completion LumaWeaveScreenMetal::poll() {
    if (dev_) vsmCounters_.collect(*dev_);
    auto& a = *state_;
    if (!a.door || !a.s.pending) return {};
    const ThreadMemory memory;
    return value(nemi_fdg_luma_screen_poll(a.door->door(), a.all(), a.v()));
}

} // namespace nemi::render
