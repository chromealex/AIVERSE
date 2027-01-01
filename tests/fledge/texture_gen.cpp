// Pictures drawn from a description (engine/render/TextureGen.h). The recorded result is that of the C++ that the Fledge code
// took the place of: it must not change with the platform.
#include "by_order.h"
#include "engine/render/TextureGen.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
using namespace nemi;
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
static void add(const std::string& s) { add(s.data(), s.size() + 1); }

static std::string number(double most) {
    char text[32];
    std::snprintf(text, sizeof text, "%.4g", double(next() % 4097) / 4096 * most);
    return text;
}

static std::string description(const std::vector<std::string>& names) {
    std::string out = "{\"size\": " + std::to_string(next() % 40 == 0 ? next() % 9 : 8 + next() % 57);
    if (next() % 9) out += ", \"pattern\": \"" + (next() % 50 ? names[next() % names.size()] : "plaid") + "\"";
    if (next() % 3) out += ", \"output\": \"" + std::string(next() % 60 == 0 ? "relief" : next() % 3 ? "normal" : "mask") + "\"";
    if (next() % 4) out += ", \"scale\": " + (next() % 9 ? std::to_string(next() % 40) : "-" + number(9));
    if (next() % 2) out += ", \"width\": " + number(next() % 8 ? 1 : -3);
    if (next() % 2) out += ", \"variation\": " + number(2);
    if (next() % 2) out += ", \"strength\": " + number(8);
    if (next() % 2) out += ", \"angle\": " + number(100);
    if (next() % 2) out += ", \"octaves\": " + std::to_string(next() % 11);
    if (next() % 4) out += ", \"seed\": " + std::to_string(int64_t(next() >> (next() % 40 + 12u)) - (next() % 5 == 0 ? 70000 : 0));
    if (next() % 3 == 0) {
        out += ", \"colors\": [";
        const uint64_t count = next() % 10;
        for (uint64_t i = 0; i < count; ++i) {
            out += (i ? ", [" : "[") + number(1.2) + ", " + number(1);
            if (next() % 12) out += ", " + number(-0.1 + double(next() % 12) / 10);
            out += "]";
        }
        out += "]";
    }
    return out + "}";
}

int main(int argc, char**) {
    const auto names = texturePatterns();
    for (const auto& name : names) add(name), add(texturePatternColors(name).dump());
    add(texturePatternHelp());
    int made = 0, refused = 0;
    for (int i = 0; i < 6000; ++i) {
        const std::string text = description(names);
        if (argc > 1) hash = 2166136261u;
        try {
            Image image;
            generateTexture(Json::parse(text), image);
            add(&image.width, sizeof image.width);
            add(image.name);
            add(image.rgba.data(), image.rgba.size());
            ++made;
        } catch (const std::exception& e) {
            add(e.what());
            ++refused;
        }
        if (argc > 1) std::printf("%d %08x %s\n", i, hash, text.c_str());
    }
    for (int i = 0; i < 20000; ++i) {
        const float u = float(next() % 8193) / 4096 - 0.5f, v = float(next() % 8193) / 4096 - 0.5f;
        const int period = int(next() % 300) - 5, octaves = int(next() % 9);
        const float a = textureNoise(u, v, period, octaves, uint32_t(next())), b = textureVoronoi(u, v, period, uint32_t(next()));
        add(&a, sizeof a);
        add(&b, sizeof b);
    }
    std::printf("%d made, %d refused, hash %08x\n", made, refused, hash);
    if (std::getenv("NEMI_TIME"))
        for (const auto& name : names) {
            const auto start = std::chrono::steady_clock::now();
            Image image;
            generateTexture(Json::parse("{\"size\": 1024, \"pattern\": \"" + name + "\"}"), image);
            std::printf("%s %.1f ms\n", name.c_str(), std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());
        }
    return argc > 1 || hash == BY_ORDER(0x77fd3f6cu, 0x1466d83cu) ? 0 : 1;
}
