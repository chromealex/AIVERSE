// SYNAPSE (engine/neural): GPU twin of the float neural-network kernels (NeuralOps.h), one kernel body per kernel
// kind for Vulkan / OpenGL ES 3.1 / Metal through the shared RHI compute path (engine/spatial/GpuComputeKernel.h).
//
// Every kernel computes one output element per thread with the same formula and the same sequential order of
// inner reductions as the CPU reference; operands come from two storage buffers, W (constants, read-only) and A
// (activations, read-write), addressed by StepParams::slot exactly like the CPU StepMemory. Kernels with more output
// elements than one dispatch allows run as several dispatches with a base index.
//
// Integer kernels (Quantize, QMatMul, QConv; NeuralQuant.h): integer accumulation and requantization (GLSL builds the
// 64-bit product with imulExtended / uaddCarry, Metal uses long) and one rounded float multiply: BitExact.
// Float kernels check: Tolerance (float32; GPU exp / tanh / pow and fused multiply-add differ from the C library). Fixture
// tests/render/compute_gpu_neural_fixture.h: every kernel kind and the fixture models are compared element by element,
// |gpu - cpu| <= 1e-4 + 1e-3 |cpu| (stated in docs/neural.md); the integer path (stage N3) is bit-exact.
// Catalog: neural.gemm, neural.conv, neural.pointwise, neural.reduce, neural.layout, neural.recurrent (Tolerance),
// neural.int_gemm, neural.quantize (BitExact).
#pragma once
#include "NeuralOps.h"
#include "NeuralSession.h"
#include "engine/compute/shaders/generated/neural.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <algorithm>
#include <array>
#include <vector>

