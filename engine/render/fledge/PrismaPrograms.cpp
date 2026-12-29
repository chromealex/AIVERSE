#include "PrismaCall.h"
#include "engine/render/MacroHistoryProgram.h"
#include "engine/render/graph/ShaderGraph.h"
#include "engine/render/shaders/generated/prisma_bloom.h"
#include "engine/render/shaders/generated/prisma_composite.h"
#include "engine/render/shaders/generated/prisma_edges.h"
#include "engine/render/shaders/generated/prisma_exposure.h"
#include "engine/render/shaders/generated/prisma_focus.h"
#include "engine/render/shaders/generated/prisma_motion.h"
#include "engine/render/shaders/generated/prisma_rays.h"
#include "third_party/smaa/AreaTex.h"
#include "third_party/smaa/SearchTex.h"

// What PRISMA makes once and keeps (engine/fledge/post_programs.fdg): here are the texts of its shaders, the files and what was made.
namespace nemi::render {

gfx::PipelineHandle Prisma::makeProgram(int which, const char* vertex, const char* fragment, const char* metal, gfx::ShaderHandle& shader) {
    gfx::DeviceDoor door(*dev_);
    const ThreadMemory memory;
    int32_t made[2] = {};
    const auto wrong = text(nemi_fdg_post_program(door.door(), which, fledge::detail::given(vertex), fledge::detail::given(fragment), fledge::detail::given(metal), {made, 2}));
    if (!wrong.empty()) complain(wrong);
    shader = {uint32_t(made[0])};
    return {uint32_t(made[1])};
}

void Prisma::complain(const std::string& why) {
    error_ = why;
    std::fprintf(stderr, "[postfx] %s\n", error_.c_str());
}

gfx::PipelineHandle Prisma::program(Prog p) {
    if (pipes_[p].valid() || failed_[p]) return pipes_[p];
    const auto make = [&](const char* vertex, const char* fragment, const char* metal) { pipes_[p] = makeProgram(p, vertex, fragment, metal, shaders_[p]); };
    switch (p) {
#define NEMI_PRISMA_PASS(id, name) case id: make(name::kVertex, name::kFragment, name::kMetal); break;
    NEMI_PRISMA_PASS(kPrefilter, prisma_bloom::prefilter)
    NEMI_PRISMA_PASS(kDown, prisma_bloom::down)
    NEMI_PRISMA_PASS(kUp, prisma_bloom::up)
    NEMI_PRISMA_PASS(kBlur, prisma_bloom::blur)
    NEMI_PRISMA_PASS(kShaftsPre, prisma_bloom::shafts_mask)
    NEMI_PRISMA_PASS(kShafts, prisma_bloom::shafts)
    NEMI_PRISMA_PASS(kFxaa, prisma_edges::fxaa)
    NEMI_PRISMA_PASS(kDepthOfField, prisma_focus::depth_of_field)
    NEMI_PRISMA_PASS(kExposureLog, prisma_exposure::light)
    NEMI_PRISMA_PASS(kExposureReduce, prisma_exposure::reduce)
    NEMI_PRISMA_PASS(kExposureAdapt, prisma_exposure::adapt)
    NEMI_PRISMA_PASS(kMotionVectors, prisma_motion::motion_vectors)
    NEMI_PRISMA_PASS(kMotionBlur, prisma_motion::motion_blur)
    NEMI_PRISMA_PASS(kTemporalResolve, prisma_motion::temporal)
    NEMI_PRISMA_PASS(kAo, prisma_rays::ambient_occlusion)
    NEMI_PRISMA_PASS(kAoApply, prisma_rays::occlusion_apply)
    NEMI_PRISMA_PASS(kSsr, prisma_rays::reflections)
    NEMI_PRISMA_PASS(kFlareGhost, prisma_bloom::flare_ghosts)
    NEMI_PRISMA_PASS(kSmaaEdge, prisma_edges::smaa_edges)
    NEMI_PRISMA_PASS(kSmaaWeight, prisma_edges::smaa_weights)
    NEMI_PRISMA_PASS(kSmaaBlend, prisma_edges::smaa_blend)
    NEMI_PRISMA_PASS(kFsrEasu, prisma_edges::fsr_easu)
    NEMI_PRISMA_PASS(kFsrRcas, prisma_edges::fsr_rcas)
    NEMI_PRISMA_PASS(kHistogram, prisma_exposure::histogram)
    NEMI_PRISMA_PASS(kHistogramResolve, prisma_exposure::percentiles)
    NEMI_PRISMA_PASS(kSsrGbuffer, prisma_rays::surface_reflections)
    NEMI_PRISMA_PASS(kSsrHit, prisma_rays::reflection_hits)
    NEMI_PRISMA_PASS(kRtTemporal, prisma_rays::traced_history)
    NEMI_PRISMA_PASS(kRtComposite, prisma_rays::traced_apply)
    NEMI_PRISMA_PASS(kMacroBoxResolve, prisma_bloom::box_resolve)
    NEMI_PRISMA_PASS(kMacroFocus, prisma_focus::macro_far)
    NEMI_PRISMA_PASS(kMacroFocusMeter, prisma_focus::macro_meter)
#undef NEMI_PRISMA_PASS
    case kMacroReceiverResolve:
    case kMacroReceiverStore: {
        const auto texts = p == kMacroReceiverResolve ? macro_history::texts({kPrismaReceiverBytes}) : macro_history::storing(kPrismaTogetherBytes);
        make(texts.vertex.c_str(), texts.fragment.c_str(), texts.metal.c_str());
        break;
    }
    case kProgCount: break;
    }
    failed_[p] = !pipes_[p].valid();
    return pipes_[p];
}

gfx::PipelineHandle Prisma::composite(uint32_t does, const Json* graph, const std::string* graphKey) {
    const std::string graphText = !graph ? std::string() : graphKey ? *graphKey : graph->dump(-1);
    const std::string key = std::to_string(does) + graphText;
    if (const auto it = composites_.find(key); it != composites_.end()) return it->second.second;
    if (compositeFailed_.count(key)) return {};
    compositeFailed_[key] = true;
    graph::Program made;
    if (graph) {
        try {
            made = graph::compile(*graph, "postfx");
        } catch (const std::exception& wrong) { return error_ = wrong.what(), gfx::PipelineHandle{}; }
        graphPaths_[graphText] = made.textures;
    }
    gfx::DeviceDoor door(*dev_);
    const ThreadMemory memory;
    int32_t out[2] = {};
    using fledge::detail::given;
    const auto wrong = text(nemi_fdg_post_last_program(door.door(), int32_t(does), given(prisma_composite::kVertex), given(prisma_composite::kFragment), given(prisma_composite::kMetal),
                                                       given(made.glsl), given(made.msl), given(graph ? made.outputs.at("color") : std::string()),
                                                       graph ? int32_t(made.textures.size()) : -1, {out, 2}));
    if (!wrong.empty()) complain(wrong);
    if (!out[1]) return {};
    compositeFailed_.erase(key);
    return (composites_[key] = {{uint32_t(out[0])}, {uint32_t(out[1])}}).second;
}

// A file as post_programs.image takes it: 0 a table of colours, 1 dirt on the lens, 2 for a graph.
gfx::TextureHandle Prisma::fileTexture(int use, const std::string& path, int& height) {
    int width = 0;
    std::vector<uint8_t> bytes;
    if (!loader_ || !loader_(path, width, height, bytes)) bytes.clear();
    gfx::DeviceDoor door(*dev_);
    const ThreadMemory memory;
    int32_t made = 0;
    const auto wrong = text(nemi_fdg_post_image(door.door(), use, fledge::detail::given(path), {bytes.data(), int64_t(bytes.size())}, width, height, {&made, 1}));
    if (!wrong.empty()) complain(wrong);
    return {uint32_t(made)};
}

const Prisma::Lut* Prisma::lut(const std::string& path) {
    const auto [it, fresh] = luts_.try_emplace(path);
    if (fresh) it->second.tex = fileTexture(0, path, it->second.n);
    return it->second.tex.valid() ? &it->second : nullptr;
}

gfx::TextureHandle Prisma::graphTexture(const std::string& path) {
    const auto [it, fresh] = graphTextures_.try_emplace(path);
    int height = 0;
    if (fresh) it->second = fileTexture(2, path, height);
    else if (!it->second.valid()) error_ = "shader graph: cannot load texture '" + path + "'";
    return it->second.valid() ? it->second : black_;
}

gfx::TextureHandle Prisma::imageTexture(const std::string& path) {
    if (path.empty()) return {};
    const auto [it, fresh] = images_.try_emplace(path);
    int height = 0;
    if (fresh) it->second = fileTexture(1, path, height);
    return it->second;
}

bool Prisma::smaaTextures() {
    if (smaaArea_.valid() && smaaSearch_.valid()) return true;
    if (smaaFailed_ || !dev_) return false;
    gfx::DeviceDoor door(*dev_);
    const ThreadMemory memory;
    int32_t made[2] = {};
    const auto wrong = text(nemi_fdg_post_tables(door.door(), {const_cast<uint8_t*>(areaTexBytes), int64_t(sizeof areaTexBytes)},
                                                 {const_cast<uint8_t*>(searchTexBytes), int64_t(sizeof searchTexBytes)}, AREATEX_WIDTH, SEARCHTEX_WIDTH, {made, 2}));
    if (!wrong.empty()) error_ = wrong;
    smaaArea_ = {uint32_t(made[0])}, smaaSearch_ = {uint32_t(made[1])};
    return !(smaaFailed_ = !smaaArea_.valid());
}

} // namespace nemi::render
