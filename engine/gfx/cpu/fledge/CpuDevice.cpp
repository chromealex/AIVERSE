// The device without a GPU as a gfx::Device for C++. It is written in Fledge (cpu_device.fdg); here are only the arguments
// and the checks of descriptions that all backends share, until their callers move too.
#include "engine/gfx/Gfx.h"
#include "engine/gfx/fledge/Arguments.h"
#include "engine/gfx/cpu/fledge/generated/nemi_cpu_fdg.h"
#include <cstdio>
#include <unordered_map>
#include <utility>

namespace nemi::gfx {
namespace {

thread_local int liveDevices = 0;

class CpuDevice final : public Device {
public:
    CpuDevice() {
        // A mistake in the Fledge code, such as an index outside its array: the operation gives 0.
        nemi_cpu_fdg_on_error([](void*, const char* json) { std::fprintf(stderr, "[gfx] CPU: %s\n", json); }, nullptr);
        call_ = nemi_cpu_fdg_open({[](void* to, fl_str why) { static_cast<CpuDevice*>(to)->error_.assign(why.ptr, size_t(why.len)); }, this});
        nemi_cpu_fdg_keep();
        ++liveDevices;
    }
    ~CpuDevice() override {
        op(CpuOp_CLOSE);
        if (--liveDevices == 0) nemi_cpu_fdg_thread_end();
    }
    const DeviceInfo& info() const override { return info_; }
    const std::string& lastError() const override { return error_; }
    bool supports(PixelFormat f) const override { return f == PixelFormat::RGBA8 || f == PixelFormat::Depth; }

    BufferHandle createBuffer(const BufferDesc& d) override {
        if (!d.size || (d.type != BufferType::Vertex && d.type != BufferType::Index)) return {no("CPU device requires a nonempty vertex or index buffer")};
        Row row(d.data);
        return {uint32_t(op(CpuOp_BUFFER, int(d.type == BufferType::Index) | int(d.usage == Usage::Dynamic) << 1, int64_t(d.size), row.data()))};
    }
    void updateBuffer(BufferHandle h, const void* data, size_t size, size_t offset) override {
        Row row(offset, data);
        op(CpuOp_UPDATE_BUFFER, h.id, int64_t(size), row.data());
    }
    void destroyBuffer(BufferHandle h) override { op(CpuOp_DROP_BUFFER, h.id); }

    TextureHandle createTexture(const TextureDesc& d) override {
        if (validateTextureDesc(d) != TextureDescError::None || !supports(d.format) || (d.format == PixelFormat::Depth && !d.renderTarget) ||
            d.dimension != TextureDimension::Texture2D || d.depth != 1 || d.arrayLayers != 1 || d.sampleCount != 1 || d.mipLevels > 1 ||
            d.levelCount || d.storage || d.mipmaps || d.compare)
            return {no("CPU device requires a single-level RGBA8 image or depth attachment")};
        Row row(d.format == PixelFormat::Depth, d.renderTarget, d.repeat, d.filter == Filter::Nearest, d.data);
        return {uint32_t(op(CpuOp_TEXTURE, d.width, d.height, row.data()))};
    }
    void updateTexture(TextureHandle h, int x, int y, int w, int ht, const void* data, int pitch) override {
        Row row(x, y, w, ht, data);
        op(CpuOp_UPDATE_TEXTURE, h.id, pitch, row.data());
    }
    void destroyTexture(TextureHandle h) override { op(CpuOp_DROP_TEXTURE, h.id); }
    bool textureInfo(TextureHandle h, TextureInfo& out) const override {
        Row<3> row;
        if (!op(CpuOp_TEXTURE_INFO, h.id, 0, row.data())) return false;
        out = {int(row[0]), int(row[1]), row[2] ? PixelFormat::Depth : PixelFormat::RGBA8};
        return true;
    }

    ShaderHandle createShader(const ShaderDesc& d) override {
        const bool textured = d.cpu == CpuShader::ClipColorTexture;
        if ((!textured && d.cpu != CpuShader::ClipColor) || d.textureSlots != int(textured)) return {no("missing native CPU shader implementation")};
        const uint32_t id = uint32_t(op(CpuOp_SHADER, textured));
        shaders_[id] = textured;
        return {id};
    }
    void destroyShader(ShaderHandle h) override {
        shaders_.erase(h.id);
        op(CpuOp_DROP_SHADER, h.id);
    }
    PipelineHandle createPipeline(const PipelineDesc& d) override {
        if (d.depthAlwaysWrite) return {no("depth atlas overwrite unsupported")};
        const auto shader = shaders_.find(d.shader.id);
        const bool textured = shader != shaders_.end() && shader->second;
        const auto fits = [&](int i, VertexFormat f, uint32_t bytes) {
            return d.attrs[i].location == uint32_t(i) && d.attrs[i].format == f && uint32_t(d.stride) >= bytes && uint32_t(d.attrs[i].offset) <= uint32_t(d.stride) - bytes;
        };
        if (shader == shaders_.end() || d.primitive != Primitive::Triangles || d.attrCount != (textured ? 3 : 2) || !fits(0, VertexFormat::Float4, 16) ||
            !fits(1, VertexFormat::Float4, 16) || (textured && !fits(2, VertexFormat::Float2, 8)) || d.depthOnly || d.vertexPerInstance ||
            d.colorFormat != PixelFormat::RGBA8 || d.colorAttachmentCount != 1 || d.sampleCount != 1 || d.depthBiasConstant || d.depthBiasSlope ||
            (d.blend != BlendMode::Opaque && d.blend != BlendMode::Alpha))
            return {no("unsupported CPU triangle pipeline")};
        const int index = d.indexType == IndexType::None ? 0 : d.indexType == IndexType::UInt16 ? 2 : 4;
        Row row(d.attrs[0].offset, d.attrs[1].offset, textured ? d.attrs[2].offset : 0, index, d.depthTest, d.depthWrite, d.colorWrite,
                d.blend == BlendMode::Alpha, d.cull == CullMode::Back ? 1 : d.cull == CullMode::Front ? 2 : 0);
        return {uint32_t(op(CpuOp_PIPELINE, d.shader.id, d.stride, row.data()))};
    }
    void destroyPipeline(PipelineHandle h) override { op(CpuOp_DROP_PIPELINE, h.id); }

