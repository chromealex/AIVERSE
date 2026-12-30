// Inputs of pack_writer_test.fdg. Link against nemi_pack and its dependencies.
#include "engine/pack/PackWriter.h"
#include <cstdio>

using namespace nemi::pack;

static void line(const std::string& bytes) {
    for (unsigned char c : bytes) std::printf("%02x", unsigned(c));
    std::puts("");
}

int main() {
    PackWriter w;
    const std::string text(160, 'T');
    if (!w.addData("ui/Z.txt", text) || !w.addData("./ui//z.txt", "hello") ||
        !w.addData("img/a.png", std::string(80, 'X')) || !w.addData("boot", text) ||
        !w.addData("a", std::string("A\0B", 3)) || !w.addData("nil", "")) return 1;
    WriteOptions opt;
    opt.external = true;
    opt.levelRules = {{"boot", 3}, {"*", 0}};
    SplitOptions split;
    split.chunkPrefix = "data";
    split.chunkSize = 1024;
    split.base = {"ui/Z.txt"};
    split.priority = {"ui/*"};
    for (unsigned threads : {1u, 3u}) {
        opt.threads = threads;
        std::string base, error;
        std::vector<std::string> chunks;
        WriteStats stats;
        SplitResult result;
        if (!w.writeToString(base, opt, &stats, &error)) return 2;
        line(base);
        if (!w.writeSplit(base, chunks, opt, split, &stats, &result, &error)) return 3;
        line(base);
        for (const auto& c : chunks) line(c);
        std::printf("raw=%llu total=%llu duplicates=%zu content=%llu\n",
                    (unsigned long long)stats.rawBytes, (unsigned long long)result.totalBytes,
                    stats.duplicates, (unsigned long long)stats.contentHash);
        for (const auto& c : result.chunks) std::printf("%s %zu %s\n", c.file.c_str(), c.files, c.sha256.c_str());
        for (const auto& warning : stats.warnings) std::puts(warning.c_str());
    }
}
