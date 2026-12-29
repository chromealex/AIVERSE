// RtDeform: the C++ side of engine/fledge/ray_pose.fdg (see RtDeform.h).
#include "RtDeform.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/rt_deform.h"
#include "engine/fledge/Call.h"
#include "Model.h"
#include "RtDeformVisibilityValidation.h"
#include <array>
#include <bit>
#include <new>

namespace nemi::render {
namespace {
// The ledger of GPU memory behind a door of gpu.c, in the order of ray_pose.fdg.
enum class Ledger : int32_t { Reserve, Retire, Collect };
struct LedgerDoor {
    int64_t (*call)(LedgerDoor*, int32_t what, int64_t a, int64_t b, const void*);
};
static_assert(sizeof(ModelVertex) == 60 && kMaxPaletteJoints == 80 && kMaxMorphTargets == 64, "ray_pose.fdg has the same numbers");

// A job as ray_pose.fdg reads it.
using Row = std::array<int64_t, 30>;
Row rowOf(const RtDeformJob& j, std::span<const float> params, uint32_t joints, bool changed, gfx::BufferHandle status = {},
          gfx::BufferHandle excluded = {}) {
    const auto bits = [](float x) { return int64_t(std::bit_cast<uint32_t>(x)); };
    return {int64_t(j.poseKey), j.source.id, int64_t(j.sourceOffset), j.bufferVertices, j.firstVertex, j.vertexCount, j.mode, j.params, j.morphParams,
            j.bakedTex.id, bits(j.bakedRowA), bits(j.bakedRowB), bits(j.bakedMix), j.morphTex.id, j.morphActive, j.morphTexel, j.morphFirstVertex,
            j.morphVertexCount, j.morphTargets, j.morphTexWidth, j.sourceStorageBindable, int64_t(reinterpret_cast<intptr_t>(params.data())),
            int64_t(params.size()), changed, joints, status.id, excluded.id, j.model ? j.model->vb.id : 0u, j.model ? j.model->ib.id : 0u,
            j.model != nullptr};
}
} // namespace

bool validateRtDeformVisibilityJob(const gfx::Device& dev, const RtDeformJob& job, std::span<const float> params, uint32_t paletteCount) {
    Row row = rowOf(job, params, paletteCount, false);
    gfx::DeviceDoor door(const_cast<gfx::Device&>(dev));
    return nemi_fdg_ray_pose_good(door.door(), {row.data(), int64_t(row.size())}, {const_cast<float*>(params.data()), int64_t(params.size())});
}

struct RtDeform::State : LedgerDoor {
    struct Inside {
        explicit Inside(fl_memory* m) : before(nemi_fdg_memory_use(m)) {}
        ~Inside() { nemi_fdg_memory_use(before); }
        Inside(const Inside&) = delete;
        Inside& operator=(const Inside&) = delete;
        fl_memory* before;
    };
    explicit State(bool checked) : LedgerDoor{&State::ask} {
        if (!memory) throw std::bad_alloc();
        const Inside inside(memory);
        poses = nemi_fdg_ray_poses(static_cast<LedgerDoor*>(this), facts, checked);
    }
    ~State() { nemi_fdg_memory_free(memory); }
    State(const State&) = delete;
    State& operator=(const State&) = delete;

    static int64_t ask(LedgerDoor* self, int32_t what, int64_t a, int64_t b, const void*) {
        auto& s = *static_cast<State*>(self);
        const Inside inside(s.outside);
        const Ledger op{what};
        if (op == Ledger::Reserve && !s.budget) s.budget = s.device->acquireGpuAllocationBudget();
        if (!s.budget) return 2;
        if (op != Ledger::Retire) s.budget->collect(s.device->gpuCompletedFence());
        if (op == Ledger::Reserve) return s.budget->reserve(size_t(a));
        if (op == Ledger::Retire) s.budget->retire(size_t(a), uint64_t(b));
        return 0;
    }

