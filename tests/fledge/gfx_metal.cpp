// The Metal device of engine/gfx/metal/fledge: what C++ asks for comes back right from the GPU. Pictures are read back, so mistakes in
// slots, offsets and formats show.
#include "engine/gfx/Gfx.h"
#include "engine/gfx/RayTracing.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

using namespace nemi::gfx;

namespace {
int errors = 0;
#define CHECK(c) do { if (!(c)) { ++errors; std::printf("FAILED %s:%d: %s (%s)\n", __FILE__, __LINE__, #c, gpu.lastError().c_str()); } } while (0)

// Whether pictures of draws are compared: a pretended Metal draws nothing.
bool drawn = true;

const char* kFlat = R"(#include <metal_stdlib>
using namespace metal;
struct In { float2 at [[attribute(0)]]; };
struct Out { float4 at [[position]]; };
struct U { float4 color, move; };
vertex Out vs_main(In in [[stage_in]], constant U& u [[buffer(1)]], uint n [[instance_id]]) {
    Out o; o.at = float4(in.at + u.move.xy + float2(float(n), 0.0) * u.move.zw, 0.5, 1.0); return o;
}
fragment float4 fs_main(Out in [[stage_in]], constant U& u [[buffer(1)]]) { return u.color; }
)";
const char* kTextured = R"(#include <metal_stdlib>
using namespace metal;
struct In { float2 at [[attribute(0)]]; };
struct Out { float4 at [[position]]; float2 uv; };
struct U { float4 color, move; };
vertex Out vs_main(In in [[stage_in]]) { Out o; o.at = float4(in.at, 0.5, 1.0); o.uv = in.at * float2(0.5, -0.5) + 0.5; return o; }
fragment float4 fs_main(Out in [[stage_in]], constant U& u [[buffer(2)]], texture2d<float> t [[texture(3)]], sampler s [[sampler(3)]]) {
    return t.sample(s, in.uv) * u.color;
}
)";
const char* kAdd = R"(#include <metal_stdlib>
using namespace metal;
struct U { uint add, count; };
kernel void cs_main(device uint* to [[buffer(0)]], device const uint* from [[buffer(1)]], constant U& u [[buffer(8)]], uint i [[thread_position_in_grid]]) {
    if (i < u.count) to[i] = from[i] + u.add;
}
)";

struct Color { float color[4], move[4]; };

std::vector<uint8_t> pixels(Device& gpu, TextureHandle t) {
    std::vector<uint8_t> out;
    CHECK(gpu.readColorRGBA8(t, out));
    return out;
}
bool is(const std::vector<uint8_t>& p, size_t at, int r, int g, int b, int a) {
    return !drawn || (p.size() >= 4 * at + 4 && std::abs(p[4 * at] - r) < 3 && std::abs(p[4 * at + 1] - g) < 3 && std::abs(p[4 * at + 2] - b) < 3 &&
                      std::abs(p[4 * at + 3] - a) < 3);
}

