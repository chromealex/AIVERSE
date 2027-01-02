// The sums of pack_writer_test.fdg for protected packs: what the C++ PackWriter writes with a key of 32 bytes 42.
// Link against nemi_pack and its dependencies, or engine/pack/{Pack,PackWriter,PackCrypto}.cpp and the generated C of nemi_fdg.
#include "engine/pack/PackWriter.h"
#include "engine/pack/Sha256.h"
#include <cstdio>

using namespace nemi::pack;

static void line(const char* name, const std::string& bytes) {
    const auto sum = sha256(bytes.data(), bytes.size());
    std::printf("%s %zu %s\n", name, bytes.size(), toHex(sum.data(), sum.size()).c_str());
}

int main() {
    PackWriter w;
    const std::string text(160, 'T');
    if (!w.addData("ui/Z.txt", text) || !w.addData("./ui//z.txt", "hello") ||
        !w.addData("img/a.png", std::string(80, 'X')) || !w.addData("boot", text) ||
        !w.addData("a", std::string("A\0B", 3)) || !w.addData("nil", "")) return 1;
    WriteOptions opt;
    opt.levelRules = {{"boot", 3}, {"*", 0}};
    opt.encrypt = true;
    opt.key.fill(42);
    SplitOptions split;
    split.chunkPrefix = "data";
    split.chunkSize = 1024;
    split.base = {"ui/Z.txt"};
    split.priority = {"ui/*"};
    for (int i = 0; i < 8; ++i) {
        opt.compress = i & 1;
        opt.encryptToc = i & 2;
        std::string base, error;
        std::vector<std::string> chunks;
        if (!(i & 4 ? w.writeSplit(base, chunks, opt, split, nullptr, nullptr, &error) : w.writeToString(base, opt, nullptr, &error))) return 2;
        line("base", base);
        for (const auto& c : chunks) line("part", c);
    }
    // Made up files: names of few letters, some equal contents, pieces that compress and pieces that do not.
    uint32_t dice = 7;
    auto roll = [&](uint32_t n) { dice = dice * 1664525u + 1013904223u; return (dice >> 8) % n; };
    std::string all;
    size_t refused = 0;
    for (int round = 0; round < 200; ++round) {
        PackWriter some;
        std::vector<std::string> bodies;
        for (uint32_t n = 1 + roll(12); n > 0; --n) {
            std::string name(1, char('a' + roll(4)));
            name += "/";
            name += std::to_string(roll(40));
            name += roll(3) ? ".txt" : ".png";
            std::string body;
            if (!bodies.empty() && !roll(4)) body = bodies[roll(uint32_t(bodies.size()))];
            else {
                const uint32_t kinds = roll(2) ? 3 : 251;
                for (uint32_t k = roll(700); k > 0; --k) body += char(roll(kinds));
            }
            bodies.push_back(body);
            some.addData(name, body);
        }
        WriteOptions o;
        o.encrypt = true;
        for (auto& b : o.key) b = uint8_t(roll(256));
        o.compress = roll(3) != 0;
        o.encryptToc = roll(2) != 0;
        o.external = roll(2) != 0;
        o.level = int(1 + roll(9));
        o.threads = 1;
        SplitOptions s;
        s.chunkSize = 1024 + roll(1500);
        s.baseSize = roll(2) ? 400 + roll(3000) : 0;
        s.fillBase = s.baseSize != 0 && roll(2) != 0;
        s.base = {"a/*"};
        s.priority = {"c/*"};
        const bool whole = roll(2) != 0;
        std::string base;
        std::vector<std::string> chunks;
        if (!(whole ? some.writeToString(base, o) : some.writeSplit(base, chunks, o, s))) { ++refused; all += "-"; continue; }
        all += base;
        for (const auto& c : chunks) all += c;
    }
    std::printf("refused %zu ", refused);
    line("made", all);
}
