// Pictures with shadows in corners (engine/render/LumaWeaveHybridAo{SoftwareOwner,Temporal,RigidMotion,PoseHistoryBounds,Composite,GeometryRing}.h,
// LumaWeaveHybridSdfBvhUpload.h; engine/fledge/ao_passes.fdg, ao_frames.fdg, ao_steady.fdg, ao_ring.fdg): the calls of the device and the answers are those of
// the old C++, also with wrong numbers, little memory, buffers that the card still reads, and a card that fails or is lost.
#include "engine/render/LumaWeaveHybridAoComposite.h"
#include "engine/render/LumaWeaveHybridAoGeometryRing.h"
#include "trace_device.h"
#include <chrono>
#include <cstdlib>
#include <random>

using namespace nemi;
using namespace nemi::render::hybrid;

static std::mt19937 r;
static uint32_t below(uint32_t n) { return uint32_t(r() % n); }
static bool one(uint32_t n) { return below(n) == 0; }
static float real(double a, double b) { return float(a + (b - a) * (double(r() >> 8) / 16777216.)); }

struct Card : TraceDevice {
    bool supportsGlesComputeResources(uint32_t, uint32_t) const override { return true; }
    HybridLightingBuffer buffer(uint64_t bytes) {
        const int before = std::exchange(fails, 0);
        gfx::BufferDesc d;
        d.size = size_t(bytes), d.type = gfx::BufferType::Storage;
        const auto b = createBuffer(d);
        fails = before;
        return {b, bytes};
    }
    gfx::TextureHandle picture(int w, int h, gfx::PixelFormat f) {
        const int before = std::exchange(fails, 0);
        gfx::TextureDesc d;
        d.width = w, d.height = h, d.format = f;
        const auto t = createTexture(d);
        fails = before;
        return t;
    }
    void next() {
        if (!::one(12)) ++fence;
        const uint32_t behind = 1 + below(3);
        if (!::one(6)) completed = std::max(completed, fence > behind ? fence - behind : 0);
    }
};
static void backend(Card& d, int game) { d.about.backend = std::array{gfx::Backend::Metal, gfx::Backend::Vulkan, gfx::Backend::GLES3}[size_t(game % 3)]; }
static uint64_t end(Card& d, const char* what) {
    std::printf("%s %016llx of %llu calls\n", what, (unsigned long long)d.hash, (unsigned long long)d.calls);
    return d.hash;
}

static HybridAoSoftwareScene scene(Card& d, uint64_t token) {
    HybridAoSoftwareScene s;
    s.nodeCount = 1 + below(200), s.triangleCount = 1 + below(200), s.maxVisits = 1 + below(100);
    s.nodes = d.buffer(s.nodeCount * 48), s.triangles = d.buffer(s.triangleCount * 48);
    s.sceneToken = token, s.revision = 1, s.submissionFence = d.fence, s.boundsPadding = 0.1f, s.distanceError = real(0, 0.02);
    for (float& f : s.origin) f = real(-50, 50);
    s.snapshotCertified = s.opaqueTwoSided = s.completeCoverage = s.numericsCertified = true;
    s.historySource = 1 + below(9), s.rootIndex = below(s.nodeCount);
    if (s.instanced()) s.instanceCount = 1 + below(50), s.instances = d.buffer(s.instanceCount * 64);
    if (s.cutout()) s.alphaCutoutCertified = true, s.alphaTexelCount = 1 + below(100), s.alphaTexels = d.buffer(s.alphaTexelCount * 4), s.alphaTriangles = d.buffer(s.triangleCount * 64);
    s.transmissionCertified = s.transmission();
    return s;
}

static void drop(Card& d, const HybridAoSoftwareScene& s) {
    for (auto b : {s.nodes, s.triangles, s.instances, s.alphaTriangles, s.alphaTexels})
        if (b.handle.valid()) d.destroyBuffer(b.handle);
}

