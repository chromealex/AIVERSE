#pragma once
// Experimental GPU frustum visibility stage for persistent scene records.
// This dispatch is diagnostic; results are NOT used to decide draw visibility
// until shaders/indirect commands can consume the GPU visibility buffer.
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/scene_draws.h"
#include "engine/gfx/Gfx.h"
#include "GpuOwnedMemory.h"
#include "Math3D.h"
#include <array>
#include <cstdint>
#include <cstring>

namespace nemi::render {
class GpuSceneCulling {
public:
    GpuSceneCulling() = default;
    ~GpuSceneCulling() = default;
    GpuSceneCulling(const GpuSceneCulling&) = delete;
    GpuSceneCulling& operator=(const GpuSceneCulling&) = delete;

    bool dispatch(gfx::Device& device, gfx::BufferHandle scene,
                  uint32_t objectSlots, uint64_t frameIndex, const mat4& viewProj) {
        if (device.info().backend != gfx::Backend::Metal || !device.supportsCompute() ||
            !scene.valid() || !objectSlots || !frameIndex) return false;
        if (!pipeline_.valid()) {
            pipeline_ = compute::createPipeline(device, compute::scene_draws::seen(), "persistent scene frustum culling");
            if (!pipeline_.valid()) return false;
        }
        Slot& slot = slots_[frameIndex % slots_.size()];
        const size_t required = size_t(objectSlots) * sizeof(uint32_t);
        if (!slot.visible.valid() || slot.bytes < required) {
            if (slot.visible.valid()) device.destroyBuffer(slot.visible);
            gfx::BufferDesc desc{};
            desc.type = gfx::BufferType::Storage;
            desc.size = required;
            desc.label = "persistent scene visible flags";
            slot.visible = device.createBuffer(desc);
            slot.bytes = slot.visible.valid() ? required : 0;
            if (!slot.visible.valid()) return false;
        }
        if (!device.beginCompute(pipeline_)) return false;
        device.setComputeBuffer(0, scene);
        device.setComputeBuffer(1, slot.visible);
        struct alignas(16) Uniforms {
            float viewProj[16];
            uint32_t count;
            uint32_t pad[3] = {};
            uint32_t view[4] = {0, 0, 1, 0}; // the depth of Metal goes from 0
        } uniforms{};
        std::memcpy(uniforms.viewProj, viewProj.m, sizeof(uniforms.viewProj));
        uniforms.count = objectSlots;
        device.setComputeUniforms(&uniforms, sizeof(uniforms));
        device.dispatch(objectSlots);
        device.endCompute();
        return true;
    }
    gfx::BufferHandle visibility(uint64_t frameIndex) const {
        return slots_[frameIndex % slots_.size()].visible;
    }
    // One visibility allocation per GPU frame slot, never sampled/read back.
    GpuOwnedMemoryStats ownedGpuMemoryStats(const gfx::Device& dev) const {
        GpuOwnedMemoryCounter counter(dev);
        for (const auto& slot : slots_) counter.buffer(slot.visible);
        return counter.stats();
    }
    void release(gfx::Device& device) {
        for (auto& slot : slots_) {
            if (slot.visible.valid()) device.destroyBuffer(slot.visible);
            slot = {};
        }
        if (pipeline_.valid()) device.destroyCompute(pipeline_);
        pipeline_ = {};
    }
private:
    struct Slot { gfx::BufferHandle visible{}; size_t bytes = 0; };
    std::array<Slot, 3> slots_{};
    gfx::ComputeHandle pipeline_{};
};
} // namespace nemi::render
