// The windows of Linux and Windows (engine/system/fledge/window_x11.fdg, window_win32.fdg): what the program hears about messages of the
// system. Without a screen only the numbers of the events are checked. The lines are those of the C++ that the Fledge code replaced.
#include "engine/platform/Platform.h"
#include "engine/system/fledge/Glue.h"

#include <cstdio>
#include <cstdlib>
#include <string>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#elif defined(__linux__) && !defined(__ANDROID__)
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#endif

using namespace nemi::native;

namespace {
int g_failed = 0;
std::string g_heard;

void happened(void*, int32_t kind, float x, float y, float a, float b, int64_t code, int32_t more) {
    char line[128];
    std::snprintf(line, sizeof line, "%d %g,%g %g,%g %lld %x|", kind, double(x), double(y), double(a), double(b), static_cast<long long>(code), unsigned(more));
    g_heard += line;
}
void heard(const char* want, const char* what) {
    if (g_heard != want) { std::printf("FAILED: %s\n  want %s\n  got  %s\n", what, want, g_heard.c_str()); ++g_failed; }
    g_heard.clear();
}
void check(bool ok, const char* what) {
    if (!ok) { std::printf("FAILED: %s\n", what); ++g_failed; }
}

void numbers() {
    using enum nemi::platform::EventType;
    int i = 0;
    for (const auto e : {MouseDown, MouseUp, MouseMove, MouseWheel, KeyDown, KeyUp, Char, TouchBegin, TouchMove, TouchEnd, Resized, FocusGained, FocusLost, QuitRequested})
        check(nemi_system_fdg_window_kind(i++) == int(e), "the number of an event");
}

int64_t g_row[40];
const fl_arr_long kRow{g_row, 40};
int32_t g_wish[10] = {300, 200, 120, 90, 1, 1};

#if defined(_WIN32)
LRESULT CALLBACK messages(HWND h, UINT kind, WPARAM w, LPARAM l) {
    return LRESULT(nemi_system_fdg_win32_message(kRow, int64_t(h), kind, int64_t(w), int64_t(l), {happened, nullptr},
                                                 {[](void*, void* edges, int32_t edge, int32_t, int32_t) { static_cast<int32_t*>(edges)[3] = edge; }, nullptr}));
}
void window() {
    check(nemi_system_fdg_win32_open(kRow, {g_wish, 10}, given(std::string("Окно")), reinterpret_cast<void*>(messages), false), "a window");
    const auto w = reinterpret_cast<HWND>(g_row[0]);
    wchar_t title[16];
    GetWindowTextW(w, title, 16);
    check(std::wstring(title) == L"\x41e\x43a\x43d\x43e", "its title");
    g_heard.clear();
    const auto at = [](int x, int y) { return MAKELPARAM(x, y); };
    SendMessageW(w, WM_MOUSEMOVE, 0, at(50, -6));
    SendMessageW(w, WM_LBUTTONDOWN, 0, at(5, 6));
    SendMessageW(w, WM_LBUTTONDBLCLK, 0, at(5, 6));
    SendMessageW(w, WM_LBUTTONUP, 0, at(5, 6));
    SendMessageW(w, WM_MBUTTONUP, 0, at(5, 6));
    heard("2 50,-6 0,0 0 0|0 5,6 0,0 0 0|1 5,6 0,0 0 0|1 5,6 0,0 2 0|", "the mouse");
    POINT p{33, 44};
    ClientToScreen(w, &p);
    SendMessageW(w, WM_MOUSEWHEEL, WPARAM(MAKELONG(0, -240)), at(p.x, p.y));
    SendMessageW(w, WM_MOUSEHWHEEL, WPARAM(MAKELONG(0, 30)), at(p.x, p.y));
    heard("3 33,44 0,-2 0 0|3 33,44 -0.25,0 0 0|", "the wheel");
    SendMessageW(w, WM_KEYDOWN, 'A', 1);
    SendMessageW(w, WM_KEYDOWN, VK_CONTROL, 0x41000001);
    SendMessageW(w, WM_SYSKEYUP, VK_RETURN, 1);
    heard("4 0,0 0,0 65 0|4 0,0 0,0 17 500|5 0,0 0,0 13 200|", "keys");
    for (const wchar_t c : {wchar_t(L'a'), wchar_t(31), wchar_t(127), wchar_t(0xd83d), wchar_t(0xde00)}) SendMessageW(w, WM_CHAR, c, 0);
    heard("6 0,0 0,0 97 0|6 0,0 0,0 128512 0|", "letters");
    RECT r{10, 20, 300, 400};
    check(SendMessageW(w, WM_SIZING, 5, LPARAM(&r)) == 1 && r.bottom == 5, "the shape while the user drags an edge");
    MINMAXINFO m{};
    SendMessageW(w, WM_GETMINMAXINFO, 0, LPARAM(&m));
    check(m.ptMinTrackSize.x > 120 && m.ptMinTrackSize.y > 90, "the least size");
    SendMessageW(w, WM_CLOSE, 0, 0);
    heard("14 0,0 0,0 0 0|", "the end");
    nemi_system_fdg_win32_close(kRow);
}
#elif defined(__linux__) && !defined(__ANDROID__)
void window() {
    if (!nemi_system_fdg_x11_open(kRow, {g_wish, 10}, given(std::string("Окно")))) { std::puts("no screen: the window is not checked"); return; }
    auto* d = reinterpret_cast<Display*>(g_row[1]);
    const auto w = Window(g_row[2]);
    std::string typed;
    const auto look = [&] {
        XSync(d, False);
        nemi_system_fdg_x11_events(kRow, {happened, nullptr}, {[](void* to, fl_str s) { static_cast<std::string*>(to)->append(s.ptr, size_t(s.len)); }, &typed});
    };
    char* title = nullptr;
    XFetchName(d, w, &title);
    check(title && std::string(title) == "Окно", "its title");
    XSizeHints hints{};
    long given = 0;
    XGetWMNormalHints(d, w, &hints, &given);
    check(hints.flags == (PMinSize | PAspect) && hints.min_width == 120 && hints.min_height == 90 && hints.max_aspect.x == 300 && hints.min_aspect.y == 200, "its sizes");
    look();
    g_heard.clear();
    const auto send = [&](int type, int x, int y, unsigned state, unsigned code) {
        XEvent e{};
        e.xbutton.type = type;   // the events of keys, buttons and the pointer begin alike
        e.xbutton.window = w;
        e.xbutton.x = x;
        e.xbutton.y = y;
        e.xbutton.state = state;
        e.xbutton.button = code;
        e.xbutton.same_screen = True;
        XSendEvent(d, w, False, 0, &e);
    };
    send(MotionNotify, 50, -6, ShiftMask, 0);
    for (const unsigned b : {1u, 2u, 3u, 5u, 6u}) { send(ButtonPress, 7, 8, 0, b); send(ButtonRelease, 7, 8, 0, b); }
    look();
    heard("2 50,-6 0,0 0 1|0 7,8 0,0 0 0|1 7,8 0,0 0 0|0 7,8 0,0 2 0|1 7,8 0,0 2 0|0 7,8 0,0 1 0|1 7,8 0,0 1 0|3 7,8 0,-1 0 0|3 7,8 1,0 0 0|", "the mouse");
    send(KeyPress, 0, 0, ShiftMask, XKeysymToKeycode(d, XK_a));
    send(KeyRelease, 0, 0, ControlMask | Mod1Mask, XKeysymToKeycode(d, XK_a));
    look();
    heard("4 0,0 0,0 97 1|5 0,0 0,0 97 6|", "keys");
    check(typed == "A", "text");
    g_row[8] = 1;   // the left button is a finger, with Control two
    send(ButtonPress, 10, 20, ControlMask, 1);
    send(MotionNotify, 30, 40, Button1Mask, 0);
    send(ButtonRelease, 30, 40, 0, 1);
    send(MotionNotify, 31, 41, 0, 0);
    look();
    heard("7 10,20 0,0 1 2|7 290,180 0,0 2 2|8 30,40 0,0 1 0|8 270,160 0,0 2 0|9 30,40 0,0 1 0|9 270,160 0,0 2 0|", "fingers");
    XEvent e{};
    e.xclient.type = ClientMessage;
    e.xclient.window = w;
    e.xclient.message_type = XInternAtom(d, "WM_PROTOCOLS", False);
    e.xclient.format = 32;
    e.xclient.data.l[0] = long(XInternAtom(d, "WM_DELETE_WINDOW", False));
    XSendEvent(d, w, False, 0, &e);
    look();
    heard("14 0,0 0,0 0 0|", "the end");
    nemi_system_fdg_x11_close(kRow);
}
#else
void window() {}
#endif
} // namespace

int main() {
    const Memory memory;
    numbers();
    window();
    std::printf("%s\n", g_failed ? "FAILED" : "ok");
    return g_failed ? 1 : 0;
}
