// Textures in blocks and their files: KTX2, DDS, BLP (engine/render/TextureCodec.h). The recorded result is that of the C++
// that the Fledge code took the place of: it must not change with the platform.
#include "engine/render/DdsTexture.h"
#include <cstdio>
#include <cstring>
using namespace nemi::render;

static uint64_t state = 1;
static uint64_t next() {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}

static uint32_t hash = 2166136261u;
static void add(const void* data, size_t size) {
    const auto* bytes = static_cast<const uint8_t*>(data);
    for (size_t i = 0; i < size; ++i) hash = (hash ^ bytes[i]) * 16777619u;
}
static void add(int64_t v) { add(&v, sizeof v); }

static void put(std::string& to, uint32_t v) {
    for (int i = 0; i < 4; ++i) to += char(v >> (8 * i) & 255u);
}
static void noise(std::string& to, size_t count) {
    for (size_t i = 0; i < count; ++i) to += char(next() >> 20u);
}
template <size_t N> static uint32_t one(const uint32_t (&list)[N]) { return list[next() % N]; }

static void add(const CompressedImage& t) {
    for (const int64_t v : {int64_t(t.format), int64_t(t.width), int64_t(t.height), int64_t(t.depth), int64_t(t.arrayLayers), int64_t(t.faces),
                            int64_t(t.oneDimensional), int64_t(t.threeDimensional), int64_t(t.srgb), int64_t(t.vkFormat)})
        add(v);
    std::vector<uint8_t> rgba;
    for (size_t level = 0; level < t.levels.size(); ++level) {
        add(t.levels[level].data(), t.levels[level].size());
        const int last = levelImageCount(t, int(level)) - 1;
        if (decodeBlocksSlice(t, int(level), last, rgba)) add(rgba.data(), rgba.size());
        else add(-1);
    }
}

static void spoil(std::string& file, size_t head) {
    if (next() % 4 == 0) file.resize(next() % (file.size() + 1));
    if (next() % 3 == 0 && !file.empty()) file[next() % std::min(file.size(), head)] = char(next() >> 9u);
}

static std::string ktx2() {
    const uint32_t kinds[] = {37, 43, 131, 132, 133, 134, 137, 138, 139, 141, 143, 144, 145, 146, 147, 148, 151, 152, 153, 157, 158, 165, 166, 9};
    CompressedImage t;
    const uint32_t kind = one(kinds), shape = uint32_t(next() % 4);
    t.width = int(1 + next() % 17);
    t.height = shape == 1 ? 1 : shape == 2 ? t.width : int(1 + next() % 17);
    t.depth = shape == 3 ? int(1 + next() % 5) : 1;
    t.arrayLayers = shape == 3 ? 1 : int(1 + next() % 3);
    t.faces = shape == 2 ? 6 : 1;
    const bool wide = (kind >= 137 && kind <= 138) || (kind >= 141 && kind <= 146) || kind == 151 || kind == 152 || kind >= 157;
    t.format = kind <= 43 ? BlockFormat::None : kind >= 165 ? BlockFormat::ASTC_6x6 : wide ? BlockFormat::BC7 : BlockFormat::BC1;
    const uint32_t levels = uint32_t(1 + next() % 5);
    std::string file("\xABKTX 20\xBB\r\n\x1A\n", 12), body;
    for (const uint32_t v : {kind, 1u, uint32_t(t.width), shape == 1 ? 0u : uint32_t(t.height), shape == 3 ? uint32_t(t.depth) : 0u,
                             uint32_t(t.arrayLayers) - uint32_t(next() % 2 && t.arrayLayers == 1), uint32_t(t.faces), levels, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u})
        put(file, v);
    for (uint32_t level = 0; level < levels; ++level) {
        const size_t size = levelByteSize(t.format, levelWidth(t, int(level)), levelHeight(t, int(level))) * size_t(levelImageCount(t, int(level)));
        for (const uint32_t v : {uint32_t(80 + levels * 24 + body.size()), 0u, uint32_t(size), 0u, uint32_t(size), 0u}) put(file, v);
        noise(body, size);
    }
    file += body;
    spoil(file, 80 + levels * 24);
    return file;
}

