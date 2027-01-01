// The window of Android (engine/platform/android/PlatformAndroid.cpp) on a phone that this computer plays (played_android.cpp): the size of the
// picture, OpenGL ES, the files of the APK, a long frame, the times of frames and what comes from Java. Each scene is a whole run of a game in a
// process of its own. The sum is that of the C++ with EGL and the asset manager that the Fledge code took the place of.
#include "engine/gfx/Gfx.h"
#include "engine/pack/PackWriter.h"
#include "engine/platform/PlatformCommon.h"
#include "engine/platform/android/AndroidGame.h"
#include "tests/fledge/android_shim/android_native_app_glue.h"
#include "tests/fledge/played_android.h"

#include <atomic>
#include <chrono>
#include <cstring>
#include <ctime>
#include <dlfcn.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <thread>
#include <unistd.h>

using namespace nemi;

void android_main(android_app* app);
extern "C" {
void Java_software_nemi_platform_NemiActivity_nativeKey(JNIEnv*, jclass, jint);
void Java_software_nemi_platform_NemiActivity_nativeKeyboard(JNIEnv*, jclass, jint);
void Java_software_nemi_platform_NemiActivity_nativeSafeArea(JNIEnv*, jclass, jint, jint, jint, jint);
void Java_software_nemi_platform_NemiActivity_nativeTextInputEnded(JNIEnv*, jclass);
}

namespace {
constexpr uint64_t kWant = 0xaf82a4446d892ecaull;
constexpr int kScenes = 9;

int g_scene, g_frame, g_out = 1;
std::atomic<int64_t> g_nanoseconds{5'000'000'000};   // the clock of the phone
android_app g_app{};
ANativeActivity g_activity{};
std::vector<int> g_orders;   // what the system tells the game before a frame

void line(const std::string& s) { phone().line(s); }
std::string number(double v) {
    char out[40];
    std::snprintf(out, sizeof out, "%g ", v);
    return out;
}
void logged() {   // the log so far, without the lines that the thread of the prints brings at any time
    auto& p = phone();
    const std::lock_guard<std::mutex> only(p.lock);
    std::string prints;
    for (const auto& one : p.logged) (one.find("printed") == std::string::npos ? p.text : prints) += "log " + one + "\n";
    p.logged.clear();
    p.text += prints;
}
void order(android_app* app, android_poll_source*) {
    const int one = g_orders.front();
    g_orders.erase(g_orders.begin());
    line("order " + std::to_string(one));
    app->onAppCmd(app, one);
    if (one == APP_CMD_TERM_WINDOW) app->window = nullptr;
}
android_poll_source g_source{order};

class Device final : public gfx::Device {
public:
    gfx::DeviceInfo info_;
    std::string error_ = "none";
    const gfx::DeviceInfo& info() const override { return info_; }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc&) override { return {1}; }
    void updateBuffer(gfx::BufferHandle, const void*, size_t, size_t) override {}
    void destroyBuffer(gfx::BufferHandle) override {}
    gfx::TextureHandle createTexture(const gfx::TextureDesc&) override { return {1}; }
    void updateTexture(gfx::TextureHandle, int, int, int, int, const void*, int) override {}
    void destroyTexture(gfx::TextureHandle) override {}
    gfx::ShaderHandle createShader(const gfx::ShaderDesc&) override { return {1}; }
    void destroyShader(gfx::ShaderHandle) override {}
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc&) override { return {1}; }
    void destroyPipeline(gfx::PipelineHandle) override {}
    const std::string& lastError() const override { return error_; }
    bool waitForResourceIdle() override { return true; }
    void beginFrame(int w, int h) override { line("frame " + std::to_string(w) + " " + std::to_string(h)); }
    void endFrame() override {}
    void beginPass(const gfx::PassDesc&) override {}
    void endPass() override {}
    void setViewport(const gfx::Rect&) override {}
    void setScissor(const gfx::Rect&) override {}
    void setPipeline(gfx::PipelineHandle) override {}
    void setVertexBuffer(gfx::BufferHandle, size_t) override {}
    void setIndexBuffer(gfx::BufferHandle, size_t) override {}
    void setTexture(int, gfx::TextureHandle) override {}
    void setUniforms(int, const void*, size_t) override {}
    void draw(uint32_t, uint32_t) override {}
    void drawIndexed(uint32_t, uint32_t, int32_t, uint32_t) override {}
};

