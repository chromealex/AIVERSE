// Local reflection probes (ReflectionProbes.h): the probe set, cube face capture, the prefiltered atlas and the
// uniforms the model shaders read. Baking runs inside Renderer3D::render(), before the sun shadow pass.
#pragma once
#include "Math3D.h"
#include "ReflectionProbes.h"
#include "../gfx/Gfx.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace aiverse::render {
class PostProcess;
class Renderer3D;

class ReflectionProbePass {
public:
    // Local reflection probes (ReflectionProbes.h, Renderer3DProbes.cpp): persistent scene data, any
    // game (map / recipe "reflectionProbes"). Invalid probes are dropped and reported in
    // reflectionProbeStats().error. Baking runs inside render(), before the sun shadow pass, a few
    // frames after the probes are set (so light maps and streamed models are in place):
    // six cube faces per probe from its position, prefiltered into the shared GGX atlas.
    // Glossy models inside a probe box then reflect the box-projected probe instead of the
    // global environment / sky hemisphere when SSR misses.
    void set(Renderer3D& r, std::vector<ReflectionProbe> probes);
    // Re-capture every probe (time of day changed, lights switched, scene edited). Not per frame.
    void rebake(int delayFrames = 1);
    // reflection probes (Renderer3DProbes.cpp)
    bool initPasses(Renderer3D& r);
    void bakePending(Renderer3D& r, PostProcess* post); // render(): before the sun shadow pass
    void bakeOne(Renderer3D& r, size_t index);
    void updateActive(Renderer3D& r);         // render(): after the bake, fills probeUniforms_
    void shutdown(Renderer3D& r);
    bool captureKeeps(float3 lo, float3 hi) const;
    // Texture slot of the probe atlas for a colour model permutation, -1 = no probes for it.
    int modelSlot(const Renderer3D& r, int usedSlots, bool giPhase, bool shadow, bool materialCapture) const;
    const gfx::TextureHandle& atlas() const { return probeAtlas_; }
    const auto& uniforms() const { return probeUniforms_; }
    bool probeBakePass() const { return probeBakePass_; }
    bool reflectionProbesEnabled() const { return reflectionProbesEnabled_; }
    const std::vector<ReflectionProbe>& reflectionProbes() const { return reflectionProbes_; }
    void beginScene(const Renderer3D& r);

private:
    friend class Renderer3D;   // the frame schedule and the public API
    // reflection probes
    std::vector<ReflectionProbe> reflectionProbes_;
    std::vector<uint8_t> probeBaked_, probeDirty_;
    std::vector<int> probeTiles_, probeActive_;
    gfx::TextureHandle probeAtlas_{};
    std::array<gfx::TextureHandle, 6> probeFaces_{};
    gfx::TextureHandle probeFaceDepth_{};
    int probeFaceSize_ = 0;
    bool probeFaceLinear_ = false;
    gfx::ShaderHandle probeFilterShader_{};
    gfx::PipelineHandle probeFilterPipe_{};
    gfx::BufferHandle probeFilterVB_{};
    bool probeInitTried_ = false, reflectionProbesEnabled_ = true, probeStaticOnly_ = false;
    bool probeCaptureKeep_ = false, probeBakePass_ = false;
    float3 probeCaptureMin_{}, probeCaptureMax_{};
    int probeBakeBudget_ = 0, probeBakeDelay_ = 0;
    std::array<float, reflection_probe::kUniformVec4 * 4> probeUniforms_{};
    ReflectionProbeStats probeStats_;
};

} // namespace aiverse::render