void buffers(Device& gpu) {
    std::vector<uint32_t> data(40000), back(data.size());
    for (size_t i = 0; i < data.size(); ++i) data[i] = uint32_t(i * 2654435761u);
    const auto fixed = gpu.createBuffer({BufferType::Storage, Usage::Immutable, data.size() * 4, data.data()});
    const auto moving = gpu.createBuffer({BufferType::Storage, Usage::Dynamic, data.size() * 4, data.data()});
    CHECK(fixed.valid() && moving.valid());
    BufferInfo about;
    CHECK(gpu.bufferInfo(moving, about) && about.logicalBytes == data.size() * 4);
    CHECK(!gpu.bufferInfo({9999}, about));
    CHECK(gpu.readBuffer(fixed, back.data(), back.size() * 4) && back == data);
    // small writes, one after another and apart, outside and inside of a frame
    for (int round = 0; round < 3; ++round) {
        if (round) gpu.beginOffscreenFrame();
        for (size_t i = 0; i < 300; ++i) {
            data[100 + i] = uint32_t(i + 7000u * unsigned(round));
            gpu.updateBuffer(moving, &data[100 + i], 4, (100 + i) * 4);
        }
        for (size_t i = 0; i < 3000; i += 100) data[20000 + i] = uint32_t(i);
        gpu.updateBuffer(moving, &data[20000], 12000, 80000);
        if (round) gpu.endFrame();
        back.assign(back.size(), 0);
        CHECK(gpu.waitIdle());
        CHECK(gpu.readBuffer(moving, back.data(), back.size() * 4) && back == data);
    }
    CHECK(!gpu.bufferUpdateStats(moving).available);
    CHECK(!gpu.updateStorageBufferChecked(fixed, data.data(), 16, 0));   // outside of a frame
    CHECK(gpu.beginOffscreenFrame());
    const uint32_t four[4] = {1, 2, 3, 4};
    CHECK(gpu.updateStorageBufferChecked(moving, four, 16, 64));
    CHECK(!gpu.updateStorageBufferChecked(moving, four, 16, data.size() * 4 - 8));
    CHECK(gpu.copyStorageBufferChecked(moving, fixed, 16, 64, 32));
    int came = 0;
    CHECK(gpu.readBufferRangeAsync(moving, 64, 16, [&](std::vector<uint8_t> b) { came += b.size() == 16 && !std::memcmp(b.data(), four, 16); }));
    CHECK(!gpu.readBufferRangeAsync(moving, data.size() * 4, 16, [&](std::vector<uint8_t>) { came += 100; }));
    gpu.endFrame();
    CHECK(gpu.waitIdle());
    CHECK(came == 1);
    uint32_t two[12] = {};
    CHECK(gpu.readBuffer(fixed, two, sizeof two) && !std::memcmp(two + 8, four, 16));
    gpu.destroyBuffer(fixed);
    CHECK(!gpu.bufferInfo(fixed, about));
    gpu.destroyBuffer(fixed);
    const auto again = gpu.createBuffer({BufferType::Vertex, Usage::Immutable, 16, four});
    CHECK(again.valid() && again.id == fixed.id);
    gpu.destroyBuffer(again);
    gpu.destroyBuffer(moving);
}

// Buffers that have a copy for each frame in flight, written many times in a frame, and the counters of lists of draws.
void versions(Device& gpu) {
    for (BufferType type : {BufferType::Vertex, BufferType::Indirect}) for (int kind = 0; kind < 3; ++kind) {
        BufferDesc d{type, Usage::Dynamic, 8192, nullptr};
        d.snapshotUpdates = kind > 0;
        d.discardOnUpdate = kind == 2;
        const auto b = gpu.createBuffer(d);
        CHECK(b.valid());
        std::vector<uint32_t> now(2048), back(2048);
        for (uint32_t i = 0; i < 2048; ++i) now[i] = i;
        gpu.updateBuffer(b, now.data(), 8192);
        for (int f = 0; f < 7; ++f) {
            CHECK(gpu.beginOffscreenFrame());
            for (int n = 0; n < 4; ++n) {
                if (kind == 2 || n == 0) {   // what a frame changes is only right after it wrote everything
                    for (auto& v : now) v += uint32_t(f + n);
                    gpu.updateBuffer(b, now.data(), 8192);
                } else {
                    const size_t at = size_t(f * 200 + n * 31);
                    for (size_t i = 0; i < 40; ++i) now[at + i] = uint32_t(f * 1000 + n);
                    gpu.updateBuffer(b, &now[at], 160, at * 4);
                }
            }
            gpu.endFrame();
            CHECK(gpu.readBuffer(b, back.data(), 8192) && back == now);
        }
        const auto kept = gpu.bufferUpdateStats(b);
        CHECK(kept.available == (type == BufferType::Indirect && kind > 0));
        CHECK(!kept.available || (kept.updateCalls == 29 && kept.requestedBytes >= 8192 + 28 * 160));
        gpu.destroyBuffer(b);
    }
}