static uint64_t pictures(int fails) {
    r.seed(5 + uint32_t(fails));
    Card d;
    uint32_t made = 0, steady = 0, moved = 0, measured = 0;
    for (int game = 0; game < 120; ++game) {
        d.fails = 0, d.healthy = true, d.dice = uint32_t(game * 7919 + fails), d.scopes = game % 2;
        backend(d, game);
        d.about.rayTracingHardware = game % 4 == 0;
        HybridAoSoftwareOwner owner;
        HybridAoTemporalOwner past;
        HybridAoRigidMotionOwner rigid;
        const int kind = game / 3 % 4;   // still, moving, boxes of what moved, boxes of posed models
        const bool deformed = game % 5 == 0;
        uint32_t w = 2 + below(20), h = 2 + below(20), fw = w * 2, fh = h * 2;
        auto depth = d.picture(int(fw), int(fh), gfx::PixelFormat::Depth), surface = d.picture(int(fw), int(fh), gfx::PixelFormat::RGBA16F);
        auto identity = d.picture(int(fw), int(fh), deformed ? gfx::PixelFormat::RGBA32F : gfx::PixelFormat::RGBA16F);
        HybridAoViewRequest q;
        q.samples = 1 + below(4), q.certifiedMaterialRecords = q.completeCoverage = true;
        std::array<uint64_t, 6> pictureOf{1, 1, 1, 1, 1, 1}, consumed{};
        uint64_t revision = 1;
        for (int k = 0; k < 60; ++k) {
            d.next(), d.fails = fails;
            const uint64_t token = uint64_t(k + 1);
            if (one(25)) w = 2 + below(20), h = 2 + below(20), fw = w * 2, fh = h * 2,
                depth = d.picture(int(fw), int(fh), gfx::PixelFormat::Depth), surface = d.picture(int(fw), int(fh), gfx::PixelFormat::RGBA16F),
                identity = d.picture(int(fw), int(fh), deformed ? gfx::PixelFormat::RGBA32F : gfx::PixelFormat::RGBA16F);
            if (one(20)) q.samples = 1 + below(5);
            if (one(30)) q.radius = real(0.5, 2);
            if (one(20)) ++revision;
            q.width = w, q.height = h;
            q.memoryBudget = one(9) ? below(40000) : 4000000, q.workBudget = one(40) ? 1000 : 1ull << 40;
            auto s = scene(d, one(60) ? token + 1 : token);
            HybridAoReceiverParams p{};
            for (float& f : p.inverseViewProjection) f = real(-2, 2);
            p.dimensions[0] = w, p.dimensions[1] = h, p.dimensions[2] = fw, p.dimensions[3] = fh;
            p.settings[0] = q.radius, p.settings[1] = q.bias, p.settings[2] = q.epsilon, p.settings[3] = 1;
            p.flags[0] = game % 2, p.flags[1] = game / 2 % 2;
            if (one(60)) p.settings[2] = 5;
            const size_t camera = below(one(3) ? 6 : 2);
            HybridAoTemporalSettings t;
            t.enabled = true, t.world = 1 + camera / 4, t.camera = 1 + camera % 4, t.epoch = 1, t.sceneRevision = kind > 1 ? 1 : revision, t.sequence = pictureOf[camera] += one(20) ? 2 : 1;
            t.staticGeometryCertified = kind == 0, t.motionGeometryCertified = kind == 1, t.reactiveGeometryCertified = kind > 1;
            t.memoryBudget = one(9) ? below(200000) : 4000000, t.workBudget = one(60) ? 100 : 100000000;
            HybridAoReactiveHistory react;
            HybridAoPoseHistoryInput pose;
            if (kind > 1) {
                react.world = t.world, react.sequence = t.sequence, react.halo = one(40) ? 0.1f : 8;
                const bool first = one(12);
                react.previousSequence = first ? 0 : t.sequence - 1, react.revision = t.sceneRevision = first ? t.sequence : 1;
                if (!first)
                    for (uint32_t i = below(5); i; --i) {
                        HybridAoReactiveBox b;
                        for (int a = 0; a < 3; ++a) b.lo[size_t(a)] = real(-9, 0), b.hi[size_t(a)] = real(0, 9);
                        react.add(b);
                    }
                if (kind == 3) {
                    react.gpuBounds = !one(15), react.poseSources = react.gpuBounds ? below(6) : 0;
                    pose.nodes = s.nodes, pose.nodeCount = s.nodeCount, pose.origin = {s.origin[0], s.origin[1], s.origin[2]};
                    pose.packet.world = react.world, pose.packet.sequence = react.sequence, pose.packet.submissionFence = d.fence, pose.packet.count = react.poseSources;
                    for (uint32_t i = 0; i < react.poseSources; ++i) pose.packet.leaves[i] = below(s.nodeCount + (one(40) ? 9 : 0));
                }
            }
            float view[16];
            for (float& f : view) f = real(-1, 1);
            if (one(90)) view[3] = NAN;
            std::vector<HybridAoRigidMotionRow> rows(one(30) ? 0 : 1 + below(9));
            for (auto& row : rows) row.previousFromCurrent[0] = real(0, 1), row.identity[0] = r();
            const bool lost = one(200), late = one(200);
            const bool loose = one(5), refuses = one(25), other = one(4);
            auto consumer = [&](gfx::Device& device, HybridLightingBuffer ao, HybridLightingBuffer places, uint32_t lw, uint32_t lh) {
                d.note("consume", {double(ao.handle.id), double(ao.bytes), double(places.handle.id), double(places.bytes), double(lw), double(lh)});
                HybridAoMotionInput m;
                if (kind == 1) {
                    HybridAoRigidMotionSettings c;
                    c.enabled = true, c.targetBudget = 1000000, c.memoryBudget = loose ? 3000 : 1000000, c.workBudget = 100000, c.includeDeformed = deformed;
                    m = rigid.run(device, identity, rows, places, p, t, c);
                    moved += m.certified;
                    d.note("moved", {double(m.guides.handle.id), double(m.guides.bytes), double(m.world), double(m.sequence), double(m.previousSequence), double(m.fullWidth), double(rigid.bytes()),
                                     double(rigid.canShutdown(d.completed))});
                }
                const auto got = past.run(device, ao, places, q, t, p, view, kind > 1 ? react.revision : revision, [&](HybridLightingBuffer b) {
                    d.note("steady", {double(b.handle.id), double(b.bytes)});
                    if (lost) d.healthy = false;
                    return !refuses;
                }, m, kind == 3 ? 5 : s.historySource, react, pose);
                steady += got.historyUsed;
                d.note("got", {double(got.encoded), double(got.historyUsed), double(got.consumed), double(past.bytes()), double(past.canShutdown(d.completed))});
                if (late) ++d.fence;
                return got.consumed || !got.encoded;
            };
            const auto observe = [&](gfx::Device&, HybridLightingBuffer a, HybridLightingBuffer b, uint32_t n) { d.note("observe", {double(a.handle.id), double(b.handle.id), double(n)}); };
            const auto tracer = [&](gfx::Device&, HybridLightingBuffer a, HybridLightingBuffer b, uint32_t n) { return d.note("tracer", {double(a.handle.id), double(b.handle.id), double(n)}), other; };
            HybridAoTraceMeasurement measure;
            const auto got = owner.run(d, s, token, depth, one(90) ? depth : surface, p, q, uint32_t(k), consumer, observe, tracer, game % 3 ? &measure : nullptr);
            made += got.consumed, measured += measure.tag != 0;
            d.note("picture", {double(got.encoded), double(got.consumed), double(got.fenced), double(measure.tag), double(measure.fence), double(owner.bytes()), double(owner.canShutdown(d.completed)),
                               double(owner.canShutdown(UINT64_MAX)), double(past.canShutdown(UINT64_MAX))});
            if (one(40)) past.invalidate(t.world, t.camera);
            d.healthy = true;
            if (one(90) || (one(4) && (!owner.canShutdown(UINT64_MAX) || !past.canShutdown(UINT64_MAX) || !rigid.canShutdown(UINT64_MAX))))
                owner.shutdownAfterGpuIdle(), past.shutdownAfterGpuIdle(), rigid.shutdownAfterGpuIdle();
            drop(d, s);
        }
        owner.shutdownAfterGpuIdle(), past.shutdownAfterGpuIdle(), rigid.shutdownAfterGpuIdle();
        d.note("gone", {double(owner.bytes() + past.bytes() + rigid.bytes()), double(d.buffers.size())});
    }
    std::printf("%u pictures, %u with the one before, %u with movement, %u measured\n", made, steady, moved, measured);
    return end(d, "pictures");
}

