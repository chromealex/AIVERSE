// Random work, much of it wrong: Direct3D (engine/gfx/d3d/fledge) refuses the same things with the same words as the C++ that it took
// the place of. The pictures depend on the driver, so `direct3d_random 11 pictures` prints their hash to compare two builds on one machine.
#include "engine/gfx/Gfx.h"
#include "engine/gfx/d3d/Direct3D.h"
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <random>
#include <string>
#include <vector>

using namespace nemi::gfx;

namespace {

constexpr uint64_t kOfTheCpp11 = 0x06fbd0f790cbf409ull, kOfTheCpp9 = 0x8a84308bb5addd79ull;

const char* kModel4 = R"(
cbuffer U : register(b0) { float4 tint; float4 move; };
struct Input { float4 pos : TEXCOORD0; float4 rgba : TEXCOORD1; };
struct Out { float4 pos : SV_Position; float4 rgba : COLOR0; float2 uv : TEXCOORD0; };
Out vs_main(Input i) { Out o; o.pos = i.pos + move; o.rgba = i.rgba * tint; o.uv = i.pos.xy; return o; }
Texture2D image : register(t0); SamplerState samp : register(s0);
float4 ps_main(Out i) : SV_Target { return i.rgba * image.Sample(samp, i.uv); }
)";
const char* kModel3 = R"(
float4 tint : register(c0); float4 move : register(c1);
struct Input { float4 pos : TEXCOORD0; float4 rgba : TEXCOORD1; };
struct Out { float4 pos : POSITION; float4 rgba : COLOR0; float2 uv : TEXCOORD0; };
Out vs_main(Input i) { Out o; o.pos = i.pos + move; o.rgba = i.rgba * tint; o.uv = i.pos.xy; return o; }
sampler2D image : register(s0);
float4 ps_main(float4 rgba : COLOR0, float2 uv : TEXCOORD0) : COLOR0 { return rgba * tex2D(image, uv); }
)";

struct Hash {
    uint64_t value = 1469598103934665603ull;
    void add(const void* data, size_t size) {
        const uint8_t* bytes = static_cast<const uint8_t*>(data);
        for (size_t i = 0; i < size; ++i) value = (value ^ bytes[i]) * 1099511628211ull;
    }
    void add(int n) { add(&n, sizeof n); }
};

class Work {
public:
    explicit Work(Device& device) : d_(device) {}
    Hash words, pictures;
    bool sizes = true;   // a picture is as large as its frame

    bool run(int frames) {
        ShaderDesc s;
        s.textureSlots = 1;
        s.hlsl11 = kModel4;
        s.hlsl9 = kModel3;
        shader_ = d_.createShader(s);
        if (!shader_.valid()) return false;
        for (int i = 0; i < 4; ++i) {
            pipelines_[i] = pipeline(false);
            vertices_[i] = vertices(30);
            indices_[i] = indices();
            textures_[i] = texture();
        }
        for (int i = 0; i < frames; ++i) frame();
        return true;
    }

private:
    int in(int a, int b) { return a + int(random_() % uint32_t(b - a + 1)); }
    bool once(int n) { return in(0, n) == 0; }
    float part() { return float(in(0, 999)) / 999; }
    void note() {
        if (d_.lastError() == last_) return;
        last_ = d_.lastError();
        words.add(last_.data(), last_.size());
    }
    template<class T> T any(const T (&list)[4]) {
        if (once(30)) return {uint32_t(in(0, 1) * 77777)};
        return list[in(0, 3)];
    }

    PipelineHandle pipeline(bool wrong) {
        PipelineDesc p;
        p.shader = shader_;
        p.stride = 32;
        p.attrCount = 2;
        p.attrs[0] = {0, VertexFormat::Float4, 0};
        p.attrs[1] = {1, VertexFormat::Float4, 16};
        p.cull = CullMode(in(0, 2));
        p.primitive = once(3) ? Primitive::Lines : Primitive::Triangles;
        p.indexType = IndexType(in(1, 2));
        p.blend = BlendMode(in(0, 1));
        p.depthTest = in(0, 1) != 0;
        p.depthWrite = in(0, 1) != 0;
        p.colorWrite = !once(7);
        if (wrong) switch (in(0, 5)) {
            case 0: p.stride = uint32_t(in(0, 1) ? in(0, 31) : 4000); break;
            case 1: p.attrs[1].offset = uint32_t(in(17, 40)); break;
            case 2: p.attrs[1].location = in(16, 20); break;
            case 3: p.blend = BlendMode(in(0, 5)); break;
            case 4: p.sampleCount = 4; break;
            case 5: p.shader = {99999}; break;
        }
        return d_.createPipeline(p);
    }
    BufferHandle vertices(int n) {
        std::vector<float> v;
        for (int i = 0; i < 8 * n; ++i) v.push_back(i % 8 < 2 ? part() * 2.4f - 1.2f : i % 8 == 3 ? 1 : part());
        const Usage usage = Usage(in(0, 1));
        return d_.createBuffer({BufferType::Vertex, usage, v.size() * 4, v.data()});
    }
    BufferHandle indices() {
        std::vector<uint16_t> v(size_t(2 * in(2, 30)));
        for (uint16_t& i : v) i = uint16_t(in(0, 29));
        const Usage usage = Usage(in(0, 1));
        return d_.createBuffer({BufferType::Index, usage, v.size() * 2, v.data()});
    }
    TextureHandle texture() {
        TextureDesc t;
        t.width = in(1, 20);
        t.height = in(1, 20);
        t.filter = Filter(in(0, 1));
        t.repeat = in(0, 1) != 0;
        std::vector<uint32_t> pixels(size_t(t.width * t.height));
        for (uint32_t& p : pixels) p = uint32_t(random_());
        t.data = pixels.data();
        if (once(20)) t.width = in(0, 1) ? 0 : 9000;
        return d_.createTexture(t);
    }

