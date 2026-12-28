// What MARKUP takes out of texts and pictures (engine/fledge/Redact.h). The recorded result is that of the C++ that the
// Fledge code took the place of: it must not change with the platform.
#include "engine/fledge/Redact.h"
#include <cstdio>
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

static const char* const kPieces[] = {"/Users/", "/home/", "/VAR/", "/ruN/", "/run", "~/", "\\\\", "\\", "C:", "c:/", "d:\\", "file://",
                                      "FILE:///", "https://", "//", "a@b.c", "@", ".", "x@.", "://", ":", "=", "(", "[", "]", ",", ";",
                                      "'", "\"", "<", "|", " ", "\t", "name", "Nova", "no", "\xd0\x90\xd0\xb1", "\xff", "/", "1"};
static const char* piece() { return kPieces[next() % (sizeof(kPieces) / sizeof(*kPieces))]; }

static std::string joined(uint64_t most) {
    std::string out;
    for (uint64_t left = next() % most; left > 0; --left) out += piece();
    return out;
}

int main() {
    int changed = 0, refused = 0;
    for (int round = 0; round < 60000; ++round) {
        const std::string text = joined(12);
        std::vector<std::string> terms;
        for (uint64_t left = next() % 4; left > 0; --left) terms.push_back(joined(3));
        const std::string clean = redactText(text, terms);
        changed += clean != text;
        add(clean);

        std::string list;
        for (uint64_t left = next() % 9; left > 0; --left) list += next() % 2 ? "," : piece();
        if (next() % 50 == 0) list += std::string(120 + next() % 12, 'q');
        if (next() % 50 == 0)
            for (uint64_t left = next() % 20; left > 0; --left) list += ",ab";
        const auto words = redactTerms(list);
        refused += !words;
        add(words ? "terms" : "none");
        if (words)
            for (const auto& word : *words) add(word);
    }
    for (int round = 0; round < 3000; ++round) {
        const int width = int(1 + next() % 40);
        const int height = int(1 + next() % 40);
        std::vector<uint8_t> pixels(size_t(width) * size_t(height) * 4, 7);
        std::vector<float> rects(next() % 4 * 4);
        for (float& at : rects) at = float(next() % 1001) / 1000.f;
        redactPixels(pixels, width, height, rects);
        add({reinterpret_cast<const char*>(pixels.data()), pixels.size()});
    }
    std::printf("redact: %d of 60000 texts changed, %d lists refused, digest %08x\n", changed, refused, hash);
    return hash == 0x01a5ae57u ? 0 : 1;
}
