// SYNAPSE sessions, see NeuralSession.h. The plans are engine/fledge/neural_plan.fdg, the kernels neural.fdg there with their GPU twins in
// GpuNeural.h.
#include "NeuralSession.h"
#include "GpuNeural.h"
#include "NeuralRow.h"
#include "engine/compute/ComputeProfile.h"
#include "engine/core/WorkerPool.h"
#include "engine/fledge/NeuralPlan.h"

#include <algorithm>
#include <chrono>
#include <cstring>
#include <optional>
#include <memory>

namespace nemi::neural {
namespace {

// CPU execution of one step; a large one is split over the host's worker pool (its parts are independent).
void runStepCpu(const StepParams& p, const StepMemory<float>& m, WorkerPool* pool) {
    const auto step = kernelStep(p, m);
    const Kernel k = Kernel(p.kernel);
    const bool rows = k == Kernel::Conv || k == Kernel::ConvTranspose;
    const uint32_t parts = fledge::neural::parts(step);
    if (!pool || pool->lanes() <= 1 || parts <= 1 || p.count < (rows || k == Kernel::MatMul ? 4096u : 16384u)) {
        fledge::neural::run(step, 0, parts);
        return;
    }
    pool->parallelForRanges(parts, std::max<size_t>(rows ? 1 : 1024, parts / (pool->lanes() * 4)),
                            [&](size_t b, size_t e) { fledge::neural::run(step, uint32_t(b), uint32_t(e)); });
}

// The row of a plan (engine/fledge/neural_plan.fdg, `row`).
struct PlanRow {
    std::span<const int32_t> row;
    size_t at = 16;   // behind the head

    enum Head { Asks, Memory, Folded, Fused, ProductsLow, ProductsHigh, Weights, Steps, Recipes, Constants, Inputs, Outputs, Guards, Place, Many, Name };
    uint32_t head(Head h) const { return uint32_t(row[h]); }
    int32_t next() { return row[at++]; }
    int64_t wide() {
        const uint32_t low = uint32_t(next());
        return int64_t(uint64_t(uint32_t(next())) << 32 | low);
    }
    std::span<const int32_t> take(size_t many) {
        at += many;
        return row.subspan(at - many, many);
    }

