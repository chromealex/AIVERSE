// Rays: reflections (ray_mirror.fdg), taking out their noise (ray_smooth.fdg) and models that bend (ray_pose.fdg).
// A device writes down every call and sometimes refuses; the numbers were recorded from the C++ that did it before.
#include "engine/render/LumaWeaveGpuPacket.h"
#include "engine/render/Model.h"
#include "engine/render/RtDeform.h"
#include "engine/render/RtDeformVisibilityValidation.h"
#include "engine/render/RtDenoise.h"
#include "engine/render/RtReflections.h"
#include "engine/platform/Platform.h"
#include "tests/fledge/recorder.h"
#include <cstring>
#include <cmath>

using namespace nemi;
using namespace nemi::render;

namespace {

gfx::Backend backend() {
    const uint32_t k = random(8);
    return k < 4 ? gfx::Backend::Vulkan : k < 7 ? gfx::Backend::Metal : gfx::Backend::GLES3;
}

template<class H> H some(uint32_t missing = 40) { return random(missing) ? H{1 + random(90)} : H{}; }

uint32_t mirrors() {
    digest = 2166136261u;
    for (int round = 0; round < 700; ++round) {
        Recorder dev;
        dev.about.backend = backend();
        dev.about.rayTracing = random(20) != 0;
        dev.compute = random(20) != 0;
        dev.tables.supported = random(20) != 0;
        if (random(3) == 0) dev.refuses = 12 + random(60);
        RtReflectionPass pass;
        const uint32_t pictures = random(12) ? 64u << random(3) : random(2) * 5000;
        add(pass.init(dev, pictures)), add(pass.ready()), add(pass.lastError().c_str());
        if (random(3) == 0) add(pass.init(dev, pictures));
        for (int frame = 0; frame < 6; ++frame) {
            RtFrameResources from;
            from.available = random(30) != 0;
            from.reason = "none";
            from.tlas = some<gfx::AccelerationStructureHandle>();
            from.materials = some<gfx::BufferHandle>();
            from.instances = some<gfx::BufferHandle>();
            from.textures = some<gfx::TextureTableHandle>();
            const uint32_t used = random(6);
            for (uint32_t i = 0; i < used; ++i) from.geometry.push_back({1 + random(90)});
            from.environment = some<gfx::TextureHandle>(3);
            from.environmentRotation = around(3);
            from.environmentIntensity = part() * 2;
            from.instanceRecords = random(100000);
            from.materialRecords = random(5000);
            from.lights = random(4) != 0;
            from.dynamicGi = random(2) != 0;
            for (float& x : from.lightBlock) x = around(10);
            from.lightTexture = some<gfx::TextureHandle>(8);
            for (float& x : from.dynamicGiBlock) x = around(10);
            from.dynamicGiAtlas = some<gfx::TextureHandle>(8);
            from.reflectionProbes = random(2) != 0;
            for (float& x : from.probeBlock) x = around(10);
            from.probeAtlas = some<gfx::TextureHandle>(8);
            if (random(3)) {
                auto luma = std::make_shared<LumaGpuInputPacket>();
                luma->lights.resize(random(40));
                luma->cells.resize(random(200));
                luma->candidateIndices.resize(random(300));
                for (auto& v : luma->candidateIndices) v = random(1000);
                const auto fill = [](auto& list) {
                    for (auto& item : list) {
                        float x[sizeof(item) / 4];
                        for (float& f : x) f = around(20);
                        std::memcpy(&item, x, sizeof x);
                    }
                };
                fill(luma->lights), fill(luma->cells);
                auto& g = luma->uniforms;
                g.origin.x = around(50), g.origin.y = around(50), g.origin.z = around(50);
                g.cellSize.x = part(), g.cellSize.y = part(), g.cellSize.z = part(), g.cellSize.w = float(random(2));
                for (auto& n : g.dims) n = 1 + random(30);
                from.luma = luma;
            }
            RtReflectionView v;
            for (float& x : v.invViewProj) x = around(3);
            for (float& x : v.eye) x = around(100);
            v.flipY = random(2) != 0, v.zeroToOne = random(2) != 0;
            v.width = int(random(900)), v.height = int(random(900));
            v.sceneWidth = int(random(1900)), v.sceneHeight = int(random(1900));
            v.maxRoughness = part(), v.rayDistance = around(100), v.mirrorRoughness = part();
            v.hybrid = random(2) != 0, v.shadowRays = random(2) != 0;
            v.samplesPerPixel = int(random(7)) - 1;
            v.ssrAccept = part(), v.ssrFallback = random(2) != 0;
            v.bounces = int(random(7)) - 1;
            v.bounceMaxRoughness = around(2), v.minThroughput = around(1);
            v.frameIndex = random(3) ? random(5000) : 4294960000u + random(7000);
            const bool dark = random(10) == 0;
            for (float& x : v.sunDir) x = dark ? 0.0f : around(1);
            v.sunIntensity = part() * 5;
            for (int i = 0; i < 3; ++i) v.sunColor[i] = part(), v.skyColor[i] = part(), v.groundColor[i] = part(), v.fogColor[i] = part();
            v.ambientScale = part(), v.fogDensity = around(1);
            v.glass = random(2) != 0, v.glassLayers = int(random(8)) - 1, v.glassTint = around(2);
            v.hitAoRays = int(random(5)) - 1, v.hitAoRadius = around(2), v.hitAoStrength = around(6);
            v.lumaLights = random(5) != 0, v.debugInstances = random(9) == 0;
            RtReflectionTargets to;
            to.depth = some<gfx::TextureHandle>(), to.surfaceGbuffer = some<gfx::TextureHandle>(), to.ssrHit = some<gfx::TextureHandle>(3);
            to.reflection = some<gfx::TextureHandle>(), to.aux = some<gfx::TextureHandle>();
            const bool ok = pass.dispatch(from, v, to);
            add(ok), add(pass.dispatches()), add(pass.lumaLightCount());
            if (!ok) add(pass.lastError().c_str());
            dev.next_frame();
        }
        if (random(4) == 0) add(pass.init(dev, 32)), add(pass.ready());
        pass.shutdown();
        add(pass.ready()), add(pass.lumaLightCount()), add(dev.gone), add(dev.buffers.size());
    }
    for (int i = -400; i < 5000; ++i) {
        const float x = rtSrgbDecode(float(i) / 1024.0f);
        add(&x, 4);
    }
    return digest;
}

uint32_t smooths() {
    digest = 2166136261u;
    for (int round = 0; round < 1500; ++round) {
        Recorder dev;
        dev.about.backend = backend();
        dev.compute = random(20) != 0;
        if (random(3) == 0) dev.refuses = 12 + random(80);
        RtDenoisePass pass;
        add(pass.init(dev)), add(pass.ready()), add(pass.lastError().c_str());
        RtDenoiseImages im;
        const auto pictures = [&] {
            im.forEach([](gfx::TextureHandle& t) { add(t.id); });
            add(uint64_t(im.width)), add(uint64_t(im.height)), add(uint64_t(im.fullWidth)), add(uint64_t(im.fullHeight)), add(uint64_t(im.current));
        };
        for (int frame = 0; frame < 6; ++frame) {
            RtDenoiseView v;
            for (float& x : v.invViewProj) x = around(3);
            for (float& x : v.prevViewProj) x = around(3);
            for (float& x : v.prevInvViewProj) x = around(3);
            for (int i = 0; i < 3; ++i) v.eye[i] = around(50), v.prevEye[i] = around(50);
            v.flipY = random(2) != 0, v.zeroToOne = random(2) != 0;
            v.width = 8 + int(random(3)) * 8, v.height = 16;
            v.sceneWidth = random(2) ? 24 : v.width, v.sceneHeight = 16;
            v.historyValid = random(3) != 0, v.temporal = random(4) != 0;
            v.historyFrames = around(80), v.fireflyClamp = around(8);
            v.iterations = int(random(9)) - 1;
            v.maxRoughness = part(), v.mirrorRoughness = part(), v.maxRadius = around(60);
            v.sigmaLuminance = around(8), v.normalPower = around(100), v.planeTolerance = around(2), v.sigmaRoughness = around(1), v.clipGamma = around(3);
            const bool same = RtDenoisePass::matches(im, v.width, v.height, v.sceneWidth, v.sceneHeight);
            add(same);
            if (!same && random(8)) {
                im.forEach([&](gfx::TextureHandle& t) { if (t.valid()) dev.destroyTexture(t); });
                im = {};
            }
            const bool made = pass.ensure(im, v.width, v.height, v.sceneWidth, v.sceneHeight);
            add(made), pictures();
            if (!made) add(pass.lastError().c_str());
            const RtDenoiseInputs in{some<gfx::TextureHandle>(), some<gfx::TextureHandle>(), some<gfx::TextureHandle>(), some<gfx::TextureHandle>()};
            RtDenoiseResult out;
            const bool ok = pass.run(v, in, im, out);
            add(ok), add(out.output.id), add(out.sceneResolution), add(uint64_t(out.passes)), pictures();
            if (!ok) add(pass.lastError().c_str());
        }
        pass.shutdown();
        add(pass.ready());
    }
    return digest;
}

// A job that is right, then spoiled now and then.
RtDeformJob job_of(Recorder& dev, const std::vector<Model>& models, const std::vector<gfx::TextureHandle>& tables, std::vector<float>& numbers, uint32_t& joints) {
    RtDeformJob j;
    j.model = &models[random(uint32_t(models.size()))];
    j.source = random(6) ? j.model->vb : models[0].vb;
    j.bufferVertices = 1 + random(200);
    j.firstVertex = random(j.bufferVertices);
    j.vertexCount = 1 + random(j.bufferVertices - j.firstVertex);
    j.sourceOffset = random(3) ? 0 : 60 * random(50);
    j.sourceStorageBindable = random(3) != 0;
    j.mode = random(3);
    joints = 0;
    if (j.mode) {
        joints = 1 + random(8);
        j.params = uint32_t(numbers.size() / 4);
        const uint32_t count = j.mode == kRtDeformSkin ? joints * 12 : (joints + 3) / 4 * 4;
        for (uint32_t i = 0; i < count; ++i) numbers.push_back(j.mode == kRtDeformSkin ? around(4) : float(random(10)));
    }
    if (j.mode == kRtDeformBaked) {
        j.bakedTex = tables[random(uint32_t(tables.size()))];
        j.bakedRowA = float(random(20)), j.bakedRowB = float(random(20)), j.bakedMix = part();
    }
    if (random(3) == 0) {
        j.mode |= kRtDeformMorph;
        j.morphParams = uint32_t(numbers.size() / 4);
        j.morphTargets = 1 + random(12);
        j.morphActive = 1 + random(j.morphTargets);
        for (uint32_t i = 0; i < 64; ++i) numbers.push_back(i < j.morphActive ? part() + 0.1f : 0.0f);
        for (uint32_t i = 0; i < 64; ++i) numbers.push_back(i < j.morphActive ? float(i) : 0.0f);
        j.morphTex = tables[0];
        j.morphTexWidth = 60, j.morphTexel = random(20);
        j.morphFirstVertex = j.firstVertex, j.morphVertexCount = j.vertexCount;
        if (random(2)) j.morphVertexCount = j.vertexCount = 1;
    }
    if (random(5) == 0) {   // one thing is wrong
        switch (random(18)) {
        case 0: j.source = {}; break;
        case 1: j.vertexCount = 0; break;
        case 2: j.firstVertex = j.bufferVertices; break;
        case 3: j.sourceOffset = 6; break;
        case 4: j.sourceOffset = 4ull * 0xFFFFFFF0u; break;
        case 5: j.mode |= 8; break;
        case 6: j.mode |= 3; break;
        case 7: joints = 257 * random(2); break;
        case 8: j.params = 1000000; break;
        case 9: j.bakedMix = 1.5f; break;
        case 10: j.bakedRowA = 2.5f; break;
        case 11: j.morphActive = 65; break;
        case 12: j.morphTexWidth = 61; break;
        case 13: if (!numbers.empty()) numbers[random(uint32_t(numbers.size()))] = INFINITY; break;
        case 14: numbers.push_back(1); break;
        case 15: j.model = nullptr; break;
        case 16: j.vertexCount = 0xFFFFFFF0u; break;
        case 17: j.source = {99999}; break;
        }
    }
    j.poseKey = random(3) ? 5000 + random(12) : 0x8000000000000000ull + random(12);
    (void)dev;
    return j;
}

uint32_t poses() {
    digest = 2166136261u;
    for (int round = 0; round < 1200; ++round) {
        Recorder dev;
        dev.about.backend = backend();
        dev.about.rayTracing = random(5) != 0;
        dev.compute = random(30) != 0;
        dev.reads = random(30) != 0;
        dev.healthy = random(30) != 0;
        dev.small = random(3) != 0;
        const bool checked = random(2) != 0;
        auto budget = dev.acquireGpuAllocationBudget({}, random(4) ? 0 : 60 * 700);
        std::vector<Model> models(3);
        for (Model& m : models) {
            gfx::BufferDesc d;
            d.size = 60 * (200 + random(60)), d.label = "vertices";
            m.vb = dev.createBuffer(d);
            m.ib = dev.createBuffer(d);
        }
        std::vector<gfx::TextureHandle> tables;
        for (int i = 0; i < 3; ++i) {
            gfx::TextureDesc d;
            d.width = i == 2 ? 31 : 60, d.height = 30 + i, d.format = random(20) ? gfx::PixelFormat::RGBA32F : gfx::PixelFormat::RGBA16F;
            tables.push_back(dev.createTexture(d));
        }
        gfx::BufferDesc one;
        one.size = random(20) ? 64 : 2, one.label = "status";
        const gfx::BufferHandle status = dev.createBuffer(one);
        if (random(3) == 0) dev.refuses = 12 + random(80);
        RtDeform deform(checked ? RtDeformPurpose::CheckedVisibility : RtDeformPurpose::HardwareRt);
        add(deform.supported(dev)), add(deform.supported(dev, true)), add(deform.visibilityCompatible(dev));
        gfx::BufferHandle last;
        for (int frame = 0; frame < 12; ++frame) {
            deform.beginFrame();
            const uint32_t jobs = random(5);
            for (uint32_t i = 0; i < jobs; ++i) {
                std::vector<float> numbers;
                uint32_t joints = 0;
                RtDeformJob j = job_of(dev, models, tables, numbers, joints);
                add(validateRtDeformVisibilityJob(dev, j, numbers, joints));
                if (checked) {
                    gfx::BufferHandle out = random(20) ? status : gfx::BufferHandle{random(2) ? j.source.id : 0u};
                    const gfx::BufferHandle other = random(3) ? gfx::BufferHandle{} : random(4) ? models[0].ib : last;
                    const auto pose = deform.dispatchVisibilityPose(dev, j, numbers, joints, out, other);
                    add(pose.id);
                    if (pose.valid()) last = pose;
                    add(deform.visibilityUsesBuffer(last)), add(deform.visibilityUsesBuffer(models[1].vb));
                    continue;
                }
                if (numbers.size() % 4) numbers.push_back(0), numbers.resize(numbers.size() / 4 * 4);
                const uint32_t base = deform.addParams(numbers.data(), uint32_t(numbers.size() / 4));
                j.params += base, j.morphParams += base;
                const uint32_t index = deform.addJob(j);
                if (random(9)) add(deform.poseBuffer(dev, j.poseKey, random(12) ? j.bufferVertices : random(2) * 700).id);
                add(deform.existingPose(j.poseKey, j.bufferVertices).id);
                const bool sure = random(3) == 0;
                add(deform.dispatch(dev, random(30) ? index : 77, sure));
            }
            add(deform.poseBuffer(dev, 5000, 10).id), add(deform.existingPose(5001, 20).id);
            add(deform.lastError().c_str());
            const RtDeformStats& s = deform.stats();
            add(s.jobs), add(s.dispatches), add(s.failed), add(s.buffers), add(s.bufferBytes), add(s.totalDispatches);
            dev.next_frame();
            deform.collect(dev, deform.frame(), 2);
            const auto held = budget->stats();
            add(held.active), add(held.retiring), add(held.peak), add(held.denied), add(dev.gone);
            add(deform.visibilityReleaseReady(dev)), add(deform.stats().buffers), add(deform.stats().bufferBytes);
            if (random(12) == 0) deform.releaseAll(dev), add(dev.gone), add(dev.buffers.size());
        }
        dev.done = dev.fence;
        deform.releaseAll(dev);
        add(dev.gone), add(dev.buffers.size()), add(dev.pictures.size());
    }
    return digest;
}

int failed = 0;
void check(const char* name, uint32_t got, uint32_t want) {
    std::printf("%s 0x%08x%s\n", name, got, got == want ? "" : " is NOT what the C++ gave");
    failed += got != want;
}

} // namespace

int nemiMain(int, char**) { // the platform layer of nemi_runtime has main()
    check("smooths", smooths(), 0xc75cdbcf);
    check("poses", poses(), 0x777d9189);
    // Last, because its kernel has two buffers fewer than the C++ had since it is in Fledge: fewer calls that can be refused.
    check("mirrors", mirrors(), 0xa6ddd13a);
    return failed != 0;
}