void textures(Device& gpu) {
    std::vector<uint32_t> picture(32 * 16);
    for (size_t i = 0; i < picture.size(); ++i) picture[i] = uint32_t(i * 0x01030507u);
    TextureDesc d;
    d.width = 32; d.height = 16; d.data = picture.data(); d.mipmaps = false;
    const auto t = gpu.createTexture(d);
    CHECK(t.valid());
    TextureInfo about;
    CHECK(gpu.textureInfo(t, about) && about.width == 32 && about.height == 16 && about.format == PixelFormat::RGBA8);
    const uint32_t patch[6] = {1, 2, 3, 4, 5, 6};
    gpu.updateTexture(t, 4, 5, 3, 2, patch, 12);
    for (size_t i = 0; i < 6; ++i) picture[(5 + i / 3) * 32 + 4 + i % 3] = patch[i];
    TextureUploadDesc u;
    u.x = 30; u.y = 15; u.width = 2; u.rowPitchBytes = 8; u.data = patch;
    CHECK(gpu.updateTextureRegion(t, u));
    picture[15 * 32 + 30] = 1; picture[15 * 32 + 31] = 2;
    u.x = 31;
    CHECK(!gpu.updateTextureRegion(t, u));
    int came = 0;
    CHECK(gpu.beginOffscreenFrame());
    CHECK(gpu.readTextureAsync(t, {}, [&](TextureReadbackResult r) {
        came += r.success() && r.width == 32 && r.height == 16 && r.pixels.size() == picture.size() * 4 && !std::memcmp(r.pixels.data(), picture.data(), r.pixels.size());
    }));
    CHECK(!gpu.readTexturePixelAsync(t, 5, 6, [&](std::vector<uint8_t>) { came += 100; }));   // only of targets
    TextureReadbackDesc wrong;
    wrong.mipLevel = 1;
    CHECK(!gpu.readTextureAsync(t, wrong, [&](TextureReadbackResult) { came += 100; }));
    gpu.endFrame();
    CHECK(gpu.waitIdle());
    CHECK(came == 1);
    // layers, levels, views
    TextureDesc layers;
    layers.width = layers.height = 16; layers.arrayLayers = 4; layers.dimension = TextureDimension::Texture2DArray; layers.mipLevels = 3;
    const auto a = gpu.createTexture(layers);
    CHECK(a.valid());
    TextureUploadDesc l;
    l.mipLevel = 1; l.arrayLayer = 2; l.x = 1; l.y = 2; l.width = 3; l.height = 2; l.rowPitchBytes = 12; l.data = patch;
    CHECK(gpu.updateTextureRegion(a, l));
    const auto v = gpu.createTextureView(a, {TextureDimension::Texture2D, TextureAspect::Color, 1, 2, 2, 1});
    CHECK(v.valid());
    CHECK(!gpu.createTextureView(a, {TextureDimension::Texture2D, TextureAspect::Color, 1, 3, 2, 1}).valid());
    SamplerDesc s;
    const auto near = gpu.createSampler(s);
    CHECK(near.valid());
    s.lodBias = 1;
    CHECK(!gpu.createSampler(s).valid());
    TextureReadbackDesc part;
    part.mipLevel = 1; part.arrayLayer = 2;
    CHECK(gpu.beginOffscreenFrame());
    CHECK(gpu.readTextureAsync(a, part, [&](TextureReadbackResult r) { came += r.width == 8 && r.pixels.size() == 256 && !std::memcmp(&r.pixels[(2 * 8 + 1) * 4], patch, 12) ? 1000 : 0; }));
    gpu.endFrame();
    CHECK(gpu.waitIdle());
    CHECK(came == 1001);
    TextureDesc none;
    none.width = 0;
    CHECK(!gpu.createTexture(none).valid());
    size_t seen = 0;
    for (const auto& r : gpu.textureResources()) seen += r.handle.id == a.id && r.arrayLayers == 4 && r.mipLevels == 3;
    CHECK(seen == 1);
    // a buffer into a texture
    std::vector<uint32_t> wide(64 * 8 + 64);
    for (size_t i = 0; i < wide.size(); ++i) wide[i] = uint32_t(i * 0x01020305u);
    const auto from = gpu.createBuffer({BufferType::Storage, Usage::Dynamic, wide.size() * 4, wide.data()});
    TextureDesc target;
    target.width = 64; target.height = 8; target.mipmaps = false;
    const auto to = gpu.createTexture(target);
    BufferTextureCopy2D copy;
    copy.width = 64; copy.height = 8; copy.rowPitchBytes = 256; copy.sourceOffset = 256;
    CHECK(gpu.beginOffscreenFrame());
    wide[70] = 5;
    gpu.updateBuffer(from, &wide[70], 4, 280);
    CHECK(gpu.copyStorageBufferToTexture2D(from, to, copy));
    copy.width = 65;
    CHECK(!gpu.copyStorageBufferToTexture2D(from, to, copy));
    CHECK(gpu.readTextureAsync(to, {}, [&](TextureReadbackResult r) { came += r.pixels.size() == 2048 && !std::memcmp(r.pixels.data(), &wide[64], 2048) ? 10000 : 0; }));
    gpu.endFrame();
    CHECK(gpu.waitIdle());
    CHECK(came == 11001);
    gpu.destroyTextureView(v);
    gpu.destroySampler(near);
    for (auto x : {t, a, to}) gpu.destroyTexture(x);
    gpu.destroyBuffer(from);
    CHECK(!gpu.textureInfo(t, about));
}

