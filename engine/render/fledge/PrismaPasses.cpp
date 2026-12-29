#include "engine/render/PrismaPasses.h"
#include "PrismaGiven.h"
#include "RayGiven.h"
#include "engine/render/RtDenoise.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include <bit>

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

Prisma::EffectExecution prismaTold(const PrismaRan& r, std::span<const gfx::PipelineHandle> pipelines, const PrismaEffect& e, const std::string& traced,
                                   const std::string& foreign) {
    static_assert(offsetof(PostRan, alive) == offsetof(PrismaRan, alive) && offsetof(PostRan, has_foreign) == offsetof(PrismaRan, hasForeign) &&
                  offsetof(PostRan, frozen) == offsetof(PrismaRan, frozen) && sizeof(PostRan) == sizeof(PrismaRan));   // the fields go in the same order
    bool is[4] = {};
    const ThreadMemory memory;
    Prisma::EffectExecution out{};
    out.reason = text(nemi_fdg_effect_told(std::bit_cast<PostRan>(r), {reinterpret_cast<int32_t*>(const_cast<gfx::PipelineHandle*>(pipelines.data())), int64_t(pipelines.size())},
                                           int32_t(e.type), Numbers(&e), e.enabled, int32_t(e.minQuality), !e.text.empty(), fledge::detail::given(traced), fledge::detail::given(foreign), {is, 4}));
    out.type = e.type, out.authored = true, out.requested = is[0], out.pipelinePrepared = is[1], out.encoded = is[2], out.degraded = is[3];
    return out;
}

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

PrismaDrawing::Lens PrismaDrawing::lens(const macro::MacroFocusFrame& frame, const macro::MacroFocusSettings& settings, const PrismaPassView& s, const LensAsk& a,
                                        PrismaLensEye& eye, macro::MacroBokehGovernor& governor, void* self, bool (*program)(void*, int32_t)) const {
    Call c(*this);
    LensFrame f{};
    if (a.measured) f.number = a.measured->sampleSequence, f.read = a.measured->gpuFenceAtRead, f.ms = a.measured->lastGpuMs, f.timed = true;
    f.done = device->gpuCompletedFence(), f.time = a.time, f.turn_x = a.turn.x, f.turn_y = a.turn.y, f.picture = id(a.picture), f.black = id(a.black);
    f.before = a.before, f.governed = a.governed;
    LensEye was{};
    was.time = eye.time, was.first = id(eye.history[0]), was.second = id(eye.history[1]), was.now = eye.current, was.near = eye.depthNear, was.far = eye.depthFar;
    was.spot = eye.spotPixels, was.flat = eye.orthographic, was.valid = eye.valid;
    const LensDrawn n = nemi_fdg_lens_blur(c.door.door(), c.rows(), c.pipelines(), c.with(), std::bit_cast<LensView>(frame), std::bit_cast<LensSettings>(settings), given(s), f,
                                           was, std::bit_cast<LensGovernor>(governor), c.out(), {program, self});
    c.picture();
    const LensEye& e = n.eye;
    eye = {{{uint32_t(e.first)}, {uint32_t(e.second)}}, e.now, n.metered, e.flat, e.near, e.far, e.spot, e.time};
    governor = std::bit_cast<macro::MacroBokehGovernor>(n.governor);
    return {std::bit_cast<macro::MacroFocusPlan>(n.plan), {uint32_t(n.picture)}, n.ms, n.spot, n.taps, n.ceiling, n.compact, n.adapts, n.timed, n.kept, n.metered, n.followed};
}

void prismaTracedPaths(const std::vector<uint8_t>& points, size_t count, float& share, float& length) {
    const TracedPaths p = nemi_fdg_traced_paths({const_cast<uint8_t*>(points.data()), int64_t(points.size())}, int64_t(count));
    share = p.share, length = p.length;
}

void Prisma::governTraced(RtGovernorView& g, PrismaEffect& e, const PrismaTracedTimes& t) {
    static_assert(sizeof(RtGovernorView) == sizeof(TracedGovernor) && offsetof(RtGovernorView, seenView) == offsetof(TracedGovernor, seen_view) &&
                  offsetof(RtGovernorView, known) == offsetof(TracedGovernor, known));
    TracedTimes times{};
    times.view = t.view, times.frame = t.frame, times.view_ms = t.viewMs, times.frame_ms = t.frameMs, times.tier = t.tier;
    times.has_view = t.hasView, times.has_frame = t.hasFrame, times.full = t.full;
    g = std::bit_cast<RtGovernorView>(nemi_fdg_traced_govern(std::bit_cast<TracedGovernor>(g), {e.values.data(), int64_t(e.values.size())}, times));
}

