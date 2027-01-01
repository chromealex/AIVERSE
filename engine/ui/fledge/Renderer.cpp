// What RmlUi asks its renderer for goes to engine/fledge/ui_paint.fdg.
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#include "engine/render/shaders/generated/ui_draw.h"
#include "engine/ui/UiInternal.h"
#ifdef __ANDROID__
#include "engine/gfx/StartupImage.h"
#include <cstdio>
#include <unordered_map>
#endif
#include "stb_image.h"
#include <RmlUi/Core/Core.h>
#include <RmlUi/Core/FileInterface.h>
#include <RmlUi/Core/Log.h>

namespace nemi::ui {
using namespace fledge::detail;

static_assert(sizeof(Rml::Vertex) == 20 && offsetof(Rml::Vertex, colour) == 8 && offsetof(Rml::Vertex, tex_coord) == 12);

struct UiRenderer::State {
    explicit State(gfx::Device& device) : door(device) {
        namespace plain = render::ui_draw::plain;
        namespace light = render::ui_draw::light;
        fl_str texts[]{given(plain::kVertex), given(plain::kFragment), given(plain::kMetal), given(light::kVertex), given(light::kFragment), given(light::kMetal)};
        const InMemory inside(memory);
        painter = nemi_fdg_ui_painter(door.door(), {texts, 6});
    }
    ~State() { nemi_fdg_memory_free(memory); }
    gfx::DeviceDoor door;
#ifdef __ANDROID__
    std::unordered_map<Rml::TextureHandle, std::shared_ptr<gfx::StartupImage>> splashes;
#endif
    fl_memory* memory = nemi_fdg_memory_new(0);
    decltype(nemi_fdg_ui_painter({}, {})) painter{};
};

namespace {
int64_t pair(int low, int high) { return int64_t(uint64_t(uint32_t(low)) | uint64_t(uint32_t(high)) << 32); }
std::span<const unsigned char> bytes(std::string_view s) { return {reinterpret_cast<const unsigned char*>(s.data()), s.size()}; }
template<class T> std::span<const unsigned char> bytes(Rml::Span<const T> s) { return {reinterpret_cast<const unsigned char*>(s.data()), s.size() * sizeof(T)}; }
} // namespace

UiRenderer::UiRenderer() = default;
UiRenderer::~UiRenderer() = default;

int64_t UiRenderer::call(int what, int64_t a, int64_t b, std::span<float> numbers, std::span<const unsigned char> data) const {
    if (!state_) return 0;
    const InMemory inside(state_->memory);
    return state_->painter.fn(state_->painter.ctx, PaintDo(what), a, b, numbers.data(), int32_t(numbers.size()), const_cast<unsigned char*>(data.data()), int32_t(data.size()));
}

bool UiRenderer::init(gfx::Device& dev) {
    state_ = std::make_unique<State>(dev);
    if (call(PaintDo_IS_READY)) return true;
    Rml::Log::Message(Rml::Log::LT_ERROR, "ui shader: %s", dev.lastError().c_str());
    return false;
}
void UiRenderer::shutdown() {
    call(PaintDo_CLOSE);
    state_.reset();
}
bool UiRenderer::setLinear(bool on) {
    if (!state_) return !on;
    const int64_t r = call(PaintDo_LIGHT, on);
    if (r < 0) Rml::Log::Message(Rml::Log::LT_ERROR, "ui linear shader: %s", state_->door.device().lastError().c_str());
    return r > 0;
}
bool UiRenderer::linear() const { return call(PaintDo_IS_LIGHT) != 0; }
uint32_t UiRenderer::draws() const { return uint32_t(call(PaintDo_DRAWS)); }

void UiRenderer::beginFrame(int fbW, int fbH) {
    call(PaintDo_BEGIN, fbW, fbH);
    hasTransform_ = false;
#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
    if (markupCoverage_) {
        const auto& f = markupCoverage_->frame;
        markupCoverage_->recorded = fbW > 0 && fbH > 0 && f.width == uint32_t(fbW) && f.height == uint32_t(fbH) && f.serial == state_->door.device().frameSerial();
    }
#endif
}

void UiRenderer::setDynamicTexture(const std::string& name, gfx::TextureHandle tex, int w, int h, bool renderTarget) {
    call(PaintDo_SHARE, tex.id, pair(w, renderTarget ? h | INT32_MIN : h), {}, bytes(name));
}
bool UiRenderer::usesDynamicTexture(const std::string& name) const { return call(PaintDo_SHOWS, 0, 0, {}, bytes(name)) != 0; }

Rml::CompiledGeometryHandle UiRenderer::CompileGeometry(Rml::Span<const Rml::Vertex> vertices, Rml::Span<const int> indices) {
    const std::span corners(reinterpret_cast<float*>(const_cast<Rml::Vertex*>(vertices.data())), vertices.size() * 5);
    return Rml::CompiledGeometryHandle(call(PaintDo_ADD, 0, 0, corners, bytes(indices)));
}
void UiRenderer::RenderGeometry(Rml::CompiledGeometryHandle geometry, Rml::Vector2f translation, Rml::TextureHandle texture) {
    float at[6]{translation.x, translation.y};   // then the bounds of what was drawn
    if (!call(PaintDo_SHOW, int64_t(geometry), int64_t(texture), at)) return;
#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
    if (markupCoverage_ && markupCoverage_->recorded) markupCoverage_->add(at[2], at[3], at[4], at[5], hasTransform_);
#endif
}
void UiRenderer::ReleaseGeometry(Rml::CompiledGeometryHandle geometry) { call(PaintDo_DROP, int64_t(geometry)); }

Rml::TextureHandle UiRenderer::LoadTexture(Rml::Vector2i& dims, const Rml::String& source) {
#ifdef __ANDROID__
    if (state_) {
        const auto path = source.rfind("engine/ui/", 0) == 0 ? source.substr(7) : source;
        if (auto image = gfx::StartupImage::find(state_->door.device(), path)) {
            const auto handle = Rml::TextureHandle(call(PaintDo_LOAD_SPLASH, image->texture.id));
            if (!handle) return 0;
            dims = {image->width, image->height};
            state_->splashes.emplace(handle, std::move(image));
            std::printf("[startup] reused splash texture %dx%d\n", dims.x, dims.y);
            return handle;
        }
    }
#endif
    if (!source.empty() && source[0] == '#') {
        const int64_t r = call(PaintDo_LOAD_SHARED, 0, 0, {}, bytes(std::string_view(source).substr(1)));
        dims = {int(r >> 32 & 65535), int(r >> 48)};
        return Rml::TextureHandle(uint32_t(r));
    }
    std::vector<unsigned char> rgba;
    std::string file;
    if (Rml::GetFileInterface()->LoadFile(source, file) && !file.empty()) {
        int n = 0;
        unsigned char* px = stbi_load_from_memory(reinterpret_cast<const unsigned char*>(file.data()), int(file.size()), &dims.x, &dims.y, &n, 4);
        if (!px) { Rml::Log::Message(Rml::Log::LT_WARNING, "ui: cannot decode image '%s'", source.c_str()); return 0; }
        rgba.assign(px, px + size_t(dims.x) * size_t(dims.y) * 4);
        stbi_image_free(px);
    } else {
        // Not a plain file: maybe packed into a texture atlas (same engine/ui <-> ui lookup as files).
        const auto places = uiPlaces(source);
        if (!imageSource_ || std::ranges::none_of(places, [&](const auto& path) { return imageSource_(path, dims.x, dims.y, rgba); }) ||
            size_t(dims.x) * size_t(dims.y) * 4 != rgba.size())
            return 0;
    }
    return Rml::TextureHandle(call(PaintDo_LOAD_PICTURE, dims.x, dims.y, {}, rgba));
}
Rml::TextureHandle UiRenderer::GenerateTexture(Rml::Span<const Rml::byte> source, Rml::Vector2i dims) {
    return Rml::TextureHandle(call(PaintDo_LOAD_POINTS, dims.x, dims.y, {}, bytes(source)));
}
void UiRenderer::ReleaseTexture(Rml::TextureHandle texture) {
    call(PaintDo_DROP_TEXTURE, int64_t(texture));
#ifdef __ANDROID__
    if (state_) state_->splashes.erase(texture);
#endif
}

void UiRenderer::EnableScissorRegion(bool enable) { call(PaintDo_CLIP, enable); }
void UiRenderer::SetScissorRegion(Rml::Rectanglei r) { call(PaintDo_SET_CLIP, pair(r.Left(), r.Top()), pair(r.Right(), r.Bottom())); }
void UiRenderer::EnableClipMask(bool enable) { call(PaintDo_MASK, enable); }
void UiRenderer::RenderToClipMask(Rml::ClipMaskOperation op, Rml::CompiledGeometryHandle geometry, Rml::Vector2f translation) {
    float at[2]{translation.x, translation.y};
    if (op != Rml::ClipMaskOperation::SetInverse) call(PaintDo_ADD_MASK, int64_t(geometry), op == Rml::ClipMaskOperation::Intersect, at);
}
void UiRenderer::SetTransform(const Rml::Matrix4f* t) {
    hasTransform_ = t != nullptr;
    call(PaintDo_TURN, 0, 0, t ? std::span(const_cast<float*>(t->data()), 16) : std::span<float>{});   // column after column
}

} // namespace nemi::ui