struct Scene {
    BufferHandle corners, numbers, wide;
    ShaderHandle flat, textured;
    PipelineHandle plain, picture;
    TextureHandle target, depth;
};

Scene scene(Device& gpu) {
    Scene s;
    const float corners[] = {-1, 1, 0, 1, -1, 0, 0, 0,   -1, 1, 1, 1, -1, -1, 1, -1};   // a quarter, everything
    const uint16_t numbers[] = {0, 1, 2, 2, 1, 3};
    const uint32_t wide[] = {0, 1, 2, 2, 1, 3, 4, 5, 6, 6, 5, 7};
    s.corners = gpu.createBuffer({BufferType::Vertex, Usage::Immutable, sizeof corners, corners});
    s.numbers = gpu.createBuffer({BufferType::Index, Usage::Immutable, sizeof numbers, numbers});
    s.wide = gpu.createBuffer({BufferType::Index, Usage::Immutable, sizeof wide, wide});
    ShaderDesc text;
    text.msl = kFlat; text.label = "flat";
    s.flat = gpu.createShader(text);
    text.msl = kTextured; text.label = "textured";
    s.textured = gpu.createShader(text);
    CHECK(s.flat.valid() && s.textured.valid());
    PipelineDesc p;
    p.shader = s.flat;
    p.attrs[0] = {0, VertexFormat::Float2, 0};
    p.attrCount = 1; p.stride = 8; p.cull = CullMode::None;
    s.plain = gpu.createPipeline(p);
    p.shader = s.textured;
    p.depthTest = p.depthWrite = false;
    s.picture = gpu.createPipeline(p);
    CHECK(s.plain.valid() && s.picture.valid());
    TextureDesc d;
    d.width = d.height = 8; d.renderTarget = true;
    s.target = gpu.createTexture(d);
    d.format = PixelFormat::Depth;
    s.depth = gpu.createTexture(d);
    CHECK(s.target.valid() && s.depth.valid());
    return s;
}

