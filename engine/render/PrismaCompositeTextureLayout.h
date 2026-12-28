#pragma once
// PRISMA postprocess composite texture layout. Pure CPU policy: no RHI types.
//
// Slots 0..4 are owned by the fixed composite, 5..8 by the postfx Shader Graph (at most four independent textures), 9 by HDR
// AutoExposure, 10..13 by flares, dirt, streaks and halation, 14 by the depth of the scene (shaders/prisma_composite.fdg).
// Prisma::composite and the binding of the textures use the same plan.
#include <cstddef>

namespace nemi::render {

struct PrismaCompositeTextureLayout {
    static constexpr int kGraphFirst = 5;
    static constexpr std::size_t kMaxGraphTextures = 4;
    static constexpr int kExposure = 9;

    bool valid = false;
    int exposureSlot = kExposure;
    int textureSlots = kGraphFirst;

    static constexpr PrismaCompositeTextureLayout plan(
            std::size_t graphTextures, bool automaticExposure) {
        if (graphTextures > kMaxGraphTextures) return {};
        const int graphEnd = kGraphFirst + static_cast<int>(graphTextures);
        return {true, kExposure, automaticExposure ? kExposure + 1 : graphEnd};
    }
};

static_assert(PrismaCompositeTextureLayout::plan(0, true).exposureSlot == 9);
static_assert(PrismaCompositeTextureLayout::plan(3, true).textureSlots == 10);
static_assert(PrismaCompositeTextureLayout::plan(4, true).exposureSlot == 9);
static_assert(PrismaCompositeTextureLayout::plan(4, true).textureSlots == 10);
static_assert(!PrismaCompositeTextureLayout::plan(5, true).valid);

} // namespace nemi::render
