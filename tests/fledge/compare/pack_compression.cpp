// Link once against each writer. Compare the binary stream on stdout,
// and measure only the repeated builds (microseconds on stderr).
#include "engine/pack/PackWriter.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>

int main(int argc, char** argv) {
    using namespace nemi::pack;
    if (argc != 4) return 1;
    WriteOptions opt;
    opt.threads = std::atoi(argv[1]);
    opt.levelRules = {{"raw/*", 0}, {"quick/*", 1}, {"*", 4}};
    const int count = std::atoi(argv[2]);
    const int runs = std::atoi(argv[3]);
    PackWriter w;
    std::string last;
    uint32_t seed = 47;
    for (int i = 0; i < count; ++i) {
        const auto path = (i % 7 == 0 ? "raw/" : i % 3 ? "quick/" : "full/") +
            std::to_string(i) + (i % 11 ? ".txt" : ".png");
        if (i % 5 != 4) {
            last.resize(4096 + (i % 8) * 4096);
            for (auto& ch : last) {
                seed = seed * 1664525u + 1013904223u;
                ch = char(seed >> (i % 4 ? 29 : 24));
            }
        }
        if (!w.addData(path, last)) return 2;
    }
    SplitOptions split;
    split.chunkSize = 128 * 1024;
    split.base = {"quick/1.txt"};
    std::string out;
    std::vector<std::string> parts;
    WriteStats stats;
    auto build = [&] { return w.writeSplit(out, parts, opt, split, &stats); };
    if (!build() || stats.duplicates != size_t(count / 5)) return 3;
    const auto start = std::chrono::steady_clock::now();
    for (int n = 0; n < runs; ++n) if (!build()) return 4;
    const auto elapsed = std::chrono::steady_clock::now() - start;
    std::fprintf(stderr, "%.3f\n", std::chrono::duration<double, std::micro>(elapsed).count() / runs);
    std::fwrite(out.data(), 1, out.size(), stdout);
    for (const auto& part : parts) std::fwrite(part.data(), 1, part.size(), stdout);
    return std::ferror(stdout) ? 5 : 0;
}
