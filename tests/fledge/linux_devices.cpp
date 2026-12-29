// Cameras, pads and motors of Linux (engine/system/fledge/camera_v4l2.fdg and pads.fdg) on devices that this program plays itself: the calls of
// the system for /dev/video*, /dev/input/* and /sys/class/input end here. What the program hears, and what the devices are asked, has the
// digest of the C++ that the Fledge code replaced (engine/video/linux/CameraV4l2.cpp, engine/platform/gamepad and haptics before 6.0).
#include "engine/platform/Gamepad.h"
#include "engine/platform/Haptics.h"
#include "engine/video/CameraCapture.h"

#include <dirent.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <linux/input.h>
#include <linux/joystick.h>
#include <linux/videodev2.h>
#include <poll.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>

#include <cerrno>
#include <chrono>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>

namespace {
std::string g_log, g_case;   // what the devices were asked; which faults they have
std::mutex g_one;
bool with(const char* fault) { return g_case.find(fault) != std::string::npos; }
void note(const char* format, ...) {
    char line[256];
    va_list a;
    va_start(a, format);
    std::vsnprintf(line, sizeof line, format, a);
    va_end(a);
    const std::lock_guard lock(g_one);
    g_log += line;
    g_log += '\n';
}
int fails(int why) { errno = why; return -1; }

enum { kMeta = 900, kCamera = 901, kStick = 910, kEvents = 920, kEnd = 930 };
constexpr intptr_t kFolder = 0x1000;

// The camera
std::vector<uint8_t> g_buffer[3];
uint32_t g_size, g_pixels, g_stride;
std::vector<uint32_t> g_queue;
int g_frame;

int camera(int file, unsigned long what, void* p) {
    static int calls;
    if (with("intr") && ++calls % 3 == 0) return fails(EINTR);
    switch (what) {
    case VIDIOC_QUERYCAP: {
        auto& c = *static_cast<v4l2_capability*>(p);
        std::strcpy(reinterpret_cast<char*>(c.card), file == kMeta ? "meta" : "Camera with a long name 1234567");
        c.capabilities = V4L2_CAP_VIDEO_CAPTURE | V4L2_CAP_STREAMING | V4L2_CAP_DEVICE_CAPS;
        c.device_caps = file == kMeta ? V4L2_CAP_META_CAPTURE : V4L2_CAP_VIDEO_CAPTURE | V4L2_CAP_STREAMING;
        return 0;
    }
    case VIDIOC_ENUM_FMT: {
        static constexpr uint32_t kAll[] = {V4L2_PIX_FMT_H264, V4L2_PIX_FMT_YUYV, V4L2_PIX_FMT_NV12};
        auto& f = *static_cast<v4l2_fmtdesc*>(p);
        if (f.index >= 3 || f.type != V4L2_BUF_TYPE_VIDEO_CAPTURE || with("nofmt")) return fails(EINVAL);
        f.pixelformat = kAll[f.index];
        return 0;
    }
    case VIDIOC_ENUM_FRAMESIZES: {
        auto& s = *static_cast<v4l2_frmsizeenum*>(p);
        if (s.pixel_format == V4L2_PIX_FMT_NV12) {
            if (s.index) return fails(EINVAL);
            s.type = V4L2_FRMSIZE_TYPE_STEPWISE;
            s.stepwise = {16, 33, 1, 16, 17, 1};
            return 0;
        }
        static constexpr uint32_t kSizes[][2] = {{64, 48}, {128, 72}, {192, 108}};
        if (s.index >= 3) return fails(EINVAL);
        s.type = V4L2_FRMSIZE_TYPE_DISCRETE;
        s.discrete = {kSizes[s.index][0], kSizes[s.index][1]};
        return 0;
    }
    case VIDIOC_ENUM_FRAMEINTERVALS: {
        auto& i = *static_cast<v4l2_frmivalenum*>(p);
        if (i.index >= 3) return fails(EINVAL);
        i.type = i.index == 1 ? V4L2_FRMIVAL_TYPE_CONTINUOUS : V4L2_FRMIVAL_TYPE_DISCRETE;
        i.discrete = i.index == 2 ? v4l2_fract{1001, 30000} : v4l2_fract{1, 10 + i.width / 64};
        return 0;
    }
    case VIDIOC_S_FMT: {
        auto& f = static_cast<v4l2_format*>(p)->fmt.pix;
        note("format %u %u %x %u", f.width, f.height, f.pixelformat, f.field);
        if (with("fmtfail")) return fails(EBUSY);
        if (with("switch")) f.pixelformat = V4L2_PIX_FMT_H264;
        const uint32_t row = f.width * (f.pixelformat == V4L2_PIX_FMT_YUYV ? 2 : 1);
        f.bytesperline = with("nostride") ? 0 : row + 32;
        g_stride = f.bytesperline ? f.bytesperline : row;
        g_pixels = f.pixelformat;
        f.quantization = with("full") ? V4L2_QUANTIZATION_FULL_RANGE : V4L2_QUANTIZATION_DEFAULT;
        g_size = g_stride * (f.height + (g_pixels == V4L2_PIX_FMT_NV12 ? (f.height + 1) / 2 : 0));
        return 0;
    }
    case VIDIOC_S_PARM: {
        auto& t = static_cast<v4l2_streamparm*>(p)->parm.capture.timeperframe;
        note("rate %u/%u", t.numerator, t.denominator);
        if (with("noparm")) return fails(ENOTTY);
        t.denominator *= 2;
        return 0;
    }
    case VIDIOC_REQBUFS: static_cast<v4l2_requestbuffers*>(p)->count = with("onebuf") ? 1 : 3; return 0;
    case VIDIOC_QUERYBUF: {
        auto& b = *static_cast<v4l2_buffer*>(p);
        if (with("noquery")) return fails(EINVAL);
        b.length = g_size;
        b.m.offset = b.index * 4096;
        return 0;
    }
    case VIDIOC_QBUF: g_queue.push_back(static_cast<v4l2_buffer*>(p)->index); return 0;
    case VIDIOC_STREAMON: note("on"); return with("noon") ? fails(EIO) : 0;
    case VIDIOC_STREAMOFF: note("off"); return 0;
    case VIDIOC_DQBUF: {
        auto& b = *static_cast<v4l2_buffer*>(p);
        if (g_frame > 30) return fails(ENODEV);   // unplugged
        if (g_queue.empty() || g_frame % 7 == 3) { ++g_frame; return fails(EAGAIN); }
        b.index = g_queue.front();
        g_queue.erase(g_queue.begin());
        b.bytesused = g_frame % 11 == 5 ? 100 : g_size;   // now and then half a picture, or a broken one
        b.flags = g_frame % 13 == 6 ? V4L2_BUF_FLAG_ERROR : 0;
        b.timestamp = {5000000000 + g_frame, g_frame * 1000 + 7};
        for (uint32_t k = 0; k < g_size; ++k) g_buffer[b.index][k] = uint8_t((k * 2654435761u >> 13) + uint32_t(g_frame) * 17);
        ++g_frame;
        return 0;
    }
    }
    note("unknown %lx", what);
    return fails(ENOTTY);
}

// The pads in places 0 and 2; the second one leaves after a while and has no name.
uint32_t g_random = 7;
int chance() { return int((g_random = g_random * 1103515245u + 12345u) >> 16); }
int g_reads, g_entry, g_sets;

int pad(int file, unsigned long what, void* p) {
    if (what == JSIOCGNAME(128)) {
        if (file == kStick + 2) return fails(ENOTTY);
        std::strcpy(static_cast<char*>(p), "Pad of a test");
        return 14;
    }
    if (what == EVIOCGBIT(EV_FF, 16)) {
        std::memset(p, 0, 16);
        if (!with("nomotor")) static_cast<uint8_t*>(p)[FF_RUMBLE / 8] = 1 << FF_RUMBLE % 8;
        return 16;
    }
    if (what == EVIOCSFF) {
        auto& e = *static_cast<ff_effect*>(p);
        note("effect %x %d %d %d %d", e.type, e.id, e.replay.length, e.u.rumble.strong_magnitude, e.u.rumble.weak_magnitude);
        if (with("setfail") && ++g_sets == 5) return fails(EINVAL);
        if (e.id < 0) e.id = int16_t(file - kEvents + 3);
        return 0;
    }
    note("unknown %lx", what);
    return -1;
}

int device(const char* path, int how) {   // -2: a true file
    int i = 0;
    if (!std::strcmp(path, "/dev/video0")) return kMeta;
    if (!std::strcmp(path, "/dev/video1")) return with("busy") ? fails(EBUSY) : kCamera;
    if (!std::strncmp(path, "/dev/video", 10)) return fails(ENOENT);
    if (std::sscanf(path, "/dev/input/js%d", &i) == 1) return i == 0 || (i == 2 && g_reads < 60) ? kStick + i : fails(ENOENT);
    if (std::sscanf(path, "/dev/input/event%d", &i) == 1) { note("open event %d %x", i, how); return kEvents + i; }
    return -2;
}
template <class F>
F* real(const char* name) { return reinterpret_cast<F*>(dlsym(RTLD_NEXT, name)); }
} // namespace

