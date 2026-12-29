// The choice of a GPU, what its name says, and the reports of the twin bench, in Fledge (engine/fledge/gpu_choice.fdg, twin_report.fdg):
// random work whose results are those of the C++ before, as hashes. GPU_CHOICE_OLD: headers of that C++, to compare with it directly.
#include "engine/compute/TwinBench.h"
#include "engine/gfx/GpuPreference.h"
#include "engine/gfx/GpuTier.h"

#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
#ifdef GPU_CHOICE_OLD
#include "old.h"
#endif

using namespace nemi;

namespace {
struct Random {
    uint64_t s;
    uint32_t next() { s = s * 6364136223846793005ULL + 1442695040888963407ULL; return uint32_t(s >> 33); }
    int below(int n) { return int(next() % uint32_t(n)); }
};
uint64_t hash = 14695981039346656037ULL;
void add(uint64_t v) { hash = (hash ^ v) * 1099511628211ULL; hash ^= hash >> 29; }
void add(const std::string& s) { for (const char c : s) add(uint64_t(uint8_t(c))); add(uint64_t(s.size())); }
#ifdef GPU_CHOICE_OLD
int wrong = 0;
void check(bool ok, const char* what) { if (!ok && ++wrong < 10) std::printf("wrong: %s\n", what); }
#else
constexpr int wrong = 0;
#endif

std::string name(Random& r) {
    static const char* parts[] = {"Mali-G", "Mali-T", "Mali-4", "Adreno (TM) ", "PowerVR Rogue G", "PowerVR SGX", "Xclipse ", "Apple A", "Apple M", "Immortalis-G",
                                  "NVIDIA GeForce RTX ", "Intel(R) UHD ", "llvmpipe ", "SwiftShader ", "lavapipe", "ANGLE (", "adreno ", ""};
    std::string s = r.below(4) == 0 ? "ANGLE (" : "";
    s += parts[r.below(18)];
    if (r.below(3)) s += r.below(2) ? "E" : "X6";
    if (r.below(4)) s += std::to_string(r.below(900));
    return s;
}

void choices() {
    Random r{1};
    for (int i = 0; i < 20000; ++i) {
        const std::string n = name(r);
        const bool traces = r.below(4) != 0;
        const bool tables = r.below(4) != 0;
        const bool weak = gfx::isWeakMobileGpu(n), mobile = gfx::isMobileGpu(n);
        const auto tier = gfx::rayTracingTierFor(n, traces, tables);
        add(uint64_t(weak) | uint64_t(mobile) << 1 | uint64_t(tier) << 2);
        std::vector<gfx::GpuCandidate> list(size_t(r.below(6)));
        for (auto& g : list) {
            g.kind = gfx::GpuKind(r.below(5));
            g.memoryBytes = uint64_t(r.below(4)) << 30;
            g.usable = r.below(4) != 0;
        }
        const auto preference = gfx::GpuPreference(r.below(3));
        const int best = gfx::chooseGpu(list, preference);
        add(uint64_t(best + 1));
#ifdef GPU_CHOICE_OLD
        check(weak == old::isWeakMobileGpu(n) && mobile == old::isMobileGpu(n) && int(tier) == old::tier(n, traces, tables), n.c_str());
        check(best == old::chooseGpu(list, preference), "choice");
#endif
    }
}

double time(Random& r) { return double(r.below(1000000)) / std::pow(10.0, r.below(7)); }

void reports() {
    Random r{2};
    for (int i = 0; i < 400; ++i) {
        std::vector<compute::TwinBenchResult> list(size_t(r.below(5)));
        for (auto& t : list) {
            const auto times = [&r] {
                std::vector<double> v(size_t(r.below(8)));
                for (double& x : v) x = time(r);
                const auto s = compute::twin_bench_detail::summarize(v);
#ifdef GPU_CHOICE_OLD
                const auto o = old::summarize(v);
                check(s.median == o.median && s.p95 == o.p95 && s.n == o.n, "summary");
#endif
                return s;
            };
            static const char* names[] = {"none \"such\"", "spatial.bvh_rotations", "world.heat_conduct", "audio.speech_controls"};
            t.twin = names[r.below(4)];
            t.variant = name(r);
            t.unit = "texels\n\x01\\";
            t.elements = r.next();
            t.supported = r.below(4) != 0;
            t.ran = r.below(4) != 0;
            t.error = t.ran ? "" : "no \"compute\"";
            t.cpuMs = times(); t.gpuMs = times(); t.gpuWallMs = times(); t.readbackMs = times();
            t.uploadBytes = uint64_t(r.next()) << 8;
            t.readbackBytes = r.next();
            t.parity.compared = r.next();
            t.parity.mismatches = r.below(2) ? 0 : uint64_t(r.below(1000)) % (t.parity.compared + 1);
            t.parity.maxError = time(r);
            t.parity.ok = r.below(8) != 0;
            t.parity.exact = r.below(2) != 0;
            t.parity.note = "bit-identical";
        }
        const std::string gpu = name(r);
        const bool parity = r.below(2) != 0;
        const std::string document = compute::twinBenchJson(list, "GLES", gpu, compute::twinBenchSoftware(gpu));
        const std::string table = compute::twinBenchTable(list, "GLES", gpu, compute::twinBenchSoftware(gpu));
        const bool passed = compute::twinBenchPassed(list, parity);
        add(document); add(table); add(uint64_t(passed));
#ifdef GPU_CHOICE_OLD
        old::compare(list, gpu, parity, document, table, passed);
#endif
    }
}
} // namespace

int main() {
    choices();
    const uint64_t first = hash;
    reports();
    std::printf("%016llx %016llx\n", (unsigned long long)first, (unsigned long long)hash);
    return wrong != 0 || first != 0xa3959675dbc6de90ULL || hash != 0x544dfa1ea88515e0ULL;
}
