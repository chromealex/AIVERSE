// The Fledge fonts behind engine/fledge/Font.h. The expected numbers are what stb_truetype 1.26, the library it took the
// place of, gave for the same questions. `--print` writes the numbers of this build. The first argument is the source
// folder of the engine.
#include "engine/fledge/Font.h"
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <thread>
using namespace nemi;

static int failures = 0;
static void check(bool ok, const std::string& what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what.c_str());
        ++failures;
    }
}

struct Hash {
    uint64_t value = 14695981039346656037ull;
    void add(int x) {
        for (int i = 0; i < 4; ++i) byte(uint8_t(uint32_t(x) >> (i * 8)));
    }
    void byte(uint8_t b) { value = (value ^ b) * 1099511628211ull; }
};

struct Answers {
    uint64_t glyphs = 0, spaces = 0, pairs = 0, outlines = 0, pictures = 0;
    bool operator==(const Answers&) const = default;
};

static Answers ask(const fledge::Font& font) {
    std::vector<int> found; // some glyphs that the font has
    Hash glyphs, spaces, pairs, outlines, pictures;
    for (uint32_t c = 0; c < 0x20000; ++c) {
        const int g = font.glyph(c);
        glyphs.add(g);
        if (g && (c < 0x460 || c % 16 == 0) && found.size() < 400) found.push_back(g);
    }
    for (const auto& l : {font.lines(), font.oldLines()})
        for (int x : {l.ascent, l.descent, l.gap}) spaces.add(x);
    for (int g : found) {
        const auto s = font.space(g);
        fledge::FontBox b;
        const bool some = font.box(g, b);
        for (int x : {s.advance, s.bearing, int(some), b.left, b.bottom, b.right, b.top}) spaces.add(x);
        for (const auto& t : font.outline(g))
            for (int x : {int(t.pen), t.x, t.y, t.ax, t.ay, t.bx, t.by}) outlines.add(x);
        for (float size : {11.f, 16.f, 47.f}) {
            const auto p = font.draw(g, font.scale(size));
            for (int x : {p.left, p.top, p.width, p.height}) pictures.add(p.pixels.empty() ? 0 : x);
            for (uint8_t x : p.pixels) pictures.byte(x);
        }
    }
    for (size_t a = 0; a < found.size() && a < 120; ++a)
        for (size_t b = 0; b < found.size() && b < 120; ++b) pairs.add(font.kern(found[a], found[b]));
    return {glyphs.value, spaces.value, pairs.value, outlines.value, pictures.value};
}

struct Case {
    const char* file;
    const char* family;
    Answers expected;
};
// clang-format off
static const Case kCases[] = {
    {"engine/assets/fonts/ui.ttf", "Noto Sans",
     {0x0643d06c9daca73aull, 0x500d41babef728bdull, 0x44c6fa8ba210f24eull, 0x697c4e1b7a025752ull, 0x8631aa6e24601bd3ull}},
    {"third_party/fonts/inter/Inter-Regular.ttf", "Inter",
     {0xcab7dfa39109749eull, 0x1449c0409ff31925ull, 0x0c32df4432934657ull, 0xbb68dfa440934d6full, 0xc0d0d062ddcf897bull}},
    {"third_party/fonts/lucide/lucide.ttf", "lucide",
     {0x0a0303737136c83bull, 0x467e1a091eb2c10aull, 0xe64d5c93f6cd3725ull, 0x2e49975c1093f373ull, 0xbcee43629499c1f2ull}},
    {"third_party/fonts/noto-symbols2/NotoSansSymbols2-editor.ttf", "Noto Sans Symbols 2",
     {0x3615dac7ca37acadull, 0xb92b325d98069f6eull, 0x0e03b6b7aadd6665ull, 0xad855aa7baf116d5ull, 0x9dad7c25a142a843ull}},
    {"tests/fledge/fonts/curves.otf", "Nemi Curves Я",
     {0xa67170d9f6454925ull, 0x19b377cd8d909bd3ull, 0xa2c5024d0f21c465ull, 0xf6c357b0a55d2a43ull, 0x3620e0d0806238cfull}},
};
// clang-format on