void draws(Device& gpu, const Scene& s) {
    PassDesc pass;
    pass.colorTarget = s.target; pass.depthTarget = s.depth;
    pass.clearColor[0] = pass.clearColor[1] = pass.clearColor[2] = 0;
    Color red{{1, 0, 0, 1}, {}}, green{{0, 1, 0, 1}, {1, -1, 0, 0}}, blue{{0, 0, 1, 1}, {0, -1, 1, 0}};
    CHECK(gpu.beginOffscreenFrame());
    gpu.beginPass(pass);
    gpu.setPipeline(s.plain);
    gpu.setVertexBuffer(s.corners);
    gpu.setIndexBuffer(s.numbers);
    gpu.setUniforms(0, &red, sizeof red);
    gpu.drawIndexed(6);
    gpu.setUniforms(0, &green, sizeof green);
    CHECK(gpu.drawIndexedChecked(6, 0, 0, 1, true));
    CHECK(!gpu.drawIndexedChecked(600, 0, 0, 1, true));
    gpu.setUniforms(0, &blue, sizeof blue);
    gpu.drawIndexed(6, 0, 0, 1);
    gpu.endPass();
    int came = 0;
    CHECK(gpu.readDepthTextureAsync(s.depth, [&](int w, int h, std::vector<uint8_t> b) {
        float v = 0;
        if (b.size() == 256) std::memcpy(&v, b.data(), 4);
        came += w == 8 && h == 8 && b.size() == 256 && (!drawn || v == 0.5f);
    }));
    CHECK(gpu.readTextureDepthPixelAsync(s.depth, 7, 0, [&](bool ok, float v) { came += ok && (!drawn || v == 1.0f) ? 10 : 0; }));
    CHECK(gpu.readColorTextureAsync(s.target, [&](int w, int, std::vector<uint8_t> b) { came += w == 8 && is(b, 0, 255, 0, 0, 255) ? 100 : 0; }));
    CHECK(gpu.readTexturePixelAsync(s.target, 7, 7, [&](std::vector<uint8_t> b) { came += is(b, 0, 0, 255, 0, 255) ? 10000 : 0; }));
    CHECK(gpu.captureTexture(s.target, [&](int w, int, std::vector<uint8_t> b) { came += w == 8 && b.size() == 256 ? 1000 : 0; }));
    gpu.endFrame();
    CHECK(gpu.waitIdle());
    CHECK(came == 11111);
    auto p = pixels(gpu, s.target);
    CHECK(is(p, 0, 255, 0, 0, 255) && is(p, 7, 0, 0, 0, 255) && is(p, 63, 0, 255, 0, 255) && is(p, 56, 0, 0, 255, 255));

    // big uniforms, 32 bit indices with a base, instances, viewport and scissor, a list of draws
    std::vector<Color> many(256, Color{{0, 1, 1, 1}, {1, 0, -1, 0}});
    gpu.beginOffscreenFrame();
    pass.clearDepthEnabled = false;
    gpu.beginPass(pass);
    PipelineDesc wide;
    wide.shader = s.flat;
    wide.attrs[0] = {0, VertexFormat::Float2, 0};
    wide.attrCount = 1; wide.stride = 8; wide.cull = CullMode::None; wide.depthTest = wide.depthWrite = false; wide.indexType = IndexType::UInt32;
    const auto w = gpu.createPipeline(wide);
    CHECK(w.valid());
    gpu.setPipeline(w);
    gpu.setVertexBuffer(s.corners);
    gpu.setIndexBuffer(s.wide);
    gpu.setUniforms(0, many.data(), many.size() * sizeof(Color));
    gpu.drawIndexed(6, 0, 0, 2);
    gpu.setViewport({0, 4, 4, 4});
    gpu.setScissor({0, 4, 4, 2});
    Color white{{1, 1, 1, 1}, {}};
    gpu.setUniforms(0, &white, sizeof white);
    gpu.drawIndexed(6, 6, 0, 1);
    gpu.endPass();
    gpu.endFrame();
    p = pixels(gpu, s.target);
    CHECK(is(p, 0, 0, 255, 255, 255) && is(p, 7, 0, 255, 255, 255) && is(p, 32, 255, 255, 255, 255) && is(p, 56, 0, 0, 0, 255));
    gpu.destroyPipeline(w);

    // a texture, sampled and through a view
    const uint32_t checks[4] = {0xff0000ffu, 0xff00ff00u, 0xffff0000u, 0xffffffffu};
    TextureDesc small;
    small.width = small.height = 2; small.data = checks; small.filter = Filter::Nearest; small.mipmaps = false;
    const auto t = gpu.createTexture(small);
    const auto view = gpu.createTextureView(t, {});
    SamplerDesc near;
    near.minFilter = near.magFilter = Filter::Nearest; near.mipFilter = SamplerMipFilter::None;
    const auto sampler = gpu.createSampler(near);
    CHECK(t.valid() && view.valid() && sampler.valid());
    for (int round = 0; round < 2; ++round) {
        gpu.beginOffscreenFrame();
        gpu.beginPass(pass);
        gpu.setPipeline(s.picture);
        gpu.setVertexBuffer(s.corners);
        gpu.setIndexBuffer(s.numbers);
        if (round) CHECK(gpu.bindTextureView(3, view, sampler)); else gpu.setTexture(3, t);
        gpu.setUniforms(1, &white, sizeof white);
        gpu.drawIndexed(6, 0, 4, 1);
        gpu.endPass();
        gpu.endFrame();
        p = pixels(gpu, s.target);
        CHECK(is(p, 0, 255, 0, 0, 255) && is(p, 7, 0, 255, 0, 255) && is(p, 56, 0, 0, 255, 255) && is(p, 63, 255, 255, 255, 255));
    }
    gpu.destroyTexture(t);
    gpu.destroyTextureView(view);
    gpu.destroySampler(sampler);
}