std::string noise(size_t bytes, uint32_t seed) {
    std::string out(bytes, 0);
    for (char& c : out) c = char((seed = seed * 1664525u + 1013904223u) >> 24);
    return out;
}
void file(const std::string& path, const std::string& bytes, bool mapped, bool readable = true) {
    PlayedPhone::File f{path, bytes, nullptr, readable};
    if (mapped) {   // where it lies in the APK is not the beginning of a page
        char* at = static_cast<char*>(mmap(nullptr, bytes.size() + 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
        std::memcpy(at + 4096 * (bytes.size() % 2) + 64, bytes.data(), bytes.size());
        f.mapped = at + 4096 * (bytes.size() % 2) + 64;
    }
    phone().files.push_back(std::move(f));
}
std::string pack(const std::string& name, uint32_t seed) {
    pack::PackWriter w;
    w.addData(name + "/large.bin", noise(200'001, seed));
    w.addData(name + "/small.txt", "small " + name);
    w.addData(name + "/even.txt", std::string(90'000, 'e'));
    std::string out;
    if (!w.writeToString(out, {})) line("no pack");
    return out;
}
void show(const char* path) {
    std::string out = "before";
    const bool there = platform::readContentFile(path, out);
    uint32_t sum = 17;
    for (const char c : out) sum = sum * 31 + uint8_t(c);
    line(std::string("file ") + path + (there ? " yes " : " no ") + std::to_string(out.size()) + " " + std::to_string(sum));
}
void sizes(const char* when) {
    line(std::string(when) + " " + number(platform::windowWidth()) + number(platform::windowHeight()) + number(platform::framebufferWidth()) +
         number(platform::framebufferHeight()) + number(platform::dpiScale()) + number(platform::renderScaleFactor()));
}

void frame(double dt) {
    ++g_frame;
    line("game " + std::to_string(g_frame) + " " + number(dt));
    g_nanoseconds += 16'600'000;
    if (g_scene <= 3 || g_scene == 7) {
        if (g_frame == 2) g_orders = {APP_CMD_GAINED_FOCUS};
        if (g_frame == 3) {
            for (const float f : {0.75f, 0.75f, 7.0f, 0.1f, 0.0f / 0.0f, 0.6f}) line("factor " + std::to_string(platform::setRenderScaleFactor(f)));
            sizes("asked");
        }
        if (g_frame == 5) g_orders = {APP_CMD_LOST_FOCUS, APP_CMD_TERM_WINDOW, 99, APP_CMD_INIT_WINDOW};
        if (g_frame == 6) phone().width = 1080, phone().height = 2400;
        if (g_frame == 7) platform::setRenderScaleFactor(1.0f);
        if (g_frame == 9) g_orders = {APP_CMD_DESTROY};
        sizes("now");
    } else if (g_scene == 4) {   // the files of the APK
        for (const char* path : {"a.txt", "none.txt", "large.bin", "packed.bin", "broken.bin", "empty.txt", "in/small.txt", "in/large.bin", "in/even.txt"}) show(path);
        for (const char* path : {"more.rpak", "content/slow.rpak", "none.rpak"}) line(std::string("mount ") + path + " " + std::to_string(platform::mountPack(path)));
        for (const char* path : {"more/large.bin", "slow/large.bin", "slow/small.txt", "slow/even.txt", "content/a.txt", "large.bin"}) show(path);
        std::printf("printed one\nprinted two, ");
        std::fprintf(stderr, "printed %s\n", std::string(700, 'x').c_str());
        std::printf("printed three\n\nprinted four\n");
        for (int i = 0; i < 400; ++i) {
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            const std::lock_guard<std::mutex> only(phone().lock);
            size_t n = 0;
            for (const auto& one : phone().logged) n += one.find("printed") != std::string::npos;
            if (n == 4) break;
        }
        platform::requestQuit();
    } else if (g_scene == 5) {   // the times of frames: most are quick, some are slow, by a clock that this test moves
        static uint32_t seed = 5;
        seed = seed * 1664525u + 1013904223u;
        g_nanoseconds += int64_t(seed >> 12) * (seed % 23 == 0 ? 60 : 8);
        if (g_frame == 200) g_orders = {APP_CMD_TERM_WINDOW, APP_CMD_INIT_WINDOW};
    } else if (g_scene == 6) {   // a long frame while events wait
        if (g_frame == 2) {
            auto& p = phone();
            platform::detail::androidHeld.touchBegin(3, 10.5f, 20.0f);
            platform::detail::androidHeld.keyDown(int(platform::Key::A));
            {
                const std::lock_guard<std::mutex> only(p.lock);
                p.events = {{2, 0, false}, {1, 4, false}, {1, 24, false}, {1, 29, true}, {1, 29, false}, {3, 24, false}};
            }
            g_nanoseconds += 3'000'000'000;
            for (int i = 0; i < 400; ++i) {
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
                const std::lock_guard<std::mutex> only(p.lock);
                if (p.next == p.events.size()) break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }
        if (g_frame == 4) {   // from Java
            Java_software_nemi_platform_NemiActivity_nativeKey(nullptr, nullptr, 0);
            Java_software_nemi_platform_NemiActivity_nativeKey(nullptr, nullptr, 1);
            Java_software_nemi_platform_NemiActivity_nativeKeyboard(nullptr, nullptr, 900);
            Java_software_nemi_platform_NemiActivity_nativeSafeArea(nullptr, nullptr, 10, 20, 30, 40);
            Java_software_nemi_platform_NemiActivity_nativeTextInputEnded(nullptr, nullptr);
        }
        if (g_frame == 5) line("covered " + number(platform::softKeyboardHeight()));
        if (g_frame == 6) g_app.destroyRequested = 1, g_orders = {APP_CMD_LOST_FOCUS};
    }
}

void ended() {   // android_main ends the process: this is the last that runs
    logged();
    const std::string& text = phone().text;
    for (size_t at = 0; at < text.size();) {
        const ssize_t n = write(g_out, text.data() + at, text.size() - at);
        if (n <= 0) break;
        at += size_t(n);
    }
    _exit(0);
}

void play(int scene) {
    g_scene = scene;
    auto& p = phone();
    if (scene == 0) p.gpu = "PowerVR B-Series BXM", p.density = 0, p.arguments = "--map 3";
    if (scene == 1) p.gpu = "Adreno (TM) 610", p.width = 1600, p.height = 720, setenv("NEMI_BENCH_UNCAPPED", "1", 1);
    if (scene == 2) p.extensions = "EGL_KHR_image", p.gpu = "Mali-T720", p.width = 480, p.height = 800;
    if (scene == 3) setenv("NEMI_RENDER_SCALE", " 0.6x", 1), p.gpu = "Mali-T720";
    if (scene == 7) p.noCurrent = 1, setenv("NEMI_RENDER_SCALE", "3", 1);
    if (scene == 4) {
        file("content/a.txt", "text of a", true);
        file("content/large.bin", noise(70'001, 1), true);
        file("content/packed.bin", noise(70'000, 2), false);
        file("content/broken.bin", "cannot be a buffer", false, false);
        file("content/empty.txt", "", true);
        file("content/content.rpak", pack("in", 3), true);
        file("content/more.rpak", pack("more", 4), true);
        file("content/slow.rpak", pack("slow", 5), false, false);
    }
    if (scene == 5) setenv("NEMI_PERF_LOG", "1.5", 1), setenv("NEMI_EXIT_AFTER_FRAMES", "500", 1);
    g_activity.internalDataPath = "played-data";
    g_activity.assetManager = reinterpret_cast<AAssetManager*>(intptr_t(51));
    g_app.activity = &g_activity;
    g_app.inputQueue = reinterpret_cast<AInputQueue*>(intptr_t(61));
    g_orders = std::vector<int>{APP_CMD_INIT_WINDOW};
    if (scene == 7) g_orders.push_back(APP_CMD_INIT_WINDOW);
    if (scene == 8) p.noConfig = 1, g_orders.push_back(APP_CMD_DESTROY);
    std::atexit(ended);
    android_main(&g_app);
}
} // namespace

namespace nemi::gfx {
std::unique_ptr<Device> createGLDevice(Backend b) {
    line("device " + std::to_string(int(b)));
    return std::make_unique<::Device>();
}
} // namespace nemi::gfx

extern "C" int clock_gettime(clockid_t which, timespec* out) noexcept {
    static const auto real = reinterpret_cast<int (*)(clockid_t, timespec*)>(dlsym(RTLD_NEXT, "clock_gettime"));
    if (which != CLOCK_MONOTONIC) return real(which, out);
    const int64_t now = g_nanoseconds;
    *out = {now / 1'000'000'000, now % 1'000'000'000};
    return 0;
}

extern "C" int ALooper_pollOnce(int, int*, int*, void** data) {
    if (g_orders.empty()) return *data = nullptr, -3;
    if (g_orders.front() == APP_CMD_INIT_WINDOW) g_app.window = reinterpret_cast<ANativeWindow*>(intptr_t(41));
    *data = &g_source;
    return 1;
}

int nemiMain(int count, char** arguments) {
    line("arguments " + std::to_string(count) + " " + arguments[0] + (count > 2 ? arguments[2] : ""));
    platform::AppConfig cfg;
    platform::AppCallbacks cb;
    cb.init = [](gfx::Device&) { sizes("begin"); };
    cb.frame = [](gfx::Device&, double dt) { frame(dt); };
    cb.event = [](const platform::Event& e) {
        line("event " + std::to_string(int(e.type)) + " " + std::to_string(int(e.key)) + " " + number(e.x) + number(e.y) + std::to_string(e.touchId));
    };
    cb.shutdown = [] { line("shutdown"); };
    const int result = platform::run(cfg, std::move(cb));
    line("over " + std::to_string(g_frame));
    return result;
}

int main(int argc, char** argv) {
    const bool say = argc > 1 && std::strcmp(argv[1], "--print") == 0;
    std::string all;   // nothing is printed before the last scene, so that each has a fresh stdout
    for (int scene = 0; scene < kScenes; ++scene) {
        int ends[2];
        if (pipe(ends) != 0) return 1;
        std::fflush(nullptr);
        const pid_t child = fork();
        if (child == 0) {
            close(ends[0]);
            g_out = ends[1];
            play(scene);
            _exit(1);
        }
        close(ends[1]);
        std::string text = "scene " + std::to_string(scene) + "\n";
        char part[4096];
        for (ssize_t n; (n = read(ends[0], part, sizeof part)) > 0;) text.append(part, size_t(n));
        close(ends[0]);
        int state = 0;
        waitpid(child, &state, 0);
        if (state != 0) text += "ended badly " + std::to_string(state) + "\n";
        all += text;
    }
    uint64_t sum = 0xcbf29ce484222325ull;
    for (const char c : all) sum = (sum ^ uint8_t(c)) * 0x100000001b3ull;
    if (say) std::fputs(all.c_str(), stdout);
    std::printf("android window: %016llx\n", static_cast<unsigned long long>(sum));
    return sum == kWant ? 0 : 1;
}