    void change() {
        const int which = in(0, 3);
        switch (in(0, 9)) {
        case 0: {
            const Rect r{in(-1, 20), in(0, 20), in(0, 30), in(1, 30)};
            d_.setViewport(r);
            break;
        }
        case 1: {
            const Rect r{in(-5, 20), in(-5, 20), in(0, 40), in(-1, 40)};
            d_.setScissor(r);
            break;
        }
        case 2: {
            const float u[8] = {part(), part(), part(), part(), part() - 0.5f, part() - 0.5f, 0, 0};
            const int slot = once(20) ? in(-1, 15) : 0;
            d_.setUniforms(slot, u, once(3) ? size_t(in(0, 32)) : 32);
            break;
        }
        case 3: {
            float v[16];
            for (float& x : v) x = part();
            const size_t size = size_t(in(0, 16) * 4);
            d_.updateBuffer(any(vertices_), v, size, size_t(in(0, 12) * 32));
            break;
        }
        case 4: {
            uint32_t pixels[400];
            for (uint32_t& p : pixels) p = uint32_t(random_());
            const Rect r{in(-1, 10), in(0, 10), in(1, 10), in(1, 10)};
            const int pitch = in(0, 1) ? 0 : in(9, 20) * 4;
            d_.updateTexture(any(textures_), r.x, r.y, r.w, r.h, pixels, pitch);
            break;
        }
        case 5: {
            d_.destroyTexture(textures_[which]);
            textures_[which] = texture();
            TextureInfo info{};
            words.add(d_.textureInfo(textures_[which], info));
            words.add(info.width);
            words.add(info.height);
            break;
        }
        case 6:
            d_.destroyBuffer(indices_[which]);
            indices_[which] = indices();
            break;
        case 7: {
            const PipelineHandle made = pipeline(true);
            words.add(made.valid());
            if (!made.valid()) break;
            d_.destroyPipeline(pipelines_[which]);
            pipelines_[which] = made;
            break;
        }
        case 8:
            d_.destroyBuffer(vertices_[which]);
            vertices_[which] = vertices(once(20) ? 3 : 30);
            break;
        default: break;
        }
        note();
    }

    void draw() {
        change();
        d_.setPipeline(any(pipelines_));
        note();
        const int slot = once(20) ? in(-1, 17) : 0;
        d_.setTexture(slot, any(textures_));
        note();
        const size_t start = once(6) ? size_t(in(0, 40) * 32) : 0;
        d_.setVertexBuffer(any(vertices_), start);
        const size_t from = once(4) ? size_t(in(0, 8)) : 0;
        d_.setIndexBuffer(any(indices_), from);
        const uint32_t count = uint32_t(in(0, 10) * 3), first = uint32_t(in(0, 8));
        if (in(0, 1)) {
            d_.draw(count, first);
        } else {
            const int base = once(4) ? in(-3, 3) : 0;
            d_.drawIndexed(count, first, base, once(20) ? uint32_t(in(0, 2)) : 1);
        }
        note();
    }

    void frame() {
        const int width = once(40) ? 0 : once(3) ? in(1, 64) : 40, height = once(3) ? in(1, 64) : 30;
        d_.beginFrame(width, height);
        note();
        for (int i = in(1, 2); i > 0; --i) {
            PassDesc p;
            for (float& c : p.clearColor) c = part();
            if (once(20)) p.clearColor[1] = 2;
            p.clearColorEnabled = !once(3);
            p.clearDepthEnabled = !once(3);
            p.clearDepth = part();
            d_.beginPass(p);
            note();
            const float plain[8] = {1, 1, 1, 1, 0, 0, 0, 0};
            d_.setUniforms(0, plain, sizeof plain);
            for (int k = in(0, 12); k > 0; --k) draw();
            for (int k = once(30) ? 2 : 1; k > 0; --k) d_.endPass();
            note();
        }
        if (width && once(1)) d_.captureNextFrame([this, width, height](int w, int h, const std::vector<uint8_t>& picture) {
            if (w || h) sizes = sizes && w == width && h == height && picture.size() == size_t(w) * size_t(h) * 4;
            words.add(w);
            pictures.add(picture.data(), picture.size());
        });
        d_.endFrame();
        note();
    }

    Device& d_;
    std::mt19937 random_{12345};
    std::string last_;
    ShaderHandle shader_;
    PipelineHandle pipelines_[4];
    BufferHandle vertices_[4], indices_[4];
    TextureHandle textures_[4];
};

} // namespace

int main(int argc, char** argv) {
    if (argc < 2 || (std::strcmp(argv[1], "11") && std::strcmp(argv[1], "9"))) return 2;
    const bool modern = std::strcmp(argv[1], "11") == 0;
    std::string error;
    auto device = createDirect3DDevice(modern ? Direct3DVersion::D3D11 : Direct3DVersion::D3D9, 40, 30, nullptr, modern, error);
    if (!device) {
        std::printf("%s\n", error.c_str());
        return 1;
    }
    Work work(*device);
    if (!work.run(200)) {
        std::printf("%s\n", device->lastError().c_str());
        return 1;
    }
    if (argc > 2) std::printf("pictures %016llx\n", static_cast<unsigned long long>(work.pictures.value));
    if (work.sizes && work.words.value == (modern ? kOfTheCpp11 : kOfTheCpp9)) return 0;
    std::printf("direct3d_random: errors differ from those of the C++: %016llx\n", static_cast<unsigned long long>(work.words.value));
    return 1;
}
