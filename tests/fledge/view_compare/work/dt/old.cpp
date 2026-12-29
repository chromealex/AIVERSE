#include "engine/data/Json.h"
// Drawing of particles (engine/fledge/fx_draw.fdg): what a device gets of pictures, trails, ribbons and meshes. The hash is the one of the C++
// that was here before, with a stable order of particles that are equally far away.
#include "engine/fx/ParticleSystem.h"
#include "engine/gfx/Gfx.h"
#include <cmath>
#include <cstdio>
#include <cstring>

using namespace nemi;
using render::float3;

namespace {
int faults = 0;
void check(bool ok, const char* what) {
    if (!ok) { ++faults; std::printf("FAULT: %s\n", what); }
}

// Keeps the corners that are drawn, in their order, with the pipeline and picture of each run.
class Recorder final : public gfx::Device {
public:
    uint32_t digest = 2166136261u;
    int corners = 0, runs = 0;
    bool lost = false;

    const gfx::DeviceInfo& info() const override { return info_; }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc&) override { return {next_++}; }
    void updateBuffer(gfx::BufferHandle, const void* p, size_t n, size_t = 0) override {
        data_.resize(n / sizeof(float));
        std::memcpy(data_.data(), p, data_.size() * sizeof(float));
    }
    void destroyBuffer(gfx::BufferHandle) override {}
    gfx::TextureHandle createTexture(const gfx::TextureDesc&) override { return {next_++}; }
    void updateTexture(gfx::TextureHandle, int, int, int, int, const void*, int) override {}
    void destroyTexture(gfx::TextureHandle) override {}
    gfx::ShaderHandle createShader(const gfx::ShaderDesc&) override { return {next_++}; }
    void destroyShader(gfx::ShaderHandle) override {}
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc&) override { return {next_++}; }
    void destroyPipeline(gfx::PipelineHandle) override {}
    const std::string& lastError() const override { return error_; }
    void beginFrame(int, int) override {}
    void endFrame() override {}
    void beginPass(const gfx::PassDesc&) override {}
    void endPass() override {}
    void setViewport(const gfx::Rect&) override {}
    void setScissor(const gfx::Rect&) override {}
    void setPipeline(gfx::PipelineHandle) override {}
    void setVertexBuffer(gfx::BufferHandle, size_t = 0) override {}
    void setIndexBuffer(gfx::BufferHandle, size_t = 0) override {}
    void setTexture(int slot, gfx::TextureHandle t) override { if (slot == 0) texture_ = t.id; }
    void setUniforms(int, const void*, size_t) override {}
    void draw(uint32_t n, uint32_t first = 0) override { take(first, n); }
    void drawIndexed(uint32_t n, uint32_t = 0, int32_t base = 0, uint32_t = 1) override { take(uint32_t(base), n / 6 * 4); }   // quads

    void add(uint32_t x) { digest = (digest ^ x) * 16777619u; }
    void number(float x, float times) {
        lost |= !std::isfinite(x);
        add(uint32_t(int32_t(std::lround(x * times))));
    }

private:
    void take(uint32_t first, uint32_t n) {
        ++runs;
        corners += int(n);
        add(texture_ == 77 ? 1 : 0);
        add(n);
        for (size_t v = first; v < size_t(first) + n; ++v) {
            const float* c = data_.data() + v * 10;
            for (int k = 0; k < 3; ++k) number(c[k], 64);
            for (int k = 3; k < 5; ++k) number(c[k], 1024);
            uint32_t colour;
            std::memcpy(&colour, c + 5, 4);
            for (int k = 0; k < 4; ++k) add((colour >> (8 * k) & 255) + 2 >> 2);   // the last bits differ between libraries
        }
    }
    gfx::DeviceInfo info_{gfx::Backend::GL33, false, false, "recorder"};
    std::string error_;
    std::vector<float> data_;
    uint32_t next_ = 1, texture_ = 0;
};

