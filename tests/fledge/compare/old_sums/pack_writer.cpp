// Inputs of pack_writer_test.fdg. Link against nemi_pack and its dependencies.
#include "engine/pack/PackWriter.h"
#include <cstdio>
#include <filesystem>
#include <fstream>

using namespace nemi::pack;

static void line(const std::string& bytes) {
    for (unsigned char c : bytes) std::printf("%02x", unsigned(c));
    std::puts("");
}

static std::string read(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(input), {});
}

int main(int argc, char** argv) {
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
    // Use only a newly created test folder under the caller's scratch directory.
    std::filesystem::path root;
    if (argc == 2) {
        root = argv[1];
        if (!std::filesystem::create_directory(root)) return 4;
    }
    for (unsigned threads : {1u, 3u}) {
        opt.threads = threads;
        std::string base, error;
        std::vector<std::string> chunks;
        WriteStats stats;
        SplitResult result;
        if (!w.writeToString(base, opt, &stats, &error)) return 2;
        if (!root.empty()) {
            auto out = root / "game/content.rpak";
            if (!w.write(out.string(), opt) || read(out) != base) return 5;
            auto small = split;
            small.totalBudget = 1;
            if (w.writeSplitFiles(out.string(), (root / "unused").string(), opt, small) ||
                read(out) != base || std::filesystem::exists(root / "unused")) return 6;
        }
        line(base);
        if (!w.writeSplit(base, chunks, opt, split, &stats, &result, &error)) return 3;
        line(base);
        for (const auto& c : chunks) line(c);
        if (!root.empty()) {
            auto out = root / "game/content.rpak";
            auto dir = root / "game/chunks";
            if (!w.writeSplitFiles(out.string(), dir.string(), opt, split) || read(out) != base ||
                read(dir / result.chunks.at(0).file) != chunks.at(0)) return 7;
            std::ofstream(root / "blocked") << "keep";
            if (w.writeSplitFiles(out.string(), (root / "blocked").string(), opt, split) ||
                read(out) != base || read(root / "blocked") != "keep") return 8;
        }
        std::printf("raw=%llu total=%llu duplicates=%zu content=%llu\n",
                    (unsigned long long)stats.rawBytes, (unsigned long long)result.totalBytes,
                    stats.duplicates, (unsigned long long)stats.contentHash);
        for (const auto& c : result.chunks) std::printf("%s %zu %s\n", c.file.c_str(), c.files, c.sha256.c_str());
        for (const auto& warning : stats.warnings) std::puts(warning.c_str());
    }
}
