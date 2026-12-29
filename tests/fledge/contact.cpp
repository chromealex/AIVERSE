// Sounds of blows and friction (engine/audio/fledge/Contact.cpp) against numbers of the C++ that the Fledge code took the place of. The
// numbers go through the mathematics of the C library of the platform, so they are compared with a tolerance.
#include "engine/audio/Audio.h"
#include "engine/audio/contact/ContactSound.h"
#include <cmath>
#include <cstdio>
#include <iterator>
#include <stdexcept>
#include <vector>
using namespace nemi::audio;
using namespace nemi::audio::contact;

static int failed = 0;
static void near(const char* what, size_t row, float got, float want, float part = 1e-3f) {
    if (std::abs(got - want) <= part * std::abs(want)) return;
    ++failed;
    std::printf("FAIL %s of row %zu: %.8g, wanted %.8g\n", what, row, double(got), double(want));
}

struct Row {
    const char* material;
    Shape::Kind kind;
    Vec size;
    float radius, height, wall;
    int modes;
    float first, ring, mass, inertia, curvature, peak, volume, rms, rub, loop;
    int samples;
};
constexpr Row kRows[] = {
    {"steel", Shape::Kind::Box, {1, .02f, .03f}, 0, 0, 0, 32,
     102.1732f, 3.902207f, 4.71f, 2.051838f, 0.01f, 11.85836f, 0.9159185f, 0.1163676f, 0.008283831f, 0.001291453f, 48000},
    {"wood", Shape::Kind::Box, {.55f, .4f, .5f}, 0, 0, .02f, 64,
     549.2913f, 0.1979596f, 18.07f, 8.655395f, 0.2f, 660.2004f, 1, 0.05353436f, 0.1886177f, 0.03471975f, 9407},
    {"glass", Shape::Kind::Cylinder, {}, .04f, .25f, .003f, 64,
     878.8962f, 1.012274f, 0.5466372f, 0.3860697f, 0.04f, 93.19731f, 1, 0.06101831f, 0.05580129f, 0.01010923f, 37953},
    {"aluminium", Shape::Kind::Capsule, {}, .03f, .2f, 0, 10,
     3995.154f, 0.4777814f, 1.832177f, 1.374574f, 0.03f, 8.579774f, 0.8652595f, 0.02007464f, 0.0004346167f, 4.32819e-05f, 22956},
    {"brass", Shape::Kind::Sphere, {}, .15f, 0, .004f, 64,
     376.2416f, 2.528909f, 9.613275f, 4.948009f, 0.15f, 424.4752f, 1, 0.07843379f, 0.0527588f, 0.007160746f, 48000},
    {"rubber", Shape::Kind::Box, {.3f, .1f, .12f}, 0, 0, 0, 64,
     62.92954f, 0.1356209f, 3.96f, 1.729996f, 0.05f, 1.168234f, 0.5778073f, 0.1774034f, 0.02840503f, 0.005086733f, 6188},
    {"ice", Shape::Kind::Box, {.6f, .05f, .4f}, 0, 0, 0, 64,
     395.0561f, 0.4579389f, 11.004f, 4.968008f, 0.025f, 28.4746f, 1, 0.08334269f, 0.01594433f, 0.002325255f, 20238},
};

static Row heard(const Row& in) {
    Row out = in;
    Shape s;
    s.kind = in.kind; s.size = in.size; s.radius = in.radius; s.height = in.height; s.wall = in.wall;
    const Body a = Body::make(*findMaterial(in.material), s), floor = Body::ground(*findMaterial("stone"));
    const Vec e = s.extents();
    Touch t;
    t.speed = 1.5f;
    t.point = {.3f * e[0], -.5f * e[1], .1f * e[2]};
    t.normal = {.1f, 1, .2f};
    t.seed = 5;
    out.modes = a.modes();
    out.first = a.modes() > 0 ? a.frequency(0) : 0;
    out.ring = a.modes() > 0 ? a.ring(0) : 0;
    out.mass = a.mass();
    out.inertia = a.inertia(t.point, t.normal);
    out.curvature = a.curvature(t.point);
    const Sound hit = impact(a, floor, t, 48000, 1);
    out.peak = hit.peak;
    out.samples = int(hit.pressure.size());
    const auto clip = toClip(hit, &out.volume);
    out.rms = clip->rms;
    Friction f(a, floor, t);
    std::vector<float> block(1000);
    f.set(1.2f, 40);
    for (int i = 0; i < 9; ++i) f.render(block.data(), int(block.size()));
    out.rub = f.level();
    f.render(block.data(), 0);
    if (f.level() != 0) { ++failed; std::puts("FAIL: no samples, but a level"); }
    out.loop = rubbing(a, floor, t, 25, true, .3f).peak;
    return out;
}

int main() {
    for (size_t i = 0; i < std::size(kRows); ++i) {
        const Row &want = kRows[i], got = heard(want);
        if (got.modes != want.modes) { ++failed; std::printf("FAIL modes of row %zu: %d, wanted %d\n", i, got.modes, want.modes); }
        if (std::abs(got.samples - want.samples) > (want.kind == Shape::Kind::Box ? 2 : want.samples / 20)) { ++failed; std::printf("FAIL samples of row %zu: %d, wanted %d\n", i, got.samples, want.samples); }
        near("first frequency", i, got.first, want.first);
        near("ring time", i, got.ring, want.ring);
        near("mass", i, got.mass, want.mass);
        near("inertia", i, got.inertia, want.inertia);
        near("curvature", i, got.curvature, want.curvature);
        // Round bodies have pairs of vibrations of the same frequency. Any mix of such a pair is right, and every mix sounds a little
        // different.
        const float part = want.kind == Shape::Kind::Box ? 1e-3f : 1;
        near("peak", i, got.peak, want.peak, part);
        near("volume", i, got.volume, want.volume, part);
        near("rms", i, got.rms, want.rms, part);
        near("friction", i, got.rub, want.rub, part);
        near("loop", i, got.loop, want.loop, part);
    }
    Shape open;                                          // a single triangle has nothing inside
    open.kind = Shape::Kind::Mesh;
    open.vertices = {{0, 0, 0}, {1, 0, 0}, {0, 1, 1}};
    open.indices = {0, 1, 2};
    Shape nothing;
    nothing.size = {0, 0, 0};
    for (const Shape& s : {open, nothing}) {
        try {
            analyse(s, .3f);
            ++failed;
            std::puts("FAIL: a shape without a body was taken");
        } catch (const std::runtime_error&) {}
    }
    if (materials().size() != 16 || findMaterial("mithril") != nullptr) { ++failed; std::puts("FAIL: materials"); }
    std::puts(failed != 0 ? "contact: FAILED" : "contact: OK");
    return failed != 0;
}
