// Sounds and textures of a game that is built (apps/editor/fledge/GameFiles.h). The recorded result is that of the C++ that the
// Fledge code took the place of: it must not change with the platform.
#include "by_order.h"
#include "apps/editor/fledge/GameFiles.h"
#include "tests/TestCheck.h"
#include <cstdio>

using namespace nemi;

static uint64_t state = 1;
static int below(int n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return int(state % uint64_t(n));
}

static uint32_t hash = 2166136261u;
template <class Bytes> static void add(const Bytes& bytes) {
    for (const auto b : bytes) hash = (hash ^ uint8_t(b)) * 16777619u;
}

int main() {
    for (int round = 0; round < 200; ++round) {
        std::vector<int16_t> pcm(size_t(below(3000)));
        int at = 0;
        for (auto& x : pcm) x = int16_t(at = (at * 7 + below(9000) - 4500) / 8);
        add(fledge::adpcmFile(pcm, 1 + round % 2, 22050 + round, below(2) == 1));
        const int w = 1 + below(30), h = 1 + below(30);
        std::vector<uint8_t> px(size_t(w * h * 4));
        for (auto& b : px) b = uint8_t(below(256));
        add(fledge::tgaFile(px, w, h, below(2) == 1));
        add(fledge::halvedPicture(px, w, h));
        std::vector<std::string> levels(size_t(1 + below(6)));
        for (auto& level : levels) level.assign(size_t(16 * (1 + below(9))), char(below(256)));
        add(fledge::astcKtx2(below(2) ? 4 : 6, below(2) == 1, w, h, levels));
    }
    std::string file = "\x13\xAB\xA1\x5C\x04\x04\x01\x05";
    file += std::string("\0\0\x04\0\0\x01\0\0", 8) + std::string(40, 'x');
    fledge::AstcFile astc;
    NEMI_TEST_CHECK(fledge::openAstc(file, astc) && astc.w == 5 && astc.h == 4 && astc.blockW == 4 && astc.blocks.size() == 32);
    file.resize(47);
    NEMI_TEST_CHECK(!fledge::openAstc(file, astc) && !fledge::openAstc("", astc));
    if (hash != BY_ORDER(0xe68ec737u, 0xcecba66fu)) {
        std::printf("the files differ: %08x\n", hash);
        return 1;
    }
    std::puts("game files: ok");
}
