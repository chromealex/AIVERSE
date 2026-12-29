#include "engine/compute/Pipeline.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/gas.h"
#include "engine/fledge/Call.h"
#include "engine/fx/SpectraGpuVolumeRenderer.h"

namespace nemi::spectra::volume {
using namespace fledge::detail;

namespace {
enum Part { Cells = 0, Solid = 5, Counts = 7, Give = 9 };
enum Now { Current, Ticks, Passes, Refused, Last, Started, Walled };

static_assert(sizeof(Config) == 23 * 4 && sizeof(Source) == 12 * 4);

template<class T> fl_arr_f32 numbers(const T* rows, size_t count = 1) {
    return {reinterpret_cast<float*>(const_cast<T*>(rows)), int64_t(count * sizeof(T) / 4)};
}
template<size_t N> fl_arr_u32 row(std::array<uint32_t, N>& r) { return {r.data(), int64_t(N)}; }
template<size_t N> fl_arr_long row(std::array<int64_t, N>& r) { return {r.data(), int64_t(N)}; }
} // namespace

size_t gpuVolumeBytes(uint32_t dimension) {
    return dimension < kMinDimension || dimension > kMaxDimension ? 0 : size_t(nemi_fdg_gas_gpu_bytes(dimension));
}

bool supportsGpuVolume(const gfx::Device& device) {
    return device.supportsCompute() && (device.info().backend == gfx::Backend::Metal ||
                                        (device.info().backend == gfx::Backend::Vulkan && device.supportsStorageUniformCompute(9)));
}

bool GpuGasGrid::init(gfx::Device& device, const Config& config, const fx::StaticSdfVolume& obstacle, std::shared_ptr<gfx::GpuAllocationBudget> budget) {
    if (!config.valid() || !obstacle.valid() || !supportsGpuVolume(device) || !device.gpuHealthy() || !device.canUpdateSharedBuffers())
        return fail("Invalid or unsupported GPU volume configuration");
    State next;
    next.config = config;
    next.budget = device.acquireGpuAllocationBudget(std::move(budget));
    if (!next.budget) return fail("GPU volume ledger mismatch");
    const size_t bytes = gpuVolumeBytes(config.dimension);
    if (!next.budget->reserve(bytes)) return fail("GPU volume allocation budget exhausted");
    next.device = &device;
    next.bytes = bytes;
    std::vector<uint8_t> walls(size_t(config.dimension) * config.dimension * config.dimension);
    if (obstacle.dimension) obstacle.walls(config.origin, config.cellSize, config.dimension, walls);
    next.walls.assign(walls.begin(), walls.end());
    const auto kernel = compute::gas::flow();
    bool made = false;
    {
        gfx::DeviceDoor door(device);
        const SmallMemory memory;
        made = nemi_fdg_gas_gpu_make(door.door(), config.dimension, const_cast<compute::Kernel*>(&kernel), row(next.parts));
    }
    if (!made) {
        error_ = "GPU volume resources: " + device.lastError();
        drop(next);
        return false;
    }
    drop(s_);
    s_ = std::move(next);
    error_.clear();
    return true;
}

bool GpuGasGrid::initAsset(gfx::Device& device, const Asset& asset, const fx::SdfResourceReader& reader, std::shared_ptr<gfx::GpuAllocationBudget> budget) {
    error_.clear();
    if (!asset.simulation.valid() || !asset.material.valid() || asset.sources.size() > kMaxSources) return fail("Invalid volume asset");
    for (const auto& source : asset.sources)
        if (!source.valid()) return fail("Invalid volume source");
    if (asset.impulse && (!asset.impulse->valid() || !between(asset.impulseSeconds, .001f, 1.f))) return fail("Invalid volume impulse");
    fx::StaticSdfVolume sdf;
    if (!asset.obstacle.empty() &&
        (!fx::validSdfResourcePath(asset.obstacle) || !reader || !fx::loadSdfBinary(asset.obstacle, reader, sdf, error_))) {
        if (error_.empty()) error_ = "Invalid volume SDF reader or resource";
        return false;
    }
    if (!init(device, asset.simulation, sdf, std::move(budget)) || !setSources(asset.sources)) return false;
    return !asset.impulse || queueImpulse(*asset.impulse, asset.impulseSeconds);
}

void GpuGasGrid::drop(State& s) {
    if (s.device) {
        {
            gfx::DeviceDoor door(*s.device);
            const SmallMemory memory;
            nemi_fdg_gas_gpu_destroy(door.door(), row(s.parts));
        }
        s.budget->retire(s.bytes, uint64_t(s.now[Last]));
        s.budget->collect(s.device->gpuCompletedFence());
    }
    s = {};
}

void GpuGasGrid::shutdown() { drop(s_); }

bool GpuGasGrid::published() const { return ready() && s_.now[Started] && s_.device->gpuHealthy(); }

GpuVolumeStats GpuGasGrid::stats() const {
    return {uint64_t(s_.now[Ticks]), uint64_t(s_.now[Passes]), uint64_t(s_.now[Refused]), s_.bytes, s_.now[Walled] ? s_.walls.size() * 4 : 0};
}

bool GpuGasGrid::setSources(const std::vector<Source>& sources) {
    if (!ready() || sources.size() > kMaxSources) return false;
    for (const auto& s : sources)
        if (!s.valid()) return false;
    s_.sources = sources;
    return true;
}

bool GpuGasGrid::translate(float3 delta) {
    if (!ready() || !finite(delta)) return false;
    Config next = s_.config;
    next.origin = next.origin + delta;
    if (!next.valid()) return false;
    auto sources = s_.sources;
    for (auto& s : sources) {
        s.position = s.position + delta;
        if (!s.valid()) return false;
    }
    if (!translateQueuedImpulse(delta)) return false;
    s_.config = next;
    s_.sources = std::move(sources);
    return true;
}

bool GpuGasGrid::translateQueuedImpulse(float3 delta) {
    if (!s_.impulse) return true;
    Source moved = s_.once;
    moved.position = moved.position + delta;
    if (!moved.valid()) return false;
    s_.once = moved;
    return true;
}

bool GpuGasGrid::setWind(float3 v) {
    if (!ready() || !bounded(v, 100)) return false;
    s_.config.wind = v;
    return true;
}

bool GpuGasGrid::setGravity(float3 v) {
    if (!ready() || !bounded(v, 100)) return false;
    s_.config.gravity = v;
    return true;
}

bool GpuGasGrid::queueImpulse(const Source& source, float seconds) {
    if (!ready() || s_.impulse || !source.valid() || !between(seconds, 0, 1)) return false;
    s_.once = source;
    s_.seconds = seconds;
    s_.impulse = true;
    return true;
}

bool GpuGasGrid::canEncode() const {
    return ready() && s_.device->gpuHealthy() && s_.device->canUpdateSharedBuffers() && s_.device->gpuSubmissionFence();
}

bool GpuGasGrid::pass(bool empty) {
    if (!ready()) {
        if (!empty) ++s_.now[Refused];
        return fail(empty ? "GPU volume clear requires active healthy frame" : "GPU volume requires active healthy frame and mask upload");
    }
    gfx::DeviceDoor door(*s_.device);
    const Config& c = s_.config;
    const ThreadMemory memory;
    error_ = text((empty ? nemi_fdg_gas_gpu_clear : nemi_fdg_gas_gpu_step)(
        door.door(), row(s_.parts), row(s_.now), {s_.walls.data(), int64_t(s_.walls.size())}, numbers(&c), int32_t(c.dimension),
        int32_t(c.pressureIterations), numbers(s_.sources.data(), s_.sources.size()), numbers(&s_.once), s_.impulse ? s_.seconds : -1.f));
    if (!error_.empty()) return false;
    s_.impulse = false;
    return true;
}

bool GpuGasGrid::clear() { return pass(true); }
bool GpuGasGrid::step() { return pass(false); }

bool GpuGasGrid::depositParticles(gfx::Device& owner, gfx::BufferHandle states, uint32_t slots, float3 rates, float seconds) {
    if (&owner != s_.device || !canEncode() || !published() || !states.valid() || !slots || slots > 262144 || !bounded(rates, 100) || rates.x < 0 ||
        rates.y < 0 || rates.z < 0 || !between(seconds, 0, .1f))
        return fail("Invalid particle deposition request");
    if (seconds == 0 || (rates.x == 0 && rates.y == 0 && rates.z == 0)) return true;
    if (!s_.parts[Give]) s_.parts[Give] = compute::createPipeline(owner, compute::gas::fromParticles(), "SpectraFX particle deposition").id;
    if (!s_.parts[Give]) return fail("Particle deposition shader unavailable");
    if (!s_.parts[Counts]) {
        const size_t bytes = s_.walls.size() * sizeof(uint32_t);
        if (!s_.budget->reserve(bytes)) return fail("Particle deposition allocation denied");
        gfx::BufferDesc desc;
        desc.type = gfx::BufferType::Storage;
        desc.usage = gfx::Usage::Immutable;
        desc.size = bytes;
        desc.label = "SpectraFX particle deposition counts";
        s_.parts[Counts] = owner.createBuffer(desc).id;
        if (!s_.parts[Counts]) {
            s_.budget->retire(bytes, 0);
            s_.budget->collect(owner.gpuCompletedFence());
            return fail("Particle deposition allocation failed");
        }
        s_.bytes += bytes;
    }
    gfx::DeviceDoor door(owner);
    const ThreadMemory memory;
    error_ = text(nemi_fdg_gas_gpu_give(door.door(), row(s_.parts), row(s_.now), numbers(&s_.config), int32_t(s_.config.dimension), int32_t(states.id), slots,
                                        rates.x * seconds, rates.y * seconds, rates.z * seconds));
    return error_.empty();
}

GpuVolumeView GpuGasGrid::view() {
    if (!published() || !s_.device->gpuSubmissionFence()) return {};
    gfx::DeviceDoor door(*s_.device);
    const SmallMemory memory;
    nemi_fdg_gas_gpu_mark(door.door(), row(s_.now));
    return {s_.device, {s_.parts[Cells + size_t(s_.now[Current])]}, {s_.parts[Solid]}, s_.config.origin, s_.config.cellSize, s_.config.dimension,
            uint64_t(s_.now[Ticks])};
}

bool GpuGasGrid::snapshot(std::vector<GpuCell>& output) {
    if (!published() || s_.device->gpuSubmissionFence() || !s_.device->canUpdateSharedBuffers()) return false;
    std::vector<GpuCell> next(s_.walls.size());
    if (!s_.device->readBuffer({s_.parts[Cells + size_t(s_.now[Current])]}, next.data(), next.size() * sizeof(GpuCell))) return false;
    output.swap(next);
    return true;
}

// ---- drawing

int drawVolume(gfx::Device& d, gfx::ComputeHandle kernel, gfx::TextureHandle scene, gfx::TextureHandle depth, gfx::TextureHandle target,
               std::array<gfx::BufferHandle, 3> buffers, const render::mat4& inverse, std::array<uint32_t, 4> size, const VolumeViewRow& view,
               const Material& material, const std::vector<PointLight>& lights) {
    static_assert(sizeof(VolumeViewRow) == 23 * 4 && sizeof(PointLight) == 8 * 4 && sizeof(Material) == 14 * 4 && sizeof(buffers) == 3 * 4);
    int32_t ids[3] = {int32_t(buffers[0].id), int32_t(buffers[1].id), int32_t(buffers[2].id)};
    gfx::DeviceDoor door(d);
    const SmallMemory memory;
    return nemi_fdg_volume_draw(door.door(), int32_t(kernel.id), int32_t(scene.id), int32_t(depth.id), int32_t(target.id),
                                {ids, ids[2] ? 3 : ids[1] ? 2 : 1}, {const_cast<float*>(inverse.m), 16}, row(size), numbers(&view), numbers(&material),
                                numbers(lights.data(), lights.size()));
}

bool undoes(const render::mat4& a, const render::mat4& b, float slack) {
    const SmallMemory memory;
    return nemi_fdg_volume_undoes({const_cast<float*>(a.m), 16}, {const_cast<float*>(b.m), 16}, slack);
}

size_t volumeHead(render::float4* to, const functional::GpuProgram& p, const GpuVolumeView* gas, const functional::HybridSettings& h, const Material& material,
                  bool indexed, bool filtered) {
    const float3 size = p.hi - p.lo;
    float head[8] = {float(p.count), float(p.maskCount), float(p.globalMaskBits), p.time, p.detailLevel, size.x, size.y, size.z};
    float field[13] = {};
    if (gas) {
        const float all[13] = {gas->origin.x,     gas->origin.y,      gas->origin.z,  gas->cellSize, float(gas->dimension), h.gasDensity,   h.gasEmission,
                               h.functionDensity, h.functionEmission, h.heatCoupling, h.heatWidth,   h.flowSeconds,         h.maxFlowOffset};
        std::copy(all, all + 13, field);
    }
    const render::float4 ways[3] = {p.transportOrigin, p.transportFlow, p.transportReaction};
    const SmallMemory memory;
    return size_t(nemi_fdg_volume_head({&to->x, 40}, {head, 8}, numbers(ways, 3), {field, gas ? 13 : 0}, numbers(&material), indexed, filtered));
}

} // namespace nemi::spectra::volume
