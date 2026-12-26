#include "apps/client/ClientPulse.h"
#if defined(_WIN32) && (defined(near) || defined(far))
#error "ClientPulse must not leak the Windows near and far macros"
#endif
#include "tests/AlwaysCheck.h"
#include <algorithm>
#include <fstream>
#include <limits>
#include <utility>
#include <vector>

using nemi::client::ClientPulse;
using Router = nemi::gfx::GpuTimingRouter;
using Clock = std::chrono::steady_clock;
using namespace std::chrono_literals;

namespace {
struct Device {
    Router router;
    uint64_t serial = 0;
    std::vector<uint64_t> issued;
    std::vector<Router::Sample> completed;

    Router& gpuTimingRouter() { return router; }
    uint64_t frameSerial() const { return serial; }
    bool timeGpuFrame(uint64_t tag) { issued.push_back(tag); return true; }
    auto takeGpuTimings() { return std::exchange(completed, {}); }
};

std::string read(const std::string& path) {
    std::ifstream in(path);
    NEMI_TEST_CHECK(in);
    return {std::istreambuf_iterator<char>(in), {}};
}
} // namespace

int main() {
    Device device;
    const auto path = "pulse-client-" + std::to_string(Clock::now().time_since_epoch().count()) + ".jsonl";
    NEMI_TEST_CHECK(!ClientPulse::start(device, nullptr, nullptr, true));
    NEMI_TEST_CHECK(!ClientPulse::start(device, "", nullptr, true));
    NEMI_TEST_CHECK(!ClientPulse::start(device, path.c_str(), "10oops", true));
    NEMI_TEST_CHECK(!ClientPulse::start(device, path.c_str(), "nan", true));
    NEMI_TEST_CHECK(device.router.subscribers() == 0);

    const auto other = device.router.subscribe();
    NEMI_TEST_CHECK(device.router.request(device, other, 17));
    auto capture = ClientPulse::start(device, path.c_str(), "25", true);
    NEMI_TEST_CHECK(capture);
    const Clock::time_point start{};
    // Unknown serial and late startup do not attribute GPU time or fire a trigger.
    NEMI_TEST_CHECK(capture->begin(device, start, true));
    NEMI_TEST_CHECK(!capture->memoryDue(start));
    NEMI_TEST_CHECK(!ClientPulse::bytesFromMiB(-1));
    NEMI_TEST_CHECK(!ClientPulse::bytesFromMiB(std::numeric_limits<double>::infinity()));
    NEMI_TEST_CHECK(!ClientPulse::bytesFromMiB(std::numeric_limits<double>::quiet_NaN()));
    NEMI_TEST_CHECK(ClientPulse::bytesFromMiB(1.5) == 1572864);
    capture->finish(start + 14ms);
    capture->afterFrame(start + 13ms); // invalid boundary is omitted
    device.serial = 17;
    auto* sample = capture->begin(device, start + 40ms, false);
    NEMI_TEST_CHECK(sample && sample == capture->pending());
    NEMI_TEST_CHECK(capture->memoryDue(start + 40ms));
    sample->memory.emplace().processBytes = ClientPulse::bytesFromMiB(1.5);
    nemi::render::Camera camera;
    camera.setPose({1, 2, 3}, {});
    capture->camera(*sample, camera, 960, 540);
    NEMI_TEST_CHECK(!sample->pose);
    sample->shadows = 0;
    sample->postfx = 3;
    int calls = 0;
    ClientPulse::measure(nullptr, "render.fx", [&] { ++calls; });
    ClientPulse::measure(sample, "render.scene", [&] { ++calls; });
    ClientPulse::measureType(nullptr, nemi::pulse::ResourceKind::Load, 19, [&] { ++calls; });
    ClientPulse::measureType(sample, nemi::pulse::ResourceKind::Wait, 33, [&] { ++calls; });
    NEMI_TEST_CHECK(calls == 4);
    NEMI_TEST_CHECK(sample->hasCamera && sample->eye[0] == 1 && sample->eye[2] == 3 && sample->yaw == 0);
    sample->region = "map.4";
    sample->tick = 71;
    sample->addScope("scene", 3);
    sample->addEvent("ready");
    capture->afterFrame(start + 45ms); // not finished
    capture->finish(start + 46ms);
    capture->afterFrame(start + 51ms);
    capture->afterFrame(start + 57ms); // host overlay, do not move the boundary
    device.serial = 21;
    auto* next = capture->begin(device, start + 68ms, false);
    NEMI_TEST_CHECK(next && !next->hasCamera && !next->tick);
    NEMI_TEST_CHECK(!next->memory && !capture->memoryDue(start + 68ms));
    capture->camera(*next, camera, 960, 540);
    capture->finish(start + 73ms);
    NEMI_TEST_CHECK(device.issued.size() == 3);
    // Reverse GPU completion order and an independent subscriber with the same client tag.
    device.completed = {{device.issued[2], 0, false}, {device.issued[1], 13, true}, {device.issued[0], 91, true}};
    device.serial = 24;
    NEMI_TEST_CHECK(capture->begin(device, start + 84ms, false));
    NEMI_TEST_CHECK(!capture->memoryDue(start + 539ms));
    NEMI_TEST_CHECK(capture->memoryDue(start + 540ms));
    NEMI_TEST_CHECK(capture->shutdown(device));
    NEMI_TEST_CHECK(device.router.subscribers() == 1 && device.router.pendingRequests() == 0);
    const auto delivered = device.router.take(other);
    NEMI_TEST_CHECK(delivered.size() == 1 && delivered[0].tag == 17 && delivered[0].milliseconds == 91);
    const auto bytes = read(path);
    NEMI_TEST_CHECK(bytes.find(R"("pacing":{"endFrameMs":5,"nextFrameMs":17})") != std::string::npos);
    NEMI_TEST_CHECK(bytes.find("pacing") == bytes.rfind("pacing"));
    NEMI_TEST_CHECK(bytes.find(R"("stream.wait":)") != std::string::npos);
    NEMI_TEST_CHECK(bytes.find(R"("kind":"type_wait","id":"type.33")") != std::string::npos);
    NEMI_TEST_CHECK(bytes.find("type.19") == std::string::npos);
    NEMI_TEST_CHECK(bytes.find(R"("samples":1,"firstBytes":1572864)") != std::string::npos);
    NEMI_TEST_CHECK(bytes.find(R"("ms":28,"body":6)") != std::string::npos);
    NEMI_TEST_CHECK(bytes.find(R"("trigger":"threshold")") != std::string::npos);
    NEMI_TEST_CHECK(bytes.find(R"("gpu":17,"ms":13)") != std::string::npos);
    NEMI_TEST_CHECK(bytes.find(R"("gpu":21)") == std::string::npos);
    NEMI_TEST_CHECK(bytes.find(R"("serial":24)") == std::string::npos);
    NEMI_TEST_CHECK(bytes.find(R"("shadows":0,"postfx":3)") != std::string::npos);
    NEMI_TEST_CHECK(bytes.find(R"("tick":71)") != std::string::npos);
    NEMI_TEST_CHECK(bytes.find(R"("region":"map.4")") != std::string::npos);
    NEMI_TEST_CHECK(bytes.find(R"("events":["first_view","ready"])") != std::string::npos);
    NEMI_TEST_CHECK(bytes.find("first_view") == bytes.rfind("first_view"));
    NEMI_TEST_CHECK(bytes.find(R"("render.scene":)") != std::string::npos);
    NEMI_TEST_CHECK(bytes.find(R"("scene":3)") != std::string::npos);

    auto duplicate = ClientPulse::start(device, path.c_str(), nullptr, false);
    NEMI_TEST_CHECK(duplicate && duplicate->begin(device, start, false));
    NEMI_TEST_CHECK(duplicate->begin(device, start + 1ms, false));
    NEMI_TEST_CHECK(!duplicate->shutdown(device));
    NEMI_TEST_CHECK(read(path) == bytes);
    NEMI_TEST_CHECK(std::filesystem::remove(path));

    // Browser export finishes while the client is still alive. The same
    // exclusive native writer is used with the tab's in-memory filesystem.
    for (const char* bad : {"0", "-1", "1801", "2x", "42949672960"})
        NEMI_TEST_CHECK(!ClientPulse::start(device, path.c_str(), "0", false, false, bad));
    NEMI_TEST_CHECK(!ClientPulse::start(device, path.c_str(), "15", false, false, "2"));
    auto bounded = ClientPulse::start(device, path.c_str(), "0", false, false, "2");
    NEMI_TEST_CHECK(bounded && !bounded->ready());
    NEMI_TEST_CHECK(bounded->begin(device, start, true));
    NEMI_TEST_CHECK(bounded->begin(device, start + 10ms, false));
    NEMI_TEST_CHECK(bounded->begin(device, start + 20ms, true));
    NEMI_TEST_CHECK(bounded->begin(device, start + 30ms, false));
    NEMI_TEST_CHECK(!bounded->ready() && !std::filesystem::exists(path));
    NEMI_TEST_CHECK(!bounded->begin(device, start + 40ms, false));
    NEMI_TEST_CHECK(bounded->ready() && !bounded->pending());
    NEMI_TEST_CHECK(bounded->shutdown(device));
    const auto window = read(path);
    NEMI_TEST_CHECK(std::count(window.begin(), window.end(), '\n') == 4);
    NEMI_TEST_CHECK(std::filesystem::remove(path));
}