namespace nemi::neural {

// Compiled kernels of every kind; encodes plan steps against caller-owned W / A storage buffers.
class GpuNeuralKernels {
    spatial::GpuKernelSet set_;
public:
    static constexpr uint32_t kKinds = uint32_t(Kernel::Count) - 1;   // Kernel::None is not compiled
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 2); }
    uint32_t splitThreads = spatial::kMaxGpuQueryEntries;   // threads per dispatch (tests lower it to cover splitting)
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::neural::pointwise(), compute::neural::matrices(), compute::neural::convolution(),
             compute::neural::convolutionBack(), compute::neural::pool(), compute::neural::measureRows(),
             compute::neural::scaleRows(), compute::neural::reduce(), compute::neural::copy(),
             compute::neural::gather(), compute::neural::pad(), compute::neural::resize(),
             compute::neural::longMemory(), compute::neural::gated(), compute::neural::quantize(),
             compute::neural::matricesOfBytes(), compute::neural::convolutionOfBytes(), compute::neural::gatherEach(),
             compute::neural::gatherRows(), compute::neural::scatterRows(), compute::neural::runningSum(),
             compute::neural::placesNotZero(), compute::neural::noise()}, "SYNAPSE neural kernels");
    }
    bool ready(const gfx::Device& d) const { return set_.ready(d); }
    // One step inside the caller's open frame. Large steps are split into several dispatches.
    bool encode(gfx::Device& d, const StepParams& step, gfx::BufferHandle weights, gfx::BufferHandle arena) {
        if (!set_.ready(d) || !d.frameSerial() || step.kernel == 0 || step.kernel > kKinds || weights == arena) return false;
        StepParams p = step;
        const uint32_t split = std::clamp<uint32_t>(splitThreads, 1, spatial::kMaxGpuQueryEntries);
        for (uint32_t base = 0; base < step.count; base += split) {
            p.pad0 = base;   // head.z
            const uint32_t threads = std::min<uint32_t>(split, step.count - base);
            const bool ok = Kernel(step.kernel) == Kernel::Random ? set_.encode(d, step.kernel - 1, {arena}, &p, sizeof p, threads)
                                                                  : set_.encode(d, step.kernel - 1, {weights, arena}, &p, sizeof p, threads);
            if (!ok) return false;
        }
        return true;
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

// A planned model on the GPU: W uploaded once, A allocated once; inputs are written with updateBuffer, every step is
// encoded in order (the RHI orders compute dispatches with barriers) and outputs are read back from the arena prefix
// (the planner places graph outputs first).
class GpuNeuralRunner {
    GpuNeuralKernels kernels_;
    gfx::BufferHandle weights_{}, arena_{};
    gfx::Device* device_ = nullptr;
    uint32_t outputEnd_ = 0;
public:
    GpuNeuralRunner() = default;
    GpuNeuralRunner(const GpuNeuralRunner&) = delete;
    GpuNeuralRunner& operator=(const GpuNeuralRunner&) = delete;
    ~GpuNeuralRunner() { if (device_) shutdown(*device_); }

    bool initialize(gfx::Device& d, const NeuralPlan& plan) {
        if (device_ && device_ != &d) return false;
        if (!kernels_.initialize(d)) return false;
        device_ = &d;
        gfx::BufferDesc wd{};
        wd.type = gfx::BufferType::Storage;
        std::vector<float> w = plan.weights;
        w.resize(std::max<size_t>(w.size(), 4));
        wd.size = w.size() * sizeof(float);
        wd.data = w.data();
        weights_ = d.createBuffer(wd);
        gfx::BufferDesc ad{};
        ad.type = gfx::BufferType::Storage;
        std::vector<float> zero(std::max<uint32_t>(plan.arenaSize, 4), 0.f);
        ad.size = zero.size() * sizeof(float);
        ad.data = zero.data();
        arena_ = d.createBuffer(ad);
        outputEnd_ = 0;
        for (const PlanIo& o : plan.outputs)
            if (!(o.slot & kSlotConst)) outputEnd_ = std::max(outputEnd_, o.slot + o.count());
        for (const PlanGuard& g : plan.guards) outputEnd_ = std::max(outputEnd_, g.slot + uint32_t(g.values.size()));
        if (!weights_.valid() || !arena_.valid()) { shutdown(d); return false; }
        return true;
    }
    gfx::BufferHandle arena() const { return arena_; }
    GpuNeuralKernels& kernels() { return kernels_; }
    gfx::BufferHandle weights() const { return weights_; }
    uint32_t outputEnd() const { return outputEnd_; }

    // Writes an input region (floats at arena offset `slot`).
    void writeInput(gfx::Device& d, uint32_t slot, const float* data, uint32_t count) {
        d.updateBuffer(arena_, data, size_t(count) * sizeof(float), size_t(slot) * sizeof(float));
    }
    // Encodes every step inside the caller's open frame. False = do not use the results.
    bool encode(gfx::Device& d, const NeuralPlan& plan) { return encode(d, plan, 0, uint32_t(plan.steps.size())); }
    // Steps [first, end) only (the session encodes one kernel family at a time while profiling).
    bool encode(gfx::Device& d, const NeuralPlan& plan, uint32_t first, uint32_t end) {
        if (device_ != &d || end > plan.steps.size()) return false;
        for (uint32_t i = first; i < end; ++i)
            if (!kernels_.encode(d, plan.steps[i], weights_, arena_)) return false;
        return true;
    }
    // After GPU completion: the arena prefix that holds every output.
    bool readOutputs(gfx::Device& d, std::vector<float>& prefix) {
        prefix.resize(std::max<uint32_t>(outputEnd_, 1));
        return d.readBuffer(arena_, prefix.data(), prefix.size() * sizeof(float));
    }
    bool readArena(gfx::Device& d, std::vector<float>& all, uint32_t count) {
        all.resize(count);
        return d.readBuffer(arena_, all.data(), size_t(count) * sizeof(float));
    }
    void shutdown(gfx::Device& d) {
        if (device_ != &d) return;
        kernels_.shutdown(d);
        if (weights_.valid()) d.destroyBuffer(weights_);
        if (arena_.valid()) d.destroyBuffer(arena_);
        weights_ = {};
        arena_ = {};
        device_ = nullptr;
    }
};

}  // namespace nemi::neural