void targets(Device& gpu, const Scene& s) {
    TextureDesc d;
    d.width = d.height = 8; d.renderTarget = true; d.sampleCount = 4;
    const auto many = gpu.createTexture(d);
    d.sampleCount = 1; d.format = PixelFormat::RGBA16F;
    const auto high = gpu.createTexture(d);
    CHECK(many.valid() && high.valid());
    gpu.beginOffscreenFrame();
    RenderTargetPassDesc pass;
    pass.colorCount = 1;
    pass.colors[0].texture = many;
    pass.colors[0].clearColor[1] = 1; pass.colors[0].clearColor[3] = 1;
    pass.colors[0].resolveTexture = s.target;
    CHECK(gpu.beginRenderTargets(pass));
    CHECK(!gpu.beginRenderTargets(pass));
    gpu.endPass();
    RenderTargetPassDesc wrong;
    CHECK(!gpu.beginRenderTargets(wrong));
    // the pipeline takes its variant for linear colours in a pass of 16 bit floats
    PassDesc linear;
    linear.colorTarget = high;
    gpu.beginPass(linear);
    CHECK(gpu.setPipelineChecked(s.picture));
    gpu.endPass();
    gpu.endFrame();
    const auto p = pixels(gpu, s.target);
    CHECK(is(p, 0, 0, 255, 0, 255));
    CHECK(gpu.copyColor(s.target, s.target) == false);
    for (int i = 0; i < 100000000 && !gpu.warmPipelineColor(s.plain, PixelFormat::RGBA16F); ++i) {}
    CHECK(gpu.warmPipelineColorStatus(s.plain, PixelFormat::RGBA16F) == Device::PipelineColorWarmStatus::Ready);
    gpu.destroyTexture(many);
    gpu.destroyTexture(high);
}

