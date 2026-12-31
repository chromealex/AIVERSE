"""Compare the actual Script.cpp scanner before and after the Fledge switch."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[2]
SCRIPT = "engine/game/Script.cpp"
PROBE = """use required_files
@export(nemi_game_fdg_required_files) fn script_dependencies(text:[u8],first:int,next_at:fn(int)->int) -> [str] = required_files.borrowed(text,first,next_at)
@export(probe_text) fn probe_text(text:str) -> [str] = required_files.paths(text)
"""
CHECK = r"""
#include "nemi_game_fdg.h"
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

namespace before {
OLD_SCANNER
void append(const std::string& text, std::vector<std::string>& todo) {
    for (auto& r : requiredFiles(text)) todo.push_back(r);
}
}
namespace after {
NEW_SCANNER
}

using List = std::vector<std::string>;
using Clock = std::chrono::steady_clock;
void compare(const char* label, List texts) {
    size_t paths = 0;
    for (size_t i = 0; i < texts.size(); ++i) {
        List expected{"existing"}, actual{"existing"};
        before::append(texts[i], expected);
        after::requiredFiles(texts[i], actual);
        if (expected != actual) throw std::runtime_error(std::string(label) + " mismatch " + std::to_string(i));
        const auto plain = probe_text({texts[i].data(), int64_t(texts[i].size())});
        if (plain.len != int64_t(expected.size()-1)) throw std::runtime_error("standalone count");
        for (int64_t j=0; j<plain.len; ++j)
            if (expected[j+1] != std::string(plain.ptr[j].ptr,size_t(plain.ptr[j].len)))
                throw std::runtime_error("standalone path");
        paths += actual.size() - 1;
    }
    auto time = [&](auto append) {
        List todo;
        const auto start = Clock::now();
        for (auto& source : texts) append(source, todo);
        const auto end = Clock::now();
        if (todo.size() != paths) throw std::runtime_error("dependency count");
        return std::chrono::duration<double, std::micro>(end - start).count();
    };
    std::vector<double> old, now;
    for (int i = 0; i < 9; ++i) {
        if (i % 2) now.push_back(time(after::requiredFiles));
        old.push_back(time(before::append));
        if (!(i % 2)) now.push_back(time(after::requiredFiles));
    }
    std::sort(old.begin(),old.end());
    std::sort(now.begin(),now.end());
    std::cout << label << ": " << texts.size() << " sources, " << paths << " paths; median us old "
              << old[4] << ", new " << now[4] << '\n';
}
int main(int argc, char** argv) {
    List scripts;
    for (int i = 1; i < argc; ++i) {
        std::ifstream in(argv[i], std::ios::binary);
        if (!in) return 2;
        scripts.emplace_back(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
    }
    if (scripts.empty()) return 3;
    compare("repository", scripts);
    List parts{"require", "require(", "require '", "require \"", "x.a", "scripts/", ".lua", "r",
               "--", "[[", ")", "( (", "'", "\"", "\t", " ", "\r\n", "\\", "в", std::string(1,'\0')};
    std::mt19937 rand(7);
    List sources(16384);
    for (auto& text : sources) {
        for (int n = int(rand() % 60); n > 0; --n)
            text += rand() % 4 ? parts[rand() % parts.size()] : std::string(1, char(rand() & 255));
    }
    compare("generated", sources);
    compare("late dependency", {std::string(65536,'x') + "require 'a.b'"});
    compare("sparse", {"require 'a.b'" + std::string(65536,'x')});
}
"""


def scanner(source, prefix):
    start = source.index(prefix + " requiredFiles(")
    return source[start:source.index("\n}", start) + 2]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--before", default="e00e9b4c43")
    args = parser.parse_args()
    prior = subprocess.check_output(["git", "show", f"{args.before}:{SCRIPT}"], cwd=ROOT, text=True)
    old = scanner(prior, "std::vector<std::string>")
    new = scanner((ROOT / SCRIPT).read_text(), "void")
    files = subprocess.check_output(["git", "ls-files", "-z", "*.lua"], cwd=ROOT, text=True)
    with tempfile.TemporaryDirectory(prefix="required-files-") as work:
        root = Path(work)
        shutil.copyfile(ROOT / "engine/fledge/required_files.fdg", root / "required_files.fdg")
        (root / "nemi_game_fdg.fdg").write_text(PROBE)
        (root / "compare.cpp").write_text(CHECK.replace("OLD_SCANNER", old).replace("NEW_SCANNER", new))
        subprocess.run([os.environ.get("FLEDGE", "fledge"), "build", "--release", "--lib", "static",
                        "nemi_game_fdg.fdg", "-o", "libnemi_game_fdg.a"], cwd=root, check=True)
        subprocess.run([os.environ.get("CXX", "c++"), "-std=c++20", "-O3", "compare.cpp",
                        "libnemi_game_fdg.a", "-lm", "-lpthread", "-o", "compare"], cwd=root, check=True)
        sources = []
        for name in files.rstrip("\0").split("\0"):
            path = ROOT / name
            if not path.is_file() or path.is_symlink():  # Sparse source checkouts can omit evidence files.
                path = root / f"script-{len(sources)}.lua"
                path.write_bytes(subprocess.check_output(["git", "show", f"HEAD:{name}"], cwd=ROOT))
            sources.append(path)
        subprocess.run([root / "compare", *sources], cwd=root, check=True)


if __name__ == "__main__":
    main()
