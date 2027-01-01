// The Direct3D 11 and 9 device of Windows as a gfx::Device, and its bare target, for C++. All of the work is Fledge code
// (direct3d/calls.fdg); here are only the arguments and the callbacks of the user, until their callers move too.
#include "engine/gfx/Gfx.h"
#include "engine/gfx/GpuPreference.h"
#include "engine/gfx/d3d/Direct3D.h"
#include "engine/gfx/fledge/Commands.h"
#include "engine/gfx/d3d/fledge/generated/nemi_d3d_fdg.h"
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <utility>

namespace nemi::gfx {
namespace {

thread_local int liveBackends = 0;

// The backend; `error` keeps what went wrong last.
class Direct3D {
public:
    std::string error;

    Direct3D(Direct3DVersion version, int width, int height, void* window, bool warp) {
        // A mistake in the Fledge code, such as an index outside its array: the operation gives 0.
        static std::once_flag once;
        std::call_once(once, [] {
            nemi_d3d_fdg_on_error([](void*, const char* json) { std::fprintf(stderr, "[gfx] Direct3D: %s\n", json); }, nullptr);
        });
        call_ = nemi_d3d_fdg_open({[](void* self, fl_str s) { static_cast<Direct3D*>(self)->error.assign(s.ptr, size_t(s.len)); }, this},
                                  version == Direct3DVersion::D3D11, width, height, window, warp, int(gpuPreference()));
        nemi_d3d_fdg_keep();
        ++liveBackends;
        works_ = call_.fn && op(D3dOp_SIZE);
    }
    ~Direct3D() {
        if (works_) op(D3dOp_CLOSE);
        if (--liveBackends == 0) nemi_d3d_fdg_thread_end();
    }
    Direct3D(const Direct3D&) = delete;
    Direct3D& operator=(const Direct3D&) = delete;

    bool works() const { return works_; }
    int64_t op(int what, int64_t x = 0, int64_t y = 0, void* p = nullptr) const { return call_.fn(call_.ctx, what, x, y, p); }
    bool attach(void* window) { return op(D3dOp_TARGET_ATTACH, IsWindow(static_cast<HWND>(window)) != FALSE, 0, window) != 0; }

private:
    decltype(nemi_d3d_fdg_open({}, false, 0, 0, nullptr, false, 0)) call_{};
    bool works_ = false;
};

class WindowsDevice final : public Device {
public:
    WindowsDevice(Direct3DVersion version, int width, int height, void* window, bool warp)
        : backend_(version, width, height, window, warp),
          identity_{version == Direct3DVersion::D3D11 ? Backend::Direct3D11 : Backend::Direct3D9, true, true,
                    version == Direct3DVersion::D3D11 ? "Direct3D 11" : "Direct3D 9"} {}
    bool start(bool present, void* window) { return backend_.works() && direct(D3dOp_START) && (!present || backend_.attach(window)); }

    const DeviceInfo& info() const override { return identity_; }
    const std::string& lastError() const override {
        play();
        return backend_.error;
    }
    bool supports(PixelFormat f) const override { return f == PixelFormat::RGBA8; }

    TextureHandle createTexture(const TextureDesc& d) override {
        if (validateTextureDesc(d) != TextureDescError::None || d.format != PixelFormat::RGBA8 || d.dimension != TextureDimension::Texture2D ||
            d.renderTarget || d.mipmaps || d.mipLevels > 1 || d.levelCount || d.sampleCount != 1 || d.storage || d.width > 8192 || d.height > 8192) {
            backend_.error = "Direct3D requires a single-level sampled RGBA8 image";
            return {};
        }
        Row row(d.width, d.height, d.filter == Filter::Linear, d.repeat, d.data);
        return {uint32_t(direct(D3dOp_CREATE_TEXTURE, 0, 0, row.data()))};
    }
    bool textureInfo(TextureHandle h, TextureInfo& info) const override {
        Row<2> row;
        if (!direct(D3dOp_TEXTURE_INFO, h.id, 0, row.data())) return false;
        info = {int(row[0]), int(row[1]), PixelFormat::RGBA8};
        return true;
    }
    void updateTexture(TextureHandle h, int x, int y, int w, int ht, const void* data, int pitch) override {
        Row row(x, y, w, ht, data, pitch);
        direct(D3dOp_UPDATE_TEXTURE, h.id, 0, row.data());
    }
    void destroyTexture(TextureHandle h) override { direct(D3dOp_DESTROY_TEXTURE, h.id); }
    void setTexture(int slot, TextureHandle h) override { list_.texture(send(), Texture, slot, h.id); }

    BufferHandle createBuffer(const BufferDesc& d) override {
        Row row(d.data, d.usage == Usage::Dynamic);
        const int kind = d.type == BufferType::Vertex ? 0 : d.type == BufferType::Index ? 1 : 2;
        return {uint32_t(direct(D3dOp_CREATE_BUFFER, kind, int64_t(d.size), row.data()))};
    }
    void updateBuffer(BufferHandle h, const void* data, size_t size, size_t offset) override {
        if (data && size <= Commands::kSmall && offset <= INT32_MAX) return list_.data(send(), Update, h.id, data, size, int64_t(offset));
        Row row(data, size);
        direct(D3dOp_UPDATE_BUFFER, h.id, int64_t(offset), row.data());
    }
    void destroyBuffer(BufferHandle h) override { direct(D3dOp_DESTROY_BUFFER, h.id); }

