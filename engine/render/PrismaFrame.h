#pragma once
// The numbers that PRISMA gives to its shaders in a frame; engine/fledge/post_frame.fdg.
#include "Math3D.h"
#include "Prisma.h"
#include <span>
#include <vector>

namespace nemi::render {

// Bits of the last pass, and which variant of its shader it needs. AUTO_EXPOSURE is set by the renderer.
enum PrismaDoes : uint32_t {
    kPfPixelate = 1u << 0, kPfCa = 1u << 1, kPfSharpen = 1u << 2, kPfTilt = 1u << 3, kPfBloom = 1u << 4,
    kPfShafts = 1u << 5, kPfGrade = 1u << 6, kPfLut = 1u << 7, kPfPosterize = 1u << 8, kPfVignette = 1u << 9,
    kPfGrain = 1u << 10, kPfFade = 1u << 11, kPfLetterbox = 1u << 12, kPfAutoExposure = 1u << 13,
    kPfUnderwater = 1u << 14, kPfUnderwaterDepth = 1u << 15, kPfLensWater = 1u << 16, kPfWaterline = 1u << 17,
    kPfDistort = 1u << 18, kPfHaze = 1u << 19, kPfShock = 1u << 20, kPfFlare = 1u << 21, kPfDirtTex = 1u << 22,
    kPfStreaks = 1u << 23, kPfHalation = 1u << 24,
};

// Which pictures of the frame are there for the last pass.
enum PrismaHas : int { kHasTilt = 1, kHasBloom = 2, kHasShafts = 4, kHasFlare = 8, kHasStreaks = 16, kHasHalation = 32, kHasDirt = 64 };

struct PrismaComposeInput {
    std::span<const PrismaEffect* const> effects;
    std::span<const PrismaShockwave> waves;
    PrismaUnderwaterState water;
    PrismaLensWaterState lens;
    mat4 viewProj, inverse;
    float3 camera{}, shafts{};
    float seconds = 0, seed = 0, jitterX = 0, jitterY = 0, bloomShare = 1, gain = 1;
    int width = 1, height = 1, sceneWidth = 1, sceneHeight = 1, outWidth = 1;
    PrismaQuality quality = PrismaQuality::High;
    int has = 0;       // PrismaHas
    int tableSide = 0; // of the colour table
    bool flipped = false, hdr = false, tone = false, orthographic = false, depthZeroToOne = false, depthReadable = false;
};

struct PrismaComposeRows {
    float rows[39][4] = {}; // the block of shaders/prisma_composite.fdg
    uint32_t does = 0;
    int waterEffects = 0;
};
PrismaComposeRows composePrisma(const PrismaComposeInput& in);

// Where shafts of the sun come from on the picture, 0..1 from the lower left, and how strong they are.
struct PrismaSunPlace { float x = 0.5f, y = 0.5f, strength = 0; };
PrismaSunPlace prismaSunPlace(const mat4& viewProj, const mat4& inverse, float3 camera, float3 sun, float intensity);

// A full-screen pass of the chain between the scene and the last pass (engine/fledge/post_chain.fdg): programs count as Prisma::Prog, targets
// and pictures as the roles of Prisma.cpp.
struct PrismaStep {
    static constexpr int kSource = -1, kNone = -2; // the picture as it is so far; no picture
    int program, to, width, height, a, b;
};
struct PrismaStepGroup {
    enum Which { Bloom, Flare, Streaks, Halation, TiltShift, Shafts };
    int which, first, count, result; // `result`: the target with what the effect gave
    int whole;                       // nothing of it is drawn unless all its targets are there
    int programs[3];
};
struct PrismaPictureSteps {
    PrismaStep steps[40];
    float numbers[40][20]; // px, p0 and the rows after them
    PrismaStepGroup groups[6];
    int stepCount = 0, groupCount = 0;
    float bloomShare = 1; // the light of all levels of the glow together
    float3 shafts{};      // colour of the shafts of the sun
};
void prismaPictureSteps(PrismaPictureSteps& out, std::span<const PrismaEffect* const> effects, int width, int height, PrismaQuality quality,
                        bool flipped, const PrismaSunPlace& sun);

struct PrismaMeterSteps {
    PrismaStep steps[17];
    float numbers[17][20];
    int count = 0; // down to one point; 0 if there is no way there
    int bins = -1; // the step whose target the histogram reads; its two steps follow after `count`
};
void prismaMeterSteps(PrismaMeterSteps& out, const PrismaEffect& exposure, int width, int height, bool flipped, const Prisma::ExposureMeterRegion& region, bool histogram);

} // namespace nemi::render
