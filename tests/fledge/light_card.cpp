// Light from walls on the graphics card (gi_card.fdg): every call to a device that sometimes refuses, as with the code in C++ before it.
#include "engine/render/GiGpuSmallScene.h"
#include "tests/fledge/trace_device.h"
#include <cstdio>
#include <random>

using namespace nemi;
using namespace nemi::render;

struct Card : TraceDevice {
    bool canUpdateSharedBuffers() const override { return true; }
};

int main() {
    std::mt19937 random(7);
    const auto number = [&](float a, float b) { return a + (b - a) * float(random() >> 8) / 16777216.0f; };
    const auto place = [&](float r) {
        const float x = number(-r, r), y = number(-r, r), z = number(-r, r);
        return float3{x, y, z};
    };
    uint64_t sum = 0, calls = 0, good = 0;
    const auto add = [&](uint64_t v) { sum = (sum ^ v) * 1099511628211ull, sum ^= sum >> 29; };
    for (int run = 0; run < 400; ++run) {
        Card device;
        device.about.backend = run % 2 ? gfx::Backend::Vulkan : gfx::Backend::Metal;
        device.fails = run % 4 == 3 ? 40 : 0;
        GiGpuSmallScene scene;
        const size_t probes = 8 + random() % 60;
        add(scene.initialize(device, probes));
        std::vector<StaticShadowGeometry::Triangle> triangles;
        std::vector<float3> albedos;
        for (int step = 0; step < 30; ++step) {
            device.fence++, device.completed = device.fence - random() % 3 - 1;
            const int what = int(random() % 6);
            bool ok = false;
            if (what < 2) {
                const size_t count = random() % 4 ? triangles.size() : random() % 300;
                triangles.resize(count), albedos.resize(count, {.5f, .5f, .5f});
                for (size_t i = 0; i < count; ++i)
                    if (random() % 20 == 0 || (triangles[i].a.x == 0 && triangles[i].b.x == 0)) {
                        const float3 a = place(20), b = place(1), c = place(1);
                        triangles[i] = {a, a + b, a + c, uint32_t(i)};
                    }
                GiGpuBvh tree;
                if (count) {
                    GiChunkedGeometryBuilder builder;
                    builder.replace(1, triangles, albedos);
                    tree = GiGpuBvh::build(builder.publish());
                }
                if (random() % 12 == 0 && !tree.nodes.empty()) tree.nodes[0].meta[0] = 9999999;
                ok = scene.setPackedGeometry(tree, random() % 10 ? uint64_t(step + 1) : 1);
                add(scene.lastGeometryUpload().full), add(scene.lastGeometryUpload().bytes), add(scene.lastGeometryUpload().regions);
            } else if (what == 2) {
                std::vector<GiMovingLight> lights(random() % 18);
                for (auto& l : lights) {
                    l.key = random() % 60, l.position = place(9), l.color = {number(0, 2), .5f, 1}, l.radius = number(.1f, 30), l.intensity = number(0, 9);
                    if (random() % 40 == 0) l.radius = -1;
                    if (random() % 40 == 0) l.color.y = NAN;
                    if (random() % 3 == 0) l.direction = {0, random() % 9 ? -1.f : -2.f, 0}, l.cosInner = .9f, l.cosOuter = random() % 9 ? .7f : .95f;
                }
                ok = scene.setLights(lights);
            } else if (what == 3) {
                GiEnvironmentLight e;
                e.sunIntensity = number(-.1f, 3), e.skyIntensity = number(0, 1), e.skyColor = {number(0, 1), .4f, .6f};
                ok = scene.setEnvironment(e);
            } else {
                std::vector<GiProbeTicket> jobs(random() % 34);
                for (size_t i = 0; i < jobs.size(); ++i) {
                    jobs[i].index = uint32_t(random() % 30 ? i : random() % 70), jobs[i].position = place(9);
                    if (random() % 200 == 0) jobs[i].position.z = INFINITY;
                }
                std::vector<uint32_t> places(jobs.size());
                for (size_t i = 0; i < jobs.size(); ++i) places[i] = jobs[i].index;
                const auto r = random() % 4 ? scene.dispatch(jobs, uint32_t(6 + random() % 60), random() % 20 ? 40.f : 0.f) : scene.clear(places);
                ok = r.submitted;
                for (const uint64_t v : {uint64_t(r.probes), uint64_t(r.samples), uint64_t(r.triangles), uint64_t(r.nodes), uint64_t(r.lights), r.primaryRayBudget, r.maximumTriangleTests}) add(v);
            }
            add(ok), good += ok;
            add(scene.triangleCount()), add(scene.nodeCount()), add(scene.lightCount()), add(scene.geometryRevision());
            if (random() % 4 == 0) scene.collectRetirements();
        }
        add(scene.shutdownAfterGpuIdle()), add(device.hash), calls += device.calls, add(device.calls);
    }
    std::printf("light card %016llx calls %llu good %llu\n", (unsigned long long)sum, (unsigned long long)calls, (unsigned long long)good);
    return sum == 0xf7fbbbec6da8f0f3ull && calls == 37747 && good == 7903 ? 0 : 1;
}
