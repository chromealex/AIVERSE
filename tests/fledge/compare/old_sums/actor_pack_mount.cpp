// Pass a fresh directory on the build volume. No files are removed.
#include "engine/pack/PackWriter.h"
#include "engine/platform/ContentReader.h"
#include <filesystem>
#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
    namespace fs = std::filesystem;
    using nemi::platform::makeContentReader;
    if (argc != 2 || !fs::create_directory(argv[1])) return 1;
    const fs::path dir = argv[1];
    nemi::pack::PackWriter writer;
    if (!writer.addData("map", "packed")) return 2;
    std::string base, out;
    std::vector<std::string> chunks;
    if (!writer.writeSplit(base, chunks, {}, {}) || chunks.size() != 1) return 3;
    auto put = [&](const char* path, const std::string& value) {
        return bool(std::ofstream(dir / path, std::ios::binary) << value);
    };
    if (!put("map", "loose") || !put("content.rpak", base)) return 4;
    auto missing = makeContentReader(argv[1]);
    if (missing("map", out)) return 5;
    std::string wrong = chunks[0];
    wrong[16] ^= 1;
    if (!put("content.001.rpkc", wrong)) return 6;
    auto invalid = makeContentReader(argv[1]);
    if (!put("content.001.rpkc", chunks[0])) return 7;
    auto fresh = makeContentReader(argv[1]);
    std::cout << missing("map", out) << ' ' << invalid("map", out) << ' '
              << fresh("map", out) << ' ' << out << '\n';
    std::cout << makeContentReader(argv[1], 5)("map", out) << ' '
              << makeContentReader(argv[1], 6)("map", out) << '\n';
}