    int64_t facts[8]{};
    bool changed = true;   // the numbers, since the last job
    gfx::Device* device = nullptr;
    std::shared_ptr<gfx::GpuAllocationBudget> budget;
    fl_memory* memory = nemi_fdg_memory_new(0);
    fl_memory* outside = nullptr;
    decltype(nemi_fdg_ray_poses(nullptr, nullptr, false)) poses{};
};

RtDeform::RtDeform(RtDeformPurpose purpose) : purpose_(purpose), state_(std::make_unique<State>(purpose == RtDeformPurpose::CheckedVisibility)) {}
RtDeform::~RtDeform() = default;   // GPU objects are released by releaseAll on the render thread

int64_t RtDeform::run(int what, const gfx::Device* dev, const RtDeformJob* job, int64_t a, int64_t b, std::span<const float> params,
                      uint32_t joints, gfx::BufferHandle status, gfx::BufferHandle excluded) const {
    State& s = *state_;
    s.device = const_cast<gfx::Device*>(dev);
    Row row{};
    if (job) row = rowOf(*job, params, joints, s.changed, status, excluded);
    const compute::Kernel kernel = purpose_ == RtDeformPurpose::CheckedVisibility ? compute::rt_deform::bendChecked() : compute::rt_deform::bend();
    int64_t out;
    if (dev) {
        gfx::DeviceDoor door(*s.device);
        const State::Inside inside(s.memory);
        s.outside = inside.before;
        out = s.poses.fn(s.poses.ctx, PoseDo(what), door.door(), row.data(), const_cast<compute::Kernel*>(&kernel), a, b);
    } else {
        const State::Inside inside(s.memory);
        s.outside = inside.before;
        out = s.poses.fn(s.poses.ctx, PoseDo(what), nullptr, row.data(), nullptr, a, b);
    }
    stats_.dispatches = uint32_t(s.facts[0]), stats_.failed = uint32_t(s.facts[1]), stats_.buffers = uint32_t(s.facts[2]);
    stats_.bufferBytes = size_t(s.facts[3]), stats_.totalDispatches = uint64_t(s.facts[4]);
    if (s.facts[5]) {
        const fledge::detail::SmallMemory small;
        error_ = fledge::detail::text(nemi_fdg_ray_pose_error(int32_t(s.facts[5])));
        if (dev && error_.ends_with(": ")) error_ += dev->lastError();
    }
    return out;
}

void RtDeform::beginFrame() {
    jobs_.clear();
    params_.clear();
    stats_.jobs = 0;
    ++frame_;
    state_->changed = true;
    run(PoseDo_FRAME, nullptr);
}

uint32_t RtDeform::addParams(const float* vec4s, uint32_t count) {
    const uint32_t first = uint32_t(params_.size() / 4);
    params_.insert(params_.end(), vec4s, vec4s + size_t(count) * 4);
    state_->changed = true;
    return first;
}

uint32_t RtDeform::addJob(const RtDeformJob& job) {
    jobs_.push_back(job);
    ++stats_.jobs;
    return uint32_t(jobs_.size() - 1);
}

bool RtDeform::supported(const gfx::Device& dev, bool storageSource) const {
    gfx::DeviceDoor door(const_cast<gfx::Device&>(dev));
    return nemi_fdg_ray_poses_supported(door.door(), purpose_ == RtDeformPurpose::CheckedVisibility, storageSource);
}

gfx::BufferHandle RtDeform::poseBuffer(gfx::Device& dev, uint64_t poseKey, uint32_t vertices) {
    if (purpose_ == RtDeformPurpose::CheckedVisibility && visibilityDevice_ != &dev) return {};
    return {uint32_t(run(PoseDo_POSE, &dev, nullptr, int64_t(poseKey), vertices))};
}

gfx::BufferHandle RtDeform::existingPose(uint64_t poseKey, uint32_t vertices) {
    return {uint32_t(run(PoseDo_KNOWN, nullptr, nullptr, int64_t(poseKey), vertices))};
}

bool RtDeform::dispatch(gfx::Device& dev, uint32_t jobIndex, bool checkedUpload) {
    static const RtDeformJob none;
    const RtDeformJob* j = job(jobIndex);
    const bool ok = run(PoseDo_RUN, &dev, j ? j : &none, checkedUpload, 0, params_) != 0;
    if (ok) state_->changed = false;
    return ok;
}

gfx::BufferHandle RtDeform::dispatchVisibilityPose(gfx::Device& dev, const RtDeformJob& j, std::span<const float> params, uint32_t paletteCount,
                                                   gfx::BufferHandle status, gfx::BufferHandle excludedDestination) {
    if (visibilityDevice_ && visibilityDevice_ != &dev) return {};
    const auto pose = run(PoseDo_CHECKED, &dev, &j, 0, 0, params, paletteCount, status, excludedDestination);
    if (state_->facts[7]) visibilityDevice_ = &dev;
    return {uint32_t(pose)};
}

bool RtDeform::visibilityCompatible(const gfx::Device& dev) const noexcept {
    return purpose_ == RtDeformPurpose::CheckedVisibility && (!visibilityDevice_ || visibilityDevice_ == &dev) &&
           rtDeformVisibilityBackendSupported(dev) && dev.gpuHealthy();
}

bool RtDeform::visibilityUsesBuffer(gfx::BufferHandle h) const noexcept { return run(PoseDo_USES, nullptr, nullptr, h.id) != 0; }

bool RtDeform::visibilityReleaseReady(const gfx::Device& dev) const noexcept {
    return purpose_ != RtDeformPurpose::CheckedVisibility ||
           ((!visibilityDevice_ || visibilityDevice_ == &dev) && run(PoseDo_READY, &dev) != 0);
}

void RtDeform::collect(gfx::Device& dev, uint64_t, uint32_t frames) {
    if (purpose_ == RtDeformPurpose::CheckedVisibility && visibilityDevice_ != &dev) return;
    run(PoseDo_COLLECT, &dev, nullptr, frames);
}

void RtDeform::releaseAll(gfx::Device& dev) {
    if (!visibilityReleaseReady(dev)) return;
    run(PoseDo_RELEASE, &dev);
    visibilityDevice_ = nullptr;
    if (purpose_ == RtDeformPurpose::CheckedVisibility) state_->budget.reset();
    state_->changed = true;
    stats_ = {};
}

} // namespace nemi::render
