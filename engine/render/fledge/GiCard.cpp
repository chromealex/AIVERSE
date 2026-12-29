// Calls gi_card.fdg for GiGpuSmallScene.h and GiGpuPagedCasterPacket.h.
#include "engine/render/fledge/LitScene.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/bounced_light.h"
#include "engine/render/GiGpuPagedCasterPacket.h"
#include "engine/render/GiGpuSmallScene.h"

namespace nemi::render {
using namespace lit;

template <class T> static fl_arr_int wordsOf(std::span<const T> from) {
    return {reinterpret_cast<int32_t*>(const_cast<T*>(from.data())), int64_t(from.size_bytes() / 4)};
}
template <class T> static fl_arr_int wordsOf(const std::vector<T>& from) { return wordsOf(std::span<const T>(from)); }

gfx::BufferHandle GiGpuSmallScene::allocate(size_t size) const {
    gfx::BufferDesc desc;
    desc.type = gfx::BufferType::Storage;
    desc.usage = gfx::Usage::Immutable;
    desc.size = size;
    desc.label = "GI bounded compute input";
    return dev_->createBuffer(desc);
}

void GiGpuSmallScene::retireBuffer(gfx::BufferHandle& h) {
    if (dev_ && h.valid()) retirement_.retire(*dev_, h);
}

bool GiGpuSmallScene::initialize(gfx::Device& device, size_t probeCount) {
    shutdown();
#if defined(__EMSCRIPTEN__) && !defined(NEMI_WITH_WEBGPU)
    (void)device, (void)probeCount;
    return false;   // WebGL 2 has no kernels
#else
    if (!backendSupported(device) || !device.supports(gfx::PixelFormat::RGBA16F) || (retirementDevice_ && retirementDevice_ != &device)) return false;
    retirementDevice_ = &device;
    if (!atlas_.initialize(device, probeCount, true)) return false;
    const auto compute = compute::createPipeline(device, compute::bounced_light::bounce(), "GI bounded triangle transport");
    if (!compute.valid()) return atlas_.release(), false;
    dev_ = &device, compute_ = compute;
    // A device wants every buffer there, also for a scene without lamps and triangles.
    triBuffer_ = allocate(sizeof(GpuTri)), nodeBuffer_ = allocate(sizeof(GpuNode)), lampBuffer_ = allocate(sizeof(GpuLamp));
    // Making probes dark has a list of its own: it may go with new light in one frame.
    jobBuffer_ = allocate(kMaxJobs * sizeof(GpuJob)), clearBuffer_ = allocate(probeCount * sizeof(GpuJob));
    if (!triBuffer_.valid() || !nodeBuffer_.valid() || !lampBuffer_.valid() || !jobBuffer_.valid() || !clearBuffer_.valid()) return shutdown(), false;
    triCapacity_ = nodeCapacity_ = 1;
    return true;
#endif
}

void GiGpuSmallScene::shutdown() {
    for (auto* h : {&triBuffer_, &nodeBuffer_, &lampBuffer_, &jobBuffer_, &clearBuffer_}) retireBuffer(*h), *h = {};
    if (dev_ && compute_.valid()) retirement_.retire(*dev_, compute_);
    compute_ = {}, dev_ = nullptr;
    atlas_.release();
    triangleCount_ = nodeCount_ = lightCount_ = triCapacity_ = nodeCapacity_ = 0;
    geometryRevision_ = 0, environment_ = {};
    lastTriangles_.clear(), lastNodes_.clear();
    geometryUpload_ = {}, geometryUploadValid_ = false;
}

void GiGpuSmallScene::collectRetirements() {
    if (retirementDevice_) retirement_.collect(*retirementDevice_);
    atlas_.collectGpuRetirements();
}

bool GiGpuSmallScene::shutdownAfterGpuIdle() {
    shutdown();
    if (!atlas_.shutdownAfterGpuIdle()) return false;
    if (retirementDevice_) retirement_.drainAfterGpuIdle(*retirementDevice_);
    retirementDevice_ = nullptr;
    return true;
}

bool GiGpuSmallScene::setEnvironment(GiEnvironmentLight value) {
    if (!ready() || !value.valid()) return false;
    environment_ = value;
    return true;
}

bool GiGpuSmallScene::setGeometry(const GiChunkedGeometrySnapshot& snapshot, uint64_t revision) {
    if (!ready() || !revision || revision <= geometryRevision_ || snapshot.triangleCount() > kMaxTriangles || !dev_->canUpdateSharedBuffers()) return false;
    return setPackedGeometry(GiGpuBvh::build(snapshot), revision);
}

// A tree with a hole must not reach the card: only what can be reached from the root is looked at, as pages may have free places.
bool GiGpuSmallScene::setPackedGeometry(const GiGpuBvh& bvh, uint64_t revision) {
    if (!ready() || !dev_->canUpdateSharedBuffers() || !revision || revision <= geometryRevision_ || bvh.triangles.size() > kMaxTriangles ||
        bvh.nodes.size() > 2 * kMaxTriangles + 4096 || !giValidateGpuBvh(bvh).valid)
        return false;
    const GiHeld held{int32_t(triBuffer_.id), int32_t(nodeBuffer_.id), int32_t(triCapacity_), int32_t(nodeCapacity_)};
    const bool sure = geometryUploadValid_;
    geometryUploadValid_ = false;   // until all has been sent the card may hold a part of it
    gfx::DeviceDoor door{*dev_};
    const ThreadMemory memory;
    const GiSent sent = nemi_fdg_gi_send(door.door(), held, sure, wordsOf(lastTriangles_), wordsOf(lastNodes_), wordsOf(bvh.triangles), wordsOf(bvh.nodes));
    gfx::BufferHandle triangles{uint32_t(sent.now.tris)}, nodes{uint32_t(sent.now.nodes)};
    if (sent.ok) {   // the old ones go when the card has finished with them
        if (triangles.valid()) std::swap(triangles, triBuffer_);
        if (nodes.valid()) std::swap(nodes, nodeBuffer_);
    }
    retireBuffer(triangles), retireBuffer(nodes);
    if (!sent.ok) return false;
    triCapacity_ = size_t(sent.now.tri_room), nodeCapacity_ = size_t(sent.now.node_room);
    lastTriangles_ = bvh.triangles, lastNodes_ = bvh.nodes;
    triangleCount_ = bvh.triangles.size(), nodeCount_ = bvh.nodes.size();
    geometryRevision_ = revision;
    geometryUpload_ = {sent.full, size_t(sent.bytes), size_t(sent.parts)};
    return geometryUploadValid_ = true;
}

bool GiGpuSmallScene::setLights(std::vector<GiMovingLight> lights) {
    if (!ready() || lights.size() > kMaxLights || !dev_->canUpdateSharedBuffers()) return false;
    const auto lamps = lampsOf(lights);
    gfx::DeviceDoor door{*dev_};
    const ThreadMemory memory;
    const gfx::BufferHandle next{uint32_t(nemi_fdg_gi_lamps(door.door(), list(lamps)))};
    if (!next.valid()) return false;
    retireBuffer(lampBuffer_);
    lampBuffer_ = next, lightCount_ = lamps.size();
    return true;
}

GiGpuSmallScene::DispatchResult GiGpuSmallScene::dispatch(const std::vector<GiProbeTicket>& jobs, uint32_t samples, float traceDistance) {
    if (jobs.size() > kMaxJobs || samples < 8 || samples > uint32_t(kMaxSamples)) return {};
    return run(jobBuffer_, jobs, samples, traceDistance);
}

GiGpuSmallScene::DispatchResult GiGpuSmallScene::clear(const std::vector<uint32_t>& probes) {
    std::vector<GiProbeTicket> jobs;
    jobs.reserve(probes.size());
    for (const auto i : probes) jobs.push_back({i, 0, 0, {}});
    return run(clearBuffer_, jobs, 0, 1);
}

GiGpuSmallScene::DispatchResult GiGpuSmallScene::run(gfx::BufferHandle jobBuffer, const std::vector<GiProbeTicket>& jobs, uint32_t samples, float traceDistance) {
    if (!ready() || jobs.empty() || jobs.size() > atlas_.probeCount() || !dev_->canUpdateSharedBuffers()) return {};
    std::vector<GiTicket> tickets;
    tickets.reserve(jobs.size());
    for (const auto& t : jobs) tickets.push_back({int64_t(t.revision), v3(t.position), int32_t(t.index), t.reasons});
    const GiCard card{int32_t(compute_.id), int32_t(triBuffer_.id), int32_t(nodeBuffer_.id), int32_t(lampBuffer_.id), int32_t(jobBuffer.id), int32_t(atlas_.texture().id),
                      int32_t(triangleCount_), int32_t(nodeCount_), int32_t(lightCount_), int32_t(atlas_.probeCount())};
    gfx::DeviceDoor door{*dev_};
    const ThreadMemory memory;
    if (!nemi_fdg_gi_run(door.door(), card, list(tickets), int32_t(samples), traceDistance, skyOf(environment_))) return {};
    const uint64_t rays = uint64_t(jobs.size()) * samples;
    return {true, uint32_t(jobs.size()), samples, uint32_t(triangleCount_), uint32_t(nodeCount_), uint32_t(lightCount_), rays, rays * triangleCount_ * (lightCount_ + 1)};
}

// ---- pages of triangles

bool GiGpuPagedCasterPacket::prepare(std::span<const GiGpuBvhTri> input, Next& next) const {
    if (input.empty() || input.size() > kMaxTriangles || !nemi_fdg_gi_good_tris({reinterpret_cast<GiTri*>(const_cast<GiGpuBvhTri*>(input.data())), int64_t(input.size())}))
        return false;
    next.builder = builder_, next.cache = cache_;   // pointers to pieces that never change, not copies of them
    const auto pages = [](size_t triangles) { return (triangles + kPageTriangles - 1) / kPageTriangles; };
    std::vector<int32_t> changed(pages(input.size()));
    changed.resize(size_t(nemi_fdg_gi_changed_pages(wordsOf(previous_), wordsOf(input), list(changed))));
    const auto xyz = [](float4 p) { return float3{p.x, p.y, p.z}; };
    for (const int32_t page : changed) {
        const size_t first = size_t(page) * kPageTriangles;
        std::vector<StaticShadowGeometry::Triangle> triangles;
        std::vector<float3> albedos;
        for (const auto& t : input.subspan(first, std::min(kPageTriangles, input.size() - first))) {
            triangles.push_back({xyz(t.a), xyz(t.b), xyz(t.c), uint32_t(albedos.size())});
            albedos.push_back(xyz(t.albedo));
        }
        next.builder.replace(uint64_t(page), std::move(triangles), std::move(albedos));
    }
    for (size_t page = pages(input.size()); page < pages(previous_.size()); ++page) next.builder.remove(page);
    const auto snapshot = next.builder.publish();
    if (snapshot.triangleCount() != input.size()) return false;
    next.cache.refresh(snapshot, kMaxTriangles);
    next.plan = arena_.plan(snapshot, next.cache);
    const auto checked = giValidateGpuBvh(next.plan.packet, kMaxTriangles);
    if (!next.plan.accepted || !checked.valid || checked.referencedTriangles != input.size()) return false;
    next.input.assign(input.begin(), input.end());
    return true;
}

void GiGpuPagedCasterPacket::take(Next&& next) {
    stats_ = next.plan.stats;
    arena_.commit(std::move(next.plan));
    builder_ = std::move(next.builder), cache_ = std::move(next.cache), previous_ = std::move(next.input);
}
} // namespace nemi::render
