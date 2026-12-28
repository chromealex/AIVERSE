// Offscreen production selection pass. Optional output contains raw color and
// depth in frame order so two builds can be compared without lossy conversion.
#include "engine/render/RenderDeviceLifetime.h"
#include "engine/render/Renderer3D.h"
#include "tests/AlwaysCheck.h"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <thread>
#include <utility>
#include <vector>

using namespace nemi;
using namespace nemi::render;

namespace {
// Keep the linear scene untouched for RGBA16F readback before tone mapping.
struct LinearTarget final : PostProcess {
    bool active() const override { return true; }
    bool linearScene() const override { return true; }
    gfx::PassDesc scenePass(const gfx::PassDesc& out, int, int) override { return out; }
    void resolve(gfx::Device& dev, const gfx::PassDesc& out, const PostFrame&) override {
        auto resume = out;
        resume.clearColorEnabled = resume.clearDepthEnabled = false;
        dev.beginPass(resume);
    }
};

void motionFrameContract() {
    using Key = std::tuple<uint64_t, int, uint32_t, uint32_t>;
    using History = nemi::render::detail::MotionFrame<Key, uint32_t>;
    History current;
    constexpr uint64_t id = (uint64_t(2) << 32) | 7;
    const Key first{id, 1, 0, 0};
    NEMI_TEST_CHECK(current.insert(first, 1));
    NEMI_TEST_CHECK(!current.insert(first, 2) && *current.find(first) == 1);
    current.replace(first, 3);
    for (uint32_t i = 1; i < 4096; ++i)
        NEMI_TEST_CHECK(current.insert({id, 1, 0, i}, uint32_t(i)));
    NEMI_TEST_CHECK(current.insert({id, 1, 1, 0}, 42));
    NEMI_TEST_CHECK(current.insert({id, 2, 0, 0}, 43));
    NEMI_TEST_CHECK(current.insert({7, 1, 0, 0}, 44));
    History previous = std::move(current);
    NEMI_TEST_CHECK(*previous.find(first) == 3 && *previous.find({7, 1, 0, 0}) == 44);
    NEMI_TEST_CHECK(*previous.find({id, 1, 1, 0}) == 42 && *previous.find({id, 2, 0, 0}) == 43);
    for (uint32_t i = 1; i < 4096; ++i)
        NEMI_TEST_CHECK(*previous.find({id, 1, 0, i}) == i);
    previous.clear();
    NEMI_TEST_CHECK(!previous.find(first) && previous.insert(first, 5) && *previous.find(first) == 5);
}

struct Frame {
    std::vector<uint8_t> color, depth;
    bool operator==(const Frame&) const = default;
};

void checkFrames(gfx::Device& dev, Renderer3D& renderer, const Mesh& box,
                 int side, bool hdr, std::ofstream& dump) {
    const auto format = hdr ? gfx::PixelFormat::RGBA16F : gfx::PixelFormat::RGBA8;
    const size_t stride = hdr ? 8 : 4;
    gfx::TextureDesc target;
    target.width = target.height = side;
    target.renderTarget = true;
    target.format = format;
    gfx::PassDesc pass;
    pass.colorTarget = dev.createTexture(target);
    target.format = gfx::PixelFormat::Depth;
    pass.depthTarget = dev.createTexture(target);
    NEMI_TEST_CHECK(pass.colorTarget.valid() && pass.depthTarget.valid());

    Camera camera;
    camera.distance = 3;
    camera.pitch = camera.yaw = 0;
    camera.ortho = true;
    camera.orthoHalfHeightOverride = 1;
    LinearTarget linear;
    const auto draw = [&](bool selected, bool hidden) {
        dev.beginFrame(side, side);
        renderer.setPresentationTime(0);
        renderer.beginScene(camera, side, side);
        const float4 tint{.3f, .4f, .6f, 1};
        if (selected)
            renderer.drawSelectionMesh(box, mat4::identity(), tint, {1, 0, 0, 1});
        else
            renderer.drawMesh(box, mat4::identity(), tint);
        if (hidden)
            renderer.drawMesh(box, mat4::translate({0, 0, 1}), {0, 1, 0, 1});
        renderer.render(pass, hdr ? &linear : nullptr);
        renderer.resolvePrisma();
        dev.endPass();

        Frame frame;
        NEMI_TEST_CHECK(dev.readTextureAsync(pass.colorTarget, {}, [&](gfx::TextureReadbackResult r) {
            NEMI_TEST_CHECK(r.success() && r.format == format && r.width == side && r.height == side);
            frame.color = std::move(r.pixels);
        }));
        NEMI_TEST_CHECK(dev.readDepthTextureAsync(pass.depthTarget, [&](int w, int h, std::vector<uint8_t> d) {
            NEMI_TEST_CHECK(w == side && h == side);
            frame.depth = std::move(d);
        }));
        dev.endFrame();
        for (int i = 0; i < 240 && (frame.color.empty() || frame.depth.empty()); ++i) {
            dev.beginFrame(side, side);
            dev.endFrame();
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        NEMI_TEST_CHECK(dev.gpuHealthy() && frame.color.size() == side * side * stride);
        NEMI_TEST_CHECK(frame.depth.size() == side * side * sizeof(float));
        if (dump.is_open()) {
            for (const auto* data : {&frame.color, &frame.depth})
                dump.write(reinterpret_cast<const char*>(data->data()), data->size());
            NEMI_TEST_CHECK(dump.good());
        }
        return frame;
    };

    const auto plain = draw(false, false);
    const auto outlined = draw(true, false);
    NEMI_TEST_CHECK(plain.depth == outlined.depth);
    // A unit box spans exactly half of each axis. Only the two exterior
    // texels on each side may change, including the four square corners.
    int changed = 0;
    for (int y = 0; y < side; ++y) {
        for (int x = 0; x < side; ++x) {
            const auto inside = [&](int margin) {
                const int lo = side / 4 - margin, hi = side - lo;
                return x >= lo && y >= lo && x < hi && y < hi;
            };
            const auto offset = (y * side + x) * stride;
            const bool differs = std::memcmp(&plain.color[offset], &outlined.color[offset], stride) != 0;
            NEMI_TEST_CHECK(differs == (inside(2) && !inside(0)));
            changed += differs;
        }
    }
    const auto covered = draw(false, true);
    NEMI_TEST_CHECK(covered.depth != plain.depth);
    NEMI_TEST_CHECK(covered == draw(true, true));
    NEMI_TEST_CHECK(plain == draw(false, false));
    NEMI_TEST_CHECK(outlined == draw(true, false));
    std::printf("Metal %s %dx%d: 6 frames, %d edge pixels, depth unchanged, occlusion and repeat OK\n",
                hdr ? "RGBA16F" : "RGBA8", side, side, changed);
    dev.destroyTexture(pass.colorTarget);
    dev.destroyTexture(pass.depthTarget);
}
} // namespace

int nemiMain(int argc, char** argv) {
    motionFrameContract();
    std::ofstream dump;
    if (argc == 3 && std::strcmp(argv[1], "--dump") == 0) {
        dump.open(argv[2], std::ios::binary);
        NEMI_TEST_CHECK(dump.is_open());
    }
    auto device = gfx::createMetalDevice(nullptr);
    NEMI_TEST_CHECK(device && device->info().backend == gfx::Backend::Metal);
    auto& dev = *device;
    RenderDeviceLifetime lifetime(dev);
    Renderer3D renderer;
    renderer.setGpuDeviceLease(lifetime.lease());
    NEMI_TEST_CHECK(renderer.init(dev));
    renderer.setShadowQuality(ShadowQuality::Off);
    renderer.setTraceEnabled(false);
    renderer.setSceneSelectionOutline(true);
    const auto box = MeshBuilder().box({0, 0, 0}, {1, 1, .25f}).upload(dev);
    NEMI_TEST_CHECK(box.vb.valid() && box.ib.valid());
    checkFrames(dev, renderer, box, 96, false, dump);
    checkFrames(dev, renderer, box, 128, true, dump);
    NEMI_TEST_CHECK(dev.waitForResourceIdle());
    renderer.shutdown();
    dev.destroyBuffer(box.vb);
    dev.destroyBuffer(box.ib);
    lifetime.retire();
    return 0;
}