static std::string dds() {
    const uint32_t letters[] = {0x31545844, 0x32545844, 0x33545844, 0x34545844, 0x35545844, 0x31495441, 0x32495441, 0x55344342, 0x55354342,
                                0x30315844, 0x30315844, 0x30315844, 0x30315844, 20, 21, 22, 23, 24, 25, 26, 28, 32, 50, 51, 7};
    const uint32_t kinds[] = {70, 71, 72, 73, 75, 76, 78, 79, 80, 82, 83, 95, 96, 97, 98, 99, 27, 28, 29, 87, 88, 90, 91, 92, 93, 85, 86, 115, 61, 62, 65, 2};
    const uint32_t flags[] = {4, 4, 4, 5, 5, 0x40, 0x41, 0x20000, 0x20001, 2, 0};
    const uint32_t bits[] = {8, 16, 24, 32, 32, 12}, masks[] = {0xff, 0xff00, 0xff0000, 0xff000000, 0x7e0, 0x3ff, 0xf000, 0, 0x55, 1};
    const uint32_t caps[] = {0, 0, 0, 0x200, 0xFE00, 0x200000}, dimensions[] = {3, 3, 3, 2, 4};
    uint32_t head[37]{};
    const uint32_t levels = uint32_t(next() % 6);
    head[0] = 0x20534444;
    head[1] = 124;
    head[2] = (next() % 2 ? 0x20000u : 0u) | (next() % 8 ? 0u : 0x800000u);
    head[3] = uint32_t(1 + next() % 17);
    head[4] = next() % 3 ? uint32_t(1 + next() % 17) : head[3];
    head[6] = uint32_t(next() % 4);
    head[7] = levels;
    head[19] = 32;
    head[20] = one(flags);
    head[21] = one(letters);
    head[22] = one(bits);
    for (int i = 23; i < 27; ++i) head[i] = one(masks);
    head[28] = one(caps);
    head[32] = one(kinds);
    head[33] = one(dimensions);
    if (head[33] == 2 && next() % 2) head[3] = 1;
    head[34] = next() % 4 ? 0 : 4;
    head[35] = next() % 3 ? 1 : uint32_t(next() % 4);
    std::string file;
    for (int i = 0; i < ((head[20] & 4u) && head[21] == 0x30315844 ? 37 : 32); ++i) put(file, head[i]);
    noise(file, next() % 9000);
    spoil(file, 148);
    return file;
}

// A JPEG that begins as it should and has noise for its pixels.
static std::string jpeg(uint32_t width, uint32_t height) {
    const auto two = [](std::string& to, size_t v) { to += {char(v >> 8u), char(v & 255u)}; };
    std::string file("\xFF\xD8", 2);
    file += {'\xFF', '\xDB'};
    two(file, 67);
    file += char(0);
    for (int i = 0; i < 64; ++i) file += char(1 + next() % 20);
    for (int table = 0; table < 2; ++table) {
        file += {'\xFF', '\xC4'};
        two(file, 19 + 12);
        file += char(table * 16);
        for (int n = 1; n <= 16; ++n) file += char(n == 2 ? 1 : n == 3 ? 3 : n == 4 ? 4 : n == 6 ? 4 : 0);
        for (int i = 0; i < 12; ++i) file += char(table == 0 ? i % 10 : i == 0 ? 0 : i == 5 ? 0xF0 : int(next() % 4) * 16 + 1 + int(next() % 6));
    }
    const int parts = int(next() % 4) + 1;
    const char sampling = next() % 3 ? '\x11' : '\x22';
    file += {'\xFF', '\xC0'};
    two(file, size_t(8 + parts * 3));
    file += char(8);
    two(file, height);
    two(file, width);
    file += char(parts);
    for (int c = 0; c < parts; ++c) file += {char(c + 1), c == 0 ? sampling : '\x11', '\0'};
    const uint32_t restart = next() % 3 ? 0 : 2;
    if (restart) file += {'\xFF', '\xDD', '\0', '\4', '\0', char(restart)};
    file += {'\xFF', '\xDA'};
    two(file, size_t(6 + parts * 2));
    file += char(parts);
    for (int c = 0; c < parts; ++c) file += {char(c + 1), '\0'};
    file += {'\0', '\x3F', '\0'};
    for (size_t left = next() % 6000; left > 0; --left) {
        const char c = char(next() >> 11u);
        file += c;
        if (c == '\xFF') file += next() % 40 ? '\0' : '\xD0';
    }
    file += {'\xFF', '\xD9'};
    return file;
}

