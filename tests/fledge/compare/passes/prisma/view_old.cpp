#include "engine/render/PrismaFrame.h"
#include <cmath>
#include <limits>
namespace nemi::render {
PrismaSizing prismaSizing(const PrismaSizeAsk& a) {
    const int width = a.width, height = a.height; const auto* effect = a.temporal;
    if (width < 64 || height < 64 || !a.healthy || a.quality != PrismaQuality::High || !a.hdr) return {};
    const bool temporalActive = effect && effect->enabled && int(a.quality) >= int(effect->minQuality) && a.together && effect->get("historyWeight") > 0;
    if (!temporalActive) return {};
    const uint64_t historyBytes = uint64_t(width) * uint64_t(height) * 16u;
    if (a.maxHistoryMiB && historyBytes > uint64_t(a.maxHistoryMiB) * 1024u * 1024u) return {PrismaSizing::Refused, 1, false, 0};
    const bool jitterRequested = a.jitter && effect->get("jitterPixels") > 0, upscaleRequested = jitterRequested && a.upscale;
    if (!upscaleRequested) return {jitterRequested ? PrismaSizing::Shifted : PrismaSizing::Steady, 1, false, 0};
    PrismaSizing out{PrismaSizing::Smaller, 1, false, 0};
    out.scale = std::floor(std::clamp(std::clamp(effect->get("renderScale"), 0.5f, 1.0f), .5f, 1.f) * 16.0f + 0.5f) / 16.0f;
    if (a.adaptive && effect->get("adaptiveResolution") > 0.5f) out.adaptive = true, out.memoryLimit = uint64_t(std::clamp(effect->get("maxPrismaMemoryMiB"), 32.0f, 4096.0f)) * uint64_t(1024 * 1024);
    return out;
}
std::pair<int, int> prismaDrawnSize(int width, int height, float scale) {
    if (scale >= 0.999f) return {width, height};
    return {std::clamp(int(std::lround(double(width) * scale)), 32, width), std::clamp(int(std::lround(double(height) * scale)), 32, height)};
}
uint64_t prismaKnownBytes(std::initializer_list<uint64_t> p) {
    uint64_t s = 0;
    for (auto b : p) s = s > std::numeric_limits<uint64_t>::max() - b ? std::numeric_limits<uint64_t>::max() : s + b;
    return s;
}
bool prismaOwnTime(uint64_t sequence, uint64_t read, uint64_t completedFence) {
    return sequence > 0 && (completedFence == 0 || read == 0 || (completedFence >= read && completedFence - read <= 8));
}
static float halton(uint32_t index, uint32_t base) {
    float result = 0.0f, factor = 1.0f;
    while (index > 0) { factor /= float(base); result += factor * float(index % base); index /= base; }
    return result;
}
float2 prismaPhase(uint64_t s) { const uint32_t index = uint32_t((s % 8u) + 1u); return {halton(index, 2) - 0.5f, halton(index, 3) - 0.5f}; }
PrismaShifted prismaShift(PrismaShift& state, const Camera& camera, float pixels, int width, int height) {
    PrismaShifted out;
    const float amplitude = std::clamp(pixels, 0.0f, 0.5f);
    const bool projectionChanged = state.projectionKnown && (state.previousOrtho != camera.ortho || std::abs(state.previousFovY - camera.fovY) > 0.002f ||
         std::abs(state.previousNear - camera.zNear) > 0.0001f || std::abs(state.previousFar - camera.zFar) > 0.01f);
    out.cut = projectionChanged;
    if (projectionChanged || !state.jitterActive || std::abs(state.lastJitterPixels - amplitude) > 1e-6f) { out.restarted = true; state.jitterSequence = 0; state.previousJitterUv = {}; }
    state.projectionKnown = true; state.previousOrtho = camera.ortho; state.previousFovY = camera.fovY; state.previousNear = camera.zNear; state.previousFar = camera.zFar;
    const uint32_t index = uint32_t((state.jitterSequence++ % 8u) + 1u);
    const float pixelX = (halton(index, 2) - 0.5f) * 2.0f * amplitude, pixelY = (halton(index, 3) - 0.5f) * 2.0f * amplitude;
    out.jitter = {2.0f * pixelX / float(width), 2.0f * pixelY / float(height)};
    state.currentJitterUv = {out.jitter.x * 0.5f, out.jitter.y * 0.5f}; state.jitterActive = true; state.lastJitterPixels = amplitude;
    return out;
}
}