    ShaderHandle createShader(const ShaderDesc& d) override {
        const char* source = identity_.backend == Backend::Direct3D11 ? d.hlsl11 : d.hlsl9;
        if (!source || d.textureSlots < 0 || d.textureSlots > 16) {
            backend_.error = "missing native Direct3D shader or invalid texture count";
            return {};
        }
        Row row(source, std::strlen(source), d.label);
        return {uint32_t(direct(D3dOp_CREATE_SHADER, 0, 0, row.data()))};
    }
    void destroyShader(ShaderHandle h) override { direct(D3dOp_DESTROY_SHADER, h.id); }
    PipelineHandle createPipeline(const PipelineDesc& d) override {
        if (d.depthAlwaysWrite) {
            backend_.error = "depth atlas overwrite unsupported";
            return {};
        }
        if (d.attrCount < 1 || d.attrCount > 8 || d.colorFormat != PixelFormat::RGBA8 || d.colorAttachmentCount != 1 || d.sampleCount != 1 ||
            d.depthOnly || d.vertexPerInstance || d.depthBiasConstant || d.depthBiasSlope ||
            (d.blend != BlendMode::Opaque && d.blend != BlendMode::Alpha)) {
            backend_.error = "unsupported Direct3D pipeline layout";
            return {};
        }
        Row<34> row(d.shader.id, d.attrCount, d.stride, d.cull == CullMode::None ? 0 : d.cull == CullMode::Back ? 1 : 2,
                    d.primitive == Primitive::Triangles, d.indexType == IndexType::None ? 0 : d.indexType == IndexType::UInt16 ? 2 : 4,
                    d.depthTest, d.depthWrite, d.colorWrite, d.blend == BlendMode::Alpha);
        size_t at = 10;
        for (int i = 0; i < d.attrCount; ++i) {
            row.put(at, d.attrs[i].location);
            row.put(at, int(d.attrs[i].format));
            row.put(at, d.attrs[i].offset);
        }
        return {uint32_t(direct(D3dOp_CREATE_PIPELINE, 0, 0, row.data()))};
    }
    void destroyPipeline(PipelineHandle h) override { direct(D3dOp_DESTROY_PIPELINE, h.id); }

    void beginFrame(int w, int h) override {
        if (!open_ && w == fbW_ && h == fbH_) {   // nothing to make, so nothing to go wrong
            list_.act(send(), BeginFrame, 0, pair(w, h));
            open_ = true;
        } else if (direct(D3dOp_BEGIN_FRAME, w, h)) {
            fbW_ = w;
            fbH_ = h;
            open_ = true;
        }
    }
    void endFrame() override {
        if (!capture_) {
            int64_t ended = 0;
            bool sent = false;
            list_.play([&](int64_t n, void* cells) { sent = true; ended = backend_.op(D3dOp_END_FRAME, n, 0, cells); });
            if (!sent) ended = backend_.op(D3dOp_END_FRAME);
            if (ended) open_ = false;
            return;
        }
        const int64_t size = direct(D3dOp_SIZE);
        const int width = int(uint32_t(size)), height = int(size >> 32);
        std::vector<uint8_t> rgba(size_t(width) * size_t(height) * 4);
        const int64_t ended = backend_.op(D3dOp_END_FRAME, 0, Row<1>::cell(rgba.data()));
        if (!ended) return;   // the frame goes on, and the picture is still wanted
        open_ = false;
        const CaptureFn done = std::exchange(capture_, {});
        if (ended > 1) done(width, height, std::move(rgba));
        else done(0, 0, {});
    }
    void captureNextFrame(CaptureFn cb) override { capture_ = std::move(cb); }
    void beginPass(const PassDesc& d) override {
        if (d.colorTarget.valid() || d.depthTarget.valid()) {
            backend_.error = "invalid Direct3D screen pass";
            return;
        }
        Row row(d.clearColorEnabled, d.clearDepthEnabled, 0, 0, d.clearDepth);
        std::memcpy(static_cast<char*>(row.data()) + 16, d.clearColor, 16);
        list_.data(send(), Begin, 0, row.data(), sizeof(row));
    }
    void endPass() override { list_.act(send(), End, 0); }
    int64_t* commandList() override { return list_.shared(Commands::kAll & ~(1 << DrawIndexed)); }   // it looks at the instances
    void setViewport(const Rect& r) override { list_.add(send(), Viewport, 0, pair(r.x, r.y), pair(r.w, r.h)); }
    void setScissor(const Rect& r) override { list_.add(send(), Scissor, 0, pair(r.x, r.y), pair(r.w, r.h)); }
    void setPipeline(PipelineHandle h) override { list_.add(send(), Pipeline, h.id); }
    void setVertexBuffer(BufferHandle h, size_t offset) override { list_.add(send(), Vertices, h.id, int64_t(offset)); }
    void setIndexBuffer(BufferHandle h, size_t offset) override { list_.add(send(), Indices, h.id, int64_t(offset)); }
    void setUniforms(int slot, const void* data, size_t bytes) override {
        list_.uniforms(send(), Uniforms, slot, bytes > 4096 ? nullptr : data, bytes > 4096 ? 0 : bytes);   // too many are refused
    }
    void draw(uint32_t n, uint32_t first) override { list_.act(send(), Draw, n, first); }
    void drawIndexed(uint32_t n, uint32_t first, int32_t base, uint32_t instances) override {
        if (!instances) return;
        if (instances != 1) {
            backend_.error = "Direct3D instancing unavailable";
            return;
        }
        list_.act(send(), DrawIndexed, n, first, base);
    }

private:
    enum Command { Pipeline, Texture, Uniforms, Vertices, Indices, Draw, DrawIndexed, Viewport = 8, Scissor, Begin, End, Update, BeginFrame };   // draw.fdg
    struct Send {
        const Direct3D& backend;
        void operator()(int64_t n, void* cells) const { backend.op(D3dOp_PLAY, n, 0, cells); }
    };
    Send send() const { return {backend_}; }
    void play() const { list_.play(send()); }
    int64_t direct(int what, int64_t x = 0, int64_t y = 0, void* p = nullptr) const {
        play();
        return backend_.op(what, x, y, p);
    }

