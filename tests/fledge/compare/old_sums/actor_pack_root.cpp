// Positional argument: fresh output folder on the build volume.
#include "engine/pack/PackWriter.h"
#include "engine/platform/ContentReader.h"
#include <filesystem>
#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
    namespace fs = std::filesystem;
    if (argc != 2 || !fs::create_directory(argv[1])) return 1;
    const fs::path dir = argv[1];
    nemi::pack::PackWriter writer;
    if (!writer.addData("base", "inline") || !writer.addData("part", "adjacent")) return 2;
    nemi::pack::SplitOptions s;
    s.base = {"base"};
    if (!writer.writeSplitFiles((dir / "content.rpak").string(), dir.string(), {}, s)) return 3;
    if (!(std::ofstream(dir / "loose") << "local")) return 4;
    for (auto path : {dir, fs::absolute(dir)}) {
        auto read = nemi::platform::makeContentReader((path / "absent" / ".." / ".").string());
        std::string out;
        for (auto name : {"base", "part", "loose"}) {
            if (!read(name, out)) return 5;
            std::cout << out << " ";
        }
        std::cout << read("../loose", out) << '\n';
    }
}
