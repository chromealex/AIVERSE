#include "engine/render/PrismaPasses.h"
#include "PrismaGiven.h"
#include "engine/compute/fledge/DeviceDoor.h"

namespace nemi::render {

namespace {
// What each call takes first, and what it gives.
struct Call {
    gfx::DeviceDoor door;
    std::span<int64_t> all;
    const PrismaDrawing& d;
    int32_t drawn[2] = {};

    explicit Call(const PrismaDrawing& drawing) : door(*drawing.device), all(drawing.store.rows()), d(drawing) {}
    fl_arr_long rows() { return {all.data(), int64_t(all.size())}; }
    fl_arr_int pipelines() { return {reinterpret_cast<int32_t*>(const_cast<gfx::PipelineHandle*>(d.pipelines.data())), int64_t(d.pipelines.size())}; }
    DrawnWith with() { return {d.size, int32_t(d.triangle.id), d.passes, d.hdr}; }
    fl_arr_int out() { return {drawn, 2}; }
    gfx::TextureHandle picture() {
        d.passes = drawn[0];
        return {uint32_t(drawn[1])};
    }
};
struct Seeing : View {
    explicit Seeing(const PrismaPassView& s) : View(s.viewProj, s.inverse, s.camera) {}
    operator fl_arr_f32() { return {v, 35}; }
};
int32_t id(gfx::TextureHandle t) { return int32_t(t.id); }
} // namespace

gfx::TextureHandle PrismaDrawing::corners(const PrismaEffect& e, const PrismaPassView& s, gfx::TextureHandle scene, gfx::TextureHandle depth) const {
    Call c(*this);
    nemi_fdg_scene_corners(c.door.door(), c.rows(), c.pipelines(), c.with(), Numbers(&e), Seeing(s), given(s), id(scene), id(depth), c.out());
    return c.picture();
}

gfx::TextureHandle PrismaDrawing::mirror(const PrismaEffect& e, const PrismaPassView& s, gfx::TextureHandle scene, gfx::TextureHandle depth, gfx::TextureHandle surfaces,
                                         int turn, bool plain, bool models) const {
    Call c(*this);
    nemi_fdg_scene_mirror(c.door.door(), c.rows(), c.pipelines(), c.with(), Numbers(&e), Seeing(s), given(s), id(scene), id(depth), id(surfaces), turn, plain, models, c.out());
    return c.picture();
}

gfx::TextureHandle PrismaDrawing::movement(const PrismaPassView& s, const mat4& before, gfx::TextureHandle scene, gfx::TextureHandle depth, gfx::TextureHandle things,
                                           bool known) const {
    Call c(*this);
    nemi_fdg_scene_movement(c.door.door(), c.rows(), c.pipelines(), c.with(), Seeing(s), numbers(before), given(s), id(scene), id(depth), id(things), known, c.out());
    return c.picture();
}

gfx::TextureHandle PrismaDrawing::shutter(const PrismaEffect& e, const PrismaPassView& s, gfx::TextureHandle picture, gfx::TextureHandle moved, gfx::TextureHandle depth,
                                          gfx::TextureHandle covered, bool cover) const {
    Call c(*this);
    nemi_fdg_scene_shutter(c.door.door(), c.rows(), c.pipelines(), c.with(), Numbers(&e), given(s), id(picture), id(moved), id(depth), id(covered), cover, c.out());
    return c.picture();
}

gfx::TextureHandle PrismaDrawing::focus(const PrismaEffect& e, const PrismaPassView& s, const Prisma::DepthOfFieldOverride* lens, gfx::TextureHandle picture,
                                        gfx::TextureHandle depth, PrismaFocused& metres) const {
    Call c(*this);
    const Focused f = nemi_fdg_scene_focus(c.door.door(), c.rows(), c.pipelines(), c.with(), Numbers(&e), given(s), given(lens), id(picture), id(depth), c.out());
    metres = {f.asked, f.used};
    return c.picture();
}

PrismaDrawing::Seen PrismaDrawing::look(PrismaEye& eye, const PrismaEffect& e, const EyeAsk& a, const PrismaTarget& scene, void* self, bool (*program)(void*, int32_t)) const {
    Call c(*this);
    Eye before{};
    before.time = eye.time, before.first = id(eye.history[0]), before.second = id(eye.history[1]), before.now = eye.current, before.skipped = eye.skipped;
    before.valid = eye.valid;
    ::EyeAsk ask{};
    ask.time = a.time, ask.interval = a.interval, ask.black = id(a.black), ask.freeze = a.freeze, ask.histogram = a.histogram;
    const EyeSeen s = nemi_fdg_eye_look(c.door.door(), c.rows(), c.pipelines(), c.with(), before, Numbers(&e), ask, given(a.region), {id(scene.tex), scene.w, scene.h}, a.flipped,
                                       c.out(), {program, self});
    c.picture();
    eye = {{{uint32_t(s.eye.first)}, {uint32_t(s.eye.second)}}, s.eye.now, s.eye.valid, s.eye.time, s.eye.skipped};
    return {{uint32_t(s.factor)}, s.kept, s.frozen, s.measured, s.histogram, s.lost};
}

PrismaDrawing::Ended PrismaDrawing::finish(const gfx::PassDesc& out, const Ending& e, gfx::PipelineHandle pipe, std::span<const float> numbers,
                                           const std::vector<int32_t>& textures) const {
    Call c(*this);
    OutPass to{};
    to.r = out.clearColor[0], to.g = out.clearColor[1], to.b = out.clearColor[2], to.a = out.clearColor[3], to.far = out.clearDepth;
    to.color = id(out.colorTarget), to.depth = id(out.depthTarget);
    to.clear = out.clearColorEnabled, to.clear_depth = out.clearDepthEnabled, to.linked = out.requireLinkedPrograms;
    PostEnding in{};
    in.width = e.width, in.height = e.height, in.out_width = e.outWidth, in.out_height = e.outHeight, in.level = int32_t(e.quality);
    in.smaa = e.smaa, in.fxaa = e.fxaa, in.larger = e.larger, in.flipped = e.flipped, in.area = id(e.area), in.search = id(e.search);
    const auto done = nemi_fdg_post_finish(c.door.door(), c.rows(), c.pipelines(), c.with(), to, in, int32_t(pipe.id),
                                           {const_cast<float*>(numbers.data()), int64_t(numbers.size())}, {const_cast<int32_t*>(textures.data()), int64_t(textures.size())},
                                           Numbers(e.smaa), Numbers(e.fxaa), Numbers(e.fsr), c.out());
    c.picture();
    return {done.smaa, done.fxaa, done.larger};
}

} // namespace nemi::render
