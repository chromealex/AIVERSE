#include "apps/client/ClientPulse.h"
#include "tests/AlwaysCheck.h"
#include <utility>

using namespace std::chrono_literals;
using nemi::client::ClientPulse;
using nemi::client::ClientPulseRoute;
using nemi::render::Camera;
using Clock = std::chrono::steady_clock;

namespace {
struct Device {
    nemi::gfx::GpuTimingRouter router;
    auto& gpuTimingRouter() { return router; }
    uint64_t frameSerial() const { return 0; }
    bool timeGpuFrame(uint64_t) { return false; }
    std::vector<nemi::gfx::GpuTimingRouter::Sample> takeGpuTimings() { return {}; }
};

std::string read(const std::string& path) {
    std::ifstream in(path);
    NEMI_TEST_CHECK(in);
    return {std::istreambuf_iterator<char>(in), {}};
}

std::string replaceOne(std::string s, std::string_view before, std::string_view after) {
    const auto at = s.find(before);
    NEMI_TEST_CHECK(at != std::string::npos);
    return s.replace(at, before.size(), after);
}
} // namespace

int main() {
    Device dev;
    const auto dir = std::filesystem::path("pulse-route-" + std::to_string(Clock::now().time_since_epoch().count()));
    NEMI_TEST_CHECK(std::filesystem::create_directory(dir));
    const auto source = (dir / "src.jsonl").string();
    const auto output = (dir / "out.jsonl").string();
    const auto invalid = (dir / "invalid.jsonl").string();
    const Clock::time_point t{};
    auto record = ClientPulse::start(dev, source.c_str(), nullptr, false);
    NEMI_TEST_CHECK(record);
    Camera a, b;
    a.target = {2.1f, 4, 17.5f};
    a.yaw = 0.1234567f;
    a.pitch = 0.61f;
    a.zNear = 0.05f;
    a.zFar = 3300;
    a.lensShift = {-0.03f, 0.002f};
    b.target = {-17, 0, 0};
    b.ortho = true;
    b.orthoHalfHeightOverride = 3.42f;
    b.designAspect = 1.7778f;
    auto* sample = record->begin(dev, t, false);
    NEMI_TEST_CHECK(sample);
    sample->region = "map.8";
    record->camera(*sample, a, 960, 540);
    // A richer source must still replay only camera inputs, never the source
    // counters, timings or loading dependencies.
    sample->memory.emplace().processBytes = 524288;
    sample->streaming = nemi::pulse::Streaming{1, 0, 0, 12};
    NEMI_TEST_CHECK(sample->resources.add(nemi::pulse::ResourceKind::Load, 19, 3));
    record->finish(t + 10ms);
    record->afterFrame(t + 16ms);
    const auto pose1 = sample->pose;
    sample = record->begin(dev, t + 30ms, false);
    NEMI_TEST_CHECK(sample);
    sample->region = "map.8";
    record->camera(*sample, b, 960, 540);
    const auto pose2 = sample->pose;
    NEMI_TEST_CHECK(record->begin(dev, t + 55ms, false));
    NEMI_TEST_CHECK(record->shutdown(dev));
    NEMI_TEST_CHECK(pose1 && pose2);
    const auto data = read(source);
    NEMI_TEST_CHECK(data.find("memoryHistory") != std::string::npos);
    NEMI_TEST_CHECK(data.find("type.19") != std::string::npos);

    auto replay = ClientPulse::start(dev, output.c_str(), "0", false);
    NEMI_TEST_CHECK(replay && replay->route.load(source.c_str(), nullptr));
    sample = replay->begin(dev, t, true);
    NEMI_TEST_CHECK(sample);
    Camera view;
    replay->route.apply(*sample, view, 960, 540);
    NEMI_TEST_CHECK(!sample->routeFrame);
    replay->camera(*sample, view, 960, 540);
    for (int i = 1; i <= 2; ++i) {
        sample = replay->begin(dev, t + i * 18ms, false);
        NEMI_TEST_CHECK(sample);
        sample->region = "map.8";
        replay->route.apply(*sample, view, 960, 540);
        replay->camera(*sample, view, 960, 540);
        NEMI_TEST_CHECK(sample->routeFrame == uint64_t(i));
        NEMI_TEST_CHECK(sample->pose == (i == 1 ? pose1 : pose2));
        NEMI_TEST_CHECK(!replay->route.publishable());
    }
    // The following entry closes the second interval without creating a third one.
    NEMI_TEST_CHECK(!replay->begin(dev, t + 94ms, false));
    NEMI_TEST_CHECK(replay->route.complete() && replay->shutdown(dev));
    const auto result = read(output);
    NEMI_TEST_CHECK(result.find("memoryHistory") == std::string::npos);
    NEMI_TEST_CHECK(result.find("type.19") == std::string::npos);
    NEMI_TEST_CHECK(result.find("pacing") == std::string::npos);
    NEMI_TEST_CHECK(result.find(R"("routeFrame":1)") != std::string::npos);
    NEMI_TEST_CHECK(result.find(R"("routeFrame":2)") != std::string::npos);
    NEMI_TEST_CHECK(result.find(R"("ms":58)") != std::string::npos);
    NEMI_TEST_CHECK(result.find(R"("f":4)") == std::string::npos);
    NEMI_TEST_CHECK(result.find("first_view") == result.rfind("first_view"));

    for (int failure = 0; failure < 4; ++failure) {
        auto check = ClientPulse::start(dev, invalid.c_str(), "0", false);
        NEMI_TEST_CHECK(check && check->route.load(source.c_str(), ""));
        sample = check->begin(dev, t, false);
        NEMI_TEST_CHECK(sample);
        sample->region = failure == 1 ? "map.9" : "map.8";
        check->route.apply(*sample, view, failure == 2 ? 1024 : 960, 540);
        if (failure == 3) view.fovY *= 0.5f;
        check->camera(*sample, view, 960, 540);
        if (failure) NEMI_TEST_CHECK(!check->begin(dev, t + 20ms, false) && check->route.failed());
        NEMI_TEST_CHECK(!check->shutdown(dev) && !std::filesystem::exists(invalid));
    }
    NEMI_TEST_CHECK(!ClientPulseRoute{}.load(source.c_str(), "1"));
    NEMI_TEST_CHECK(!ClientPulseRoute{}.load(nullptr, nullptr));
    for (const auto& text : {
        std::string("{}\n"), data + "invalid", std::string(16385, ' '),
        replaceOne(data, "first_view", "unknown"), replaceOne(data, R"("v":1)", R"("v":1,"v":1)"),
        replaceOne(data, R"("v":1)", R"("v":2)"), replaceOne(data, R"("distance":30)", R"("distance":-2)"),
        replaceOne(data, R"("distance":30)", R"("distance":30e+)"),
        replaceOne(data, R"("size":[960,540])", R"("size":[960.1,540])"),
        replaceOne(data, R"("ortho":false)", R"("ortho":0)"),
        replaceOne(data, R"("map.8")", R"("map.77")"), replaceOne(data, R"("f":2)", R"("f":1)"),
        replaceOne(data, R"("target":[)", R"("target":[10,)")}) {
        nemi::platform::writeNewFileDurably(invalid, text, "invalid route fixture");
        ClientPulseRoute rejected;
        NEMI_TEST_CHECK(!rejected.load(invalid.c_str(), nullptr) && !rejected.publishable());
        NEMI_TEST_CHECK(std::filesystem::remove(invalid));
    }
    NEMI_TEST_CHECK(std::filesystem::remove(output));
    NEMI_TEST_CHECK(std::filesystem::remove(source));
    NEMI_TEST_CHECK(std::filesystem::remove(dir));
}
