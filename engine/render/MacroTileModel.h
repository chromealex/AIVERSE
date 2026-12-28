#pragma once
// What a tile of MACRO is: a part of the picture drawn larger, with a second output that tells about each pixel (model_macro.fdg).
// The original projection remains available to shading and ray tracing; only xy of the vertex output is cropped. The metadata of a native
// centre comes from the mode that is really drawn, a base has no relief in its depth, and a candidate gives a hit only after a whole trace.
#include <cstdint>

namespace nemi::render::macro {

enum class TileModelPass : uint8_t { None, NativeCentre, Base, Candidate, NativeReceiver };

struct alignas(16) TileModelUniforms {
    float crop[4]{}; // scale xy, bias zw times clip.w
    float screen[4]{}; // original physical pixel origin xy, reciprocal sample rate, reserved
    float owner[4]{}; // exact uint32 low/high words, source eligible (0/1), graph-history tag opt-in
};
static_assert(sizeof(TileModelUniforms)==48&&alignof(TileModelUniforms)==16);

inline bool validTileModelPass(TileModelPass p) noexcept {
    return p==TileModelPass::NativeCentre||p==TileModelPass::Base||p==TileModelPass::Candidate||
        p==TileModelPass::NativeReceiver;
}

} // namespace nemi::render::macro
