// The C++ side of Page.h.
#include "Page.h"

#include "engine/platform/KeyNames.h"
#include "generated/nemi_web_fdg.h"

namespace nemi::web::page {
namespace {
using platform::Event;
using platform::EventType;
static_assert(int(EventType::MouseUp) == PageNews_MOUSE_UP && int(EventType::Char) == PageNews_CHAR && int(EventType::TouchCancel) == PageNews_TOUCH_CANCEL &&
              int(EventType::Resized) == PageNews_RESIZED);

void* home = nullptr;
fl_str text(const std::string& s) { return {s.data(), int64_t(s.size())}; }
std::string text(fl_str s) { return {s.ptr, size_t(s.len)}; }
Ear& ear(void* at) { return *static_cast<Ear*>(at); }

void event(void* at, PageNews what, double x, double y, double a, double b, int64_t number, int32_t mods) {
    Event e;
    e.type = EventType(what);
    e.x = float(x);
    e.y = float(y);
    e.mods = uint8_t(mods);
    if (what == PageNews_WHEEL) { e.wheelX = float(a); e.wheelY = float(b); }
    else if (what <= PageNews_MOUSE_MOVE) { e.deltaX = float(a); e.deltaY = float(b); e.button = int(number); }
    else if (what == PageNews_CHAR) e.codepoint = uint32_t(number);
    else if (what != PageNews_RESIZED) e.touchId = number;
    ear(at).event(e);
}
void key(void* at, PageNews what, fl_str code, int32_t mods, bool again) {
    Event e;
    e.type = EventType(what);
    e.key = platform::keyFromBrowser({code.ptr, size_t(code.len)});
    e.mods = uint8_t(mods);
    e.repeat = again;
    ear(at).event(e);
}
void typed(void* at, int32_t sign) {
    if (!sign) return ear(at).backspace();
    Event e;
    e.type = EventType::Char;
    e.codepoint = uint32_t(sign);
    ear(at).event(e);
}
} // namespace

void open(Ear& e) {
    void* at = &e;
    hearErrors();
    home = nemi_web_fdg_page_open({event, at}, {key, at}, {[](void* p) { ear(p).toggleFullscreen(); }, at}, {typed, at},
                                  {[](void* p) { ear(p).keyboardClosed(); }, at}, {[](void* p, double h) { ear(p).keyboardHeight(float(h)); }, at},
                                  {[](void* p, fl_str s, int32_t mods) { ear(p).pasted(text(s), uint8_t(mods)); }, at},
                                  {[](void* p, bool on) { ear(p).fullscreenChanged(on); }, at}, {[](void* p) { ear(p).filesLoaded(); }, at},
                                  {[](void* p, int64_t id, bool ok, fl_str s) { ear(p).pluginAnswer(uint64_t(id), ok, text(s)); }, at},
                                  {[](void* p, fl_str plugin, fl_str name, fl_str data) { ear(p).pluginEvent(text(plugin), text(name), text(data)); }, at});
    nemi_web_fdg_keep();
}
void listen() { nemi_web_fdg_page_listen(home); }

Picture picture(bool highDpi, double asked, bool mobile, bool weakGpu, double maxPixels) {
    const PageRoom room = nemi_web_fdg_page_room(highDpi);
    return {room.width, room.height, nemi_web_fdg_page_scale(room, asked, mobile, weakGpu, maxPixels)};
}
bool sizeIs(int width, int height) {
    const PageRoom room = nemi_web_fdg_page_room(false);
    return int(room.width) == width && int(room.height) == height;
}
void setPixels(int width, int height) { nemi_web_fdg_page_pixels(width, height); }
platform::Insets safeArea() {
    float in[4] = {};
    nemi_web_fdg_page_safe_area(home, {in, 4});
    return {in[0], in[1], in[2], in[3]};
}
bool isMobile() { return nemi_web_fdg_page_mobile(); }

void showKeyboard(bool show, const platform::TextInputArea& a, bool touch) { nemi_web_fdg_page_keyboard(home, show, a.x, a.y, a.w, a.h, touch); }
void setFullscreen(bool on, const std::string& orientation) { nemi_web_fdg_page_fullscreen(home, on, text(orientation)); }
void openStorage(const std::string& folder) { nemi_web_fdg_page_storage(home, text(folder)); }
void save() { if (home) nemi_web_fdg_page_save(home); }
void copy(const std::string& s) { nemi_web_fdg_page_copy(home, text(s)); }
void openAddress(const std::string& url) { nemi_web_fdg_page_open_address(text(url)); }
void setTitle(const std::string& s) { nemi_web_fdg_page_title(text(s)); }
std::string graphicsWish() { return text(nemi_web_fdg_page_graphics()); }
void setPointer(const uint8_t* rgba, int w, int h, int x, int y) { nemi_web_fdg_page_pointer(const_cast<uint8_t*>(rgba), w, h, x, y); }
bool pointerLocked() { return nemi_web_fdg_page_pointer_locked(); }
bool lockPointer(bool on) { return nemi_web_fdg_page_lock_pointer(home, on); }
void restartWithWebGL2() { nemi_web_fdg_page_restart(); }
void freshCanvas() { nemi_web_fdg_page_fresh_canvas(); }
void showTrouble(bool show) { nemi_web_fdg_page_trouble(home, show); }
bool hasPlugin(const std::string& name) { return nemi_web_fdg_plugin_has(text(name)); }
void callPlugin(const std::string& name, const std::string& method, const std::string& args, uint64_t id) {
    nemi_web_fdg_plugin_call(home, text(name), text(method), text(args), int64_t(id));
}

} // namespace nemi::web::page
