#pragma once
// The passes of PRISMA with the depth of the scene and those after the last one: engine/fledge/post_scene.fdg, post_finish.fdg. A pass gives
// the picture that it drew, none if it could not.
#include "PrismaFrame.h"
#include <vector>

namespace nemi::render {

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