void computing(Device& gpu) {
    ComputeDesc d;
    d.msl = kAdd;
    const auto add = gpu.createCompute(d);
    CHECK(add.valid());
    std::vector<uint32_t> from(1000), to(1000);
    for (size_t i = 0; i < from.size(); ++i) from[i] = uint32_t(i * i);
    const auto a = gpu.createBuffer({BufferType::Storage, Usage::Dynamic, 4000, from.data()});
    const auto b = gpu.createBuffer({BufferType::Storage, Usage::Dynamic, 4000, nullptr});
    const uint32_t groups[3] = {16, 1, 1};
    const auto list = gpu.createBuffer({BufferType::Storage, Usage::Dynamic, 12, groups});
    const uint32_t u[2] = {5, 1000};
    CHECK(!gpu.beginCompute(add));
    for (int round = 0; round < 2; ++round) {
        gpu.beginOffscreenFrame();
        CHECK(gpu.beginCompute(add));
        gpu.setComputeBuffer(0, b);
        gpu.setComputeBuffer(1, a);
        gpu.setComputeUniforms(u, sizeof u);
        if (round) CHECK(gpu.dispatchGpuIndirect(list, 0)); else gpu.dispatch(1000, 1);
        CHECK(gpu.computeDispatchSucceeded());
        gpu.endCompute();
        gpu.endFrame();
        CHECK(gpu.waitIdle());
        CHECK(gpu.readBuffer(b, to.data(), 4000));
        if (drawn) for (size_t i = 0; i < to.size(); ++i) if (to[i] != from[i] + 5) { CHECK(!"kernel"); break; }
    }
    const auto caps = gpu.textureTableCaps();
    if (caps.supported) {
        const auto table = gpu.createTextureTable(64, "table");
        CHECK(table.valid());
        TextureDesc one;
        const uint32_t white = ~0u;
        one.width = one.height = 1; one.data = &white;
        const TextureHandle t[2] = {gpu.createTexture(one), {}};
        CHECK(gpu.writeTextureTable(table, 3, t, 2));
        CHECK(!gpu.writeTextureTable(table, 63, t, 2));
        gpu.destroyTextureTable(table);
        gpu.destroyTexture(t[0]);
    } else std::printf("no tables of textures: %s\n", caps.reason);
    gpu.destroyCompute(add);
    for (auto x : {a, b, list}) gpu.destroyBuffer(x);
}

void rays(Device& gpu, const Scene& s) {
    if (!gpu.info().rayTracing) { std::printf("no ray tracing here\n"); return; }
    const float corners[] = {0, 0, 0, 1, 0, 0, 0, 1, 0};
    const uint16_t numbers[] = {0, 1, 2};
    const auto v = gpu.createBuffer({BufferType::Vertex, Usage::Immutable, sizeof corners, corners});
    const auto i = gpu.createBuffer({BufferType::Index, Usage::Immutable, sizeof numbers, numbers});
    AccelTriangleGeometry g;
    g.vertexBuffer = v; g.vertexStride = 12; g.vertexCount = 3; g.indexBuffer = i; g.indexCount = 3; g.indexType = IndexType::UInt16;
    BottomLevelAccelDesc d;
    d.geometries = &g; d.geometryCount = 1; d.flags = kAccelAllowCompaction;
    CHECK(!gpu.createBottomLevelAccel(d).valid());   // needs a frame
    CHECK(gpu.beginOffscreenFrame());
    const auto fixed = gpu.createBottomLevelAccel(d);
    d.flags = kAccelAllowUpdate;
    const auto moving = gpu.createBottomLevelAccel(d);
    CHECK(fixed.valid() && moving.valid());
    d.geometryCount = 0;
    CHECK(!gpu.createBottomLevelAccel(d).valid());
    d.geometryCount = 1;
    gpu.endFrame();
    TopLevelAccelDesc top;
    top.maxInstances = 8;
    const auto all = gpu.createTopLevelAccel(top);
    CHECK(all.valid());
    AccelInstance list[2];
    list[0].blas = fixed; list[1].blas = moving; list[1].userId = 77;
    for (int round = 0; round < 6; ++round) {
        CHECK(gpu.beginOffscreenFrame());
        if (round) CHECK(gpu.refitBottomLevelAccel(moving, d));
        CHECK(gpu.buildTopLevelAccel(all, list, 2, round == 3));
        gpu.compactBottomLevelAccel(fixed);
        gpu.endFrame();
        CHECK(gpu.waitIdle());
    }
    AccelStructureInfo about;
    CHECK(gpu.accelInfo(all, about) && about.topLevel && about.state == AccelState::Built);
    CHECK(gpu.accelInfo(moving, about) && !about.topLevel);
    const auto n = gpu.rayTracingStats();
    CHECK(n.liveBottomLevel == 2 && n.liveTopLevel == 1);
    for (auto x : {all, fixed, moving}) gpu.destroyAccel(x);
    CHECK(!gpu.accelInfo(all, about));
    gpu.destroyBuffer(v);
    gpu.destroyBuffer(i);
    (void)s;
}

