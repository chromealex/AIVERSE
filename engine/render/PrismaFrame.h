#pragma once
// The numbers that PRISMA gives to its shaders in a frame; engine/fledge/post_frame.fdg.
#include "Math3D.h"
#include "Prisma.h"
#include <initializer_list>
#include <span>
#include <utility>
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

// The scene that the passes below read (engine/fledge/post_passes.fdg). Rows are the uniform blocks of their shaders.
struct PrismaPassView {
    mat4 viewProj, inverse;
    float3 camera{};
    float depthNear = 0, depthFar = 1, seed = 0;
    int width = 1, height = 1;
    PrismaQuality quality = PrismaQuality::High;
    bool flipped = false, orthographic = false, depthZeroToOne = false;
};
using PrismaSpaceRows = float[14][4];
// Ambient occlusion: the smaller buffer, then its use on the scene.
void prismaCornerRows(PrismaSpaceRows (&rows)[2], const PrismaEffect& e, const PrismaPassView& s);
// Screen-space reflections; `turn` shifts the rays from frame to frame, `plain`: not weighed, `models`: also on models.
void prismaMirrorRows(PrismaSpaceRows& rows, const PrismaEffect& e, const PrismaPassView& s, int turn, bool plain, bool models);
// Ray-traced reflections: with those of the frame before, then on the scene.
void prismaTracedTogetherRows(PrismaSpaceRows& rows, const PrismaPassView& s, const mat4& before, int width, int height, bool history);
struct PrismaTraced {
    float intensity = 1, maxRoughness = 1, fogDensity = 0;
    int width = 1, height = 1;
    bool denoised = false, debugInstances = false;
};
void prismaTracedRows(PrismaSpaceRows& rows, const PrismaPassView& s, const PrismaTraced& t);
// Motion vectors; `known`: objects have written their own.
void prismaMovementRows(float (&rows)[11][4], const PrismaPassView& s, const mat4& before, bool known);
void prismaShutterRows(float (&rows)[5][4], const PrismaEffect& e, const PrismaPassView& s, bool reactive);
struct PrismaFocused { bool metricAsked = false, metricUsed = false; };
PrismaFocused prismaFocusRows(float (&rows)[4][4], const PrismaEffect& e, const PrismaPassView& s, const Prisma::DepthOfFieldOverride* lens);
struct PrismaTogether {
    float2 jitter{}, jitterBefore{};
    int width = 1, height = 1; // of the result
    bool history = false, reactive = false;
    bool local = false, phases = false, drawn = false, mapped = false; // MACRO: see post_passes.Together
};
void prismaTogetherRows(float (&rows)[13][4], const PrismaEffect& e, const PrismaPassView& s, const mat4& before, const PrismaTogether& t);
void prismaAdaptRows(float (&rows)[3][4], const PrismaEffect& exposure, bool flipped, float seconds, bool before);
// Passes that only draw one picture onto another, most of them after the last pass.
enum class PrismaScreenPass { Copy, SmaaEdges, SmaaWeights, SmaaBlend, Fxaa, FsrLarger, FsrCrisp, Shrink };
struct PrismaScreenInput {
    const PrismaEffect* effect = nullptr;
    int width = 1, height = 1, fromWidth = 1, fromHeight = 1, samplesPerAxis = 1;
    PrismaQuality quality = PrismaQuality::High;
    bool flipped = false;
};
void prismaScreenRows(PrismaSpaceRows& rows, PrismaScreenPass pass, const PrismaScreenInput& in); // only the first two are used

// Before the scene is drawn (engine/fledge/post_view.fdg): may frames be brought together, and how large is the scene?
struct PrismaSizeAsk {
    const PrismaEffect* temporal = nullptr; // null: it is not in the profile
    int width = 1, height = 1;
    PrismaQuality quality = PrismaQuality::High;
    uint32_t maxHistoryMiB = 0;
    bool healthy = false, hdr = false, together = false, jitter = false, upscale = false, adaptive = false;
};
struct PrismaSizing {
    enum Mode { Alone, Refused, Steady, Shifted, Smaller } mode = Alone; // Refused: the history needs more memory than the view may have
    float scale = 1;
    bool adaptive = false;
    uint64_t memoryLimit = 0;
};
PrismaSizing prismaSizing(const PrismaSizeAsk& a);
std::pair<int, int> prismaDrawnSize(int width, int height, float scale);
uint64_t prismaKnownBytes(std::initializer_list<uint64_t> parts); // stays at the largest number
bool prismaOwnTime(uint64_t sequence, uint64_t fenceAtRead, uint64_t completedFence);
// Shifts the camera of the next frame. `cut`: another lens, so that nothing of the frames before fits.
struct PrismaShifted { float2 jitter{}; bool cut = false, restarted = false; };
PrismaShifted prismaShift(PrismaShift& state, const Camera& camera, float pixels, int width, int height);
float2 prismaPhase(uint64_t sequence); // for an upscaler with a history of its own, in points of the scene

} // namespace nemi::render
