#include "PrismaCall.h"
#include <bit>

// The end of a frame of PRISMA: engine/fledge/post_picture.fdg. Programs, tables and pictures of the author are made here when it asks for them.
namespace nemi::render {

static void complain(void* prisma, fl_str why) {
    auto& error = *static_cast<std::string*>(prisma);
    if (error.empty()) error = text(why);
}

PrismaGlow Prisma::drawGlow(const PrismaDrawing& passes, std::span<const PrismaEffect* const> active, const PrismaPassView& s, const Lighting& light, const Target& picture) {
    const auto flagged = [](const char* key, int bit) { const char* v = std::getenv(key); return v && std::strcmp(v, "1") == 0 ? bit : 0; };
    PrismaDrawingCall c(passes);
    Effects e(active);
    PictureLight l{};
    l.sun = {light.sunDir.x, light.sunDir.y, light.sunDir.z}, l.strength = light.sunIntensity, l.level = int32_t(s.quality), l.flipped = s.flipped;
    l.width = s.width, l.height = s.height;
    l.graphs = flagged("NEMI_PRISMA_GRAPH_BLOOM_CHAIN", 1) | flagged("NEMI_PRISMA_GRAPH_BLOOM_PREFILTER", 2) | flagged("NEMI_PRISMA_GRAPH_BLOOM_POOL", 4) |
               flagged("NEMI_PRISMA_GRAPH_TILT_SHIFT", 8) | flagged("NEMI_PRISMA_GRAPH_SUN_SHAFTS", 16);
    const ThreadMemory memory;
    const auto g = nemi_fdg_picture_glow(
        c.door.door(), c.rows(), c.pipelines(), c.with(), {id(picture.tex), picture.w, picture.h}, e.kind(), e.number(), Seeing(s), l, c.out(),
        {+[](void* self, int32_t p) { return static_cast<Prisma*>(self)->program(Prog(p)).valid(); }, this},
        {+[](void* device, int32_t group) {
             static constexpr const char* names[] = {"post.bloom", "post.lens", "post.lens", "post.lens", "post.tiltShift", "post.sunShafts"};
             static_cast<gfx::Device*>(device)->setGpuPassLabel(names[group]);
         }, dev_},
        {complain, &error_});
    c.picture();
    return std::bit_cast<PrismaGlow>(g);
}

bool Prisma::smoothEdges(const PrismaDrawing& passes, const PrismaEffect& e, const PrismaPassView& s, bool graph, Target& picture) {
    PrismaDrawingCall c(passes);
    const ThreadMemory memory;
    const int before = passes.passes;
    nemi_fdg_picture_smooth(c.door.door(), c.rows(), c.pipelines(), c.with(), {id(picture.tex), picture.w, picture.h}, Numbers(&e), int32_t(s.quality), s.flipped, graph, c.out(),
                            {complain, &error_});
    picture.tex = c.picture();
    return passes.passes > before;
}

PrismaShown Prisma::showPicture(const PrismaDrawing& passes, const gfx::PassDesc& out, const PrismaEndAsk& a, const PrismaGlow& glow) {
    PrismaDrawingCall c(passes);
    const PrismaComposeInput& in = a.last;
    Effects e(in.effects);
    static_assert(sizeof(PrismaShockwave) == 6 * sizeof(float));
    PostView f{};
    f.seconds = in.seconds, f.seed = in.seed, f.jitter_x = in.jitterX, f.jitter_y = in.jitterY, f.gain = in.gain, f.scene_width = in.sceneWidth;
    f.scene_height = in.sceneHeight, f.out_width = in.outWidth, f.level = int32_t(in.quality);
    f.flipped = in.flipped, f.hdr = in.hdr, f.tone = in.tone, f.straight = in.orthographic, f.deep = in.depthZeroToOne;
    OutPass to{};
    to.r = out.clearColor[0], to.g = out.clearColor[1], to.b = out.clearColor[2], to.a = out.clearColor[3], to.far = out.clearDepth;
    to.color = id(out.colorTarget), to.depth = id(out.depthTarget);
    to.clear = out.clearColorEnabled, to.clear_depth = out.clearDepthEnabled, to.linked = out.requireLinkedPrograms;
    PictureEnd end{};
    end.source = {id(a.source.tex), a.source.w, a.source.h}, end.exposure = id(a.exposure), end.depth = id(a.depth), end.black = id(black_);
    end.area = id(smaaArea_), end.search = id(smaaSearch_), end.out_height = a.outHeight, end.each = a.each;
    end.settled = a.settled, end.foreign = a.foreign, end.larger = a.larger, end.smaa = a.smaa, end.graph = a.graph != nullptr;

    struct Maker {
        Prisma& prisma;
        const PrismaEndAsk& ask;
        std::vector<gfx::TextureHandle> pictures;
        const std::string* named(PrismaType type) const {
            for (const auto* effect : ask.last.effects)
                if (effect->type == type) return &effect->text;
            return nullptr;
        }
        int32_t graph(uint32_t does) {
            prisma.composite(does, &ask.graph->shaderGraph, &ask.graphText);
            bool whole = true;
            if (const auto it = prisma.graphPaths_.find(ask.graphText); it != prisma.graphPaths_.end())
                for (const auto& path : it->second) {
                    pictures.push_back(prisma.graphTexture(path));
                    const auto loaded = prisma.graphTextures_.find(path);
                    whole = whole && loaded != prisma.graphTextures_.end() && loaded->second.valid();
                }
            return whole ? int32_t(pictures.size()) : -1 - int32_t(pictures.size());
        }
        int32_t picture(int32_t which) {
            if (which < 4) return id(pictures[size_t(which)]);
            if (which == 4) {
                const auto* path = named(PrismaType::LensFlare);
                return path && !path->empty() ? id(prisma.imageTexture(*path)) : 0;
            }
            const auto* path = named(PrismaType::Lut);
            const Lut* table = path ? prisma.lut(*path) : nullptr;
            return !table ? 0 : which == 5 ? id(table->tex) : table->n;
        }
    } maker{*this, a, {}};
    View view(in.viewProj, in.inverse, in.camera);
    const auto s = nemi_fdg_picture_show(
        c.door.door(), c.rows(), c.pipelines(), c.with(), to, end, std::bit_cast<PictureGlow>(glow), e.kind(), e.number(), {view.v, 35},
        {in.waves.empty() ? nullptr : const_cast<float*>(&in.waves[0].position.x), int64_t(in.waves.size() * 6)}, given(in.water), given(in.lens), f, c.out(),
        {+[](void* m, int32_t p) { return static_cast<Maker*>(m)->prisma.program(Prog(p)).valid(); }, &maker},
        {+[](void* m, int32_t does, bool graph) {
             auto& [prisma, ask, pictures] = *static_cast<Maker*>(m);
             return id(graph ? prisma.composite(uint32_t(does), &ask.graph->shaderGraph, &ask.graphText) : prisma.composite(uint32_t(does)));
         }, &maker},
        {+[](void* m, int32_t does) { return static_cast<Maker*>(m)->graph(uint32_t(does)); }, &maker},
        {+[](void* m, int32_t which) { return static_cast<Maker*>(m)->picture(which); }, &maker},
        {+[](void* m, int32_t) { static_cast<Maker*>(m)->prisma.dev_->setGpuPassLabel("post.composite"); }, &maker});
    c.picture();
    return {uint32_t(s.does), s.water, s.pictures, s.shown, s.graph, s.whole, s.shrunk, s.enlarges, s.smaa, s.fxaa, s.larger};
}

} // namespace nemi::render
