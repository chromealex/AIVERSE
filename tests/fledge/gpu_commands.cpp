// Draws whose arguments the card writes and what hides them (draw_commands.fdg, draw_hiding.fdg), memory of the card and things that wait for it
// (gpu_owned.fdg). The numbers were recorded from the C++ that did it before.
#include "engine/render/GpuResourceRetirement.h"
#include "engine/render/GpuSceneCulling.h"
#include "engine/render/GpuSceneDrawCommands.h"
#include "engine/render/GpuTwoPassOcclusion.h"
#include "tests/fledge/recorder.h"
#include <bit>

using namespace nemi;
using namespace nemi::render;

namespace {

mat4 camera() {
    mat4 m;
    for (float& x : m.m) x = around(3);
    return m;
}

void add(const GpuOwnedMemoryStats& s) {
    add(s.textureKnownBytes), add(s.bufferKnownBytes), add(s.textures), add(s.buffers), add(s.unknownTextures), add(s.unknownBuffers);
    add(s.multiVersionBuffers), add(s.knownBytes());
}

gfx::Backend backend() {
    const uint32_t k = random(10);
    return k < 4 ? gfx::Backend::Vulkan : k < 8 ? gfx::Backend::Metal : k < 9 ? gfx::Backend::WebGPU : gfx::Backend::GLES3;
}

void change(GpuPrimitiveDrawRecord& r, uint32_t levels) {
    for (float& x : r.world) x = around(9);
    for (int i = 0; i < 4; ++i) r.boundsMin[i] = around(4), r.boundsMax[i] = around(4);
    r.command.indexCount = 3 * random(900), r.command.firstIndex = random(5000), r.command.instanceCount = 1;
    r.enabled = random(2);
    r.lodCount = random(3);
    r.lodFirst = random(200) ? (levels > 3 ? random(levels - 2) : 0) : 99;
    if (r.lodFirst + r.lodCount > levels && random(60)) r.lodCount = 0;
    r.lodMaxPixels = part() * 40;
}

uint32_t scenes() {
    digest = 2166136261u;
    for (int round = 0; round < 700; ++round) {
        Recorder dev;
        dev.about.backend = backend();
        dev.compute = random(20) != 0, dev.draws = random(20) != 0, dev.images = random(20) != 0, dev.healthy = random(40) != 0;
        if (random(3) == 0) dev.refuses = 12 + random(90);
        for (const bool asked : {false, true}) add(GpuDrawPolicy{true, true, true, asked}.available(dev)), add(GpuDrawPolicy{false, true, true, asked}.available(dev));
        GpuSceneDrawCommands commands;
        GpuTwoPassOcclusion hidden;
        GpuSceneCulling seen;
        std::vector<GpuPrimitiveDrawRecord> records;
        std::vector<GpuLodLevel> levels;
        int width = 640, height = 360;
        dev.fence = 1 + random(9);
        for (int frame = 0; frame < 14; ++frame) {
            const uint32_t passes = 1 + random(3);
            for (uint32_t pass = 0; pass < passes; ++pass) {
                if (random(5) == 0) {
                    levels.resize(random(12));
                    for (auto& l : levels) l = {random(5000), 3 * random(300), part() * 50};
                    for (auto& r : records) r.lodFirst = 0, r.lodCount = 0;
                }
                const uint32_t coarser = uint32_t(levels.size());
                if (random(4) == 0) {
                    const size_t old = records.size();
                    records.resize(random(30) ? random(150) : 0);
                    for (size_t i = old; i < records.size(); ++i) change(records[i], coarser);
                }
                if (random(2) && !records.empty())
                    for (uint32_t n = 1 + random(6); n; --n) change(records[random(uint32_t(records.size()))], coarser);
                size_t place = 77;
                const uint32_t w = random(2000), h = random(1000);
                const uint64_t serial = random(40) ? dev.fence : 0;
                const mat4 view = camera();
                const bool ok = commands.prepare(dev, records, view, serial, &place, w, h, levels);
                add(ok), add(place);
                for (size_t p = 0; p < 4; ++p) {
                    for (const uint64_t f : {dev.fence, dev.fence - 1, uint64_t(0)}) {
                        add(commands.output(f, p).id), add(commands.input(f, p, records.size()).id), add(commands.compacted(f, p).id);
                        add(commands.visibleCount(f, p).id), add(commands.compactedReady(f, p)), add(commands.lodRuns(f, p) != nullptr);
                        const auto s = commands.uploadStats(f, p);
                        add(s.records), add(s.ranges), add(s.bytes);
                    }
                }
                if (random(6) == 0) width = 20 + int(random(1800)), height = 1 + int(random(1100));
                std::vector<float> rows(random(3) ? size_t(GpuTwoPassOcclusion::packable(records.size())) * 36 : random(80));
                for (float& x : rows) x = around(5);
                add(hidden.begin(dev, commands, random(20) ? place : 0, records.size(), view, uint32_t(width), uint32_t(height), rows));
                add(hidden.early().id);
                for (uint32_t s = 0; s < 160; s += 16) add(hidden.packed(s));
                dev.depth.width = random(20) ? width : 5, dev.depth.height = height;
                dev.depth.format = random(20) ? gfx::PixelFormat::Depth : gfx::PixelFormat::R32F;
                dev.depth.depthReplay = random(20) != 0, dev.depth.sampleCount = random(20) ? 1 : 4;
                if (random(9)) add(hidden.finish(dev, {random(20) ? 7u : 0u}).id);
                const auto d = hidden.debug();
                add(d.early.id), add(d.late.id), add(d.count), add(d.frame);
            }
            const uint32_t things = random(500);
            const mat4 view = camera();
            add(seen.dispatch(dev, {random(30) ? 5u : 0u}, things, dev.fence, view));
            add(seen.visibility(dev.fence).id), add(seen.visibility(dev.fence + 1).id);
            add(commands.ownedGpuMemoryStats(dev)), add(hidden.memory(dev)), add(seen.ownedGpuMemoryStats(dev));
            dev.next_frame();
            if (random(12) == 0) ++dev.fence;
            if (random(40) == 0) hidden.releaseAfterIdle(dev), commands.release(dev), seen.release(dev), add(dev.buffers.size());
        }
        hidden.releaseAfterIdle(dev), commands.release(dev), seen.release(dev);
        add(dev.buffers.size()), add(dev.pictures.size()), add(dev.gone);
    }
    for (const char* v : {"", "auto", "1", "on", "off", "0", "yes", "ON"}) add(GpuDrawPolicy::enabled(v)), add(GpuDrawPolicy::requested(v));
    add(GpuDrawPolicy::enabled(nullptr)), add(GpuDrawPolicy::requested(nullptr));
    for (size_t n = 0; n < 70000; n += 1 + n / 50) add(GpuTwoPassOcclusion::packable(n));
    return digest;
}

uint32_t memory() {
    digest = 2166136261u;
    const uint64_t large[] = {0, 1, UINT64_MAX, UINT64_MAX - 5, 1ull << 63, 77};
    for (const uint64_t a : large) for (const uint64_t b : large) add(GpuOwnedMemoryCounter::saturatingAdd(a, b) == (a > UINT64_MAX - b ? UINT64_MAX : a + b));
    for (int round = 0; round < 900; ++round) {
        Recorder dev[2];
        GpuResourceRetirement waiting;
        int ended = 0;
        for (int step = 0; step < 60; ++step) {
            gfx::Device& d = dev[random(2)];
            Recorder& r = static_cast<Recorder&>(d);
            if (random(30) == 0) r.healthy = false;
            r.fence = random(12) ? std::max<uint64_t>(r.fence, uint64_t(step)) : 0;
            switch (random(9)) {
            case 0: { gfx::PipelineHandle h{random(9)}; waiting.retire(d, h); add(h.id); break; }
            case 1: { gfx::ShaderHandle h{random(9)}; waiting.retire(d, h); break; }
            case 2: { gfx::ComputeHandle h{random(9)}; waiting.retire(d, h); break; }
            case 3: {
                gfx::BufferDesc b;
                b.size = random(5) * 100, b.label = "b";
                auto h = random(4) ? d.createBuffer(b) : gfx::BufferHandle{4};
                const uint64_t bytes = random(3) ? 0 : random(1000);
                waiting.retire(d, h, bytes);
                break;
            }
            case 4: {
                gfx::TextureDesc t;
                t.width = int(random(9)), t.height = 4, t.format = gfx::PixelFormat(random(20)), t.label = "t";
                auto h = d.createTexture(t);
                const uint64_t bytes = random(3) ? 0 : random(1000);
                waiting.retire(d, h, bytes);
                break;
            }
            case 5: {
                const uint64_t bytes = random(2) * 50;
                waiting.retireOwned(d, [&ended, &waiting, &d] {
                    ++ended, add("end"), add(uint64_t(ended));
                    if (ended % 3 == 0) { gfx::ComputeHandle h{33}; waiting.retire(d, h); }
                }, bytes);
                break;
            }
            case 6: r.done = random(uint32_t(step) + 1); add(waiting.collect(d)); break;
            case 7: if (random(4) == 0) add(waiting.drainAfterGpuIdle(d)); break;
            case 8: if (random(9) == 0) add(waiting.abandonDevice(d)); break;
            }
            const auto s = waiting.stats(d);
            for (const uint64_t n : {uint64_t(s.pipelines), uint64_t(s.computes), uint64_t(s.buffers), uint64_t(s.textures), uint64_t(s.shaders), uint64_t(s.bundles),
                                     uint64_t(s.fenced), uint64_t(s.unfenced), s.knownPendingBytes, uint64_t(s.bundlesWithoutByteEstimate),
                                     uint64_t(s.texturesWithoutByteEstimate), uint64_t(s.buffersWithoutByteEstimate), s.completedFence,
                                     uint64_t(s.abandonedHandles), uint64_t(s.abandonedBundles)}) add(n);
        }
        add(dev[0].gone), add(dev[1].gone);
        GpuOwnedMemoryCounter counter(dev[0]);
        for (uint32_t i = 0; i < 40; ++i) counter.texture({random(140)}), counter.buffer({random(140)});
        add(counter.stats());
    }
    return digest;
}

int failed = 0;
void check(const char* name, uint32_t got, uint32_t want) {
    std::printf("%s 0x%08x%s\n", name, got, got == want ? "" : " is NOT what the C++ gave");
    failed += got != want;
}

} // namespace

int main() {
    check("scenes", scenes(), 0xa6d7a847);
    check("memory", memory(), 0x86721397);
    return failed != 0;
}