PrismaDrawing::Traced PrismaDrawing::traced(const PrismaEffect& e, const PrismaEffect& screen, const PrismaPassView& s, const TracedAsk& a, std::map<uint64_t, Prisma::RtView>& views,
                                            uint64_t view, RtReflectionPass& rays, RtDenoisePass& smooth, void* self, bool (*program)(void*, int32_t)) const {
    Call c(*this);
    Traced out;
    const auto three = [](float3 v) { return vec3{v.x, v.y, v.z}; };
    static const RtFrameResources none;
    const RtFrameResources& from = a.scene ? *a.scene : none;
    ::TracedAsk t{};
    t.sun = three(a.lighting.sunDir), t.sun_strength = a.lighting.sunIntensity, t.sun_colour = three(a.lighting.sunColor), t.sky = three(a.lighting.skyColor);
    t.ground = three(a.lighting.groundColor), t.fog = three(a.lighting.fogColor), t.fog_density = a.lighting.fogDensity, t.distance = from.sceneRayDistance;
    t.corner_radius = a.cornerRadius, t.picture = id(a.picture), t.depth = id(a.depth), t.surface = id(a.surface), t.surface_width = a.surfaceWidth;
    t.surface_height = a.surfaceHeight, t.weight = id(a.weight), t.around = id(a.around), t.shine_width = a.shineWidth, t.shine_height = a.shineHeight;
    t.turn = a.turn, t.governor_off = a.governorOff, t.device_off = a.deviceOff, t.fresh = a.scene != nullptr, t.available = from.available;
    t.full = a.full, t.screen = a.screen;
    const auto known = views.find(view);
    Prisma::RtView v = known != views.end() ? known->second : Prisma::RtView{};
    TracedEye eye{};
    eye.at = three(v.previousCameraPos), eye.ahead = three(v.previousForward), eye.frame = v.frame, eye.light = id(v.reflection), eye.distances = id(v.aux);
    eye.first = id(v.history[0]), eye.second = id(v.history[1]), eye.width = v.width, eye.height = v.height, eye.now = v.current;
    eye.valid = v.valid, eye.smooth = v.denoiseValid;
    static_assert(sizeof(RtDenoiseImages) == 16 * sizeof(int32_t) && offsetof(RtDenoiseImages, full) == 40 && offsetof(RtDenoiseImages, current) == 60);
    std::array<int32_t, 3> kernels{};
    struct Open {
        gfx::Device& device;
        RtReflectionPass& rays;
        RtDenoisePass& smooth;
        uint32_t pictures;
        std::array<int32_t, 3>& kernels;
        Traced& out;
    } open{*device, rays, smooth, from.textureCapacity, kernels, out};
    // Without the lights of LumaWeave if the kernel cannot have them or the author does not want them.
    const RayScene scene(from, e.get("lumaLights") > 0.5f && rays.lumaShaderAvailable());
    const TracedDrawn n = nemi_fdg_traced(
        c.door.door(), c.rows(), c.pipelines(), c.with(), Numbers(&e), Numbers(&screen), given(s), t, eye, Seeing(s), numbers(v.previousViewProj), numbers(v.previousInvViewProj), scene.scene,
        scene.raster, scene.glow, scene.probes, scene.grid, scene.lights, scene.cells, scene.order, scene.buffers, {rays.state().data(), int64_t(rays.state().size())},
        {kernels.data(), 3}, {reinterpret_cast<int32_t*>(&v.denoise), 16}, c.out(), fledge::detail::given(from.reason), {program, self},
        {+[](void* o, int32_t which) {
             Open& x = *static_cast<Open*>(o);
             if (which == 0) {
                 if (x.rays.init(x.device, x.pictures)) return true;
                 return x.out.why = x.rays.lastError(), false;
             }
             if (!x.smooth.init(x.device)) return x.out.whyNoisy = x.smooth.lastError(), false;
             return x.kernels = x.smooth.kernels(), true;
         }, &open},
        {+[](void* o, int32_t which, fl_str why) { (which ? static_cast<Traced*>(o)->whyNoisy : static_cast<Traced*>(o)->why) = text(why); }, &out});
    c.picture();
    out.picture = {uint32_t(n.picture)};
    out.width = n.width, out.height = n.height, out.samples = n.samples, out.bounces = n.bounces, out.askedBounces = n.asked_bounces, out.smoothPasses = n.smooth_passes;
    out.kernels = n.kernels, out.lights = n.lights, out.scene = n.scene, out.traced = n.traced, out.mixed = n.mixed, out.together = n.together, out.smoothed = n.smoothed;
    out.reset = n.reset, out.fallsBack = n.falls_back, out.glass = n.glass, out.corners = n.corners, out.shadows = n.shadows;
    if (n.kept) {
        const TracedEye& k = n.eye;
        const auto back = [](vec3 p) { return float3{p.x, p.y, p.z}; };
        v.previousCameraPos = back(k.at), v.previousForward = back(k.ahead), v.frame = uint32_t(k.frame), v.reflection = {uint32_t(k.light)}, v.aux = {uint32_t(k.distances)};
        v.history[0] = {uint32_t(k.first)}, v.history[1] = {uint32_t(k.second)}, v.width = k.width, v.height = k.height, v.current = k.now;
        v.valid = k.valid && n.picture, v.denoiseValid = k.smooth;
        if (n.picture) v.previousViewProj = s.viewProj, v.previousInvViewProj = s.inverse;
        else if (n.anew) v.previousViewProj = v.previousInvViewProj = mat4{};
        views[view] = v;
    } else if (known != views.end()) known->second.valid = false;
    return out;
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
