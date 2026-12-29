#include "TelemetryReport.h"

#include "engine/fledge/Call.h"

#include <cstdio>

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

std::vector<fl_str> crashTexts(const CrashRecord& c) {
    std::vector<fl_str> out{given(c.session), given(c.type), given(c.name), given(c.message)};
    for (const std::string& f : c.frames) out.push_back(given(f));
    return out;
}
}  // namespace

int FrameHistogram::index(double ms) { return nemi_fdg_device_step(ms); }

double FrameHistogram::percentile(double q) const {
    return nemi_fdg_device_percentile(view(std::span<const uint32_t>(bucket)), double(count), maxMs, q);
}

std::string scrubPaths(std::string_view in) {
    const BriefMemory memory;
    return text(nemi_fdg_device_without_paths(given(in)));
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
    auto texts = crashTexts(c);
    const BriefMemory memory;
    return text(nemi_fdg_device_crash(items(std::span(texts)), c.uptimeSec, items(std::span(about.texts)), items(std::span(about.size))));
}

std::string crashSignature(const CrashRecord& c) {
    auto texts = crashTexts(c);
    const BriefMemory memory;
    char buf[17];
    std::snprintf(buf, sizeof buf, "%016llx", static_cast<unsigned long long>(nemi_fdg_device_crash_key(items(std::span(texts)))));
    return buf;
}

bool parseCrashFile(std::string_view all, CrashRecord& out) {
    out = CrashRecord{};
    const BriefMemory memory;
    std::vector<std::string> list = texts(nemi_fdg_device_read_crash(given(all), items(std::span(&out.uptimeSec, 1))));
    if (list.size() < 4) return false;
    out.session = std::move(list[0]);
    out.type = std::move(list[1]);
    out.name = std::move(list[2]);
    out.message = std::move(list[3]);
    out.frames.assign(std::make_move_iterator(list.begin() + 4), std::make_move_iterator(list.end()));
    return true;
}

bool sendAllowed(std::string_view url) { return nemi_fdg_device_may_send(given(url)); }

}  // namespace nemi::telemetry
