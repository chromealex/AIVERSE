#pragma once
// Shapes, letters and pictures over a finished frame, in the order of the calls: engine/fledge/flat_draw.fdg for C++.
#include "engine/render/MeshBuilder.h"   // rgba
#include <cstdint>
#include <memory>
#include <span>
#include <string_view>

namespace nemi::gfx { class Device; }

namespace nemi::render {

class FlatDraw {
public:
    struct Size { float x = 0, y = 0; };
    struct Corner { float x, y, u, v; uint32_t colour; };

    FlatDraw();
    ~FlatDraw();
    // fontPath: a TTF of the content, else the font of the engine. fontSize: height of a line of letters, in points.
    bool init(gfx::Device& device, const char* fontPath = "fonts/ui.ttf", float fontSize = 16);
    void shutdown();
    void newFrame();   // the size of the window
    void newFrame(float width, float height, float pixelsPerPoint);
    void render();     // inside a pass
    float width() const { return width_; }
    float height() const { return height_; }
    static float roomScale();   // of the room in windows and between items
    float fontSize() const { return fontSize_; }

    void pushClip(float x0, float y0, float x1, float y1);
    void popClip();
    void rect(float x0, float y0, float x1, float y1, uint32_t colour, float round = 0);
    void frame(float x0, float y0, float x1, float y1, uint32_t colour, float round = 0, float thick = 1);   // inside the edges
    void disc(float x, float y, float radius, uint32_t colour, int sides = 0);
    void circle(float x, float y, float radius, uint32_t colour, int sides = 0, float thick = 1);
    void line(float x0, float y0, float x1, float y1, uint32_t colour, float thick = 1);
    void oval(float x, float y, float wide, float high, uint32_t colour, int sides = 0, float thick = 0);   // half of its sizes; thick 0: filled
    void arc(float x, float y, float radius, float from, float end, uint32_t colour, int sides = 0, float thick = 1);
    void polygon(std::span<const float> places, uint32_t colour);   // x, y of three or four corners
    void image(uint32_t texture, float x0, float y0, float x1, float y1, float u0 = 0, float v0 = 0, float u1 = 1, float v1 = 1, uint32_t colour = ~0u);
    void triangles(std::span<const Corner> corners, uint32_t texture = 0, float x = 0, float y = 0);
    // A line wider than `most` is broken at blanks, 0: never.
    void text(float size, float x, float y, uint32_t colour, std::string_view text, float most = 0);
    Size textSize(float size, std::string_view text, float most = 0);
    // Rows of text on a dark box.
    void openPanel(float x, float y, float alpha);
    void row(std::string_view text, uint32_t colour = ~0u, float most = 0, float scale = 1);
    void closePanel();

protected:
    int64_t window(int what, int a = 0, std::span<float> x = {}, std::string_view bytes = {}, uint32_t colour = 0);   // FlatWindow

    float fontSize_ = 16;

private:
    struct State;
    int64_t call(int what, uint32_t colour, int a, std::span<float> x, std::string_view bytes = {});
    std::unique_ptr<State> state_;
    float width_ = 0, height_ = 0;
};

} // namespace nemi::render
