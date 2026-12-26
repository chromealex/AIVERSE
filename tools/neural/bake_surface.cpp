// aiverse_neural_bake COLOR NORMAL ORM OUT_PREFIX [detail|small] [steps] [halve]: compresses the maps of one surface outside a project.
// "-" stands for a missing map; `halve` makes the source smaller that many times by two and saves it as OUT_PREFIX_{color,normal,orm}.png.
// Writes OUT_PREFIX_TIER_a.png, _b.png and .json (the "neural" block of a material) and prints the comparison.
// GPU-TWIN: exempt — a command line around engine/render/neural.
#include "engine/core/WorkerPool.h"
#include "engine/render/Model.h"
#include "engine/render/neural/NeuralSurface.h"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wsign-compare"
#endif
#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STB_IMAGE_WRITE_STATIC
#include "third_party/stb_image_write/stb_image_write.h"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
using namespace aiverse;
using namespace aiverse::render;

static std::vector<uint8_t> read(const std::string& path, neural::SurfaceMaps& m) {
    if (path == "-") return {};
    std::ifstream in(path, std::ios::binary);
    const std::string bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    Image image;
    if (!decodeImage(bytes, image)) throw std::runtime_error("cannot read " + path);
    m.width = image.width; m.height = image.height;
    return std::move(image.rgba);
}
static void write(const std::string& path, int w, int h, const std::vector<uint8_t>& rgba, int channels) {
    std::vector<uint8_t> p;
    for (size_t i = 0; i < rgba.size(); ++i) if (int(i % 4) < channels) p.push_back(rgba[i]);
    if (!stbi_write_png(path.c_str(), w, h, channels, p.data(), w * channels)) throw std::runtime_error("cannot write " + path);
}
int main(int argc, char** argv) try {
    if (argc < 5) { std::cerr << "usage: aiverse_neural_bake COLOR NORMAL ORM OUT_PREFIX [detail|small] [steps] [halve]\n"; return 2; }
    neural::SurfaceMaps m;
    m.color = read(argv[1], m); m.normal = read(argv[2], m); m.orm = read(argv[3], m);
    const std::string out = argv[4], tier = argc > 5 ? argv[5] : "detail";
    if (const int halve = argc > 7 ? std::atoi(argv[7]) : 0) {
        m = neural::mip(m, halve);
        for (auto& [name, p] : {std::pair{"_color.png", &m.color}, {"_normal.png", &m.normal}, {"_orm.png", &m.orm}}) if (!p->empty()) write(out + name, m.width, m.height, *p, 3);
    }
    WorkerPool pool;
    neural::CompressOptions o;
    o.tier = tier == "small" ? neural::Tier::Small : neural::Tier::Detail; o.steps = argc > 6 ? std::atoi(argv[6]) : o.steps; o.pool = &pool;
    const auto s = neural::compress(m, o);
    const std::string name = std::filesystem::path(out).filename().string() + "_" + tier;
    for (int i = 0; i < 2; ++i) write(out + "_" + tier + (i ? "_b.png" : "_a.png"), s.featureWidth(i), s.featureHeight(i), s.features[size_t(i)], 4);
    Json block = neural::toJson(s, name + "_a.png", name + "_b.png");
    const Json compared = neural::comparisonJson(neural::compare(m, s));
    block.set("comparison", compared);
    std::ofstream(out + "_" + tier + ".json") << block.dump(1) << "\n";
    std::cout << compared.dump(1) << "\n";
} catch (const std::exception& e) { std::cerr << e.what() << "\n"; return 1; }
