// Hands over to flat_draw.fdg.
#include "engine/render/FlatDraw.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#include "engine/platform/Platform.h"
#include "engine/render/shaders/generated/flat_draw.h"
#include <algorithm>
#include <cmath>

namespace nemi::render {
using namespace fledge::detail;

struct FlatDraw::State {
    gfx::DeviceDoor door;
    fl_memory* memory = nemi_fdg_memory_new(0);
    decltype(nemi_fdg_flat_draw({}, {}, {}, {}, {})) draw{};
    State(gfx::Device& device, const std::string& font, float size) : door(device) {
        const InMemory inside(memory);
        fl_str texts[]{given(flat_draw::kVertex), given(flat_draw::kFragment), given(flat_draw::kMetal)};
        draw = nemi_fdg_flat_draw(door.door(), {texts, 3}, {reinterpret_cast<uint8_t*>(const_cast<char*>(font.data())), int64_t(font.size())}, size, roomScale());
    }
    ~State() { nemi_fdg_memory_free(memory); }
};

float FlatDraw::roomScale() { return platform::isTouchDevice() ? 1.6f : 1.f; }

FlatDraw::FlatDraw() = default;
FlatDraw::~FlatDraw() = default;

int64_t FlatDraw::call(int what, uint32_t colour, int a, std::span<float> x, std::string_view bytes) {
    if (!state_) return 0;
    const InMemory inside(state_->memory);
    return state_->draw.fn(state_->draw.ctx, FlatDo(what), WindowDo_FRAME, colour, a, x.data(), int32_t(x.size()), const_cast<char*>(bytes.data()), int32_t(bytes.size()));
}

int64_t FlatDraw::window(int what, int a, std::span<float> x, std::string_view bytes, uint32_t colour) {
    if (!state_) return 0;
    const InMemory inside(state_->memory);
    return state_->draw.fn(state_->draw.ctx, FlatDo_WINDOW, WindowDo(what), colour, a, x.data(), int32_t(x.size()), const_cast<char*>(bytes.data()), int32_t(bytes.size()));
}

bool FlatDraw::init(gfx::Device& device, const char* fontPath, float fontSize) {
    std::string font;
    if (!fontPath || !platform::readContentFile(fontPath, font) || font.empty()) platform::readContentFile("engine/fonts/ui.ttf", font);
    fontSize_ = std::round(platform::isTouchDevice() ? fontSize * 1.4f : fontSize);
    state_ = std::make_unique<State>(device, font, fontSize_);
    return call(FlatDo_IS_READY, 0, 0, {}) != 0;
}
void FlatDraw::shutdown() {
    call(FlatDo_CLOSE, 0, 0, {});
    state_.reset();
}
void FlatDraw::newFrame() { newFrame(platform::windowWidth(), platform::windowHeight(), platform::dpiScale()); }
void FlatDraw::newFrame(float width, float height, float pixelsPerPoint) {
    width_ = width;
    height_ = height;
    float x[]{width, height, pixelsPerPoint};
    call(FlatDo_BEGIN, 0, 0, x);
}
void FlatDraw::render() { call(FlatDo_PAINT, 0, 0, {}); }

void FlatDraw::pushClip(float x0, float y0, float x1, float y1) { float x[]{x0, y0, x1, y1}; call(FlatDo_CLIP, 0, 0, x); }
void FlatDraw::popClip() { call(FlatDo_UNCLIP, 0, 0, {}); }
void FlatDraw::rect(float x0, float y0, float x1, float y1, uint32_t colour, float round) { float x[]{x0, y0, x1, y1, round}; call(FlatDo_RECT, colour, 0, x); }
void FlatDraw::frame(float x0, float y0, float x1, float y1, uint32_t colour, float round, float thick) {
    float x[]{x0, y0, x1, y1, round, thick};
    call(FlatDo_FRAME, colour, 0, x);
}
void FlatDraw::disc(float x, float y, float radius, uint32_t colour, int sides) { float n[]{x, y, radius}; call(FlatDo_DISC, colour, sides, n); }
void FlatDraw::circle(float x, float y, float radius, uint32_t colour, int sides, float thick) {
    float n[]{x, y, radius, thick};
    call(FlatDo_CIRCLE, colour, sides, n);
}
void FlatDraw::line(float x0, float y0, float x1, float y1, uint32_t colour, float thick) { float x[]{x0, y0, x1, y1, thick}; call(FlatDo_LINE, colour, 0, x); }
void FlatDraw::oval(float x, float y, float wide, float high, uint32_t colour, int sides, float thick) {
    float n[]{x, y, wide, high, thick};
    call(FlatDo_OVAL, colour, sides, n);
}
void FlatDraw::arc(float x, float y, float radius, float from, float end, uint32_t colour, int sides, float thick) {
    float n[]{x, y, radius, from, end, thick};
    call(FlatDo_ARC, colour, sides, n);
}
void FlatDraw::image(uint32_t texture, float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1, uint32_t colour) {
    float x[]{x0, y0, x1, y1, u0, v0, u1, v1};
    call(FlatDo_IMAGE, colour, int(texture), x);
}
void FlatDraw::triangles(std::span<const Corner> corners, uint32_t texture, float x, float y) {
    static_assert(sizeof(Corner) == 20);
    float n[]{x, y};
    call(FlatDo_TRIANGLES, 0, int(texture), n, {reinterpret_cast<const char*>(corners.data()), corners.size_bytes()});
}
void FlatDraw::polygon(std::span<const float> places, uint32_t colour) {
    float x[8];
    const size_t n = std::min(places.size(), std::size(x));
    std::copy_n(places.begin(), n, x);
    call(FlatDo_POLYGON, colour, 0, {x, n});
}
void FlatDraw::text(float size, float x, float y, uint32_t colour, std::string_view text, float most) {
    float n[]{size, x, y, most};
    call(FlatDo_LETTERS, colour, 0, n, text);
}
FlatDraw::Size FlatDraw::textSize(float size, std::string_view text, float most) {
    float n[]{size, 0, 0, most};
    call(FlatDo_SIZE, 0, 0, n, text);
    return {n[1], n[2]};
}
void FlatDraw::openPanel(float x, float y, float alpha) {
    float n[]{x, y, alpha, platform::isTouchDevice() ? 12.f : 8.f};
    call(FlatDo_OPEN_PANEL, 0, 0, n);
}
void FlatDraw::row(std::string_view text, uint32_t colour, float most, float scale) {
    float n[]{fontSize_ * scale, most};
    call(FlatDo_ROW, colour, 0, n, text);
}
void FlatDraw::closePanel() { call(FlatDo_CLOSE_PANEL, 0, 0, {}); }

} // namespace nemi::render
