// Device telemetry data model (docs/device-telemetry.md): the frame time histogram, the per-interval statistics, crash
// records, the report JSON (schema 1) and the path scrubber every outgoing string passes through.
//
// The code is Fledge (engine/fledge/telemetry.fdg): engine/services/Telemetry.cpp builds sessions on it, the reference
// server (tools/telemetry/telemetry_server.py) reads the same schema, and tests check it without a window.
// Presentation/diagnostics only: nothing here is simulation state, so plain doubles are used (no Real / fixed point).
#pragma once
#include "engine/platform/PluginJson.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::telemetry {

// Platform thermal state, in the order of Apple's NSProcessInfoThermalState; Android's AThermal statuses map onto it
// (none/light -> nominal, moderate -> fair, severe -> serious, critical and above -> critical).
enum class Thermal : uint8_t { Unknown, Nominal, Fair, Serious, Critical };
inline const char* name(Thermal t) {
    switch (t) {
        case Thermal::Nominal: return "nominal";
        case Thermal::Fair: return "fair";
        case Thermal::Serious: return "serious";
        case Thermal::Critical: return "critical";
        default: return "unknown";
    }
}

// Frame interval histogram with fixed buckets, so recording a frame never allocates: 0.25 ms steps up to 50 ms
// (200 buckets), 2 ms steps up to 250 ms (100 buckets), one overflow bucket. Percentiles return the bucket's upper edge,
// at most 0.25 ms off below 50 ms.
struct FrameHistogram {
    static constexpr int kFine = 200, kCoarse = 100, kBuckets = kFine + kCoarse + 1;
    std::array<uint32_t, kBuckets> bucket{};
    uint64_t count = 0;
    double sumMs = 0, maxMs = 0;
    uint32_t over33 = 0, over50 = 0;   // frames slower than 30 fps / 20 fps

    void add(double ms) {
        if (!std::isfinite(ms) || ms < 0) return;
        ++bucket[size_t(index(ms))];
        ++count;
        sumMs += ms;
        maxMs = std::max(maxMs, ms);
        if (ms > 1000.0 / 30.0) ++over33;
        if (ms > 50.0) ++over50;
    }
    static int index(double ms);
    double percentile(double q) const;
    double meanMs() const { return count ? sumMs / double(count) : 0; }
    void clear() { *this = FrameHistogram{}; }
};

// Device description sent with every report. Only coarse hardware classes: no serial numbers, advertising or
// install ids, accounts, names, locale or network data.
struct DeviceInfo {
    std::string platform;   // "android", "ios", "macos", "windows", "linux", "web"
    std::string os;         // OS version ("14", "17.5", "10.0.22631")
    std::string model;      // hardware model ("SM-A055F", "iPhone15,2", "MacBookPro18,1"); "" if unknown
    std::string gpu;        // renderer string of the graphics device
    std::string backend;    // "vulkan", "metal", "gl", "webgl2"
    int cpuCores = 0;
    int64_t ramMiB = 0;     // physical memory; 0 if unknown
};

// What the game is: id and version from game.json, the engine version, a build tag (content hash) so reports of two
// builds of the same version are told apart.
struct BuildInfo {
    std::string game, version, engine, build;
};

// One closed reporting interval of a session.
struct IntervalStats {
    double durationSec = 0;
    FrameHistogram frames;
    double rssMiB = 0, peakRssMiB = 0, availMiB = -1;   // availMiB < 0: unknown
    bool memoryKnown = false;
    std::array<double, 5> thermalSec{};                 // seconds in each Thermal state (index = enum value)
    bool thermalKnown = false;
    double throttleSec = 0;                             // seconds judged throttled (see Session::sampleVitals)
    Thermal worst() const {
        for (int i = 4; i >= 1; --i) if (thermalSec[size_t(i)] > 0) return Thermal(i);
        return Thermal::Unknown;
    }
};

// A crash captured by engine/platform/CrashCapture on the previous run.
struct CrashRecord {
    std::string session;                // session id of the run that crashed
    std::string type;                   // "signal", "exception", "terminate"
    std::string name;                   // "SIGSEGV", "EXCEPTION_ACCESS_VIOLATION", "std::terminate"
    std::string message;                // what() of an uncaught exception etc., scrubbed
    std::vector<std::string> frames;    // "module+0xoffset [symbol]", module = file name only
    double uptimeSec = -1;
};

// No file system path may leave the device (AGENTS.md local path privacy). Every outgoing string goes through
// scrubPaths: anything that looks like an absolute or home-relative path (/x/y, ~/x, C:\x, \\server\x, file://...)
// is replaced by its last component. Module names in stacks are file names already; this is the second line.
std::string scrubPaths(std::string_view in);
// True when s still holds something scrubPaths would change (used by tests and the server-side check).
inline bool hasPath(std::string_view s) { return scrubPaths(s) != s; }

namespace json = plugins::json;
json::Value num(double v, int decimals = 2);   // 0, 1 or 2 decimals

// The reports as JSON text.
std::string intervalJson(const std::string& session, uint32_t seq, const BuildInfo& b, const DeviceInfo& d, const IntervalStats& s);
std::string crashJson(const CrashRecord& c, const BuildInfo& b, const DeviceInfo& d);

// Crash grouping key: type, name and the first six frames with a module (FNV-1a 64, hex). The server computes the same.
std::string crashSignature(const CrashRecord& c);

// Text format written by CrashCapture (one "key value" pair per line, frames as "frame <text>"), parsed here so the
// signal handler only has to write bytes.
bool parseCrashFile(std::string_view text, CrashRecord& out);

// May reports go to this address: https://, or http:// to this machine.
bool sendAllowed(std::string_view url);

}  // namespace nemi::telemetry