extern "C" {
int open(const char* path, int how, ...) {
    if (const int file = device(path, how); file != -2) return file;
    va_list a;
    va_start(a, how);
    const int mode = va_arg(a, int);
    va_end(a);
    return real<int(const char*, int, int)>("open")(path, how, mode);
}
int close(int file) {
    if (file < kMeta || file >= kEnd) return real<int(int)>("close")(file);
    if (file != kMeta) note("close %d", file);
    return 0;
}
int ioctl(int file, unsigned long what, ...) noexcept {
    va_list a;
    va_start(a, what);
    void* p = va_arg(a, void*);
    va_end(a);
    if (file < kMeta || file >= kEnd) return real<int(int, unsigned long, void*)>("ioctl")(file, what, p);
    return file < kStick ? camera(file, what, p) : pad(file, what, p);
}
void* mmap(void* at, size_t n, int protect, int flags, int file, off_t offset) noexcept {
    if (file != kCamera) return real<void*(void*, size_t, int, int, int, off_t)>("mmap")(at, n, protect, flags, file, offset);
    note("map %zu %d %d %d", n, protect, flags, int(offset));
    g_buffer[offset / 4096].assign(n, 0);
    return g_buffer[offset / 4096].data();
}
int munmap(void* at, size_t n) noexcept {
    for (const auto& b : g_buffer)
        if (at && at == b.data()) { note("unmap %zu", n); return 0; }
    return real<int(void*, size_t)>("munmap")(at, n);
}
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized" // glibc declares `p` as written only, but `fd` is read
int poll(pollfd* p, nfds_t n, int time) {
    if (n != 1 || p->fd != kCamera) return real<int(pollfd*, nfds_t, int)>("poll")(p, n, time);
    std::this_thread::sleep_for(std::chrono::microseconds(100));
    p->revents = p->events;
    return p->events == POLLIN;
}
#pragma GCC diagnostic pop
ssize_t read(int file, void* to, size_t n) {
    if (file < kStick || file >= kEvents) return real<ssize_t(int, void*, size_t)>("read")(file, to, n);
    if (file == kStick + 2 && ++g_reads > 200) return fails(ENODEV);
    if (chance() % 4 == 0) return fails(EAGAIN);
    js_event e{};
    e.type = uint8_t(chance() % 5 ? 1 + chance() % 2 : 3);
    e.number = uint8_t(chance() % 12);
    e.value = int16_t(chance() % 6 ? chance() : chance() % 2 ? 32767 : -32768);
    if (chance() % 5 == 0) e.type |= JS_EVENT_INIT;
    std::memcpy(to, &e, sizeof e);
    return sizeof e;
}
ssize_t write(int file, const void* from, size_t n) {
    if (file < kEvents || file >= kEnd) return real<ssize_t(int, const void*, size_t)>("write")(file, from, n);
    const auto& e = *static_cast<const input_event*>(from);
    note("play %d %zu %d %d %d", file, n, e.type, e.code, e.value);
    return ssize_t(n);
}
DIR* opendir(const char* path) {
    if (std::strncmp(path, "/sys/class/input/js", 19)) return real<DIR*(const char*)>("opendir")(path);
    g_entry = 0;
    return reinterpret_cast<DIR*>(kFolder + path[19] - '0');
}
dirent* readdir(DIR* d) {
    const intptr_t place = reinterpret_cast<intptr_t>(d) - kFolder;
    if (place < 0 || place > 4) return real<dirent*(DIR*)>("readdir")(d);
    static dirent e;
    static constexpr const char* kNames[] = {"id", "power", "event"};
    if (g_entry > 2) return nullptr;
    std::snprintf(e.d_name, sizeof e.d_name, g_entry == 2 ? "%s%d" : "%s", kNames[g_entry], int(place));
    ++g_entry;
    return &e;
}
int closedir(DIR* d) {
    const intptr_t place = reinterpret_cast<intptr_t>(d) - kFolder;
    return place < 0 || place > 4 ? real<int(DIR*)>("closedir")(d) : 0;
}
}

