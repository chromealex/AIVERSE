#include "engine/compute/TwinBench.h"
#include "engine/fledge/Call.h"
#include <bit>
#include <cstddef>
#include <span>

namespace nemi::compute {
using namespace fledge::detail;

static_assert(sizeof(TwinBenchSample) == sizeof(::TwinSample) && offsetof(TwinBenchSample, n) == offsetof(::TwinSample, n));

namespace {
struct Rows {
    std::vector<::TwinRow> rows;
    std::vector<fl_str> texts;
    explicit Rows(std::span<const TwinBenchResult> results) {
        for (const TwinBenchResult& r : results) {
            const TwinInfo* t = findComputeTwin(r.twin);
            const auto same = [](const TwinBenchSample& s) { return std::bit_cast<::TwinSample>(s); };
            ::TwinRow row{};
            row.cpu = same(r.cpuMs);
            row.gpu = same(r.gpuMs);
            row.wait = same(r.gpuWallMs);
            row.read = same(r.readbackMs);
            row.upload = r.uploadBytes;
            row.readback = r.readbackBytes;
            row.compared = r.parity.compared;
            row.mismatches = r.parity.mismatches;
            row.error = r.parity.maxError;
            row.elements = r.elements;
            row.supported = r.supported;
            row.ran = r.ran;
            row.same = r.parity.ok;
            row.exact = r.parity.exact;
            rows.push_back(row);
            for (const std::string_view s : {std::string_view(r.twin), t ? t->area : "", t ? twinCheckName(t->check) : "", std::string_view(r.variant),
                                             std::string_view(r.unit), std::string_view(r.error), std::string_view(r.parity.note)})
                texts.push_back(given(s));
        }
    }
    std::string told(std::string_view backend, std::string_view device, bool software, bool table) const {
        const SmallMemory memory;
        return text(nemi_fdg_twin_report(items(std::span(rows)), items(std::span(texts)), given(backend), given(device), software, table));
    }
};
} // namespace

namespace twin_bench_detail {
TwinBenchSample summarize(std::span<const double> times) {
    const SmallMemory memory;
    return std::bit_cast<TwinBenchSample>(nemi_fdg_twin_summary(items(times)));
}
} // namespace twin_bench_detail

std::string twinBenchJson(std::span<const TwinBenchResult> results, std::string_view backend, std::string_view device, bool softwareGpu) {
    return Rows(results).told(backend, device, softwareGpu, false);
}

std::string twinBenchTable(std::span<const TwinBenchResult> results, std::string_view backend, std::string_view device, bool softwareGpu) {
    return Rows(results).told(backend, device, softwareGpu, true);
}

bool twinBenchSoftware(std::string_view device) {
    const SmallMemory memory;
    return nemi_fdg_twin_software(given(device));
}

bool twinBenchPassed(std::span<const TwinBenchResult> results, bool parity) {
    const Rows all(results);
    const SmallMemory memory;
    return nemi_fdg_twin_passed(items(std::span(all.rows)), parity);
}

} // namespace nemi::compute
