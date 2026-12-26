// The workshop of demos/contact-sound: the bars give a major scale, everything that falls is heard, nothing leaks.
#include "demos/contact-sound/Workshop.h"
#include <cmath>
#include <cstdio>
using namespace aiverse;
using namespace aiverse::contactdemo;
static int failed = 0;
#define CHECK(x, ...) do { if (!(x)) { ++failed; std::printf("FAIL line %d: %s ", __LINE__, #x); std::printf(__VA_ARGS__); std::puts(""); } } while (0)
int main() {
    audio::AudioEngine e;
    audio::AudioConfig cfg; cfg.openDevice = false;
    e.init(cfg);
    Workshop w(e);
    for (int m : {0, 1, 2}) {
        float first = 0;
        const int scale[]{0, 2, 4, 5, 7, 9, 11, 12};
        for (int i = 0; i < kBars; ++i) {
            audio::contact::Shape s; s.size = {.11f, .02f, w.barLength(i)};
            const float f = audio::contact::Body::make(*audio::contact::findMaterial(kMaterials[size_t(m)]), s).frequency(0);
            if (!i) first = f;
            const float off = 12 * std::log2(f / first) - float(scale[i]);
            CHECK(std::abs(off) < .35f, "%s bar %d is %.2f semitones off", kMaterials[size_t(m)], i, off);
        }
    }
    w.play();
    for (int i = 0; i < 60 * 5; ++i) w.update(1 / 60.);
    CHECK(w.blows() >= size_t(kBars), "%zu blows of the scale", w.blows());
    size_t before = w.blows();
    for (int m = 0; m < int(kMaterials.size()); ++m) {
        for (int f = 0; f < int(Form::Count); ++f) {
            w.drop(m, Form(f), {0, 2, 1});
            for (int i = 0; i < 90; ++i) w.update(1 / 60.);
            CHECK(w.blows() > before, "%s form %d is silent", kMaterials[size_t(m)], f);
            before = w.blows();
        }
        w.tune(m);
    }
    for (int i = 0; i < 80; ++i) { w.drop(i % 6, Form(i % 4), {float(i % 5) * .3f, 2, 1}); w.update(1 / 60.); }
    CHECK(w.objects().size() <= size_t(kMaxObjects), "%zu objects", w.objects().size());
    CHECK(w.hit({w.scene().position(w.objects().back().body).x, 9, w.scene().position(w.objects().back().body).z}, {0, -1, 0}, 2), "a tap strikes an object");
    w.clear();
    w.update(.1);
    CHECK(w.objects().empty() && w.sound().stats().streams == 0 && w.sound().stats().bodies == size_t(kBars) + 1, "%zu bodies", w.sound().stats().bodies);
    std::puts(failed ? "contact sound demo: FAILED" : "contact sound demo: OK");
    return failed != 0;
}
