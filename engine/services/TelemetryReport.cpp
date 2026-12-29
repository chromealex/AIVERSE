#include "TelemetryReport.h"

#include "engine/fledge/Call.h"

#include <cstdio>
#include <memory>

namespace nemi::telemetry {
using namespace fledge::detail;

namespace {
// The texts and numbers about the game and the device, in the order of telemetry.fdg.
struct About {
    std::array<fl_str, 9> texts;
    std::array<int64_t, 2> size;
    About(const BuildInfo& b, const DeviceInfo& d)
        : texts{given(b.game), given(b.version), given(b.engine), given(b.build), given(d.platform), given(d.os),
                given(d.model), given(d.gpu), given(d.backend)},
          size{d.cpuCores, d.ramMiB} {}
};

fl_arr_u8 bytes(std::string_view text) { // only read
    return {reinterpret_cast<uint8_t*>(const_cast<char*>(text.data())), int64_t(text.size())};
}

// The texts of a crash one behind the other.
struct CrashTexts {
    std::string all;
    std::vector<int32_t> ends;
    explicit CrashTexts(const CrashRecord& c, size_t most = SIZE_MAX) {
        const size_t count = std::min(c.frames.size(), most);
        ends.reserve(4 + count);
        for (const std::string* s : {&c.session, &c.type, &c.name, &c.message}) add(*s);
        for (size_t i = 0; i < count; ++i) add(c.frames[i]);
    }
    void add(const std::string& s) {
        all += s;
        ends.push_back(int32_t(all.size()));
    }
};

// Memory for a text of at most `size` bytes without paths.
struct Room {
    std::array<uint8_t, 1024> small;
    std::unique_ptr<uint8_t[]> large;
    size_t size;
    explicit Room(size_t text) : size(3 * text + 1) {
        if (size > small.size()) large.reset(new uint8_t[size]);
    }
    uint8_t* data() { return large ? large.get() : small.data(); }
    fl_arr_u8 view() { return {data(), int64_t(size)}; }
    std::string text(int32_t from, int32_t to) { return {reinterpret_cast<const char*>(data()) + from, size_t(to - from)}; }
};
}  // namespace

int FrameHistogram::index(double ms) { return nemi_fdg_device_step(ms); }

double FrameHistogram::percentile(double q) const {
    return nemi_fdg_device_percentile(view(std::span<const uint32_t>(bucket)), double(count), maxMs, q);
}

std::string scrubPaths(std::string_view in) {
    const BriefMemory memory;
    Room room(in.size());
    return room.text(0, nemi_fdg_device_without_paths(bytes(in), room.view()));
}

json::Value num(double v, int decimals) {
    const BriefMemory memory;
    return json::Value::number(text(nemi_fdg_device_decimal(v, decimals)));
}

std::string intervalJson(const std::string& session, uint32_t seq, const BuildInfo& b, const DeviceInfo& d, const IntervalStats& s) {
    About about(b, d);
    const FrameHistogram& f = s.frames;
    std::array<double, 17> row{s.durationSec, double(f.count), f.sumMs, f.maxMs, double(f.over33), double(f.over50),
                               double(s.memoryKnown), s.rssMiB, s.peakRssMiB, s.availMiB, double(s.thermalKnown)};
    std::copy(s.thermalSec.begin(), s.thermalSec.end(), row.begin() + 11);
    row[16] = s.throttleSec;
    const BriefMemory memory;
    return text(nemi_fdg_device_interval(given(session), seq, items(std::span(about.texts)), items(std::span(about.size)),
                                         view(std::span<const uint32_t>(f.bucket)), items(std::span(row))));
}

std::string crashJson(const CrashRecord& c, const BuildInfo& b, const DeviceInfo& d) {
    About about(b, d);
    CrashTexts texts(c);
    const BriefMemory memory;
    return text(nemi_fdg_device_crash(bytes(texts.all), items(std::span(texts.ends)), c.uptimeSec, items(std::span(about.texts)),
                                      items(std::span(about.size))));
}

std::string crashSignature(const CrashRecord& c) {
    CrashTexts texts(c, 6);
    Room room(texts.all.size());
    const BriefMemory memory;
    char buf[17];
    std::snprintf(buf, sizeof buf, "%016llx",
                  static_cast<unsigned long long>(nemi_fdg_device_crash_key(bytes(texts.all), items(std::span(texts.ends)), room.view())));
    return buf;
}

bool parseCrashFile(std::string_view all, CrashRecord& out) {
    out = CrashRecord{};
    Room room(all.size());
    std::array<int32_t, 2 * (4 + 64)> spans;
    const BriefMemory memory;
    const int32_t count = nemi_fdg_device_read_crash(bytes(all), room.view(), items(std::span(spans)), items(std::span(&out.uptimeSec, 1)));
    if (count < 4) return false;
    const auto text = [&](int32_t i) { return room.text(spans[size_t(2 * i)], spans[size_t(2 * i + 1)]); };
    out.session = text(0);
    out.type = text(1);
    out.name = text(2);
    out.message = text(3);
    out.frames.reserve(size_t(count - 4));
    for (int32_t i = 4; i < count; ++i) out.frames.push_back(text(i));
    return true;
}

bool sendAllowed(std::string_view url) { return nemi_fdg_device_may_send(given(url)); }

}  // namespace nemi::telemetry