static std::string read(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), {}};
}

static void brokenFiles(const std::string& good) {
    fledge::Font font;
    check(!font.open({}), "an empty file is no font");
    check(!font.open("OTTO"), "a file that ends after its first word is no font");
    check(!font.open(good, 1), "a font alone has no second one");
    // Nothing may crash or read outside; AddressSanitizer sees the copy, which ends where the file does.
    uint32_t state = 7;
    const auto random = [&](size_t below) {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        return size_t(state) % below;
    };
    int opened = 0;
    for (int round = 0; round < 60; ++round) {
        std::vector<char> file(good.begin(), good.begin() + ptrdiff_t(round % 3 ? good.size() : random(good.size())));
        for (int i = 0; i < 12 && !file.empty(); ++i) file[random(round % 2 ? file.size() : std::min<size_t>(file.size(), 400))] = char(random(256));
        fledge::Font broken;
        if (!broken.open({file.data(), file.size()})) continue;
        ++opened;
        for (int i = 0; i < 8; ++i) {
            const int g = i % 2 ? broken.glyph(uint32_t(random(0x500))) : int(random(70000));
            fledge::FontBox box;
            broken.space(g);
            broken.kern(g, 1);
            broken.outline(g);
            // A large picture with an outline that lies elsewhere is right, but slow.
            const float scale = broken.scale(14);
            if (broken.box(g, box) && float(box.right - box.left) * scale < 200 && float(box.top - box.bottom) * scale < 200) broken.draw(g, scale);
        }
        broken.family();
        broken.lines();
    }
    check(opened > 10, "some broken files still open");
}

int main(int argc, char** argv) {
    const std::string root = argc > 1 ? std::string(argv[1]) + "/" : "";
    const bool print = argc > 2 && !std::strcmp(argv[2], "--print");
    for (const Case& c : kCases) {
        const std::string data = read(root + c.file);
        fledge::Font font;
        if (!font.open(data)) {
            check(false, std::string(c.file) + " does not open");
            continue;
        }
        const Answers a = ask(font);
        if (print) {
            std::printf("    {\"%s\", \"%s\",\n     {0x%016llxull, 0x%016llxull, 0x%016llxull, 0x%016llxull, 0x%016llxull}},\n", c.file,
                        font.family().c_str(), (unsigned long long)a.glyphs, (unsigned long long)a.spaces, (unsigned long long)a.pairs,
                        (unsigned long long)a.outlines, (unsigned long long)a.pictures);
            continue;
        }
        check(font.family() == c.family, std::string(c.file) + ": the family is " + font.family());
        check(a.glyphs == c.expected.glyphs, std::string(c.file) + ": glyphs of characters");
        check(a.spaces == c.expected.spaces, std::string(c.file) + ": lines, distances and boxes");
        check(a.pairs == c.expected.pairs, std::string(c.file) + ": pairs");
        check(a.outlines == c.expected.outlines, std::string(c.file) + ": outlines");
        check(a.pictures == c.expected.pictures, std::string(c.file) + ": pictures");
    }
    if (print) return 0;
    const std::string data = read(root + kCases[0].file);
    fledge::Font shared;
    check(shared.open(data), "opens for threads");
    Answers answers[4];
    std::vector<std::thread> threads;
    for (auto& a : answers) threads.emplace_back([&shared, &a] { a = ask(shared); });
    for (auto& t : threads) t.join();
    for (const auto& a : answers) check(a == kCases[0].expected, "threads that share a font get the same");
    brokenFiles(data);
    brokenFiles(read(root + "tests/fledge/fonts/curves.otf"));
    if (!failures) std::puts("fledge font: all checks passed");
    return failures ? 1 : 0;
}
