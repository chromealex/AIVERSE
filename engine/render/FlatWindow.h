#pragma once
// Small windows with buttons, sliders, lists and fields over a frame, for tools, benches and examples: engine/fledge/flat_window.fdg for C++.
// Ask for every window and everything in it in each frame, between newFrame and render. Of a label "a##b" only "a" is shown; items with the same
// label in one window need a push().
#include "engine/render/FlatDraw.h"
#include <array>
#include <cstdarg>
#include <cstdio>
#include <string>

namespace nemi::platform { struct Event; }

namespace nemi::render {

class FlatWindow : public FlatDraw {
public:
    enum Marks { Fits = 1, Plain = 2, Still = 4, Looks = 8, Closes = 16 };   // as large as its content; no title; does not move; takes no clicks; has a cross
    static constexpr uint32_t kDim = 0xFF949494;
    enum Edited { Changed = 1, Done = 2, Entered = 4 };
    struct Item { float x0, y0, x1, y1; bool over, held, left, done; };   // held: or written in; left: let go in this frame, done: and it has changed what it shows
    struct Room { float wide, high, x, y, windowWide, windowHigh, atX, atY; };   // left in the line and in the window, the window, the place of the next item
    struct Pointer { float x, y; bool down, wentDown, wentUp, onWindow; };

    // Returns true if the windows want this event (the game should ignore it).
    bool handleEvent(const platform::Event& e);
    bool wantsMouse();
    bool wantsKeyboard();
    bool listOpen();
    Pointer pointer();
    // Between two items and two lines, and how high a line with buttons is.
    float gapX() const { return 8 * roomScale(); }
    float gapY() const { return 4 * roomScale(); }
    float lineHigh() const { return fontSize() + 10 * roomScale(); }
    void newFrame();
    void newFrame(float width, float height, float pixelsPerPoint);
    void render();

    // For the window that begins next. px, py: how much of it lies before the place. once: only when it is new.
    void nextPlace(float x, float y, bool once = false, float px = 0, float py = 0);
    void nextSize(float wide, float high, bool once = false);   // 0: as its content needs
    void nextAlpha(float alpha, uint32_t colour = 0);   // of its ground
    bool begin(std::string_view title, int marks = 0);   // false: nothing of it is seen. end() comes in any case
    bool end();                                          // whether its cross was pressed

    void label(std::string_view text, uint32_t colour = 0);
    void dim(std::string_view text);
    void wrapped(std::string_view text, uint32_t colour = 0);
    void beside(std::string_view text);   // in a line with buttons
#if defined(__GNUC__) || defined(__clang__)
    __attribute__((format(printf, 2, 3)))
#endif
    void format(const char* format, ...);
#if defined(__GNUC__) || defined(__clang__)
    __attribute__((format(printf, 3, 4)))
#endif
    void format(uint32_t colour, const char* format, ...);
#if defined(__GNUC__) || defined(__clang__)
    __attribute__((format(printf, 2, 3)))
#endif
    void formatWrapped(const char* format, ...);
    bool button(std::string_view label, uint32_t colour = 0, float wide = 0, float high = 0);   // wide -1: up to the right side
    bool smallButton(std::string_view label);
    bool area(std::string_view label, float wide, float high);   // a button that is not drawn: item() has its place
    bool check(std::string_view label, bool* on);
    bool slider(std::string_view label, float* value, float least, float most, const char* format = "%.3f");
    bool slider(std::string_view label, int* value, int least, int most, const char* format = "%d");
    bool drag(std::string_view label, float* value, float speed = 1, float least = 0, float most = 0, const char* format = "%.3f");
    bool drag3(std::string_view label, float* values, float speed = 1, float least = 0, float most = 0, const char* format = "%.3f");
    bool colour3(std::string_view label, float* rgb);
    bool number(std::string_view label, int* value);
    bool numbers(std::string_view label, double* values, int count, const char* format = "%.3f");
    bool header(std::string_view label, bool open = false);
    bool openTree(std::string_view label, bool open = false);   // closeTree() if it is open
    void closeTree();
    bool choice(std::string_view label, bool on = false, float wide = 0);
    bool openList(std::string_view label, std::string_view shown);   // closeList() if it is open, choice() for its rows
    void closeList();
    bool list(std::string_view label, int* at, std::span<const std::string> names);
    int edit(std::string_view label, std::string& text, std::string_view hint = {}, bool lines = false, float high = 0);   // Edited
    template<size_t N> int edit(std::string_view label, char (&text)[N], std::string_view hint = {}) {
        std::string s(text);
        const int r = edit(label, s, hint);
        if (r & Changed) std::snprintf(text, N, "%s", s.c_str());
        return r;
    }
    template<size_t N> int edit(std::string_view label, std::array<char, N>& text, std::string_view hint = {}, bool lines = false, float high = 0) {
        std::string s(text.data());
        const int r = edit(label, s, hint, lines, high);
        if (r & Changed) std::snprintf(text.data(), N, "%s", s.c_str());
        return r;
    }
    void separator();
    void space(float wide = 0, float high = 4);
    void image(uint32_t texture, float wide, float high, float u0 = 0, float v0 = 0, float u1 = 1, float v1 = 1);
    void sameLine(float gap = -1);
    void nextWide(float wide, float lower = 0);   // -1: up to the right side; lower: so far below the line. Of a text: where it is broken
    void push(int id);
    void push(std::string_view id);
    void pop();
    void off(bool on);   // on: what comes cannot be pressed, false: ends that
    Item item();         // the last one
    Room room();
    // Until usualLook() or the next call.
    void look(float roundWindow, float roundItem, float pad, uint32_t edge);
    void lookOfButtons(uint32_t colour);   // 0: the usual one
    void lookOfFields(uint32_t colour);
    void lookOfText(uint32_t colour);
    void usualLook();
    void letterSize(float points);
    void hint(std::string_view text);   // beside the pointer, over everything

private:
    static std::string formatted(const char* format, va_list args);
    std::string joined(std::string_view a, std::string_view b);
    std::string hint_;
    float x_ = 0, y_ = 0;
    int64_t finger_ = -1;
};

} // namespace nemi::render