    void beginFrame(int w, int h) override {
        if (!op(CpuOp_BEGIN_FRAME, w, h)) return;
        fbW_ = w;
        fbH_ = h;
    }
    void endFrame() override {
        if (!op(CpuOp_END_FRAME)) return;
        if (const auto fn = std::exchange(capture_, {})) read({}, fbW_, fbH_, fn);
    }
    void captureNextFrame(CaptureFn fn) override { capture_ = std::move(fn); }
    bool captureTexture(TextureHandle h, CaptureFn fn) override {
        TextureInfo t;
        return fn && h.valid() && textureInfo(h, t) && t.format == PixelFormat::RGBA8 && read(h, t.width, t.height, fn);
    }
    void beginPass(const PassDesc& d) override {
        Row row(d.clearColorEnabled, d.clearDepthEnabled, d.clearDepth, d.clearColor[0], d.clearColor[1], d.clearColor[2], d.clearColor[3]);
        if (!op(CpuOp_BEGIN_PASS, d.colorTarget.id, d.depthTarget.id, row.data())) return;
        now_[Pipeline] = now_[View] = now_[Scissor + 2] = 0;
    }
    void endPass() override { op(CpuOp_END_PASS); }
    void setViewport(const Rect& r) override {
        now_[View] = 1;
        rect(View + 1, r);
    }
    void setScissor(const Rect& r) override { rect(Scissor, r); }
    void setPipeline(PipelineHandle h) override { now_[Pipeline] = h.id; }
    void setVertexBuffer(BufferHandle h, size_t offset) override {
        now_[Vertices] = h.id;
        now_[Vertices + 1] = int64_t(offset);
    }
    void setIndexBuffer(BufferHandle h, size_t offset) override {
        now_[Indices] = h.id;
        now_[Indices + 1] = int64_t(offset);
    }
    void setTexture(int slot, TextureHandle h) override { op(CpuOp_USE_TEXTURE, slot, h.id); }
    void setUniforms(int, const void*, size_t) override { no("clip/color CPU shader has no uniforms"); }
    void draw(uint32_t count, uint32_t first) override { draw(count, first, 0, false); }
    void drawIndexed(uint32_t count, uint32_t first, int32_t base, uint32_t instances) override {
        if (instances > 1) no("CPU pipeline does not support instancing");
        if (instances == 1) draw(count, first, base, true);
    }

private:
    enum Place { Base = 0, Pipeline = 2, Vertices = 3, Indices = 5, View = 7, Scissor = 12, Places = 16 };   // of cpu_device.fdg
    int64_t op(CpuOp what, int64_t a = 0, int64_t b = 0, void* p = nullptr) const { return call_.fn(call_.ctx, what, a, b, p); }
    uint32_t no(const char* why) {
        error_ = why;
        return 0;
    }
    void rect(int at, const Rect& r) {
        now_[at] = r.x;
        now_[at + 1] = r.y;
        now_[at + 2] = r.w;
        now_[at + 3] = r.h;
    }
    void draw(uint32_t count, uint32_t first, int32_t base, bool indexed) {
        now_[Base] = base;
        now_[Base + 1] = indexed;
        op(CpuOp_DRAW, count, first, now_);
    }
    bool read(TextureHandle h, int w, int height, const CaptureFn& fn) {
        std::vector<uint8_t> pixels = std::move(pixels_);   // `fn` may ask for another picture
        pixels.resize(size_t(w) * size_t(height) * 4);
        if (!op(CpuOp_READ, h.id, 0, pixels.data())) return false;
        fn(w, height, pixels);
        pixels_ = std::move(pixels);
        return true;
    }

    int64_t now_[Places]{};   // what the next draw uses
    DeviceInfo info_{Backend::Cpu, false, true, "Nemi CPU"};
    std::string error_;
    std::unordered_map<uint32_t, bool> shaders_;   // has a texture
    CaptureFn capture_;
    std::vector<uint8_t> pixels_;   // of the last picture, its memory for the next
    decltype(nemi_cpu_fdg_open({})) call_{};
};

} // namespace

std::unique_ptr<Device> createCpuDevice() { return std::make_unique<CpuDevice>(); }

} // namespace nemi::gfx
