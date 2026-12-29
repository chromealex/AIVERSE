// Hands over to flat_window.fdg.
#include "engine/render/FlatWindow.h"
#include "engine/fledge/Call.h"
#include "engine/platform/Platform.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>

namespace nemi::render {

namespace {
int keyOf(const platform::Event& e) {
    using platform::Key;
    const int more = e.mods & platform::kModShift ? -32 : 0;
    switch (e.key) {
        case Key::Left: return -1 + more;
        case Key::Right: return -2 + more;
        case Key::Up: return -3 + more;
        case Key::Down: return -4 + more;
        case Key::Home: return -5 + more;
        case Key::End: return -6 + more;
        case Key::Backspace: return -7;
        case Key::Delete: return -8;
        case Key::Enter: return -9;
        case Key::Escape: return -10;
        default: return 0;
    }
}
std::string utf8(uint32_t c) {
    if (c < 0x80) return {char(c)};
    if (c < 0x800) return {char(0xC0 | c >> 6), char(0x80 | (c & 63))};
    if (c < 0x10000) return {char(0xE0 | c >> 12), char(0x80 | (c >> 6 & 63)), char(0x80 | (c & 63))};
    return {char(0xF0 | c >> 18), char(0x80 | (c >> 12 & 63)), char(0x80 | (c >> 6 & 63)), char(0x80 | (c & 63))};
}
} // namespace

bool FlatWindow::handleEvent(const platform::Event& e) {
    using platform::EventType;
    const auto point = [&](int press) {
        float x[]{x_ = e.x, y_ = e.y};
        window(WindowDo_POINT, press, x);
        return wantsMouse();
    };
    switch (e.type) {
        case EventType::MouseMove: return point(0);
        case EventType::MouseDown: return point(e.button == 0 ? 1 : 0);
        case EventType::MouseUp: return point(e.button == 0 ? -1 : 0);
        case EventType::MouseWheel: {
            float x[]{e.wheelY};
            window(WindowDo_WHEEL, 0, x);
            return wantsMouse();
        }
        case EventType::TouchBegin:
            if (finger_ != -1) return wantsMouse();
            finger_ = e.touchId;
            return point(1);
        case EventType::TouchMove: return e.touchId == finger_ ? point(0) : wantsMouse();
        case EventType::TouchEnd:
        case EventType::TouchCancel:
            if (e.touchId != finger_) return wantsMouse();
            finger_ = -1;
            return point(-1);
        case EventType::KeyDown: {
            if (!wantsKeyboard()) return false;
            if (e.mods & (platform::kModCtrl | platform::kModSuper)) {
                if (e.key == platform::Key::A) window(WindowDo_KEY, -11);
                if (e.key == platform::Key::C || e.key == platform::Key::X) {
                    std::string s(size_t(window(WindowDo_MARKED)), '\0');
                    window(WindowDo_MARKED, 0, {}, s);
                    if (!s.empty()) platform::setClipboardText(s);
                    if (!s.empty() && e.key == platform::Key::X) window(WindowDo_KEY, -8);
                }
                if (e.key == platform::Key::V) {
                    const std::string s = platform::clipboardText();
                    for (size_t i = 0; i < s.size();) {   // character after character
                        const auto b = static_cast<unsigned char>(s[i]);
                        const size_t n = std::min<size_t>(b < 0x80 ? 1 : b < 0xE0 ? 2 : b < 0xF0 ? 3 : 4, s.size() - i);
                        int c = n == 1 ? b : b & (0x7F >> n);
                        for (size_t k = 1; k < n; ++k) c = c << 6 | (s[i + k] & 63);
                        window(WindowDo_KEY, c == '\n' ? -9 : c, {}, std::string_view(s).substr(i, n));
                        i += n;
                    }
                }
            } else if (const int key = keyOf(e)) window(WindowDo_KEY, key);
            return true;
        }
        case EventType::KeyUp: return wantsKeyboard();
        case EventType::Char:
            if (!wantsKeyboard()) return false;
            if (e.codepoint >= 32 && e.codepoint != 127) window(WindowDo_KEY, int(e.codepoint), {}, utf8(e.codepoint));
            return true;
        case EventType::FocusLost:
            finger_ = -1;
            window(WindowDo_LEAVE);
            return false;
        default: return false;
    }
}
bool FlatWindow::wantsMouse() { return window(WindowDo_WANTS) & 1; }
bool FlatWindow::wantsKeyboard() { return window(WindowDo_WANTS) & 2; }
bool FlatWindow::listOpen() { return window(WindowDo_WANTS) & 4; }

void FlatWindow::newFrame() { newFrame(platform::windowWidth(), platform::windowHeight(), platform::dpiScale()); }
void FlatWindow::newFrame(float width, float height, float pixelsPerPoint) {
    FlatDraw::newFrame(width, height, pixelsPerPoint);
    window(WindowDo_FRAME);
}
void FlatWindow::render() {
    if (!hint_.empty()) {
        const Size s = textSize(fontSize(), hint_, 24 * fontSize());
        openPanel(std::max(std::min(x_ + 14, width() - s.x - 24), 0.f), std::max(std::min(y_ + 14, height() - s.y - 24), 0.f), .94f);
        row(hint_, ~0u, 24 * fontSize());
        closePanel();
        hint_.clear();
    }
    window(WindowDo_FINISH);
    FlatDraw::render();
}

void FlatWindow::nextPlace(float x, float y, bool once, float px, float py) {
    float n[]{x, y, px, py};
    window(WindowDo_PLACE, once, n);
}
void FlatWindow::nextSize(float wide, float high, bool once) {
    float n[]{wide, high};
    window(WindowDo_SIZE, once, n);
}
void FlatWindow::nextAlpha(float alpha, uint32_t colour) { window(WindowDo_ALPHA, 0, {&alpha, 1}, {}, colour); }
bool FlatWindow::begin(std::string_view title, int marks) { return window(WindowDo_OPEN, marks, {}, title); }
bool FlatWindow::end() { return window(WindowDo_SHUT); }

void FlatWindow::label(std::string_view text, uint32_t colour) { window(WindowDo_TEXT, 0, {}, text, colour); }
void FlatWindow::dim(std::string_view text) { window(WindowDo_TEXT, 1, {}, text); }
void FlatWindow::wrapped(std::string_view text, uint32_t colour) { window(WindowDo_TEXT, 2, {}, text, colour); }
void FlatWindow::beside(std::string_view text) { window(WindowDo_TEXT, 4, {}, text); }
std::string FlatWindow::formatted(const char* format, va_list args) {
    va_list again;
    va_copy(again, args);
    std::string s(size_t(std::max(std::vsnprintf(nullptr, 0, format, args), 0)), '\0');
    std::vsnprintf(s.data(), s.size() + 1, format, again);
    va_end(again);
    return s;
}
void FlatWindow::format(const char* format, ...) {
    va_list args;
    va_start(args, format);
    label(formatted(format, args));
    va_end(args);
}
void FlatWindow::format(uint32_t colour, const char* format, ...) {
    va_list args;
    va_start(args, format);
    label(formatted(format, args), colour);
    va_end(args);
}
void FlatWindow::formatWrapped(const char* format, ...) {
    va_list args;
    va_start(args, format);
    wrapped(formatted(format, args));
    va_end(args);
}
bool FlatWindow::button(std::string_view label, uint32_t colour, float wide, float high) {
    float n[]{wide, high};
    return window(WindowDo_BUTTON, 0, n, label, colour);
}
bool FlatWindow::smallButton(std::string_view label) {
    float n[]{0, 0};
    return window(WindowDo_BUTTON, 1, n, label);
}
bool FlatWindow::area(std::string_view label, float wide, float high) {
    float n[]{wide, high};
    return window(WindowDo_BUTTON, 2, n, label);
}
bool FlatWindow::check(std::string_view label, bool* on) {
    if (!window(WindowDo_CHECK, *on, {}, label)) return false;
    *on = !*on;
    return true;
}
std::string FlatWindow::joined(std::string_view a, std::string_view b) {
    std::string s(a);
    s += '\0';
    return s += b;
}
bool FlatWindow::slider(std::string_view label, float* value, float least, float most, const char* format) {
    char shown[64];
    std::snprintf(shown, sizeof shown, format, double(*value));
    float n[]{*value, least, most};
    const bool r = window(WindowDo_SLIDE, 0, n, joined(label, shown));
    if (r) *value = n[0];
    return r;
}
bool FlatWindow::slider(std::string_view label, int* value, int least, int most, const char* format) {
    char shown[64];
    std::snprintf(shown, sizeof shown, format, *value);
    float n[]{float(*value), float(least), float(most)};
    const bool r = window(WindowDo_SLIDE, 1, n, joined(label, shown));
    if (r) *value = int(n[0]);
    return r;
}
bool FlatWindow::drag(std::string_view label, float* value, float speed, float least, float most, const char* format) {
    char shown[64];
    std::snprintf(shown, sizeof shown, format, double(*value));
    float n[]{*value, least, most, speed};
    const bool r = window(WindowDo_DRAG, 0, n, joined(label, shown));
    if (r) *value = n[0];
    return r;
}
bool FlatWindow::drag3(std::string_view label, float* values, float speed, float least, float most, const char* format) {
    push(label);
    bool r = false, done = false;
    for (int i = 0; i < 3; ++i) {
        nextWide(5 * fontSize());
        r |= drag(i == 0 ? "##x" : i == 1 ? "##y" : "##z", values + i, speed, least, most, format);
        done |= item().done;
        sameLine(4);
    }
    beside(label.substr(0, label.find("##")));
    if (done) window(WindowDo_SETTLE);
    pop();
    return r;
}
bool FlatWindow::colour3(std::string_view label, float* rgb) {
    push(label);
    bool r = false, done = false;
    for (int i = 0; i < 3; ++i) {
        nextWide(3.6f * fontSize());
        r |= drag(i == 0 ? "##r" : i == 1 ? "##g" : "##b", rgb + i, 1 / 255.f, 0, 1, "%.2f");
        done |= item().done;
        sameLine(4);
    }
    const Item last = item();
    space(last.y1 - last.y0, last.y1 - last.y0);
    const Item at = item();
    uint32_t c = 0xFF000000;
    for (int i = 0; i < 3; ++i) c |= uint32_t(std::clamp(rgb[i], 0.f, 1.f) * 255 + .5f) << 8 * i;
    rect(at.x0, at.y0, at.x1, at.y1, c, 4);
    sameLine(4);
    beside(label.substr(0, label.find("##")));
    if (done) window(WindowDo_SETTLE);
    pop();
    return r;
}
bool FlatWindow::number(std::string_view label, int* value) {
    push(label);
    const int was = *value;
    std::string text = std::to_string(was);
    nextWide(6 * fontSize());
    if (edit("##n", text) & Changed) *value = int(std::clamp(std::strtoll(text.c_str(), nullptr, 10), -2147483648LL, 2147483647LL));
    bool done = item().done;
    sameLine(4);
    if (button("-") && *value > -2147483647) --*value, done = true;
    sameLine(4);
    if (button("+") && *value < 2147483647) ++*value, done = true;
    sameLine(4);
    beside(label.substr(0, label.find("##")));
    if (done) window(WindowDo_SETTLE);
    pop();
    return *value != was;
}
bool FlatWindow::numbers(std::string_view label, double* values, int count, const char* format) {
    push(label);
    bool r = false, done = false;
    for (int i = 0; i < count; ++i) {
        char shown[64];
        std::snprintf(shown, sizeof shown, format, values[i]);
        std::string text = shown;
        push(i);
        nextWide(6 * fontSize());
        if (edit("##n", text) & Changed) values[i] = std::strtod(text.c_str(), nullptr), r = true;
        done |= item().done;
        pop();
        sameLine(4);
    }
    beside(label.substr(0, label.find("##")));
    if (done) window(WindowDo_SETTLE);
    pop();
    return r;
}
bool FlatWindow::header(std::string_view label, bool open) { return window(WindowDo_HEADER, open, {}, label); }
bool FlatWindow::openTree(std::string_view label, bool open) {
    if (!window(WindowDo_TREE, open, {}, label)) return false;
    push(label);
    return true;
}
void FlatWindow::closeTree() {
    pop();
    window(WindowDo_UNINDENT);
}
bool FlatWindow::choice(std::string_view label, bool on, float wide) { return window(WindowDo_CHOICE, on, {&wide, 1}, label); }
bool FlatWindow::openList(std::string_view label, std::string_view shown) {
    if (!window(WindowDo_LIST, 0, {}, joined(label, shown))) return false;
    push(label);
    return true;
}
void FlatWindow::closeList() { closeTree(); }
bool FlatWindow::list(std::string_view label, int* at, std::span<const std::string> names) {
    const int was = *at;
    if (!openList(label, was >= 0 && was < int(names.size()) ? std::string_view(names[size_t(was)]) : std::string_view())) return false;
    bool r = false;
    for (int i = 0; i < int(names.size()); ++i) {
        push(i);
        if (choice(names[size_t(i)], i == was)) *at = i, r = true;
        pop();
    }
    closeList();
    return r;
}
int FlatWindow::edit(std::string_view label, std::string& text, std::string_view hint, bool lines, float high) {
    const int r = int(window(WindowDo_EDIT, lines, {&high, 1}, joined(joined(label, text), hint)));
    if (r & Changed) {
        text.assign(size_t(window(WindowDo_WRITTEN)), '\0');
        window(WindowDo_WRITTEN, 0, {}, text);
    }
    return r;
}
void FlatWindow::separator() { window(WindowDo_SEPARATOR); }
void FlatWindow::space(float wide, float high) {
    float n[]{wide, high};
    window(WindowDo_SPACE, 0, n);
}
void FlatWindow::image(uint32_t texture, float wide, float high, float u0, float v0, float u1, float v1) {
    float n[]{wide, high, u0, v0, u1, v1};
    window(WindowDo_IMAGE, int(texture), n);
}
void FlatWindow::sameLine(float gap) { window(WindowDo_SAME_LINE, 0, {&gap, 1}); }
void FlatWindow::nextWide(float wide, float lower) {
    float n[]{wide, lower};
    window(WindowDo_WIDTH, 0, n);
}
void FlatWindow::push(int id) { window(WindowDo_PUSH, id); }
void FlatWindow::push(std::string_view id) { window(WindowDo_PUSH, 0, {}, id); }
void FlatWindow::pop() { window(WindowDo_POP); }
void FlatWindow::off(bool on) { window(WindowDo_OFF, on ? 1 : -1); }
FlatWindow::Item FlatWindow::item() {
    float n[4]{};
    const int64_t r = window(WindowDo_ITEM, 0, n);
    return {n[0], n[1], n[2], n[3], (r & 1) != 0, (r & 2) != 0, (r & 4) != 0, (r & 8) != 0};
}
FlatWindow::Room FlatWindow::room() {
    float n[8]{};
    window(WindowDo_ROOM, 0, n);
    return {n[0], n[1], n[2], n[3], n[4], n[5], n[6], n[7]};
}
FlatWindow::Pointer FlatWindow::pointer() {
    float n[2]{};
    const int64_t r = window(WindowDo_POINTER, 0, n);
    return {n[0], n[1], (r & 1) != 0, (r & 2) != 0, (r & 4) != 0, (r & 8) != 0};
}
void FlatWindow::look(float roundWindow, float roundItem, float pad, uint32_t edge) {
    float n[]{roundWindow, roundItem, pad};
    window(WindowDo_LOOK, 0, n, {}, edge);
}
void FlatWindow::lookOfButtons(uint32_t colour) { window(WindowDo_LOOK, 1, {}, {}, colour); }
void FlatWindow::lookOfFields(uint32_t colour) { window(WindowDo_LOOK, 2, {}, {}, colour); }
void FlatWindow::lookOfText(uint32_t colour) { window(WindowDo_LOOK, 3, {}, {}, colour); }
void FlatWindow::usualLook() { window(WindowDo_LOOK, -1); }
void FlatWindow::letterSize(float points) {
    fontSize_ = points;
    window(WindowDo_LETTER, 0, {&points, 1});
}
void FlatWindow::hint(std::string_view text) { hint_ = text; }

} // namespace nemi::render