// Single steps with one wrong number each.
static uint64_t steps() {
    r.seed(9);
    Card d;
    uint32_t good[7]{};
    const gfx::ComputeHandle kernel{77};
    const std::array wrong{NAN, INFINITY, -1.f, 0.f, 2e6f, -3e6f, 1.f, 0.5f};
    const auto spoil = [&](auto& u) {
        if (one(2)) return;
        auto* words = reinterpret_cast<uint32_t*>(&u);
        const uint32_t at = below(sizeof u / 4);
        if (one(2)) words[at] = one(2) ? below(4) : r();
        else std::memcpy(&words[at], &wrong[below(uint32_t(wrong.size()))], 4);
    };
    const auto size = [&](uint64_t n) { return one(25) ? n - 1 : n + below(40); };
    for (int i = 0; i < 30000; ++i) {
        backend(d, i);
        d.fence = 5, d.completed = 4, d.about.rayTracingHardware = i % 2;
        const uint32_t w = 1 + below(16), h = 1 + below(16), n = w * h;
        const uint64_t work = one(9) ? n - below(2) : 1u << 30;
        std::array<HybridLightingBuffer, 8> b;
        const auto buffers = [&](std::initializer_list<uint64_t> sizes) {
            size_t k = 0;
            for (uint64_t s : sizes) b[k] = d.buffer(size(s)), b[k].bytes = one(30) ? s : b[k].bytes, ++k;
            if (one(20)) {
                const uint32_t to = below(uint32_t(k));
                b[to] = b[below(uint32_t(k))];
            }
            if (one(40)) b[below(uint32_t(k))].handle = {};
        };
        bool ok = false;
        const int kind = i % 7;
        if (kind == 0) {
            HybridAoReceiverParams u{};
            for (float& f : u.inverseViewProjection) f = real(-1, 1);
            u.dimensions[0] = w, u.dimensions[1] = h, u.dimensions[2] = w * 2, u.dimensions[3] = h * 2, u.settings[0] = 1, u.settings[1] = 0.01f, u.settings[2] = 0.001f, u.settings[3] = 1;
            if (one(2)) u.flags[2] = 1, u.flags[3] = below(2), u.receiverBounds[0] = u.receiverBounds[1] = -4, u.receiverBounds[2] = u.receiverBounds[3] = 9, u.receiverYBounds[1] = 3;
            spoil(u), buffers({uint64_t(n) * 48});
            ok = dispatchHybridAoReceivers(d, kernel, {1}, {one(40) ? 1u : 2u}, b[0], u, work);
        } else if (kind == 1) {
            const uint32_t each = one(40) ? below(2000) : 1 + below(6);
            buffers({uint64_t(n) * 48, uint64_t(n) * each * 32, uint64_t(n) * 16});
            ok = dispatchHybridAoRays(d, kernel, b[0], b[1], b[2], n, each, r(), work);
        } else if (kind == 2) {
            uint32_t counts[4]{n, n * 2, 2, below(2)};
            spoil(counts), buffers({uint64_t(n) * 64, uint64_t(n) * 64, uint64_t(n) * 16, uint64_t(n) * 32});
            ok = dispatchHybridAoWeighted(d, kernel, b[0], b[1], b[2], b[3], counts, one(9) ? n * 2 - below(2) : 1u << 30);
        } else if (kind == 3) {
            auto s = scene(d, 3);
            if (one(8)) s.triangles.bytes -= below(60);
            if (one(8)) s.submissionFence = below(7);
            if (one(8)) s.nodeCount += 1;
            buffers({uint64_t(n) * 32, uint64_t(n) * 32, uint64_t(n) * 32, uint64_t(n) * 32, uint64_t(n) * 4});
            const uint64_t all = uint64_t(n) * s.visitWork() * s.maxVisits;
            const float error = one(9) ? s.distanceError / 2 : 0.03f, tolerance = one(20) ? -1.f : 0.01f;
            if (one(2)) ok = dispatchHybridAoSoftwareTrace(d, kernel, s, b[0], b[1], n, error, tolerance, one(9) ? all - 1 : all);
            else ok = dispatchHybridAoSoftwareTrace(d, kernel, s, b[0], b[1], n, error, tolerance, all, b[2], b[3], b[4]);
            drop(d, s);
        } else if (kind == 4) {
            HybridAoTemporalUniforms u{};
            for (float& f : u.previousViewProjection) f = real(-1, 1);
            u.extent[0] = w, u.extent[1] = h, u.extent[2] = 1, u.settings[0] = 0.1f, u.settings[1] = 0.9f, u.settings[2] = 0.8f, u.settings[3] = 0.5f, u.control[0] = 16;
            if (one(3)) u.control[2] = 1;
            else u.control[3] = below(9), u.gpuControl[0] = below(2);
            for (uint32_t k = 0; k < u.control[3]; ++k)
                for (int a = 0; a < 3; ++a) u.reactiveLo[k][a] = real(-5, 0), u.reactiveHi[k][a] = real(0, 5);
            spoil(u);
            const uint64_t more = n + (one(12) ? 0 : 4);
            buffers({uint64_t(n) * 32, uint64_t(n) * 48, more * 80, more * 80, uint64_t(n) * 48});
            ok = dispatchHybridAoTemporal(d, kernel, b[0], b[1], b[2], b[3], u, one(9) ? n * 20 : 1u << 30, b[4]);
        } else if (kind == 5) {
            HybridAoReactiveHistory react;
            react.world = 1, react.revision = react.sequence = 4, react.halo = 2, react.gpuBounds = true, react.poseSources = below(9);
            HybridAoPoseHistoryInput pose;
            pose.nodeCount = 1 + below(50), buffers({uint64_t(pose.nodeCount) * 48, uint64_t(n + 4) * 80}), pose.nodes = b[0];
            pose.origin = {real(-9, 9), one(30) ? 2e6f : 1.f, 0};
            pose.packet.world = 1, pose.packet.sequence = 4, pose.packet.submissionFence = one(20) ? 4 : 5, pose.packet.count = react.poseSources;
            for (uint32_t k = 0; k < react.poseSources; ++k) pose.packet.leaves[k] = below(pose.nodeCount + (one(60) ? 5 : 0));
            ok = encodeHybridAoPoseHistoryBounds(d, kernel, pose, react, b[1], one(20) ? 0 : n);
        } else {
            const int fw = int(w) * 2, fh = int(h) * 2;
            const auto half = gfx::PixelFormat::RGBA16F;
            std::array<gfx::TextureHandle, 6> t;
            for (size_t k = 0; k < 6; ++k) {
                const int wide = fw + int(one(80));
                t[k] = d.picture(wide, fh, one(80) ? gfx::PixelFormat::RGBA8 : k == 2 ? gfx::PixelFormat::Depth : half);
            }
            if (one(20)) {
                const uint32_t to = below(6);
                t[to] = t[below(6)];
            }
            HybridAoCompositeInput in;
            in.indirectDiffuse = t[1], in.output = t[4], in.sceneToken = 1, in.workBudget = 1u << 20, in.width = uint32_t(fw), in.height = uint32_t(fh), in.exactLobe = true, in.darkenOnly = one(2);
            if (one(2)) in.referenceSurface = t[5];
            if (one(2)) in.receiverRegion = {true, true, {0, 5}, {-4, -4, 4, 4}, 9};
            HybridAoCompositeUniforms u{};
            for (float& f : u.inverseViewProjection) f = real(-1, 1);
            u.extent[0] = in.width, u.extent[1] = in.height, u.extent[2] = w, u.extent[3] = h;
            u.settings[0] = in.strength, u.settings[1] = in.worldPlaneTolerance, u.settings[2] = in.worldDistanceTolerance, u.settings[3] = in.normalThreshold;
            u.flags[1] = 1, u.flags[2] = in.darkenOnly, u.flags[3] = below(2);
            u.depthSettings[0] = 1, u.depthSettings[1] = in.referenceSurface.valid(), u.depthSettings[2] = in.receiverRegion.enabled, u.depthSettings[3] = in.receiverRegion.boundedY;
            std::copy_n(in.receiverRegion.bounds.begin(), 4, u.receiverBounds), std::copy_n(in.receiverRegion.yBounds.begin(), 2, u.receiverYBounds);
            if (one(3)) spoil(u);
            buffers({uint64_t(n) * (u.flags[3] ? 80 : 32)});
            ok = dispatchHybridAoComposite(d, kernel, t[0], t[2], t[3], b[0], in, u);
            for (auto x : t) d.textures.erase(x.id);
        }
        good[kind] += ok;
        d.note("step", {double(kind), double(ok)});
        d.buffers.clear();
    }
    std::printf("steps that went: %u %u %u %u %u %u %u\n", good[0], good[1], good[2], good[3], good[4], good[5], good[6]);
    return end(d, "steps");
}

