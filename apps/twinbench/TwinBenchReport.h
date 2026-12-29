// Text table and JSON of a twin bench run, shared by the per-backend nemi_twin_bench runners.
#pragma once
#include "TwinBenchCases.h"
#include <cstdio>
#include <fstream>
#include <string>

namespace nemi::twinbench {

inline const char* backendName(gfx::Backend b) {
    switch (b) {
        case gfx::Backend::Vulkan: return "vulkan";
        case gfx::Backend::Metal: return "metal";
        case gfx::Backend::GLES3: return "gles";
        case gfx::Backend::GL33: return "gl";
        default: return "other";
    }
}

struct BenchArgs {
    compute::TwinBenchOptions options;
    std::string only, jsonPath;
    bool requireParity = true;
};

inline bool parseArgs(int argc, char** argv, BenchArgs& a) {
    for (int i = 1; i < argc; ++i) {
        const std::string s = argv[i];
        auto value = [&](std::string& out) { if (i + 1 >= argc) return false; out = argv[++i]; return true; };
        std::string v;
        if (s == "--only" && value(a.only)) a.options.only = a.only;
        else if (s == "--json" && value(a.jsonPath)) {}
        else if (s == "--reps" && value(v)) a.options.repetitions = uint32_t(std::stoul(v));
        else if (s == "--sizes" && value(v)) a.options.maxSizes = std::stoul(v);
        else if (s == "--no-parity-gate") a.requireParity = false;
        else {
            std::printf("usage: nemi_twin_bench [--only <id prefix>] [--reps N] [--sizes N] [--json FILE] [--no-parity-gate]\n");
            return false;
        }
    }
    return true;
}

// Prints the table, writes JSON when asked. Returns the process exit code: 1 when a supported case failed or broke
// parity (the bench doubles as a parity check), else 0.
inline int report(gfx::Device& d, const std::vector<compute::TwinBenchResult>& results, const BenchArgs& a) {
    const auto& info = d.info();
    const bool software = info.executionKind == gfx::GpuExecutionKind::Software || compute::twinBenchSoftware(info.name);
    std::printf("%s\n", compute::twinBenchTable(results, backendName(info.backend), info.name, software).c_str());
    if (!a.jsonPath.empty()) {
        std::ofstream f(a.jsonPath, std::ios::binary);
        f << compute::twinBenchJson(results, backendName(info.backend), info.name, software) << '\n';
        if (!f) { std::printf("cannot write the JSON report\n"); return 1; }
    }
    return compute::twinBenchPassed(results, a.requireParity) ? 0 : 1;
}

}  // namespace nemi::twinbench
