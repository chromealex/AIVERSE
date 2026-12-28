// Large numbers (engine/fledge/BigNumber.h). The recorded results are those of the C++ that the package took the place of:
// they must not change with the platform.
#include "engine/fledge/BigNumber.h"
#include <cstdio>
using namespace nemi::fledge;

static uint64_t state = 1;
static uint64_t next() {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}

static uint32_t hash;
static void add(const std::string& s) {
    for (char c : s) hash = (hash ^ uint8_t(c)) * 16777619u;
    hash = (hash ^ 10u) * 16777619u;
}
static void add(const std::optional<BigFloat>& x) { add(x ? x->text() : "none"); }
static void add(const std::optional<BigNumber>& x) { add(x ? x->decimal() : "none"); }

static std::string digits(uint64_t most) {
    std::string s;
    const bool nines = next() % 5 == 0;
    for (uint64_t n = 1 + next() % most; n > 0; --n) s += nines ? '9' : next() % 3 ? char('0' + next() % 10) : '0';
    return s;
}

static BigFloat number() {
    const uint64_t range = next() % 4 ? 40 : 1000000000000000;
    std::string s = next() % 3 ? "" : "-";
    // One call for each statement: the order inside an expression is up to the compiler.
    s += digits(24);
    s += '.';
    s += digits(6);
    s += next() % 2 ? "e" : "e-";
    return BigFloat::parse(s + std::to_string(next() % range)).value_or(BigFloat{});
}

int main() {
    const uint32_t recorded[3] = {0x93333d30, 0xe58b2636, 0x72199762};
    uint32_t found[3];

    hash = 2166136261u;
    for (int round = 0; round < 3000; ++round) {
        const BigFloat a = number();
        const BigFloat b = next() % 4 ? number() : a.times(BigFloat(int64_t(next() % 5))).value_or(BigFloat{});
        add(a);
        add(a.plus(b));
        add(a.minus(b));
        add(a.times(b));
        add(a.dividedBy(b));
        add(std::to_string(a.compare(b)));
        add(a.pow(next() % 100));
        add(a.floor());
        add(a.rounded(int(next() % 20)));
        add(a.toBigNumber());
        if (round % 8) continue;
        add(a.abs().root(uint32_t(next() % 66)));
        add(a.abs().log10());
    }
    found[0] = hash;

    hash = 2166136261u;
    for (int round = 0; round < 1000; ++round) {
        const uint64_t most = round % 20 ? 60 : 4104;
        const BigNumber a = *BigNumber::parse(digits(most));
        const BigNumber b = *BigNumber::parse(digits(most));
        uint32_t rest = 0;
        add(a.plus(b));
        add(a.minus(b));
        add(a.times(b));
        add(a.dividedBy(uint32_t(next() >> 33u), &rest));
        add(std::to_string(rest));
        add(BigFloat::from(a));
    }
    found[1] = hash;

    hash = 2166136261u;
    for (const char* tag : {"en", "ru", "uk-UA", "de_AT", "fr", "es", "pt-BR", "it", "pl", "tr", "ja", "zh-Hans", "ko", "xx", ""}) {
        for (int notation = 0; notation < 5; ++notation) {
            NumberFormat f = numberFormatFor(tag, Notation(notation));
            for (int round = 0; round < 40; ++round) {
                f.overflow = Notation(2 + next() % 3);
                f.digits = 1 + int(next() % 18);
                f.fractionDigits = int(next() % 5);
                f.trimZeros = next() % 2;
                add(formatNumber(number(), f));
                add(formatNumber(*BigNumber::parse(digits(50)), f));
            }
        }
    }
    found[2] = hash;

    int failures = 0;
    for (int i = 0; i < 3; ++i) {
        if (found[i] == recorded[i]) continue;
        std::printf("large numbers, part %d: 0x%08x, recorded 0x%08x\n", i, found[i], recorded[i]);
        ++failures;
    }
    if (BigFloat::parse("1e") || BigNumber::parse("-1") || BigNumber(1).dividedBy(0) || BigFloat(1).dividedBy(BigFloat{})) {
        std::printf("large numbers: a result where there is none\n");
        ++failures;
    }
    if (!failures) std::printf("large numbers: as recorded\n");
    return failures;
}