static std::shared_ptr<SdfGpuBvhPacket> packet(uint32_t nodes, uint32_t triangles) {
    auto p = std::make_shared<SdfGpuBvhPacket>();
    p->nodes.resize(nodes), p->triangles.resize(triangles), p->originKnown = true, p->coordinateError = 0.001;
    for (auto* rows : {reinterpret_cast<uint32_t*>(p->nodes.data()), reinterpret_cast<uint32_t*>(p->triangles.data())})
        for (uint32_t i = 0; i < std::min(nodes, triangles) * 12; ++i) rows[i] = r();
    return p;
}

static std::shared_ptr<SdfGpuBvhPacket> some() {
    const uint32_t nodes = 1 + below(40);
    return packet(nodes, 1 + below(40));
}

static uint64_t trees(int fails) {
    r.seed(31 + uint32_t(fails));
    Card d;
    uint32_t good = 0, lent = 0;
    for (int game = 0; game < 300; ++game) {
        d.dice = uint32_t(game * 7919 + fails), d.fails = 0, d.healthy = true;
        backend(d, game);
        HybridAoGeometryRing ring;
        SdfBvhUpload upload;
        std::array<HybridAoGeometrySnapshot, 3> scenes;
        for (size_t i = 0; i < 3; ++i) scenes[i].packet = some(), scenes[i].sourceId = i + 1, scenes[i].certificate.geometryRevision = 1;
        auto shared = packet(20, 30);
        for (int k = 0; k < 50; ++k) {
            d.next(), d.fails = fails;
            const uint64_t token = uint64_t(k + 1);
            auto& v = scenes[below(one(3) ? 3 : 1)];
            if (one(3)) {
                auto p = one(8) ? some() : std::make_shared<SdfGpuBvhPacket>(*v.packet);
                for (uint32_t i = below(4); i; --i) p->nodes[below(uint32_t(p->nodes.size()))].lo[0] += 1, p->triangles[below(uint32_t(p->triangles.size()))].a[1] += 1;
                if (one(9)) p->origin.x += 1;
                if (one(50)) p->origin.y = 0.1;
                if (one(50)) p->coordinateError = 1;
                v.packet = p;
                if (!one(30)) ++v.certificate.geometryRevision;
            }
            auto& c = v.certificate;
            c.sceneToken = one(60) ? 0 : token, c.boundsPadding = 0.01f, c.distanceError = 0.02f, c.snapshotCertified = c.opaqueTwoSided = c.completeCoverage = c.numericsCertified = true;
            if (one(200)) d.healthy = false;
            const auto s = ring.publish(d, v, token, one(6) ? below(9000) : 100000);
            good += s.has_value();
            d.note("ring", {double(s.has_value()), double(int(ring.status())), double(ring.bytes()), double(ring.canShutdown(d.completed)), double(ring.canShutdown(UINT64_MAX))});
            if (s) d.note("tree", {double(s->nodes.handle.id), double(s->nodes.bytes), double(s->triangles.handle.id), double(s->revision), double(s->nodeCount), double(s->triangleCount), s->origin[0],
                                   s->origin[1], double(s->submissionFence), double(s->historySource), double(s->sceneToken), double(s->maxVisits), s->boundsPadding, s->distanceError});
            if (one(15)) ring.trimCompleted(below(5000), d.completed), d.note("left", {double(ring.bytes())});
            // One pair of buffers that somebody else fills.
            if (one(2)) {
                auto p = std::make_shared<SdfGpuBvhPacket>(*shared);
                for (uint32_t i = below(6); i; --i) p->nodes[below(uint32_t(p->nodes.size()))].hi[2] += 1;
                if (one(30)) p->nodes.pop_back();
                if (upload.upload(d, *p, one(30) ? 100 : 100000, d.completed)) shared = p, d.note("uploaded");
                if (!one(9)) upload.markSubmitted(d.fence);
            }
            if (one(30)) upload.markSubmitted(d.fence);
            if (one(30)) d.note("use", {double(upload.markUse())});
            HybridAoSoftwareCertificate mine = scenes[0].certificate;
            mine.uploadVersion = upload.contentVersion() + one(20), mine.geometryRevision = 3, mine.sceneToken = token, mine.boundsPadding = 0.01f, mine.distanceError = 0.02f;
            mine.snapshotCertified = mine.opaqueTwoSided = mine.completeCoverage = mine.numericsCertified = true;
            const auto borrowed = borrowHybridAoSoftwareScene(d, upload, mine, token);
            lent += borrowed.has_value();
            d.note("shared", {double(upload.contentVersion()), double(upload.nodes().id), double(upload.triangles().id), double(borrowed ? borrowed->nodes.handle.id : 0),
                              double(borrowed ? borrowed->revision : 0), double(borrowed ? borrowed->submissionFence : 0)});
            if (one(20)) d.note("end", {double(upload.shutdown(d.completed)), double(upload.contentVersion())});
            d.healthy = true;
            if (one(60) || (one(4) && !ring.canShutdown(UINT64_MAX))) ring.shutdownAfterGpuIdle(), d.note("idle", {double(int(ring.status())), double(ring.bytes())});
            if (one(60)) upload.shutdownAfterGpuIdle();
        }
        ring.shutdownAfterGpuIdle(), upload.shutdownAfterGpuIdle();
        d.note("gone", {double(d.buffers.size())});
    }
    std::printf("%u scenes, %u borrowed\n", good, lent);
    return end(d, "trees");
}

