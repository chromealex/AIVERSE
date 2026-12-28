// Right-to-left text (engine/i18n/TextDirection.h), written in Fledge. The recorded digests are those of the C++ that it
// took the place of, for the same made-up lines: letters, marks, numbers, brackets, controls and broken UTF-8.
#include "engine/i18n/TextDirection.h"
#include <cstdio>
#include <iterator>
using namespace nemi::i18n;

static uint32_t state = 1;
static uint32_t next(uint32_t below) {
    state ^= state << 13, state ^= state >> 17, state ^= state << 5;
    return state % below;
}

static char32_t sign() {
    static constexpr char32_t special[] = {0x644, 0x627, 0x622, 0x623, 0x625, 0x640, 0x64e, 0x670, '1', '2', '.', ',', '%', '$', ' ', '(', ')',
                                           '<', 0xab, 0x200f, 0x200e, 0x202b, 0x661, 0x5d0, 0x5b0, 'a', 'B', '!', 0x3000, 0x1f600, 0x621};
    switch (next(6)) {
    case 0: case 1: return special[next(uint32_t(std::size(special)))];
    case 2: return 0x5d0 + next(27);
    case 3: return 0x600 + next(0x100);
    case 4: return next(0x3100);
    default: return next(3) ? 0xf900 + next(0x700) : next(0x110000);
    }
}

struct Digest {
    uint32_t value = 2166136261u;
    void add(uint32_t v) { value = (value ^ v) * 16777619u; }
    template <class Text> void text(const Text& t) {
        add(uint32_t(t.size()));
        for (auto c : t) add(uint32_t(c) & (sizeof(c) == 1 ? 0xffu : 0xffffffffu));
    }
};

int main() {
    Digest utf8, shaped, ordered, drawn, asked;
    for (int i = 0; i < 20000; ++i) {
        std::u32string line;
        for (uint32_t n = next(24); n; --n) line += sign();
        const auto base = Direction(next(3));
        std::string bytes = encodeUtf8(line);
        utf8.text(bytes);
        shaped.text(shapeArabic(line));
        ordered.text(visualOrder(line, base));
        asked.add(uint32_t(firstStrong(line)));
        if (next(2))
            for (char& c : bytes)
                if (!next(9)) c = char(next(256));
        utf8.text(decodeUtf8(bytes));
        asked.add(hasRtl(bytes));
        drawn.text(toVisual(bytes, base));
    }
    for (char32_t c = 0; c < 0x20000; ++c) asked.add(isRtlChar(c));
    for (const char* tag : {"ar", "HE-il", "iw_X", "en", "", "fa", "ckb", "ck", "arz", "-ar", "UG"}) asked.add(isRtlLanguage(tag));

    int failures = 0;
    const auto recorded = [&](const char* what, const Digest& d, uint32_t wanted) {
        if (d.value == wanted) return;
        std::fprintf(stderr, "FAIL: %s: 0x%08xu\n", what, d.value);
        ++failures;
    };
    recorded("UTF-8", utf8, 0xf171fbceu);
    recorded("Arabic letters join", shaped, 0x86b71880u);
    recorded("the order of a line", ordered, 0x5bc27579u);
    recorded("lines as they are drawn", drawn, 0x21660f57u);
    recorded("directions", asked, 0xcd60e680u);
    if (!failures) std::puts("text direction: OK");
    return failures != 0;
}
