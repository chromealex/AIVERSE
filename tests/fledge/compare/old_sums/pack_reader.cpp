// Inputs of pack_reader_test.fdg. Print native Pack and PackSet results.
#include "engine/pack/PackWriter.h"
#include <iostream>

using namespace nemi::pack;

int main() {
    WriteOptions opt;
    opt.threads = 1;
    PackWriter base, patch;
    std::string buf, out, error;
    if (!base.addData("map/a", "old") || !base.addData("b", "base") ||
        !base.writeToString(buf, opt)) return 1;
    PackSet set;
    auto first = Pack::open(memorySource(buf));
    if (!first || !first->find("map/a") || first->find("./map/a")) return 2;
    set.mount(std::move(first));
    const std::string name = "./map\\a";
    if (!set.read(name, out)) return 3;
    std::cout << int(set.state("absent")) << ' ' << int(set.state(name)) << ' ' << out << '\n';
    std::vector<std::string> parts;
    SplitOptions split;
    opt.external = true;
    if (!patch.addData("map/a", "new") || !patch.addData("zip", std::string(500, 'z')) ||
        !patch.writeSplit(buf, parts, opt, split) || parts.size() != 1) return 4;
    auto second = Pack::open(memorySource(buf));
    if (!second || !second->external()) return 5;
    set.mount(std::move(second));
    auto& p = set.at(1);
    if (!set.contains(name) || set.read(name, out)) return 6;
    std::cout << int(set.state(name)) << ' ' << p.lastError() << '\n';
    if (!p.attachChunk(1, memorySource(parts[0]), &error)) return 7;
    std::string wrong = parts[0];
    wrong[16] ^= 1;
    if (p.attachChunk(1, memorySource(wrong), &error)) return 8;
    std::cout << error << '\n';
    if (!set.read(name, out)) return 9;
    std::cout << int(set.state(name)) << ' ' << out;
    if (!set.read("b", out)) return 10;
    std::cout << ' ' << out;
    if (!p.read("zip", out, true)) return 11;
    std::cout << ' ' << out.size() << '\n';
    std::string damaged = parts[0];
    damaged[p.find("map/a")->offset] = 'N';
    if (!p.attachChunk(1, memorySource(damaged)) || !p.read(name, out)) return 12;
    std::cout << out << ' ';
    p.setVerifyReads(true);
    if (set.read(name, out)) return 13;
    std::cout << p.lastError() << '\n';
    buf[40] ^= 1;
    if (Pack::open(memorySource(buf), &error)) return 14;
    std::cout << error << '\n';
}