static void times() {
    r.seed(3);
    Card d;
    d.about.backend = gfx::Backend::Metal;
    HybridAoSoftwareOwner owner;
    HybridAoTemporalOwner past;
    const auto depth = d.picture(1920, 1080, gfx::PixelFormat::Depth), surface = d.picture(1920, 1080, gfx::PixelFormat::RGBA16F);
    HybridAoViewRequest q;
    q.width = 960, q.height = 540, q.samples = 4, q.certifiedMaterialRecords = q.completeCoverage = true, q.memoryBudget = q.workBudget = 1ull << 50;
    HybridAoReceiverParams p{};
    p.dimensions[0] = 960, p.dimensions[1] = 540, p.dimensions[2] = 1920, p.dimensions[3] = 1080, p.settings[0] = 1, p.settings[1] = 0.01f, p.settings[2] = 0.001f, p.settings[3] = 1;
    const float view[16]{};
    HybridAoTemporalSettings t;
    t.enabled = t.staticGeometryCertified = true, t.world = t.camera = t.epoch = t.sceneRevision = 1, t.memoryBudget = t.workBudget = 1ull << 50;
    d.fence = 1, d.completed = 0;
    auto s = scene(d, 1);
    double best = 1e9;
    for (int i = 0; i < 300; ++i) {
        ++d.fence, d.completed = d.fence - 1, ++t.sequence;
        s.submissionFence = d.fence;
        const auto a = std::chrono::steady_clock::now();
        owner.run(d, s, 1, depth, surface, p, q, 1, [&](gfx::Device&, HybridLightingBuffer ao, HybridLightingBuffer places, uint32_t, uint32_t) {
            return past.run(d, ao, places, q, t, p, view, 1, [](HybridLightingBuffer) { return true; }).consumed;
        }, nullptr, nullptr);
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - a).count());
    }
    std::printf("  a picture %.2f us\n", best);
    HybridAoGeometryRing ring;
    HybridAoGeometrySnapshot v;
    v.sourceId = 1, v.packet = packet(50000, 100000);
    auto& c = v.certificate;
    c.sceneToken = 1, c.boundsPadding = c.distanceError = 0.02f, c.snapshotCertified = c.opaqueTwoSided = c.completeCoverage = c.numericsCertified = true;
    best = 1e9;
    for (int i = 0; i < 40; ++i) {
        ++d.fence, d.completed = d.fence - 1, ++c.geometryRevision;
        auto next = std::make_shared<SdfGpuBvhPacket>(*v.packet);
        next->nodes[below(50000)].lo[0] += 1;
        v.packet = next;
        const auto a = std::chrono::steady_clock::now();
        ring.publish(d, v, 1, 1u << 30);
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - a).count());
    }
    std::printf("  a tree of 50000 boxes %.0f us\n", best);
}

int main(int argc, char** argv) {
    const std::string which = argc > 1 ? argv[1] : "";
    bool ok = true;
    const auto same = [&](uint64_t got, uint64_t want) { ok &= got == want; };
    if (which.empty() || which == "pictures") same(pictures(0), 0x08adedd5e5d48c03ull), same(pictures(8), 0xda3beb6ef14f1c57ull);
    if (which.empty() || which == "steps") same(steps(), 0x30d7ce2c7776d092ull);
    if (which.empty() || which == "trees") same(trees(0), 0xd0c6a4b99608594aull), same(trees(40), 0x8031eba80ed97e71ull);
    if (std::getenv("NEMI_TIME")) times();
    return ok ? 0 : 1;
}
