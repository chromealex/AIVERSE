// The C++ side of engine/fledge/ray_smooth.fdg (RtDenoise.h); kernels in engine/compute/shaders/rt_denoise.fdg.
#include "RtDenoise.h"

#include "engine/compute/Pipeline.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/rt_denoise.h"
#include "engine/fledge/Call.h"

#include <cstddef>

namespace nemi::render {

bool RtDenoisePass::init(gfx::Device& dev) {
    if (dev_ == &dev && (ready() || failed_)) return ready();
    shutdown();
    dev_ = &dev;
    const auto fail = [&](std::string why) { error_ = std::move(why); failed_ = true; return false; };
#if defined(__EMSCRIPTEN__)
    return fail("RT compute denoiser unavailable in WebGL2");
#else
    if (!dev.supportsCompute()) return fail("device has no compute");
    const auto make = [&](const compute::Kernel& kernel, const char* label, gfx::ComputeHandle& out) {
        out = compute::createPipeline(dev, kernel, label);
        if (!out.valid()) error_ = std::string("denoiser unavailable (") + label + "): " + dev.lastError();
        return out.valid();
    };
    if (!make(compute::rt_denoise::overFrames(), "RT denoise temporal", temporal_) ||
        !make(compute::rt_denoise::overNeighbours(), "RT denoise a-trous", atrous_) ||
        !make(compute::rt_denoise::enlarge(), "RT denoise upsample", upsample_)) {
        const std::string why = error_;
        shutdown();
        return fail(why);
    }
    error_.clear();
    return true;
#endif
}

void RtDenoisePass::shutdown() {
    if (dev_) for (gfx::ComputeHandle* k : {&temporal_, &atrous_, &upsample_}) if (k->valid()) dev_->destroyCompute(*k);
    temporal_ = atrous_ = upsample_ = {};
    failed_ = false;
}

namespace {
// The images are the row of numbers of ray_smooth.fdg.
static_assert(sizeof(RtDenoiseImages) == 16 * sizeof(int32_t) && offsetof(RtDenoiseImages, full) == 40 && offsetof(RtDenoiseImages, current) == 60);
fl_arr_int row(const RtDenoiseImages& im) { return {reinterpret_cast<int32_t*>(const_cast<RtDenoiseImages*>(&im)), 16}; }
} // namespace

bool RtDenoisePass::matches(const RtDenoiseImages& im, int width, int height, int sceneWidth, int sceneHeight) {
    return nemi_fdg_ray_smooth_matches(row(im), width, height, sceneWidth, sceneHeight);
}

bool RtDenoisePass::ensure(RtDenoiseImages& im, int width, int height, int sceneWidth, int sceneHeight) {
    if (!dev_) { error_ = "denoiser not initialized"; return false; }
    gfx::DeviceDoor door(*dev_);
    if (nemi_fdg_ray_smooth_ensure(door.door(), row(im), width, height, sceneWidth, sceneHeight)) return true;
    error_ = "denoiser image allocation failed: " + dev_->lastError();
    return false;
}

bool RtDenoisePass::run(const RtDenoiseView& v, const RtDenoiseInputs& in, RtDenoiseImages& im, RtDenoiseResult& out) {
    out = {};
    if (!dev_ || !ready()) { error_ = "denoiser not initialized"; return false; }
    if (!in.reflection.valid() || !in.aux.valid() || !in.depth.valid() || !in.surfaceGbuffer.valid() ||
        !matches(im, v.width, v.height, v.sceneWidth, v.sceneHeight)) { error_ = "denoiser inputs unavailable"; return false; }
    SmoothView s{};
    s.width = v.width, s.height = v.height, s.full_width = v.sceneWidth, s.full_height = v.sceneHeight;
    s.passes = v.iterations, s.frames = v.historyFrames, s.spark = v.fireflyClamp;
    s.most_rough = v.maxRoughness, s.mirror = v.mirrorRoughness, s.reach = v.maxRadius;
    s.brightness = v.sigmaLuminance, s.normals = v.normalPower, s.plane = v.planeTolerance, s.roughness = v.sigmaRoughness, s.clip = v.clipGamma;
    s.flipped = v.flipY, s.from_zero = v.zeroToOne, s.history = v.historyValid, s.over_frames = v.temporal;
    static_assert(offsetof(RtDenoiseView, eye) == 48 * sizeof(float) && offsetof(RtDenoiseView, prevEye) == 51 * sizeof(float));
    float* numbers = const_cast<float*>(v.invViewProj);
    int32_t kernels[3] = {int32_t(temporal_.id), int32_t(atrous_.id), int32_t(upsample_.id)};
    int32_t from[4] = {int32_t(in.reflection.id), int32_t(in.aux.id), int32_t(in.depth.id), int32_t(in.surfaceGbuffer.id)};
    gfx::DeviceDoor door(*dev_);
    const SmoothDone done = nemi_fdg_ray_smooth(door.door(), {kernels, 3}, row(im), s, {numbers, 48}, {numbers + 48, 6}, {from, 4});
    out.passes = done.passes;
    if (done.wrong) {
        error_ = (done.wrong == 1 ? "beginCompute: " : "denoiser dispatch: ") + dev_->lastError();
        if (done.wrong != 1) dev_->endCompute();
        return false;
    }
    out.output = {uint32_t(done.picture)};
    out.sceneResolution = true;
    return true;
}

} // namespace nemi::render
