#pragma once
// SHATTER D4: GPU twin of the deterministic debris tick (engine/destruction/Debris.h: integrate, contact, apply) on
// Metal, Vulkan and GLES 3.1 compute (engine/compute/shaders/debris.fdg). One thread per body per phase, pure 32-bit integer arithmetic (signed division
// truncates toward zero and `&` is two's complement on every backend), so each step is bit-identical to
// debrisTickReference in both numeric modes (catalog check BitExact).
#include "engine/destruction/Debris.h"
#include "engine/compute/shaders/generated/debris.h"
#include "engine/spatial/GpuQuery.h"
#include <array>

namespace nemi::destruction {

class GpuDestructionDebris {
    std::array<gfx::ComputeHandle, 3> kernels_{};
    gfx::BufferHandle noBoxes_{};  // bound as the static boxes when there are none (GLES refuses aliased bindings)
    gfx::Device* owner_ = nullptr;

public:
    GpuDestructionDebris() = default;
    GpuDestructionDebris(const GpuDestructionDebris&) = delete;
    GpuDestructionDebris& operator=(const GpuDestructionDebris&) = delete;
    static bool supported(const gfx::Device& d) {
        return spatial::GpuFlatQuery::supported(d) &&
               (d.info().backend != gfx::Backend::GLES3 || d.supportsGlesComputeResources(4, 0));
    }
    bool initialize(gfx::Device& d) {
        if ((owner_ && owner_ != &d) || !supported(d)) return false;
        if (owner_ == &d && kernels_[0].valid()) return true;
        owner_ = &d;
        const compute::Kernel kernels[3] = {compute::debris::moveBodies(), compute::debris::meet(), compute::debris::settle()};
        const char* labels[3] = {"SHATTER debris integrate", "SHATTER debris contact", "SHATTER debris apply"};
        for (int k = 0; k < 3; ++k) {
            kernels_[std::size_t(k)] = spatial::gpu_query_detail::createKernel(d, kernels[k], labels[k]);
            if (!kernels_[std::size_t(k)].valid()) {
                shutdown(d);
                return false;
            }
        }
        gfx::BufferDesc bd{};
        bd.type = gfx::BufferType::Storage;
        bd.size = sizeof(DebrisStatic) * 2;
        noBoxes_ = d.createBuffer(bd);
        if (!noBoxes_.valid()) {
            shutdown(d);
            return false;
        }
        return true;
    }
    // Encodes `ticks` ticks (three phases each) of debrisTickReference. `bodies`: DebrisState per body, `spins`:
    // DebrisSpin per body (both read and written in place), `statics`: DebrisStatic per box (limits[3] of them; may be
    // an invalid handle when there are none), `contacts`: DebrisContact per body (scratch). Params as validated by
    // validDebrisParams; limits[2] bodies.
    bool step(gfx::Device& d, gfx::BufferHandle bodies, gfx::BufferHandle spins, gfx::BufferHandle statics,
              gfx::BufferHandle contacts, const DebrisParams& params, std::uint32_t ticks = 1) {
        using spatial::gpu_query_detail::bufferFits;
        const auto count = static_cast<std::uint32_t>(params.limits[2]);
        const auto boxes = static_cast<std::uint32_t>(params.limits[3]);
        if (owner_ != &d || !d.frameSerial() || !kernels_[0].valid() || !validDebrisParams(params) || !count ||
            !bufferFits(d, bodies, std::size_t(count) * sizeof(DebrisState)) ||
            !bufferFits(d, spins, std::size_t(count) * sizeof(DebrisSpin)) ||
            !bufferFits(d, contacts, std::size_t(count) * sizeof(DebrisContact)) ||
            (boxes && !bufferFits(d, statics, std::size_t(boxes) * sizeof(DebrisStatic))))
            return false;
        const gfx::BufferHandle box = boxes ? statics : noBoxes_;  // bound but never read when there are no boxes
        for (std::uint32_t t = 0; t < ticks; ++t)
            for (int k = 0; k < 3; ++k) {
                if (!d.beginCompute(kernels_[std::size_t(k)])) return false;
                d.setComputeBuffer(0, bodies);
                d.setComputeBuffer(1, spins);
                if (k == 1) d.setComputeBuffer(2, box);
                if (k != 0) d.setComputeBuffer(k == 1 ? 3 : 2, contacts);
                d.setComputeUniforms(&params, sizeof params);
                const bool ok = d.dispatchChecked(count);
                d.endCompute();
                if (!ok) return false;
            }
        return true;
    }
    void shutdown(gfx::Device& d) {
        if (owner_ != &d) return;
        for (auto& k : kernels_)
            if (k.valid()) d.destroyCompute(k);
        kernels_ = {};
        if (noBoxes_.valid()) d.destroyBuffer(noBoxes_);
        noBoxes_ = {};
        owner_ = nullptr;
    }
};

}  // namespace nemi::destruction
