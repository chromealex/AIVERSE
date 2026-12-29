#pragma once
// The passes of PRISMA with the depth of the scene and those after the last one: engine/fledge/post_scene.fdg, post_finish.fdg. A pass gives
// the picture that it drew, none if it could not.
#include "PrismaFrame.h"
#include <vector>

namespace nemi::render {

// What happened in a frame, see post_report.PostRan, and what became of an effect.
struct PrismaRan {
    uint32_t does = 0;
    PrismaQuality quality = PrismaQuality::Off;
    bool alive = false, shown = false, hdr = false, exposureOn = false, focusOn = false, shutterOn = false, togetherOn = false, larger = false, corners = false,
         mirror = false, focus = false, shutter = false, together = false, fxaa = false, smaa = false, fsr = false, foreign = false, metresAsked = false, metres = false,
         before = false, refused = false, wantsTogether = false, manual = false, manualShown = false, exposure = false, exposurePlace = false, histogramAsked = false,
         histogram = false, frozen = false, graph = false, graphPictures = false, shafts = false, flare = false, streaks = false, halo = false, smaaReady = false,
         smaaFailed = false, traced = false, tracedReady = false, hybrid = false, mirrorBehind = false, hasForeign = false;
};
Prisma::EffectExecution prismaTold(const PrismaRan&, std::span<const gfx::PipelineHandle> pipelines, const PrismaEffect&, const std::string& traced,
                                   const std::string& foreign);

// As much as the card can do in time: changes the numbers of the effect. See post_traced.govern.
struct PrismaTracedTimes {
    uint64_t view = 0, frame = 0;
    double viewMs = 0, frameMs = 0;
    int tier = 0;
    bool hasView = false, hasFrame = false, full = false;
};

// Bytes of the numbers of the pass that brings frames together, and with 32 receivers.
inline constexpr size_t kPrismaTogetherBytes = 208, kPrismaReceiverBytes = 2768;

struct PrismaTogetherAsk {
    const mat4& before;                                  // the camera of the frame before as the pass takes it
    gfx::TextureHandle picture, depth, ownDepth, movement, covered;
    int width = 0, height = 0;                           // of the result
    bool previous = false, mapped = false, receivers = false;
};

// From a picture of distances, see post_traced.paths.
void prismaTracedPaths(const std::vector<uint8_t>& points, size_t count, float& share, float& length);

struct PrismaDrawing {
    gfx::Device* device = nullptr;
    PrismaStore& store;
    PrismaStore::Size size = 0;
    std::span<const gfx::PipelineHandle> pipelines;   // by Prisma::Prog
    gfx::BufferHandle triangle;
    bool hdr = false;
    int& passes;                                      // counts those that were drawn

    gfx::TextureHandle corners(const PrismaEffect&, const PrismaPassView&, gfx::TextureHandle scene, gfx::TextureHandle depth) const;
    // `surfaces`: normals and roughness of this frame, or none. See post_passes.mirrors for the rest.
    gfx::TextureHandle mirror(const PrismaEffect&, const PrismaPassView&, gfx::TextureHandle scene, gfx::TextureHandle depth, gfx::TextureHandle surfaces, int turn,
                              bool plain, bool models) const;
    gfx::TextureHandle movement(const PrismaPassView&, const mat4& before, gfx::TextureHandle scene, gfx::TextureHandle depth, gfx::TextureHandle things, bool known) const;
    gfx::TextureHandle shutter(const PrismaEffect&, const PrismaPassView&, gfx::TextureHandle picture, gfx::TextureHandle moved, gfx::TextureHandle depth,
                               gfx::TextureHandle covered, bool cover) const;
    gfx::TextureHandle focus(const PrismaEffect&, const PrismaPassView&, const Prisma::DepthOfFieldOverride* lens, gfx::TextureHandle picture, gfx::TextureHandle depth,
                             PrismaFocused& metres) const;

    // How the eye of a view gets used to the light.
    struct EyeAsk {
        double time = 0;
        int interval = 1;
        bool freeze = false, histogram = false, flipped = false;
        gfx::TextureHandle black;
        Prisma::ExposureMeterRegion region;
    };
    struct Seen {
        gfx::TextureHandle factor;
        bool kept = false, frozen = false, measured = false, histogram = false, lost = false;   // see post_eye.EyeSeen
    };
    Seen look(PrismaEye&, const PrismaEffect&, const EyeAsk&, const PrismaTarget& scene, void* self, bool (*program)(void*, int32_t)) const;

    // The lens of close views, see post_lens.fdg. `view` and `governor` go on to the next frame if something was drawn.
    struct LensAsk {
        double time = 0;
        const Prisma::ViewGpuTiming* measured = nullptr;
        float2 turn{};                                       // of the scene, where its depth still has it
        gfx::TextureHandle picture, black;
        bool before = false, governed = false;               // there was a frame before; the governor is of it
    };
    struct Lens {
        macro::MacroFocusPlan plan;
        gfx::TextureHandle picture;                          // none: nothing was drawn
        double ms = 0;
        float spot = 0;
        int taps = 0, ceiling = 0;
        bool compact = false, adapts = false, timed = false, kept = false, metered = false, followed = false;
    };
    Lens lens(const macro::MacroFocusFrame&, const macro::MacroFocusSettings&, const PrismaPassView&, const LensAsk&, PrismaLensEye&, macro::MacroBokehGovernor&,
              void* self, bool (*program)(void*, int32_t)) const;

    // Reflections with rays, see post_traced.fdg.
    struct TracedAsk {
        const Lighting& lighting;
        const RtFrameResources* scene = nullptr;             // of this frame, if there is one
        gfx::TextureHandle picture, depth, surface, weight, around;
        int surfaceWidth = 0, surfaceHeight = 0, shineWidth = 0, shineHeight = 0, turn = 0;
        float cornerRadius = 1;
        bool governorOff = false, deviceOff = false, full = false, screen = false;
    };
    struct Traced {
        gfx::TextureHandle picture;                          // none: nothing was drawn
        int width = 0, height = 0, samples = 0, bounces = 0, askedBounces = 0, smoothPasses = 0, kernels = 0, lights = 0;
        bool scene = false, traced = false, mixed = false, together = false, smoothed = false, reset = false, fallsBack = false, glass = false, corners = false,
             shadows = false;
        std::string why, whyNoisy;
    };
    Traced traced(const PrismaEffect&, const PrismaEffect& screen, const PrismaPassView&, const TracedAsk&, std::map<uint64_t, Prisma::RtView>&, uint64_t view, RtReflectionPass&,
                  RtDenoisePass&, void* self, bool (*program)(void*, int32_t)) const;

    struct Ending {
        int width = 1, height = 1, outWidth = 1, outHeight = 1;   // of the picture that is made, of what the caller draws into
        PrismaQuality quality = PrismaQuality::High;
        bool flipped = false;
        const PrismaEffect *smaa = nullptr, *fxaa = nullptr;      // none: without it
        bool larger = false;
        const PrismaEffect* fsr = nullptr;                        // its numbers, if there are any
        gfx::TextureHandle area, search;                          // the tables of SMAA
    };
    struct Ended { bool smaa = false, fxaa = false, larger = false; };
    // Makes the picture that is shown and leaves the pass of the caller open. `textures`: place and picture.
    Ended finish(const gfx::PassDesc& out, const Ending&, gfx::PipelineHandle, std::span<const float> numbers, const std::vector<int32_t>& textures) const;
};

} // namespace nemi::render
