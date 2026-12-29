// The augmented reality of Android (engine/xr/ArCoreBackend.cpp, engine/system/fledge/arcore.fdg) with an ARCore of this computer (played_arcore.cpp)
// and the Java of tests/fledge/java. The sum is that of the C++ with arcore_c_api.h that the Fledge code took the place of. `print` shows the text,
// `time` measures a frame.
#include "engine/platform/android/AndroidGame.h"
#include "engine/xr/ArNativeBackend.h"
#include "tests/fledge/java/Machine.h"
#include "tests/fledge/played_arcore.h"

#include <chrono>
#include <cstdio>
#include <cstring>
#include <random>

using namespace nemi::xr;

namespace {
constexpr uint64_t kWant = 0x606829c0247c3f7dull;
uint64_t g_sum = 0xcbf29ce484222325ull;
bool g_print = false;

uint64_t sum(const void* p, size_t n, uint64_t h = 0xcbf29ce484222325ull) {
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 0x100000001b3ull;
    return h;
}
template <class... T> void say(const char* form, T... a) {
    char line[400];
    const int n = std::snprintf(line, sizeof line, form, a...);
    if (g_print) std::puts(line);
    g_sum = sum(line, size_t(n), g_sum);
}
void mood(int m) {   // of the game's Java: what it says of the camera; 9 throws
    using nemi::platform::detail::callActivity;
    std::string said;
    callActivity("setMood", "(I)V", {}, {0});
    callActivity("take", "()Ljava/lang/String;", {}, {}, &said);
    say("java %s", said.c_str());
    callActivity("setMood", "(I)V", {}, {m});
}
void heard() {   // what ARCore, GL and the log got
    auto& a = played::arcore();
    if (g_print) std::fputs(a.said.c_str(), stdout);
    g_sum = sum(a.said.data(), a.said.size(), g_sum);
    a.said.clear();
}

void pose(const char* what, const XrPose& p) {
    say("%s %.6g %.6g %.6g, %.6g %.6g %.6g %.6g, %d", what, p.position.x, p.position.y, p.position.z, p.orientation.x, p.orientation.y, p.orientation.z,
        p.orientation.w, int(p.valid));
}
void way(const ArUvTransform& t) { say(" way %.6g %.6g %.6g %.6g %.6g %.6g", t.a, t.b, t.c, t.d, t.tx, t.ty); }

void show(const ArFrame& f) {
    say("frame %.3f tracking %d lens %.6g %.6g %.6g %.6g", f.time, int(f.tracking), f.fov.left, f.fov.right, f.fov.up, f.fov.down);
    pose(" camera", f.camera);
    for (const auto& p : f.planes) {
        say("plane %d kind %d %d extent %.6g %.6g points %d of %llx in %d", int(p.id), int(p.kind), int(p.tracking), p.extentX, p.extentZ, int(p.polygon.size()),
            (unsigned long long)sum(p.polygon.data(), p.polygon.size() * sizeof(ArVec2)), int(p.subsumedBy));
        pose(" at", p.pose);
    }
    for (const auto& a : f.anchors) say("anchor %d %d", int(a.id), int(a.tracking)), pose(" at", a.pose);
    say("light %d %.6g %.6g %.6g %.6g", int(f.light.valid), f.light.intensity, f.light.colour[0], f.light.colour[1], f.light.colour[2]);
}

void images(ArBackend& b) {
    ArCameraImage c;
    ArDepthImage d;
    const bool gave = b.calls->images(*b.native, &c, nullptr), deep = b.calls->images(*b.native, nullptr, &d);
    say("picture %d depth %d", int(gave), int(deep));
    if (gave) say(" %d x %d of %llx %llx at %.3f", c.width, c.height, (unsigned long long)sum(c.luma.data(), c.luma.size()), (unsigned long long)sum(c.chroma.data(), c.chroma.size()), c.time), way(c.viewToImage);
    if (deep) say(" %d x %d of %llx at %.3f", d.width, d.height, (unsigned long long)sum(d.metres.data(), d.metres.size() * 4), d.time), way(d.viewToDepth);
}

bool begin(ArBackend& b, int wishes) {
    ArSessionConfig c;
    c.planesHorizontal = wishes & 1, c.planesVertical = wishes & 2, c.lightEstimate = wishes & 4, c.depth = wishes & 8;
    std::string error;
    const bool ok = b.calls->start(*b.native, c, error);
    say("start %d: %d '%s'", wishes, int(ok), error.c_str());
    heard();
    return ok;
}

void run(int64_t game) {
    auto& phone = played::arcore();
    std::mt19937 random(5);
    const auto pick = [&](unsigned n) { return unsigned(random() % n); };
    std::string why;
    for (const int answer : {0, 1, 2, 100, 201, 202}) {
        phone.availability = answer;
        const auto none = makeNativeArBackend(&why);
        say("availability %d: %d '%s'", answer, int(none != nullptr), why.c_str());
        heard();
    }
    phone.availability = 203;
    nemi::platform::detail::androidGame.activity = 0;
    say("no game %d", int(makeNativeArBackend(&why) != nullptr));
    nemi::platform::detail::androidGame.activity = game;
    auto b = makeNativeArBackend();
    say("name %s", b->label.c_str());
    ArFrame f;
    say("before the start %d %d", int(b->calls->poll(*b->native, 0, f)), int(b->calls->createAnchor(*b->native, {}, 0)));
    images(*b);
    for (const int m : {0, 1, 3, 9, 2}) {   // of the camera's permission
        mood(m);
        phone.gl = m != 1;
        phone.configured = m == 2 ? -5 : 0;
        begin(*b, 7);
    }
    phone.gl = true, phone.configured = 0, phone.resumed = -4;
    begin(*b, 15);
    phone.resumed = 0;
    for (int round = 0; round < 40; ++round) {
        played::scene(uint32_t(round) + 1);
        phone.depth = round % 3;
        if (round % 5 == 1) nativeArSetDisplay(*b, round % 4, 1000 + round, 600);
        if (!begin(*b, round % 16)) break;
        images(*b);
        std::vector<uint64_t> anchors;
        for (int i = 0; i < 60; ++i) {
            played::next(pick(5) != 0);
            const bool got = b->calls->poll(*b->native, i * 0.1, f);
            say("poll %d", int(got));
            if (got) show(f);
            if (pick(3) == 0) {
                const uint64_t plane = f.planes.empty() || pick(3) == 0 ? pick(9) : f.planes[pick(unsigned(f.planes.size()))].id;
                anchors.push_back(b->calls->createAnchor(*b->native, {{float(i), 2, float(round)}, {0, 0.6f, 0, 0.8f}, true}, plane));
                say("anchor %d", int(anchors.back()));
            }
            if (!anchors.empty() && pick(5) == 0) b->calls->destroyAnchor(*b->native, anchors[pick(unsigned(anchors.size()))]);
            if (pick(2)) images(*b);
            if (pick(20) == 0) nativeArSetDisplay(*b, int(pick(4)), int(pick(2000)), 700);
            heard();
        }
        if (round % 4 == 3) b->calls->stop(*b->native), heard();
    }
    b.reset();
    heard();
    say("held %d wrong %d", phone.alive, phone.wrong);
}

void measure() {
    mood(2);
    auto b = makeNativeArBackend();
    begin(*b, 15);
    played::scene(3);
    played::next(true, 20);
    ArFrame f;
    b->calls->poll(*b->native, 0, f);
    for (int i = 0; i < 4; ++i) b->calls->createAnchor(*b->native, {{1, 2, 3}, {}, true}, f.planes[size_t(i)].id);
    double best = 1e9;
    for (int k = 0; k < 40; ++k) {
        double all = 0;
        for (int i = 0; i < 300; ++i) {
            played::next(true, 20);
            const auto from = std::chrono::steady_clock::now();
            b->calls->poll(*b->native, i, f);
            all += std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count();
        }
        best = std::min(best, all / 300);
    }
    std::printf("a frame with %d planes and %d anchors: %.2f us\n", int(f.planes.size()), int(f.anchors.size()), best);
}
} // namespace

int main(int argc, char** argv) {
    java::Machine java;
    if (!java.start(NEMI_TEST_CLASSES)) return std::puts("no Java here: nothing tested"), 0;
    const int64_t game = java.make("software/nemi/platform/Game");
    if (!game) return std::puts("no classes: javac is missing, nothing tested"), 0;
    nemi::platform::detail::androidGame.vm = int64_t(reinterpret_cast<intptr_t>(java.vm()));
    nemi::platform::detail::androidGame.activity = game;
    if (argc > 1 && !std::strcmp(argv[1], "time")) return measure(), 0;
    g_print = argc > 1 && !std::strcmp(argv[1], "print");
    run(game);
    std::fprintf(stderr, "sum 0x%llx\n", (unsigned long long)g_sum);
    return g_sum == kWant ? 0 : 1;
}
