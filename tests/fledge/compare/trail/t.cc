// Random scenes given to the old pass of movement and to the one in Fledge: see build.sh.
#include "engine/render/Renderer3D.h"
#include "engine/render/shaders/generated/object_motion.h"
#include "engine/render/shaders/generated/object_cover.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "tests/fledge/trace_device.h"
#include "trail_game.h"
#include <memory>
using namespace nemi; using namespace nemi::render;
struct Card : TraceDevice {
    bool wide = true;
    bool supports(gfx::PixelFormat f) const override { return f != gfx::PixelFormat::RGBA16F || wide; }
};
static Card* card_now;
extern "C" void test_fence(int64_t a, int64_t b) { card_now->fence = uint64_t(a), card_now->completed = uint64_t(b); }
namespace nemi::render {
bool nereidRangeVisible(const NereidRangeBounds& b, const mat4& model, const mat4& vp, bool half) {
    if (!b.valid) return true;
    float x[6] = {b.lo.x, b.lo.y, b.lo.z, b.hi.x, b.hi.y, b.hi.z};
    return trial_seen({x, 6}, {const_cast<float*>(model.m), 16}, {const_cast<float*>(vp.m), 16}, half);
}
}
struct Read {
    std::vector<double> v; size_t at = 0;
    double d() { if (at >= v.size()) { puts("cells end"); exit(3); } return v[at++]; }
    float f() { return float(d()); } int i() { return int(d()); } uint32_t u() { return uint32_t(d()); } bool b() { return d() != 0; }
    mat4 m() { mat4 o; for (float& x : o.m) x = f(); return o; }
    std::vector<float> row() { const int n = i(); std::vector<float> o; for (int k = 0; k < n; ++k) o.push_back(f()); return o; }
};
struct Post : PostProcess {
    bool wanted = true, known = true; uint64_t view = 0, epoch = 0; mat4 clip; gfx::TextureHandle depth, trails, covers;
    bool active() const override { return true; }
    gfx::PassDesc scenePass(const gfx::PassDesc& o, int, int) override { return o; }
    void resolve(gfx::Device&, const gfx::PassDesc&, const PostFrame&) override {}
    bool wantsObjectMotionVectors() const override { return wanted; }
    gfx::TextureHandle objectMotionSceneDepth() const override { return depth; }
    uint64_t objectMotionEpoch(uint64_t) const override { return epoch; }
    bool objectMotionContext(uint64_t& v, mat4& p) const override { v = view, p = clip; return known; }
    void acceptObjectMotionVectors(MotionTextureInput i) override { trails = i.texture; }
    void acceptMotionReactiveMask(MotionTextureInput i) override { covers = i.texture; }
};
static std::string texts() {
    std::string o;
    auto put = [&](const char* s) { if (!o.empty()) o += '\r'; o += s; };
#define P(space, n) put(space::n::kVertex), put(space::n::kFragment), put(space::n::kMetal)
    P(object_motion, rigid); P(object_motion, group); P(object_motion, posed); P(object_motion, clip); P(object_motion, masked);
    P(object_cover, plain); P(object_cover, cutout); P(object_cover, posed); P(object_cover, clip);
    return o;
}
static size_t draws[8];
static void heights(Image& p, bool y) { if (y) p.macroNormalRelief = std::shared_ptr<const MacroNormalReliefSource>(std::shared_ptr<int>(new int), reinterpret_cast<const MacroNormalReliefSource*>(8)); }
static std::vector<int64_t> old_run(Read r, Card& g) {
    static const AlphaMode alphas[] = {AlphaMode::Opaque, AlphaMode::Mask, AlphaMode::Blend, AlphaMode::Additive, AlphaMode::AdditiveUnweighted};
    static const TeamMode teams[] = {TeamMode::None, TeamMode::Tint, TeamMode::Mask, TeamMode::BaseAlpha, TeamMode::VertexAlpha};
    r.at = 4;
    const int n = r.i();
    std::vector<Model> models(static_cast<size_t>(n));
    for (auto& m : models) {
        m.vb = {r.u()}, m.ib = {r.u()}, m.gpuBaseVertex = r.u(), m.gpuFirstIndex = r.u();
        if (r.b()) m.geometry = std::shared_ptr<std::remove_reference_t<decltype(*m.geometry)>>(std::shared_ptr<int>(new int), reinterpret_cast<std::remove_reference_t<decltype(*m.geometry)>*>(8));
        m.morphTex = {r.u()}, m.morphTexWidth = r.i(), m.baked.tex = {r.u()};
        for (int i = 0; i < 3; ++i) { Image p; p.tex = {r.u()}, p.proceduralGraphRetired = r.b(), heights(p, r.b()), p.gpuNormalXY = r.b(); m.images.push_back(p); }
        for (int i = 0; i < 5; ++i) {
            Material l; l.alpha = alphas[r.i()], l.team = teams[r.i()], l.transparent = r.b();
            if (r.b()) l.shaderGraph = std::shared_ptr<const graph::Program>(std::shared_ptr<int>(new int), reinterpret_cast<const graph::Program*>(8));
            l.vertexColors = r.b(), l.vertexOcclusion = r.b(), l.baseTex = r.i(), l.uvRotation = r.f(), l.alphaCutoff = r.f(), l.baseColor.w = r.f();
            l.uvOffset.x = r.f(), l.uvOffset.y = r.f(), l.uvScale.x = r.f(), l.uvScale.y = r.f();
            m.materials.push_back(l);
        }
    }
    auto* R3 = static_cast<Renderer3D*>(std::calloc(1, sizeof(Renderer3D)));   // only the fields the pass reads
    Renderer3D& w = *R3;
    w.dev_ = &g;
    ObjectMotionPass pass;
    std::vector<int64_t> o;
    const int steps = r.i();
    for (int s = 0; s < steps; ++s) {
        const int act = r.i(); const uint64_t view = uint64_t(r.d()); const int64_t fence = int64_t(r.d()), done = int64_t(r.d());
        test_fence(fence, done);
        if (act == 0) {
            Post post; post.view = view, post.wanted = r.b(), post.known = r.b(), post.epoch = uint64_t(r.d());
            const int own = r.i(); const float reach = r.f();
            w.sceneW_ = r.i(), w.sceneH_ = r.i(), post.depth = {r.u()}, w.water_.nereidRangeCullingEnabled_ = r.b(), w.white_ = {r.u()}, w.geometryMainView_ = r.b();
            Camera3D cam; cam.ortho = r.b(); cam.yaw = cam.pitch = 0, cam.distance = reach;
            post.clip = r.m(), w.viewProj_ = r.m();
            w.actorReveal.x = r.f(), w.actorReveal.y = r.f(), w.actorReveal.z = r.f(), w.actorReveal.w = r.f();
            cam.target.x = r.f(), cam.target.y = r.f(), cam.target.z = r.f(), r.f();
            w.cam_ = cam;
            w.jointData_ = r.row(), w.morphData_ = r.row();
            const int items = r.i();
            std::vector<Primitive> prims(static_cast<size_t>(items));
            std::vector<renderer3d_detail::ModelItem> list;
            for (auto& p : prims) {
                renderer3d_detail::ModelItem it{};
                const Model& m = models[size_t(r.i()) - 1];
                it.model = &m, it.mat = &m.materials[size_t(r.i())], it.prim = &p;
                p.firstVertex = r.u(), p.vertexCount = r.u(), p.morphTargets = r.i(), p.morphTexel = r.i();
                for (int k = r.i(); k > 0; --k) p.jointPalette.push_back(static_cast<decltype(p.jointPalette)::value_type>(r.i()));
                it.motionPersistentId = uint64_t(r.d()), it.motionNodeIndex = r.i(), it.geometryPrimitive = size_t(r.i()), it.firstIndex = r.u(), it.indexCount = r.u();
                it.rigid = r.b(), it.inView = r.b(), it.joints = r.i(), it.baked = r.b(), it.morph = r.i(), it.dissolve = r.f(), it.lodThreshold = r.f(), it.lodInvert = r.b();
                it.materialRole = uint8_t(r.i()), it.shadowRole = uint8_t(r.i()), it.flags = r.u(), it.world = r.m();
                it.anim.x = r.f(), it.anim.y = r.f(), it.anim.z = r.f(), it.anim.w = r.f(), it.tint.w = r.f(), it.macroTemporalDepthEncoded = r.b();
                list.push_back(it);
            }
            w.modelItems_ = list;
            const int sheets = r.i();
            std::vector<Mesh> meshes(static_cast<size_t>(sheets));
            w.items_.clear();
            for (auto& m : meshes) {
                renderer3d_detail::DrawItem it{};
                m.vb = {r.u()}, m.ib = {r.u()}, m.indexCount = r.u(), it.mesh = &m, it.color.w = r.f(), it.flags = r.b() ? uint32_t(kDrawWaterSurface) : 0u;
                if (!r.b()) it.waterFlow.lifetime = std::make_shared<const std::atomic<bool>>(false);
                it.waterFirstIndex = r.u(), it.waterIndexCount = r.u();
                if (const auto box = r.row(); !box.empty()) it.waterBounds = {{box[0], box[1], box[2]}, {box[3], box[4], box[5]}, true};
                it.model = r.m();
                w.items_.push_back(it);
            }
            pass.motionReactiveDraws_.clear();
            for (int i = 0; i < own; ++i) pass.motionReactiveDraws_.push_back([i](gfx::Device& d, gfx::TextureHandle z, int a, int b) { d.beginGpuScope(uint64_t(int64_t(z.id) * 10000 + a * 10 + b + i)); });
            pass.renderVectors(w, post);
            const auto& k = pass.objectMotionStats_;
            for (int64_t x : {int64_t(k.viewId), int64_t(k.rigidInstances), int64_t(k.rigidDraws), int64_t(k.cutoutDraws), int64_t(k.skinnedDraws), int64_t(k.bakedDraws), int64_t(k.rejected), int64_t(k.submitted), int64_t(k.velocitySeedOnly),
                 int64_t(k.reactiveDraws), int64_t(k.reactiveAnimatedDraws), int64_t(k.reactiveMeshDraws), int64_t(k.cutoutReactiveDraws), int64_t(k.dissolveReactiveDraws), int64_t(k.actorRevealReactiveDraws), int64_t(k.lodReactiveDraws),
                 int64_t(k.reactiveCallbacks), int64_t(k.reactiveCallbacksDropped), int64_t(k.reactiveSubmitted), int64_t(post.trails.id), int64_t(post.covers.id)}) o.push_back(x);
            draws[0] += k.rigidDraws, draws[1] += k.cutoutDraws, draws[2] += k.skinnedDraws, draws[3] += k.bakedDraws, draws[4] += k.reactiveDraws, draws[5] += k.reactiveAnimatedDraws, draws[6] += k.reactiveMeshDraws, draws[7] += k.reactiveCallbacks;
        } else if (act == 1) pass.resetHistory(view);
        else if (act == 2) pass.resetAllHistory();
        else if (act == 3) pass.retireView(w, view, 0);
        else if (act == 4) o.push_back(int64_t(pass.retireUnregisteredViews(w, {view})));
        else if (act == 5) o.push_back(int64_t(pass.collectCompleted(w, uint64_t(done))));
        else if (act == 6) o.push_back(int64_t(pass.drainAfterGpuIdle(w)));
        else pass.releaseViewAfterGpuIdle(w, view);
        const auto q = pass.retirementStats(w);
        for (int64_t x : {int64_t(q.liveViews), int64_t(q.fencedTextures), int64_t(q.unfencedTextures), int64_t(q.knownPendingBytes)}) o.push_back(x);
    }
    if (r.at != r.v.size()) { puts("cells left"); exit(3); }
    return o;
}
int main(int argc, char** argv) {
    const int from = argc > 1 ? atoi(argv[1]) : 0, to = argc > 2 ? atoi(argv[2]) : 100;
    const std::string all = texts();
    uint64_t sum = 1469598103934665603ull; size_t calls = 0, bad = 0;
    for (int seed = from; seed < to; ++seed) {
        Read r; { const auto c = trial_cells(seed); r.v.assign(c.ptr, c.ptr + c.len); }
        Card a, b;
        for (Card* g : {&a, &b}) g->about.renderTargetFlipY = r.v[0] != 0, g->about.clipDepthZeroToOne = r.v[1] != 0, g->wide = r.v[2] != 0, g->fails = int(r.v[3]), g->scopes = true;
        card_now = &a;
        if (a.told) fprintf(stderr, "== old %d\n", seed);
        const auto x = old_run(r, a);
        card_now = &b;
        if (a.told) fprintf(stderr, "== new %d\n", seed);
        gfx::DeviceDoor door(b);
        const auto t = trial_run(seed, door.door(), {all.data(), int64_t(all.size())});
        const std::vector<int64_t> y(t.ptr, t.ptr + t.len);
        if (a.hash != b.hash || a.calls != b.calls || x != y) {
            size_t k = 0; while (k < x.size() && k < y.size() && x[k] == y[k]) ++k;
            if (++bad < 6) printf("seed %d: calls %zu %zu, hash %d, rows %zu %zu part at %zu (%lld %lld)\n", seed, size_t(a.calls), size_t(b.calls), a.hash == b.hash, x.size(), y.size(), k, k < x.size() ? (long long)x[k] : -1, k < y.size() ? (long long)y[k] : -1);
        }
        calls += a.calls; sum = (sum ^ a.hash) * 1099511628211ull;
        for (auto v : x) sum = (sum ^ uint64_t(v)) * 1099511628211ull;
    }
    printf("%d..%d: %zu differ, %zu calls, sum %016llx; draws", from, to, bad, calls, (unsigned long long)sum);
    for (auto d : draws) printf(" %zu", d);
    puts("");
    return bad != 0;
}