static std::string blp() {
    const bool first = next() % 2;
    const uint32_t width = uint32_t(1 + next() % 40), height = uint32_t(1 + next() % 40);
    const uint32_t alphas[] = {0, 1, 4, 8, 8, 3}, coding[] = {1, 2, 2, 2, 3, 4}, kinds[] = {0, 1, 7, 7};
    std::string file(first ? "BLP1" : "BLP2"), body;
    if (first) {
        const uint32_t kind = uint32_t(next() % 2);
        for (const uint32_t v : {kind, one(alphas), width, height, 4u, 0u}) put(file, v);
        body = kind == 0 ? jpeg(width + uint32_t(next() % 3), height) : std::string();
        const uint32_t head = kind == 0 ? uint32_t(next() % (body.size() + 1)) : 1024;
        if (kind) noise(body, 1024 + 2 * width * height);
        put(file, kind == 0 ? 160 + head : 156 + 1024);
        file.resize(92);
        put(file, uint32_t(body.size() - head));
        file.resize(156);
        if (kind == 0) put(file, head);
    } else {
        put(file, 1);
        file += {char(one(coding)), char(one(alphas)), char(one(kinds)), '\0'};
        for (const uint32_t v : {width, height, 148u + 1024u}) put(file, v);
        file.resize(84);
        put(file, 4 * width * height + 64);
        file.resize(148);
        noise(body, 1024 + 4 * width * height + 64);
    }
    file += body;
    spoil(file, 160);
    return file;
}

int main() {
    int blocks = 0, read[4]{};
    for (int f = 0; f <= int(BlockFormat::BC6H_SFloat); ++f)
        for (int round = 0; round < 20000; ++round) {
            uint8_t block[16], out[64]{};
            for (uint8_t& b : block) b = uint8_t(next() >> 13u);
            if (next() % 8 == 0) std::memset(block, int(next() % 256), 1 + next() % 16);
            if (f == int(BlockFormat::None) || !decodeBlock(BlockFormat(f), block, out)) continue;
            ++blocks;
            add(out, sizeof out);
        }
    CompressedImage t;
    std::string why;
    for (int round = 0; round < 6000; ++round) {
        if (parseKtx2(ktx2(), t, why)) ++read[0], add(t);
        else add(-2);
        const std::string file = dds();
        if (parseDdsTexture(file, t, why)) ++read[1], add(t);
        else add(-2);
        for (const bool wantsBlp : {false, true}) {
            FilePicture p;
            if (!(wantsBlp ? decodeBlp(blp(), p) : decodeDds(file, p))) {
                add(-3);
                continue;
            }
            ++read[wantsBlp ? 3 : 2];
            add(p.width);
            add(p.height);
            add(p.rgba.data(), p.rgba.size());
            if (p.blocks) add(*p.blocks);
        }
    }
    std::printf("texture_files: %d blocks; of 6000 files each %d KTX2, %d and %d DDS, %d BLP read; digest %08x\n", blocks, read[0], read[1], read[2],
                read[3], hash);
    return hash == 0x98a59fe0u ? 0 : 1;
}
