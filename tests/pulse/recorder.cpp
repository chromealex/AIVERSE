#include "engine/pulse/Recorder.h"
#include "tests/AlwaysCheck.h"
#include <chrono>
#include <iostream>
#include <string>

using namespace aiverse::pulse;
#define CHECK AIVERSE_TEST_CHECK

namespace {

Frame sample(uint64_t number, double interval = 10) {
    Frame f;
    f.frame = number;
    f.serial = 100 + number;
    f.tick = number / 2;
    f.ms = interval;
    f.bodyMs = interval - 1;
    f.seconds = number * 0.01;
    return f;
}

std::string exportTrace(const Recorder& r) {
    std::ostringstream stream;
    stream << std::hex; // observer stream formatting cannot corrupt JSON
    CHECK(r.writeJsonl(stream));
    return stream.str();
}

void thresholdAndWrap() {
    Recorder r;
    CHECK(!r.active() && !r.ready() && !r.mark() && !r.record(sample(0)));
    CHECK(r.start({2, 2, 20}));
    CHECK(!r.start({1, 0, 0}));
    Frame first = sample(0, 70);
    first.startup = true;
    CHECK(r.record(first) && !r.triggered());
    CHECK(r.recordGpu(100, 19.5));
    for (uint64_t i = 1; i < 13; ++i) CHECK(r.record(sample(i, 20)));
    CHECK(!r.triggered() && r.size() == 3);
    CHECK(!r.recordGpu(102, 10));
    CHECK(r.record(sample(13, 30)) && r.triggered() && !r.ready());
    CHECK(!r.mark() && !r.record(sample(13)));
    CHECK(r.record(sample(14, 33)));
    CHECK(r.active() && r.size() == 4);
    CHECK(r.record(sample(15)) && !r.active() && r.ready() && r.size() == 5);
    CHECK(!r.record(sample(16)));
    CHECK(!r.recordGpu(115, -1) && !r.recordGpu(110, 11) && !r.recordGpu(116, 10));
    CHECK(r.recordGpu(115, 8.5) && r.recordGpu(113, 24) && !r.recordGpu(113, 25));
    std::istringstream input(exportTrace(r));
    std::string line;
    for (int i = 11; i <= 15; ++i) {
        CHECK(std::getline(input, line));
        CHECK(line.starts_with(R"({"f":)" + std::to_string(i) + ','));
        CHECK((line.find(R"("trigger":"threshold")") != std::string::npos) == (i == 13));
        if (i == 13 || i == 15) {
            CHECK(std::getline(input, line));
            CHECK(line == (i == 13 ? R"({"gpu":113,"ms":24,"p":{}})" : R"({"gpu":115,"ms":8.5,"p":{}})"));
        }
    }
    CHECK(!std::getline(input, line));
    CHECK(!r.start({Recorder::kMaxFrames, 0, 0}));
    CHECK(!r.start({1, SIZE_MAX, 0}));
    CHECK(!r.start({0, 0, -1}));
    CHECK(!r.start({0, 0, std::numeric_limits<double>::quiet_NaN()}));
    CHECK(r.ready() && r.size() == 5);
    CHECK(r.start({0, 0, 5}) && r.record(sample(0)) && r.ready());
    CHECK(exportTrace(r).find(R"("gpu")") == std::string::npos);
}

void manualCapture() {
    Recorder r;
    std::ostringstream stream;
    CHECK(!r.writeJsonl(stream));
    CHECK(r.start({0, 1, 0}));
    CHECK(r.record(sample(0, 500)) && !r.triggered());
    CHECK(r.mark() && !r.mark());
    Frame bad = sample(1, std::numeric_limits<double>::infinity());
    CHECK(!r.record(bad));
    bad = sample(1);
    bad.hasCamera = true;
    bad.eye[1] = std::numeric_limits<double>::quiet_NaN();
    CHECK(!r.record(bad));
    bad = sample(1);
    bad.serial = 100;
    CHECK(!r.record(bad));
    bad = sample(1);
    bad.bodyMs = -1;
    CHECK(!r.record(bad));
    Frame f;
    f.frame = 1;
    f.ms = 11;
    f.seconds = 0.25;
    CHECK(f.addEvent("rain") && f.addEvent("rain") && f.addEvent("night"));
    CHECK(!f.region.assign("invalid/path") && !f.addEvent("quoted\"text"));
    CHECK(f.addScope("sim", 2) && f.addScope("sim", 1.5));
    CHECK(!f.addScope("sim", -1) && !f.addScope("gpu", std::numeric_limits<double>::infinity()));
    CHECK(r.record(f) && r.triggered() && !r.writeJsonl(stream));
    CHECK(!r.record(sample(2))); // start clock went backwards
    r.stop();
    CHECK(r.ready() && r.size() == 1);
    CHECK(exportTrace(r) == R"({"f":1,"t":0.25,"ms":11,"startup":false,"s":{"sim":3.5},"ctx":{"events":["rain","night"]},"trigger":"manual"})" "\n");
    stream.setstate(std::ios::badbit);
    CHECK(!r.writeJsonl(stream));
    CHECK(r.start({1, 1, 0}));
    for (int i = 0; i < 5; ++i) CHECK(r.record(sample(i)));
    r.stop();
    CHECK(!r.triggered() && r.size() == 2 && r.ready());
    CHECK(exportTrace(r).find("trigger") == std::string::npos);
}

void boundedLabels() {
    Frame f;
    CHECK(!f.addEvent("") && !f.addEvent(std::string(64, 'a')));
    CHECK(f.region.assign(std::string(63, 'a')));
    CHECK(!f.addScope("bad\nname", 1));
    for (int i = 0; i < 16; ++i) {
        std::string id = "k." + std::to_string(i);
        CHECK(f.addScope(id, 1));
        CHECK(f.addEvent(id) == (i < 8));
    }
    CHECK(!f.addScope("overflow", 1) && f.addScope("k.1", 1));
    CHECK(f.addEvent("k.1"));
}

void emit() {
    Recorder r;
    CHECK(r.start({2, 1, 30}));
    double start = 0;
    for (double ms : {10, 11, 45, 12}) {
        auto f = sample(r.size() + 1, ms);
        f.seconds = start;
        start += ms / 1000;
        f.region = "river";
        f.hasCamera = true;
        f.eye = {10, 2, 6};
        if (ms > 30) CHECK(f.addEvent("rain"));
        CHECK(f.addScope("sim", ms > 30 ? 37 : 3));
        CHECK(r.record(f));
    }
    CHECK(r.writeJsonl(std::cout));
}

void bench() {
    Recorder r;
    CHECK(r.start({900, 300, 0}));
    constexpr uint64_t count = 500000;
    const auto start = std::chrono::steady_clock::now();
    for (uint64_t n = 0; n < count; ++n) {
        auto f = sample(n);
        f.hasCamera = true;
        f.eye = {static_cast<double>(n), 2, 6};
        f.region = "river";
        CHECK(f.addEvent("rain") && f.addScope("sim", 3) && f.addScope("draw", 6));
        CHECK(r.record(f));
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    r.stop();
    CHECK(exportTrace(r).find(R"("f":499999,)") != std::string::npos);
    std::cout << "frames=" << count << " storageBytes=" << r.storageBytes()
              << " meanBuildAndRecordNs=" << std::chrono::duration<double, std::nano>(elapsed).count() / count << '\n';
}

} // namespace

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--emit") emit();
    else if (argc == 2 && std::string_view(argv[1]) == "--bench") bench();
    else if (argc == 1) {
        thresholdAndWrap();
        manualCapture();
        boundedLabels();
        std::ostringstream stream;
        Recorder empty;
        CHECK(empty.start());
        empty.stop();
        CHECK(!empty.ready() && !empty.writeJsonl(stream));
    } else return 2;
    return 0;
}