namespace nemi::video {
std::vector<CameraDevice> v4l2CameraList();
std::unique_ptr<CameraStream> v4l2CameraOpen(std::string_view, const CameraConfig&, CameraFrameSink&, std::string*);
}
static nemi::platform::GamepadState g_pads[nemi::platform::kMaxGamepads];
namespace nemi::platform { const GamepadState& gamepad(int i) { return g_pads[i]; } }

namespace {
using namespace nemi;

uint64_t digest(const void* p, size_t n, uint64_t h = 1469598103934665603ull) {
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 1099511628211ull;
    return h;
}

void cameras() {
    for (const char* faults : {"", "busy", "nofmt", "fmtfail", "switch", "nostride full", "noparm", "onebuf", "noquery", "noon", "intr"})
        for (const int width : {128, 20}) {
            g_case = faults;
            note("== %s %d", faults, width);
            g_queue.clear();
            g_frame = 0;
            for (const auto& d : video::v4l2CameraList()) {
                note("%s '%s'", d.id.c_str(), d.name.c_str());
                for (const auto& m : d.modes) note("%dx%d %d %s", m.width, m.height, m.fps, m.format.c_str());
            }
            video::CameraConfig c;
            c.width = width;
            c.height = width / 2;
            c.fps = width == 20 ? 0 : 30;
            video::CameraFrameSink sink;
            std::string error;
            const auto cam = video::v4l2CameraOpen("/dev/video1", c, sink, &error);
            if (!cam) { note("no: %s", error.c_str()); continue; }
            while (sink.error().empty()) std::this_thread::sleep_for(std::chrono::milliseconds(1));
            video::VideoFrame f;
            uint64_t n = 0;
            sink.take(f, 0, n);
            note("%dx%d %d: %d pictures, %s", cam->width(), cam->height(), cam->fps(), int(sink.count()), sink.error().c_str());
            const auto& y = f.yuv;
            note("%016llx %lld %d", static_cast<unsigned long long>(digest(y.u.data(), y.u.size(), digest(y.y.data(), y.y.size()))), static_cast<long long>(f.ptsUs), int(y.colorSpace.range));
        }
}

void pads(const char* faults) {
    using namespace platform;
    g_case = faults;
    note("== %s", faults);
    const auto& b = haptics::detail::platformBackend();
    for (int k = 0; k < 160; ++k) {
        platform::detail::pollGamepadBackend(g_pads);
        for (const auto& p : g_pads) note("%d '%s' %016llx", p.connected, p.name.c_str(), static_cast<unsigned long long>(digest(p.axes, sizeof p.axes, digest(p.buttons, sizeof p.buttons))));
        haptics::DeviceInfo d[8];
        const int n = b.devices(d, k % 5 ? 8 : 1);
        for (int i = 0; i < n; ++i) note("motors %d %s %d %d %d", d[i].index, d[i].name.c_str(), int(d[i].kind), d[i].dualMotor, d[i].amplitude);
        static constexpr float kPower[] = {0, 0.1f, 0.5f, 1, 2, -1};
        b.motors(k % 6 - 1, kPower[k % 6], kPower[k / 6 % 6]);
        if (k % 9 == 0) b.stop(0);
    }
}
} // namespace

int main(int argc, char**) {
    cameras();
    pads("setfail");
    if (argc > 1) std::fputs(g_log.c_str(), stdout);
    const uint64_t got = digest(g_log.data(), g_log.size());
    constexpr uint64_t kWant = 0x1c5fbc91eb992541;
    std::printf("%s %016llx\n", got == kWant ? "ok" : "DIFFERENT", static_cast<unsigned long long>(got));
    return got == kWant ? 0 : 1;
}