void times(Device& gpu, const Scene& s) {
    CHECK(!gpu.beginGpuScope(1));
    CHECK(gpu.enableGpuPassTimeline(true));
    for (int f = 0; f < 5; ++f) {
        CHECK(gpu.beginOffscreenFrame());
        CHECK(gpu.timeGpuFrame(uint64_t(50 + f)));
        if (gpu.beginGpuScope(7)) gpu.endGpuScope();
        gpu.setGpuPassLabel("mine");
        PassDesc pass;
        pass.colorTarget = s.target;
        gpu.beginPass(pass);
        gpu.endPass();
        gpu.endFrame();
        CHECK(gpu.waitIdle());
    }
    const auto frames = gpu.takeGpuTimings();
    CHECK(frames.size() == 5 && frames[0].tag == 50 && frames[4].tag == 54);
    size_t named = 0;
    for (const auto& f : gpu.takeGpuPassTimeline()) for (const auto& p : f.passes) named += !std::strcmp(p.label, "mine");
    CHECK(named == 5);
    gpu.enableGpuPassTimeline(false);
    gpu.takeGpuScopeTimings();
    CHECK(gpu.gpuFrameMs() >= 0);
}

void jobs(Device& gpu) {
    ShaderDesc text;
    text.msl = kFlat;
    auto job = gpu.createShaderAsync(text), same = gpu.createShaderAsync(text);
    ShaderHandle a, b;
    for (int i = 0; i < 100000 && !job(a); ++i) {}
    for (int i = 0; i < 100000 && !same(b); ++i) {}
    CHECK(a.valid() && b.valid());
    text.msl = "#error no";
    CHECK(!gpu.createShader(text).valid());
    CHECK(gpu.lastError().find("MSL compile") == 0);
    PipelineDesc p;
    p.shader = a;
    p.attrs[0] = {0, VertexFormat::Float2, 0};
    p.attrCount = 1; p.stride = 8;
    auto wait = gpu.createPipelineAsync(p);
    PipelineHandle made;
    for (int i = 0; i < 100000000 && !wait(made); ++i) {}
    CHECK(made.valid());
    p.shader = {};
    wait = gpu.createPipelineAsync(p);
    CHECK(wait(made) && !made.valid());
    CHECK(!gpu.createPipeline(p).valid());
    gpu.destroyShader(a);
    gpu.destroyShader(b);
}

void retirement(Device& gpu) {
    const uint64_t before = gpu.beginResourceRetirement();
    CHECK(before);
    CHECK(gpu.beginOffscreenFrame());
    gpu.endFrame();
    CHECK(gpu.waitForSubmittedGpuWork());
    CHECK(gpu.waitForResourceIdle());
    CHECK(gpu.resourceRetirementStatus(before) == ResourceRetirementStatus::Complete);
    gpu.endResourceRetirement(before);
    CHECK(gpu.completedFrameSerial() == gpu.frameSerial());
}
} // namespace

int runMetalDevice(void* surface, bool pretended) {
    drawn = !pretended;
    auto device = createMetalDevice(surface);
    Device& gpu = *device;
    std::printf("%s\n", gpu.info().name.c_str());
    buffers(gpu);
    versions(gpu);
    textures(gpu);
    const Scene s = scene(gpu);
    draws(gpu, s);
    targets(gpu, s);
    computing(gpu);
    rays(gpu, s);
    times(gpu, s);
    jobs(gpu);
    retirement(gpu);
    CHECK(gpu.gpuHealthy());
    std::printf(errors ? "%d FAILED\n" : "gfx_metal: ok\n", errors);
    return errors;
}

#ifndef NEMI_PRETENDED_METAL
extern "C" void* MTLCreateSystemDefaultDevice();
// Packed shaders are not used here.
namespace nemi::platform { bool readContentFile(const std::string&, std::string& out) { out.clear(); return false; } }
int main() {
    if (!MTLCreateSystemDefaultDevice()) { std::printf("SKIP no Metal device\n"); return 77; }
    return runMetalDevice(nullptr, false) ? 1 : 0;
}
#endif