    StepParams step() {
        StepParams p;
        p.kernel = uint32_t(next());
        p.count = uint32_t(next());
        std::memcpy(p.slot.data(), take(8).data(), sizeof p.slot);
        std::memcpy(p.i.data(), take(64).data(), sizeof p.i);
        std::memcpy(p.f.data(), take(8).data(), sizeof p.f);
        return p;
    }
    // The constants from the one with the number `known` on; those before stand in `weights` already.
    void weights(const std::vector<const TensorData*>& tensors, size_t& known, std::vector<float>& weights) {
        const auto recipes = take(size_t(head(Recipes)) * 4);
        const auto constants = take(head(Constants));
        weights.resize(head(Weights), 0.f);
        for (; known < head(Recipes); ++known) {
            const auto recipe = recipes.subspan(known * 4, 4);
            float* to = weights.data() + recipe[0];
            const size_t many = size_t(recipe[1]);
            if (recipe[2] < 0) std::memcpy(to, constants.data() + recipe[3], many * sizeof(float));
            else if (const TensorData& t = *tensors[size_t(recipe[2])]; t.isInt())
                for (size_t i = 0; i < many; ++i) to[i] = float(t.at(i));
            else std::memcpy(to, t.floats.data(), many * sizeof(float));
        }
    }
    PlanIo port(const ValueInfo& info, bool input) {
        PlanIo io{info.name, {}, info.type, uint32_t(next())};
        const bool whole = next() != 0;
        if (!input) io.type = whole ? DType::Int64 : DType::Float;
        io.shape.resize(size_t(next()));
        for (int64_t& d : io.shape) d = wide();
        return io;
    }
};

double numberOf(const void* tensors, int32_t tensor, int32_t at) {
    return (*static_cast<const std::vector<const TensorData*>*>(tensors))[size_t(tensor)]->at(size_t(at));
}

// Plans `model`. Where a shape depends on numbers of the run, the steps so far run on `inputs`, and the plan is made again with the answer.
bool makePlan(const NeuralModel& model, const SessionOptions& options, const std::vector<std::vector<float>>* inputs, NeuralPlan& out,
              std::string& error, bool* dataDependent) {
    out = NeuralPlan{};
    const auto tensors = tensorsOf(model);
    const auto network = rowOf(model, false);
    fledge::neural::PlanSettings settings;
    settings.shapes = options.inputShapes;
    settings.other = options.defaultDim;
    settings.fuse = options.fuseActivations;
    settings.exact = options.deterministic;
    settings.seed = options.seed;
    std::vector<float> answers, arena;
    size_t weightsKnown = 0, stepsDone = 0;
    for (;; ++settings.answers) {
        settings.numbers = answers;
        std::string why;
        const auto made = fledge::neural::planNetwork(network, settings, numberOf, &tensors, why);
        if (made.empty()) {
            error = "SYNAPSE: " + why;
            out = NeuralPlan{};
            return false;
        }
        PlanRow row{made};
        const bool asks = row.head(PlanRow::Asks) != 0;
        if (asks && !inputs) {
            std::string name;
            for (const int32_t c : std::span(made).last(row.head(PlanRow::Name))) name += char(c);
            if (dataDependent) *dataDependent = true;
            error = "SYNAPSE: shapes depend on input values ('" + name + "' decides a shape at run time); plan with planModelFor or run a session";
            return false;
        }
        out.steps.clear();
        for (uint32_t s = 0; s < row.head(PlanRow::Steps); ++s) out.steps.push_back(row.step());
        row.weights(tensors, weightsKnown, out.weights);
        for (const ValueInfo& i : model.inputs) out.inputs.push_back(row.port(i, true));
        if (asks) {
            // Each buffer of an unfinished plan has a place of its own, so the steps of the tries before need not run again.
            const bool first = arena.empty();
            arena.resize(row.head(PlanRow::Memory), 0.f);
            for (size_t i = 0; first && i < out.inputs.size() && i < inputs->size(); ++i)
                std::copy_n((*inputs)[i].begin(), std::min<size_t>((*inputs)[i].size(), out.inputs[i].count()), arena.begin() + out.inputs[i].slot);
            const StepMemory<float> memory{out.weights, arena};
            for (; stepsDone < out.steps.size(); ++stepsDone) runStepCpu(out.steps[stepsDone], memory, options.workers);
            const auto from = arena.begin() + row.head(PlanRow::Place);
            answers.insert(answers.end(), from, from + row.head(PlanRow::Many));
            out.inputs.clear();
            continue;
        }
        for (const ValueInfo& o : model.outputs) out.outputs.push_back(row.port(o, false));
        for (uint32_t g = 0; g < row.head(PlanRow::Guards); ++g) {
            PlanGuard guard;
            guard.step = uint32_t(row.next());
            guard.slot = uint32_t(row.next());
            guard.values.resize(size_t(row.next()));
            if (!guard.values.empty()) std::memcpy(guard.values.data(), row.take(guard.values.size()).data(), guard.values.size() * sizeof(float));
            out.guards.push_back(std::move(guard));
        }
        out.arenaSize = row.head(PlanRow::Memory);
        out.foldedNodes = row.head(PlanRow::Folded);
        out.fusedActivations = row.head(PlanRow::Fused);
        out.multiplyAdds = uint64_t(row.head(PlanRow::ProductsHigh)) << 32 | row.head(PlanRow::ProductsLow);
        return true;
    }
}

}  // namespace

bool planModel(const NeuralModel& model, const SessionOptions& options, NeuralPlan& out, std::string& error, bool* dataDependent) {
    if (dataDependent) *dataDependent = false;
    return makePlan(model, options, nullptr, out, error, dataDependent);
}

bool planModelFor(const NeuralModel& model, const SessionOptions& options, const std::vector<std::vector<float>>& inputs,
                  NeuralPlan& out, std::string& error) {
    return makePlan(model, options, &inputs, out, error, nullptr);
}

NeuralSession::NeuralSession() = default;
NeuralSession::~NeuralSession() {
    if (device_) device_->waitForSubmittedGpuWork();
    gpu_.reset();
    cache_.clear();
}

namespace {
std::vector<NeuralSession::StepGroup> groupsOf(const NeuralPlan& plan) {
    std::vector<NeuralSession::StepGroup> groups;
    for (uint32_t i = 0; i < plan.steps.size(); ++i) {
        const char* id = kernelTwinId(Kernel(plan.steps[i].kernel));
        const int twin = *id ? compute::computeTwinIndex(id) : -1;
        if (groups.empty() || groups.back().twin != twin) groups.push_back({i, i + 1, twin});
        else groups.back().end = i + 1;
    }
    return groups;
}

uint64_t ioBytes(const std::vector<PlanIo>& ios) {
    uint64_t bytes = 0;
    for (const PlanIo& io : ios)
        if (!(io.slot & kSlotConst)) bytes += uint64_t(io.count()) * sizeof(float);
    return bytes;
}

bool sameBits(const float* a, const std::vector<float>& b) { return std::memcmp(a, b.data(), b.size() * sizeof(float)) == 0; }
}  // namespace

bool NeuralSession::adopt(NeuralPlan&& plan, std::string& error) {
    gpu_.reset();
    plan_ = std::move(plan);
    arena_.assign(plan_.arenaSize, 0.f);
    groups_ = groupsOf(plan_);
    if (options_.backend != Backend::Cpu) {
        if (options_.device && GpuNeuralKernels::supported(*options_.device)) {
            auto runner = std::make_unique<GpuNeuralRunner>();
            if (runner->initialize(*options_.device, plan_)) {
                gpu_ = std::move(runner);
                device_ = options_.device;
            }
        }
        if (!gpu_ && options_.backend == Backend::Gpu) {
            error = options_.device ? "SYNAPSE: the GPU kernels could not be created on this device: " + options_.device->lastError()
                                    : "SYNAPSE: Backend::Gpu needs SessionOptions::device";
            return false;
        }
    }
    return true;
}

bool NeuralSession::create(const NeuralModel& model, const SessionOptions& options, std::string& error) {
    return createShared(model, nullptr, options, error);
}

bool NeuralSession::create(std::shared_ptr<const NeuralModel> model, const SessionOptions& options, std::string& error) {
    if (!model) { error = "SYNAPSE: no model"; return false; }
    const NeuralModel& m = *model;
    return createShared(m, std::move(model), options, error);
}

bool NeuralSession::createShared(const NeuralModel& model, std::shared_ptr<const NeuralModel> shared, const SessionOptions& options,
                                 std::string& error) {
    if (device_) device_->waitForSubmittedGpuWork();
    valid_ = false;
    gpu_.reset();
    cache_.clear();
    device_ = nullptr;
    groups_.clear();
    plan_ = NeuralPlan{};
    arena_.clear();
    dynamic_ = false;
    plansMade_ = 0;
    model_.reset();
    stage_.clear();
    stageIo_.clear();
    options_ = options;
    profiler_ = options.profiler;
    NeuralPlan plan;
    bool dataDependent = false;
    if (!planModel(model, options, plan, error, &dataDependent)) {
        if (!dataDependent) return false;
        // Shapes depend on values: plan at run() for the actual inputs. Input shapes are known now.
        error.clear();
        dynamic_ = true;
        model_ = shared ? std::move(shared) : std::make_shared<NeuralModel>(model);
        for (const ValueInfo& vi : model.inputs) {
            Shape s = vi.shape;
            for (const auto& [name, given] : options.inputShapes)
                if (name == vi.name) s = given;
            for (int64_t& d : s)
                if (d < 0) d = options.defaultDim;
            stageIo_.push_back({vi.name, s, vi.type, 0});
            stage_.emplace_back(size_t(elementCount(s)), 0.f);
        }
        if (options.backend != Backend::Cpu) {
            if (options.device && GpuNeuralKernels::supported(*options.device)) device_ = options.device;
            else if (options.backend == Backend::Gpu) {
                error = options.device ? "SYNAPSE: the GPU kernels are not supported on this device" : "SYNAPSE: Backend::Gpu needs SessionOptions::device";
                return false;
            }
        }
        valid_ = true;
        return true;
    }
    if (!adopt(std::move(plan), error)) return false;
    valid_ = true;
    return true;
}

// CPU run of the current plan with its guards. 1 done, 0 a guard did not hold.
static int runPlanCpu(const NeuralPlan& plan, std::vector<float>& arena, const std::vector<NeuralSession::StepGroup>& groups,
                      compute::ComputeProfiler* profiler, WorkerPool* pool) {
    const StepMemory<float> mem{plan.weights, arena};
    size_t g = 0;
    auto guardsHold = [&](uint32_t step) {
        for (; g < plan.guards.size() && plan.guards[g].step <= step; ++g)
            if (!sameBits(arena.data() + plan.guards[g].slot, plan.guards[g].values)) return false;
        return true;
    };
    const bool profiled = profiler && profiler->active();
    if (plan.guards.empty() && !profiled) {
        for (const StepParams& p : plan.steps) runStepCpu(p, mem, pool);
        return 1;
    }
    for (const NeuralSession::StepGroup& grp : groups) {
        std::optional<compute::ComputeScope> scope;
        if (profiled && grp.twin >= 0) scope.emplace(profiler, grp.twin, compute::ComputePath::Cpu);
        for (uint32_t i = grp.first; i < grp.end; ++i) {
            if (!guardsHold(i)) return 0;
            runStepCpu(plan.steps[i], mem, pool);
        }
    }
    return guardsHold(uint32_t(plan.steps.size())) ? 1 : 0;
}

bool NeuralSession::runCpu() {
    if (!valid_) return false;
    if (dynamic_) {
        auto keep = std::move(gpu_);   // plan and run on the CPU for this call
        Backend saved = options_.backend;
        options_.backend = Backend::Cpu;
        const bool ok = runDynamic();
        options_.backend = saved;
        if (!gpu_) gpu_ = std::move(keep);
        return ok;
    }
    return runPlanCpu(plan_, arena_, groups_, profiler_, options_.workers) == 1;
}

bool NeuralSession::encodeGpu() {
    if (!valid_ || !gpu_ || !device_) return false;
    if (!plan_.guards.empty() || dynamic_) { lastError_ = "SYNAPSE: shapes of this model depend on data; use run()"; return false; }
    for (const PlanIo& io : plan_.inputs) gpu_->writeInput(*device_, io.slot, arena_.data() + io.slot, io.count());
    bool ok = true;
    if (!profiler_ || !profiler_->active()) {
        ok = gpu_->encode(*device_, plan_);
    } else {
        // One host + GPU timestamp scope per kernel family run; the input upload is counted on the first one.
        bool first = true;
        for (const StepGroup& g : groups_) {
            if (g.twin < 0) { ok = gpu_->encode(*device_, plan_, g.first, g.end); }
            else {
                compute::GpuComputeScope<gfx::Device> scope(profiler_, g.twin, *device_);
                if (first) scope.transfer(ioBytes(plan_.inputs), 0);
                first = false;
                ok = gpu_->encode(*device_, plan_, g.first, g.end);
            }
            if (!ok) break;
        }
    }
    if (!ok) { lastError_ = "SYNAPSE: GPU encode failed: " + device_->lastError(); return false; }
    return true;
}

bool NeuralSession::fetchGpu() {
    if (!valid_ || !gpu_ || !device_) return false;
    if (!gpu_->readOutputs(*device_, readback_)) { lastError_ = "SYNAPSE: GPU read-back failed: " + device_->lastError(); return false; }
    if (profiler_ && profiler_->active() && !groups_.empty() && groups_.back().twin >= 0)
        profiler_->addTransfer(groups_.back().twin, 0, uint64_t(readback_.size()) * sizeof(float));
    for (const PlanIo& io : plan_.outputs)
        if (!(io.slot & kSlotConst)) std::copy_n(readback_.data() + io.slot, io.count(), arena_.data() + io.slot);
    return true;
}

// Current plan on the chosen backend, checking its guards. GPU: one frame per stretch between guard steps, the guards
// are read back with the outputs prefix (guarded buffers are placed there).
int NeuralSession::execute() {
    if (!gpu_ || options_.backend == Backend::Cpu) return runPlanCpu(plan_, arena_, groups_, profiler_, options_.workers);
    std::vector<uint32_t> cuts;
    for (const PlanGuard& g : plan_.guards)
        if (cuts.empty() || cuts.back() != g.step) cuts.push_back(g.step);
    cuts.push_back(uint32_t(plan_.steps.size()));
    uint32_t from = 0;
    size_t gi = 0;
    for (uint32_t cut : cuts) {
        device_->beginFrame(8, 8);
        if (from == 0)
            for (const PlanIo& io : plan_.inputs) gpu_->writeInput(*device_, io.slot, arena_.data() + io.slot, io.count());
        const bool encoded = gpu_->encode(*device_, plan_, from, cut);
        device_->endFrame();
        if (!encoded || !device_->waitForSubmittedGpuWork() || !device_->gpuHealthy()) {
            lastError_ = "SYNAPSE: GPU work failed: " + device_->lastError();
            return -1;
        }
        if (!gpu_->readOutputs(*device_, readback_)) { lastError_ = "SYNAPSE: GPU read-back failed: " + device_->lastError(); return -1; }
        for (; gi < plan_.guards.size() && plan_.guards[gi].step <= cut; ++gi) {
            const PlanGuard& g = plan_.guards[gi];
            if (g.slot + g.values.size() > readback_.size() || !sameBits(readback_.data() + g.slot, g.values)) return 0;
        }
        from = cut;
    }
    for (const PlanIo& io : plan_.outputs)
        if (!(io.slot & kSlotConst)) std::copy_n(readback_.data() + io.slot, io.count(), arena_.data() + io.slot);
    return 1;
}

void NeuralSession::swapCurrent(Planned& p) {
    std::swap(plan_, p.plan);
    std::swap(arena_, p.arena);
    std::swap(gpu_, p.gpu);
    std::swap(groups_, p.groups);
}

bool NeuralSession::runDynamic() {
    auto load = [&] {
        for (size_t i = 0; i < plan_.inputs.size() && i < stage_.size(); ++i)
            std::copy_n(stage_[i].begin(), std::min<size_t>(stage_[i].size(), plan_.inputs[i].count()), arena_.begin() + plan_.inputs[i].slot);
    };
    const bool cpu = options_.backend == Backend::Cpu;
    auto attempt = [&]() -> int {
        if (cpu) return runPlanCpu(plan_, arena_, groups_, profiler_, options_.workers);
        return execute();
    };
    if (plansMade_ > 0) {
        load();
        int r = attempt();
        if (r < 0) return false;
        if (r == 1) return true;
        for (Planned& c : cache_) {
            swapCurrent(c);
            load();
            r = attempt();
            if (r < 0) return false;
            if (r == 1) return true;
        }
    }
    NeuralPlan plan;
    std::string error;
    if (!planModelFor(*model_, options_, stage_, plan, error)) { lastError_ = error; return false; }
    if (plansMade_ > 0) {
        cache_.insert(cache_.begin(), Planned{});
        swapCurrent(cache_.front());
        if (cache_.size() + 1 > std::max<uint32_t>(options_.maxPlans, 1)) cache_.resize(std::max<uint32_t>(options_.maxPlans, 1) - 1);
    }
    if (!adopt(std::move(plan), error)) { lastError_ = error; return false; }
    ++plansMade_;
    load();
    const int r = attempt();
    if (r == 1) return true;
    if (r == 0 && !cpu && runPlanCpu(plan_, arena_, groups_, profiler_, options_.workers) == 1) return true;   // GPU rounding moved a guarded value
    if (r == 0) lastError_ = "SYNAPSE: a data-dependent value changed between planning and running";
    return false;
}

bool NeuralSession::run() {
    if (!valid_) return false;
    if (dynamic_) return runDynamic();
    if (!gpu_) return runCpu();
    device_->beginFrame(8, 8);
    const bool encoded = encodeGpu();
    device_->endFrame();
    // A synchronous run blocks the caller while it waits and reads back: count that on the last family's row.
    const bool timed = profiler_ && profiler_->active() && !groups_.empty() && groups_.back().twin >= 0;
    const auto start = std::chrono::steady_clock::now();
    if (!device_->waitForSubmittedGpuWork() || !device_->gpuHealthy()) { lastError_ = "SYNAPSE: GPU work failed: " + device_->lastError(); return false; }
    const bool fetched = encoded && fetchGpu();
    if (timed)
        profiler_->addHostTime(groups_.back().twin, compute::ComputePath::Gpu,
                               uint64_t(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - start).count()));
    return fetched;
}

std::span<float> NeuralSession::input(std::string_view name) {
    if (dynamic_) {
        for (size_t i = 0; i < stageIo_.size(); ++i)
            if (stageIo_[i].name == name) return stage_[i];
        return {};
    }
    for (const PlanIo& io : plan_.inputs)
        if (io.name == name) return std::span<float>(arena_).subspan(io.slot, io.count());
    return {};
}

std::span<const float> NeuralSession::output(std::string_view name) const {
    for (const PlanIo& io : plan_.outputs)
        if (io.name == name) {
            if (io.slot & kSlotConst) return std::span<const float>(plan_.weights).subspan(io.slot & ~kSlotConst, io.count());
            return std::span<const float>(arena_).subspan(io.slot, io.count());
        }
    return {};
}

const Shape* NeuralSession::inputShape(std::string_view name) const {
    for (const PlanIo& io : dynamic_ ? stageIo_ : plan_.inputs)
        if (io.name == name) return &io.shape;
    return nullptr;
}

const Shape* NeuralSession::outputShape(std::string_view name) const {
    for (const PlanIo& io : plan_.outputs)
        if (io.name == name) return &io.shape;
    return nullptr;
}

}  // namespace nemi::neural