    mutable Commands list_;
    Direct3D backend_;
    DeviceInfo identity_;
    CaptureFn capture_;
    bool open_ = false;   // a frame is
};

class WindowsTarget final : public Direct3DTarget {
public:
    WindowsTarget(Direct3DVersion version, int width, int height, void* window, bool warp)
        : backend_(version, width, height, window, warp), modern_(version == Direct3DVersion::D3D11) {}
    bool works() const { return backend_.works(); }
    const std::string& error() const { return backend_.error; }

    bool begin(const std::array<float, 4>& clear, std::string& error) override { return tell(D3dOp_TARGET_BEGIN, error, 0, 0, given(clear.data())); }
    bool beginLoad(std::string& error) override { return tell(D3dOp_TARGET_LOAD, error); }
    bool end(std::string& error) override { return tell(D3dOp_TARGET_END, error); }
    bool resize(int width, int height, std::string& error) override { return tell(D3dOp_TARGET_RESIZE, error, width, height, nullptr, false); }
    bool attachWindow(void* window, std::string& error) override {
        const bool done = backend_.attach(window);
        if (!done) error = backend_.error;
        return done;
    }
    bool present(std::string& error) override { return tell(D3dOp_TARGET_PRESENT, error, 0, 0, nullptr, false); }
    bool readRgba(std::vector<uint8_t>& pixels, std::string& error) override {
        const int64_t size = backend_.op(D3dOp_SIZE);
        std::vector<uint8_t> result(size_t(uint32_t(size)) * size_t(size >> 32) * 4);
        if (!tell(D3dOp_TARGET_READ, error, 0, 0, result.data())) return false;
        pixels.swap(result);
        return true;
    }
    ID3D11Device* device11() const override { return modern_ ? native<ID3D11Device>(D3dOp_DEVICE) : nullptr; }
    ID3D11DeviceContext* context11() const override { return modern_ ? native<ID3D11DeviceContext>(D3dOp_CONTEXT) : nullptr; }
    IDirect3DDevice9* device9() const override { return modern_ ? nullptr : native<IDirect3DDevice9>(D3dOp_DEVICE); }

private:
    template<class T> T* native(int what) const {
        void* p = nullptr;
        backend_.op(what, 0, 0, &p);
        return static_cast<T*>(p);
    }
    bool tell(int what, std::string& error, int64_t x = 0, int64_t y = 0, void* p = nullptr, bool clear = true) {
        const bool done = backend_.op(what, x, y, p) != 0;
        if (!done) error = backend_.error;
        else if (clear) error.clear();
        return done;
    }

    Direct3D backend_;
    bool modern_;
};

std::unique_ptr<Device> makeDevice(Direct3DVersion version, int width, int height, void* window, bool warp, bool present, std::string& error) {
    auto device = std::make_unique<WindowsDevice>(version, width, height, window, warp);
    if (device->start(present, window)) return device;
    error = device->lastError();
    return {};
}

} // namespace

std::unique_ptr<Direct3DTarget> createDirect3DTarget(Direct3DVersion version, int width, int height, void* window, bool warp, std::string& error) {
    error.clear();
    auto target = std::make_unique<WindowsTarget>(version, width, height, window, warp);
    if (target->works()) return target;
    error = target->error();
    return {};
}
std::unique_ptr<Device> createDirect3DDevice(Direct3DVersion version, int width, int height, void* window, bool warp, std::string& error) {
    return makeDevice(version, width, height, window, warp, false, error);
}
std::unique_ptr<Device> createDirect3DWindowDevice(Direct3DVersion version, int width, int height, void* window, bool warp, std::string& error) {
    return makeDevice(version, width, height, window, warp, true, error);
}

} // namespace nemi::gfx
