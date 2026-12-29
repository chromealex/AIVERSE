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
