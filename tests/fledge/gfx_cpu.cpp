// The device without a GPU (engine/gfx/cpu/fledge): random work gives the same pictures and errors as the C++ that it took the place of.
#include "engine/gfx/Gfx.h"
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <random>
#include <vector>

using namespace nemi::gfx;

namespace {

constexpr uint64_t kOfTheCpp = 0x731f0508c25a0850ull;

struct Vertex {
    float clip[4], color[4], uv[2];
};

class Work {
public:
    uint64_t run() {
        for (int i = 0; i < 2; ++i) {
            ShaderDesc s;
            s.cpu = i ? CpuShader::ClipColorTexture : CpuShader::ClipColor;
            s.textureSlots = i;
            shaders_[i] = device_->createShader(s);
        }
        for (int i = 0; i < 400; ++i) frame();
        return hash_;
    }

private:
    int below(int n) { return int(random_() % uint32_t(n)); }
    float between(float a, float b) { return a + (b - a) * float(random_() / 4294967296.0); }
    void note(const void* data, size_t size) {
        const uint8_t* bytes = static_cast<const uint8_t*>(data);
        for (size_t i = 0; i < size; ++i) hash_ = (hash_ ^ bytes[i]) * 1099511628211ull;
    }

    PipelineHandle pipeline(int textured, IndexType indices) {
        PipelineDesc p;
        p.shader = shaders_[textured];
        p.stride = sizeof(Vertex);
        p.attrCount = 2 + textured;
        p.attrs[0] = {0, VertexFormat::Float4, 0};
        p.attrs[1] = {1, VertexFormat::Float4, 16};
        p.attrs[2] = {2, VertexFormat::Float2, 32};
        p.blend = below(2) ? BlendMode::Alpha : BlendMode::Opaque;
        p.cull = CullMode(below(3));
        p.depthTest = below(2) != 0;
        p.depthWrite = below(2) != 0;
        p.colorWrite = below(5) != 0;
        p.indexType = indices;
        return device_->createPipeline(p);
    }

    std::vector<Vertex> triangles() {
        const int kind = below(4);   // flat, in perspective, partly behind the eye, with corners on pixels
        std::vector<Vertex> list(size_t(3 * (1 + below(6))));
        for (Vertex& v : list) {
            float w = 1;
            if (kind == 1) w = between(0.1f, 2);
            if (kind == 2) w = between(-0.5f, 2);
            for (int k = 0; k < 2; ++k) v.clip[k] = kind == 3 ? float(below(9) - 4) / 4 : between(-1.6f, 1.6f) * w;
            v.clip[2] = between(-1.1f, 1.1f) * w;
            v.clip[3] = w;
            for (float& c : v.color) c = between(-0.1f, 1.1f);
            for (float& c : v.uv) c = between(-2, 2);
            if (below(200) == 0) v.clip[below(4)] = INFINITY;
            if (below(200) == 0) v.uv[1] = NAN;
        }
        return list;
    }

    void draw(int width, int height, TextureHandle texture) {
        const std::vector<Vertex> list = triangles();
        const int n = int(list.size());
        const BufferHandle vertices = device_->createBuffer({BufferType::Vertex, Usage::Dynamic, list.size() * sizeof(Vertex), list.data()});
        if (below(3) == 0) device_->updateBuffer(vertices, list.data(), sizeof(Vertex), sizeof(Vertex) * list.size() - size_t(20 * below(2)));
        const IndexType kind = IndexType(below(3));
        std::vector<uint8_t> numbers;
        for (int i = 0; i < n; ++i) {
            const int beyond = below(30) == 0;
            const uint32_t v = uint32_t(below(n + beyond));
            const uint8_t bytes[4] = {uint8_t(v), uint8_t(v >> 8), 0, 0};
            numbers.insert(numbers.end(), bytes, bytes + (kind == IndexType::UInt16 ? 2 : 4));
        }
        const BufferHandle indices = device_->createBuffer({BufferType::Index, Usage::Immutable, numbers.size(), numbers.data()});
        const PipelineHandle made = pipeline(below(2), kind);
        device_->setPipeline(made);
        device_->setVertexBuffer(vertices, below(9) == 0 ? 4 : 0);
        device_->setIndexBuffer(indices, 0);
        device_->setTexture(0, texture);
        if (below(3) == 0) {
            const Rect r{below(width) - 3, below(height) - 2, below(width + 5), 1 + below(height)};
            device_->setScissor(r);
        }
        if (below(4) == 0) {
            const Rect r{below(20) - 10, below(9) - 4, width + below(9) - 4, height};
            device_->setViewport(r);
        }
        if (kind == IndexType::None) {
            device_->draw(uint32_t(n), uint32_t(below(20) == 0));
        } else {
            const int less = below(5) == 0 ? below(2) : 0;
            device_->drawIndexed(uint32_t(n - less), 0, below(9) == 0);
        }
        device_->destroyBuffer(vertices);
        device_->destroyBuffer(indices);
        device_->destroyPipeline(made);
        note(device_->lastError().data(), device_->lastError().size());
    }

    void frame() {
        TextureDesc size;
        size.width = 1 + below(97);
        size.height = 1 + below(61);
        size.renderTarget = true;
        const TextureHandle color = device_->createTexture(size);
        size.format = PixelFormat::Depth;
        const TextureHandle depth = device_->createTexture(size);

        TextureDesc image;
        image.width = 1 + below(9);
        image.height = 1 + below(7);
        image.repeat = below(2) != 0;
        image.filter = below(2) ? Filter::Linear : Filter::Nearest;
        uint32_t pixels[63];
        for (uint32_t& p : pixels) p = uint32_t(random_());
        image.data = pixels;
        const TextureHandle texture = device_->createTexture(image);
        if (image.width > 1) device_->updateTexture(texture, 1, 0, 1, image.height > 1 ? 2 : 1, pixels + 40, below(2) * 8);

        device_->beginFrame(size.width, size.height);
        PassDesc pass;
        for (float& c : pass.clearColor) c = between(-0.1f, 1.1f);
        pass.clearDepth = between(0.3f, 1);
        pass.clearColorEnabled = below(4) != 0;
        const int where = below(3);   // the window, a texture, a texture with depth
        if (where) pass.colorTarget = color;
        if (where == 2) pass.depthTarget = depth;
        device_->beginPass(pass);
        for (int i = 0; i < 6; ++i) draw(size.width, size.height, texture);
        device_->endPass();
        const auto see = [this](int width, int height, const std::vector<uint8_t>& picture) {
            note(&width, sizeof width);
            note(&height, sizeof height);
            note(picture.data(), picture.size());
        };
        if (where) device_->captureTexture(color, see);
        else device_->captureNextFrame(see);
        device_->endFrame();
        for (TextureHandle t : {color, depth, texture}) device_->destroyTexture(t);
    }

    std::mt19937 random_{5};
    std::unique_ptr<Device> device_ = createCpuDevice();
    ShaderHandle shaders_[2];
    uint64_t hash_ = 1469598103934665603ull;
};

} // namespace

int main() {
    const uint64_t hash = Work().run();
    if (hash == kOfTheCpp) return 0;
    std::printf("gfx_cpu: pictures or errors differ from those of the C++: %016llx\n", static_cast<unsigned long long>(hash));
    return 1;
}