const char* kEffect = R"({"emitters": [
 {"shape": "sphere", "radius": 1, "rate": 60, "loop": true, "life": [0.5, 1.2], "speed": [1, 3], "size": [0.1, 0.4], "rotation": [-180, 180], "texture": "sheet", "frames": [4, 2],
  "color": [[0, "#ff8033ff"], [1, "#3366ff33"]], "sort": "distance", "trail": {"time": 0.3, "width": [[1, 0], [0, 1]], "texture": "sheet"}},
 {"shape": "cone", "spread": 40, "rate": 40, "loop": true, "life": 1, "speed": 3, "size": 0.2, "align": "velocity", "stretch": 0.4, "blend": "additive", "flipRotation": 0.5,
  "trail": {"time": 0.4, "textureMode": "tile", "blend": "additive"}, "light": {"color": "#ff9950ff", "radius": 2, "max": 4}},
 {"shape": "line", "length": 2, "rate": 30, "loop": true, "life": 1.5, "speed": 1, "size": 0.3, "hidden": false, "trail": {"mode": "ribbon", "ribbons": 2, "sizeAffectsWidth": false}},
 {"shape": "box", "box": [2, 1, 2], "burst": 8, "life": 3, "speed": 0.5, "size": 0.5, "meshes": ["builtin:cube"], "rotation": [0, 90], "spin": 40, "blend": "opaque"},
 {"shape": "disc", "radius": 2, "rate": 10, "loop": true, "life": 1, "speed": 0, "size": 1, "align": "ground", "sizeOverLife": [[0.2, 0], [1, 0.5], [0.4, 1]], "pivot": [0.2, 0.1, 0]}
]})";
} // namespace

int main() {
    Recorder device;
    fx::ParticleSystem particles;
    particles.init(&device);
    particles.setTextureLoader([](const std::string&, fx::FxTexture& t) { t.tex.id = 77; return true; });
    particles.setQuality(fx::FxQuality::High);
    particles.resetDeterministicSeed(7);
    std::vector<std::string> errors;
    fx::EffectDef effect;
    check(fx::parseEffect(Json::parse(kEffect), "fx/a.json", effect, errors), "the effect is good");
    for (const auto& e : errors) std::printf("%s\n", e.c_str());
    const auto play = particles.play(particles.define("a", effect), {0, 1, 0}, {0, 1, 0}, 1);

    fx::SpectraFxView view;
    view.eye = {0, 2, 9};
    view.forward = {0, 0, -1};
    view.right = {1, 0, 0};
    view.up = {0, 1, 0};
    view.projectionYScale = 1.7f;
    view.width = 1280;
    view.height = 720;
    render::mat4 to, picture{};
    to.at(0, 3) = 0, to.at(1, 3) = -2, to.at(2, 3) = -9;
    picture.at(0, 0) = 1, picture.at(1, 1) = 1.7f, picture.at(2, 2) = -1, picture.at(2, 3) = -0.1f, picture.at(3, 2) = -1, picture.at(3, 3) = 0;
    view.viewProj = picture * to;

    std::vector<fx::FxPointLight> lights;
    size_t mostLights = 0;
    int trailParts = 0, meshCorners = 0;
    for (int i = 0; i < 120; ++i) {
        particles.move(play, {std::sin(float(i) * 0.05f), 1, 0});
        particles.update(1 / 60.0f);
        particles.setView(view);
        particles.render({});
        lights.clear();
        particles.collectLights(lights, 3);
        for (const auto& l : lights)
            for (const float x : {l.pos.x, l.pos.y, l.pos.z, l.color.x, l.radius}) device.number(x, 64);
        mostLights = std::max(mostLights, lights.size());
        trailParts = std::max(trailParts, particles.stats().trailQuads);
        meshCorners = std::max(meshCorners, particles.stats().meshVerts);
        check(particles.stats().drawn > 0 || i < 3, "something is drawn");
    }
    check(!device.lost, "every number is finite");
    check(mostLights == 3, "three lights at most");
    check(trailParts > 100, "trails and ribbons");
    check(meshCorners == 8 * 36, "eight cubes");
#if defined(__GLIBC__) && defined(__x86_64__) // as in particles.cpp
    if (device.digest != 0x4bfaf1d4u) std::printf("%08x, %d corners in %d runs\n", device.digest, device.corners, device.runs);
    check(device.digest == 0x4bfaf1d4u, "the corners are where they were");
#endif
    // When the play is over nothing is left.
    particles.kill(play);
    particles.update(1 / 60.0f);
    const int before = device.corners;
    particles.render({});
    check(device.corners == before, "nothing is left to draw");
    return faults ? 1 : 0;
}
