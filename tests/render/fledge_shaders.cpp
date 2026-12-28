// The shaders in Fledge (engine/render/shaders) as the GL backend runs them, against colours of the GLSL that they replaced.
#include "fledge_shader_picture.h"
#include "engine/render/shaders/generated/selection_outline.h"
#include "engine/render/shaders/generated/sky_dome.h"
#include <cmath>

namespace {
int failures = 0;

struct Expected {
    int x, y;
    float colour[3];
};

void compare(const char* what, const std::vector<float>& picture, int width, const std::vector<Expected>& expected) {
    if (picture.empty()) {
        ++failures;
        std::fprintf(stderr, "%s: no picture\n", what);
        return;
    }
    for (const Expected& e : expected) {
        const float* got = &picture[size_t(e.y * width + e.x) * 4];
        for (int i = 0; i < 3; ++i)
            if (!(std::fabs(got[i] - e.colour[i]) < 0.002f)) { // drivers differ in pow and in the last bits
                ++failures;
                std::fprintf(stderr, "%s at %d, %d: {%.6ff, %.6ff, %.6ff}\n", what, e.x, e.y, got[0], got[1], got[2]);
                break;
            }
    }
}

void skyDome(ShaderPicture& gpu) {
    // A view along z with the sun a little to the right and above.
    const float sky[36] = {1, 0, 0, 0, 0, 0.6f, 0, 0, 0, 0, 0, -1, 0, 0, 1, 1, 0, 0, 0, 0.5f, 0.196116f, 0.196116f, 0.960769f, 1,
                           0.7f, 0.6f, 0.5f, 0.3f, 0.1f, 0.3f, 0.8f, 1, 1, 0.8f, 0.4f, 0.7f};
    compare("sky", gpu.draw(nemi::render::sky_dome::kVertex, nemi::render::sky_dome::kFragment, false, sky, sizeof sky, 64, 64), 64,
            {{0, 0, {0.780835f, 0.709679f, 0.611646f}},
             {32, 32, {0.797883f, 0.727719f, 0.620724f}},
             {38, 42, {0.892889f, 0.882263f, 0.861524f}},
             {50, 60, {0.082845f, 0.337564f, 0.832225f}}});
    compare("sky, linear", gpu.draw(nemi::render::sky_dome::kVertex, nemi::render::sky_dome::kFragment, true, sky, sizeof sky, 64, 64), 64,
            {{0, 0, {0.447988f, 0.318547f, 0.214041f}},
             {32, 32, {0.490743f, 0.344418f, 0.221006f}},
             {38, 42, {0.966050f, 0.875858f, 0.737129f}},
             {50, 60, {0.015128f, 0.076321f, 0.604506f}}});
}

// A selected block of 8 x 8 pixels: the line is two pixels wide around it, and nothing is inside.
void selectionOutline(ShaderPicture& gpu) {
    const int size = 32;
    std::vector<unsigned char> mask(size * size * 4);
    for (int y = 10; y < 18; ++y)
        for (int x = 12; x < 20; ++x) mask[size_t(y * size + x) * 4 + 2] = 255;
    const float outline[4] = {1.0f / size, 1.0f / size, 0, 0};
    compare("outline", gpu.draw(nemi::render::selection_outline::kVertex, nemi::render::selection_outline::kFragment, false, outline, sizeof outline, size, size, mask),
            size, {{15, 14, {0, 0, 0}}, {12, 10, {0, 0, 0}}, {10, 8, {0, 0, 1}}, {21, 19, {0, 0, 1}}, {15, 19, {0, 0, 1}}, {9, 8, {0, 0, 0}}, {22, 14, {0, 0, 0}}});
}
} // namespace

int main() {
    ShaderPicture gpu;
    if (!gpu.open()) {
        std::puts("SKIP: no OpenGL ES 3 with float targets");
        return 77;
    }
    skyDome(gpu);
    selectionOutline(gpu);
    if (!failures) std::puts("the shaders in Fledge give the recorded colours");
    return failures != 0;
}
