// New links in files of models (apps/editor/fledge/ResourceRepair.h). The recorded result is that of the C++ that the Fledge
// code took the place of: it must not change with the platform.
#include "apps/editor/fledge/ResourceRepair.h"
#include <cstdio>
#include <stdexcept>
using namespace nemi::fledge;

static uint64_t state = 1;
static uint64_t next() {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}

static uint32_t hash = 2166136261u;
static void add(std::string_view bytes) {
    for (const char c : bytes) hash = (hash ^ uint8_t(c)) * 16777619u;
    hash = (hash ^ uint32_t(bytes.size())) * 16777619u;
}

static int refused = 0;
template <class Work> static void attempt(Work work) {
    std::string out;
    try {
        out = work();
    } catch (const std::runtime_error&) {
        out = "refused";
        ++refused;
    }
    add(out);
}

template <size_t N> static std::string joined(const char* const (&pieces)[N], uint64_t most) {
    std::string out;
    for (uint64_t left = next() % most; left > 0; --left) out += pieces[next() % N];
    return out;
}
static std::string noise(uint64_t most) {
    std::string out;
    for (uint64_t left = next() % most; left > 0; --left) out += char(next() & 255u);
    return out;
}
static void word(std::string& out, uint64_t value) {
    for (unsigned shift = 0; shift < 32; shift += 8) out += char((value >> shift) & 255u);
}

static const char* const kLines[] = {"mtllib ", "mtllib\t", "newmtl a\n", "newmtl", "map_Kd ", "map_Bump ", "map_bump", "bump ", "norm ",
                                     "map_Ke ", "map_Ka ", "\n", "\r\n", "#", " ", "\r", "a.png", "b c.mtl", "-s 1 1 ", "\xd0\x90"};
static const char* const kLetters[] = {"a", "<", "&", ">", "\xc2\x80", "\xdf\xbf", "\xe0\xa0\x80", "\xef\xbf\xbf", "\xf0\x90\x80\x80",
                                       "\xf4\x8f\xbf\xbf", "\xf0\x9f\x98\x80", "\xf4\x90\x80\x80", "\xed\xa0\x80", "\xc3", "\x80", "\xff",
                                       "\xc0\x80", "\xe0\x80\x80"};

int main() {
    for (int round = 0; round < 20000; ++round) {
        const std::string text = joined(kLines, 30);
        auto slots = wavefrontSlots(text, next() % 2 == 0);
        std::map<std::string, std::string> values;
        for (const auto& slot : slots) {
            add(slot.key);
            add(slot.value);
            add(std::to_string(slot.begin) + "-" + std::to_string(slot.end));
            if (next() % 2) values[slot.key] = joined(kLines, 4);
        }
        if (next() % 9 == 0) values["other"] = "x";
        if (next() % 5 == 0 && !slots.empty()) slots[next() % slots.size()].end += next() % 6;
        attempt([&] { return patchedSlots(text, slots, values); });

        const std::string letters = joined(kLetters, 7);
        const int order = int(next() % 3);
        attempt([&] {
            const std::string out = toUtf16(letters, order);
            return out + std::to_string(utf16Order(out));
        });
        add(xmlEscaped(letters));

        std::string hex = toHex(noise(20));
        add(hex);
        if (next() % 3 == 0) hex += "0gF"[next() % 3];
        attempt([&] { return fromHex(hex); });

        std::string tail;
        for (uint64_t left = next() % 4; left > 0; --left) {
            std::string data = noise(12);
            if (next() % 6) data.resize(data.size() / 4 * 4);
            word(tail, data.size());
            word(tail, next() % 15 ? 0x004e4942 : 0x4e4f534a);
            tail += data;
        }
        std::string file = glbPrefix(next() % 2 ? "{\"a\":[1,2]}" : "{}", tail.size()) + tail;
        if (next() % 3 == 0) file[next() % 12] ^= char(1u << next() % 8);
        if (next() % 9 == 0) file.resize(next() % file.size());
        attempt([&] { return std::to_string(glbJsonLength(file)); });
        const uint64_t more = next() % 3 ? next() % 100 : next() % 2 ? 0xffffffffull - next() % 60 : next();
        std::string start = glbPrefix("{\"b\":0}", more);
        add(start);
        if (!start.empty() && next() % 2) start[next() % start.size()] ^= char(1u << next() % 8);
        add(glbPrefixFits(start, more) ? "fits" : "no");
    }
    std::printf("resource repair: %d refused, digest %08x\n", refused, hash);
    return hash == 0x6d23bfb9u ? 0 : 1;
}
