// Reports of desyncs, their comparison and checksum traces (engine/fledge/desync.fdg), offsets after a correction (net_pace.fdg): what they
// give for random reports, also damaged ones, has the digest of the C++ that the Fledge code took the place of.
#include "engine/net/Smoothing.h"
#include "engine/net/lockstep/TimeTravel.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>
#include <string>
using namespace nemi;
using namespace nemi::net;
using namespace nemi::net::lockstep;

static uint64_t seed, digest = 14695981039346656037ull;
static uint64_t next() {
    uint64_t z = (seed += 0x9e3779b97f4a7c15ull);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
    return z ^ (z >> 31);
}
static uint64_t below(uint64_t n) { return next() % n; }
static void add(uint64_t x) { for (int i = 0; i < 8; ++i) { digest ^= x >> (i * 8) & 255; digest *= 1099511628211ull; } }
static void add(const std::string& s) { add(uint64_t(s.size())); for (const char c : s) { digest ^= uint8_t(c); digest *= 1099511628211ull; } }

static double number() {
    switch (below(7)) {
    case 0: return 0;
    case 1: return double(int64_t(below(2000)) - 1000);
    case 2: return double(int64_t(below(1000000))) / 1000;
    case 3: {
        double x = double(below(1000000000)) / 1e9;
        const bool small = below(2) != 0;
        for (uint64_t k = below(20); k > 0; --k) x = small ? x / 10 : x * 10;
        return x;
    }
    case 4: return -double(below(1ull << 40)) / 65536;
    case 5: return double(below(100));
    default: return std::numeric_limits<double>::infinity();
    }
}

static DesyncReport report(bool values) {
    DesyncReport r;
    r.tick = uint32_t(below(5));
    r.checksum = below(3);
    r.dataHash = below(8) ? 1 : 2;
    r.seed = below(8) ? 1 : 2;
    r.buildId = std::string(below(20), 'b');
    r.label = std::string(below(9), 'l');
    r.sections.detail = int(below(3));
    r.sections.captureValues = values;
    const uint64_t labels = 1 + below(5);
    if (values) for (uint64_t i = 1; i < labels; ++i) r.sections.labels.push_back("L" + std::to_string(below(6)));
    for (uint64_t i = below(30); i > 0; --i) {
        HashSections::Entry e;
        e.name = "part" + std::to_string(below(6));
        e.id = below(4);
        e.hash = below(3);
        e.level = uint8_t(below(4));
        if (values) for (uint64_t k = below(5); k > 0; --k) {
            HashSections::Value v;
            v.kind = "uixdsb?"[below(7)];
            v.label = uint16_t(below(labels));
            v.bits = below(3) ? below(3) : next();
            v.num = v.kind == 's' || v.kind == 'b' ? double(below(5000)) : number();
            e.values.push_back(v);
        }
        r.sections.entries.push_back(e);
    }
    if (below(3) == 0) r.state = std::string(below(300), 's');
    return r;
}

static std::string damaged(std::string bytes) {
    for (uint64_t k = below(4); k > 0 && !bytes.empty(); --k) {
        const uint64_t at = below(bytes.size());
        bytes[at] = char(below(2) ? next() : below(4));
    }
    if (below(2)) bytes.resize(below(bytes.size() + 1));
    if (below(10) == 0) bytes += "zz";
    return bytes;
}

static void reports() {
    const bool values = below(2) != 0;
    DesyncReport a = report(values), b = a;
    if (below(2)) b = report(below(3) ? values : !values);
    if (below(2)) for (auto& e : b.sections.entries) {
        if (below(4) == 0) e.hash = below(4);
        if (below(5) == 0 && !e.values.empty()) { const uint64_t at = below(e.values.size()); e.values[at].bits = next(); }
        if (below(9) == 0) e.values.clear();
    }
    const std::string bytes = a.encode();
    add(bytes);
    for (int i = 0; i < 6; ++i) {
        DesyncReport read;
        std::string error;
        const bool ok = read.decode(i ? damaged(bytes) : bytes, &error);
        add(uint64_t(ok));
        add(error);
        if (ok) add(read.encode());
    }
    const auto diff = diffDesync(a, b);
    add(uint64_t(diff.comparable));
    add(diff.problem);
    for (const auto& s : diff.sections) { add(s.name); add(s.id); add(s.hashA); add(s.hashB); add(uint64_t(s.valueIndex)); add(s.label); }
    add(formatDesyncDiff(diff, below(5) ? 40 : below(4)));
}

static void traces() {
    ChecksumTrace t;
    t.dataHash = next();
    t.seed = next();
    t.buildId = std::string(below(9), 'x');
    t.label = std::string(below(9), 'y');
    t.startTick = uint32_t(below(99));
    for (uint64_t k = below(50); k > 0; --k) t.checksums.push_back(next());
    const std::string bytes = t.encode();
    add(bytes);
    for (int i = 0; i < 5; ++i) {
        ChecksumTrace read;
        std::string error;
        const bool ok = read.decode(i ? damaged(bytes) : bytes, &error);
        add(uint64_t(ok));
        add(error);
        if (ok) add(read.encode());
    }
}

static double offsets() {                                     // through `pow` of the platform: a sum with a tolerance
    CorrectionSmoother s;
    double sum = 0;
    for (int i = 0; i < 20000; ++i) {
        const uint64_t id = below(20);
        if (below(3) == 0) {
            const float x = float(below(100)) / 30 - 1.6f;
            const float y = float(below(100)) / 30 - 1.6f;
            s.correct(id, x, y);
        } else if (below(3) == 0) s.advance(float(below(40)));
        float x = 0, y = 0;
        s.offset(id, x, y);
        sum += std::abs(double(x)) + std::abs(double(y)) * 2 + double(s.active());
    }
    return sum;
}

int main() {
    constexpr uint64_t kDigest = 0x8a3262f67132fb70ull;
    constexpr double kSum = 363701.077;
    for (uint64_t i = 0; i < 600; ++i) {
        seed = i * 77 + 5;
        reports();
        traces();
    }
    seed = 9;
    const double sum = offsets();
    const bool ok = digest == kDigest && std::abs(sum - kSum) < 1e-3 * kSum;
    std::printf("desync: digest %016llx, offsets %.9g: %s\n", (unsigned long long)digest, sum, ok ? "OK" : "FAILED");
    return !ok;
}
