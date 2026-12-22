// Terra plants -> GLB: grown trees and bushes with sprig atlases, three levels of detail.
//   aiverse_terra_plants --out DIR --species oak[,spruce...] [--variants 3] [--seed 1] [--materials VEGETATION_TEXTURES]
//                        [--atlas 2048] [--levels game|film] [--height CM --crown CM] [--pack NAME] [--far 1024]
//   aiverse_terra_plants --out DIR --tufts fescue[,sedge...] [--variants 3] [--seed 1] [--atlas 1024] [--levels game|film|macro] [--pack NAME]
// Without --pack every species gets its own file and atlas, with it all share one of each.
// --far 1024 adds an impostor of every tree: <species>.<variant>.{colour,normal,surface}.png and <file>.far.json.
// Meshes are named <species>.<variant>.<level>. See docs/terrain/terra-plants.md.
#include "engine/world/TerraWeaveArborForms.h"
#include "engine/world/TerraWeaveArborGrowthMesh.h"
#include "engine/world/TerraWeaveGrassTuft.h"
#include "engine/world/TerraWeavePlantImpostor.h"
#include "engine/world/TerraWeaveSprigAtlas.h"
#include "tools/terrain/PlantGlb.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "third_party/stb_image_write/stb_image_write.h"
#include <filesystem>
#include <iostream>
#include <sstream>
#include <thread>
namespace fs = std::filesystem;
using namespace aiverse::terraweave;
using namespace aiverse::terrain_export;

static std::string encode(const std::vector<uint8_t>& rgba, int n, bool png) {
    std::string out;
    const auto sink = [](void* to, void* data, int size) { static_cast<std::string*>(to)->append(static_cast<char*>(data), size_t(size)); };
    if (png) stbi_write_png_to_func(sink, &out, n, n, 4, rgba.data(), n * 4);
    else stbi_write_jpg_to_func(sink, &out, n, n, 4, rgba.data(), 90);
    if (out.empty()) throw std::runtime_error("image encoding failed");
    return out;
}
static std::string file(const fs::path& p) {
    std::ifstream f(p, std::ios::binary); std::stringstream s; s << f.rdbuf();
    if (!f) throw std::runtime_error("missing " + p.filename().string());
    return s.str();
}

// The far tree: eight rows of the dome at once.
static std::string writeFar(const ArborMesh& mesh, const SprigAtlas& sprigs, const fs::path& out, const std::string& name, int size) {
    std::vector<PlantImpostor> part(4, PlantImpostor{8, 0, 0, SprigAtlas(size)}); std::vector<std::thread> work;
    for (int k = 0; k < 4; ++k) work.emplace_back([&, k] { part[k] = bakePlantImpostor(mesh, sprigs, size, 8, .5f, .4f, 4, k * 2, k * 2 + 2); });
    for (auto& t : work) t.join();
    auto& all = part[0];
    const auto merge = [&](auto member) { for (size_t k = 1; k < 4; ++k) { const size_t row = (all.pictures.*member).size() / 4; std::copy_n((part[k].pictures.*member).begin() + long(row * k), row, (all.pictures.*member).begin() + long(row * k)); } };
    merge(&SprigAtlas::colour); merge(&SprigAtlas::normal); merge(&SprigAtlas::surface);
    bleedSprigAtlas(all.pictures);
    for (const auto& [kind, image] : {std::pair{"colour", &all.pictures.colour}, {"normal", &all.pictures.normal}, {"surface", &all.pictures.surface}})
        std::ofstream(out / (name + "." + kind + ".png"), std::ios::binary) << encode(*image, size, true);
    std::ostringstream j;
    j << "\"" << name << "\":{\"radius\":" << all.radius * .01f << ",\"centreY\":" << all.centreY * .01f << ",\"height\":" << all.height * .01f << ",\"crownRadius\":" << all.crownRadius * .01f
      << ",\"top\":{\"cover\":" << all.topCover << ",\"brightness\":" << all.topBrightness << ",\"light\":" << all.topLight << ",\"height\":" << all.topHeight << "}}";
    return j.str();
}

// Grass, sedge, flowers: one file for the list with --pack, else one per species.
static void writeTufts(const std::vector<const GrassTuftForm*>& group, const std::string& name, const fs::path& out, int variants, uint64_t seed, int atlasSize, int firstLevel) {
    PlantGlb glb;
    std::vector<std::string_view> broad; // each kind of broad leaf has its own atlas
    for (const auto* f : group) if (!f->broadLeaf.empty() && std::find(broad.begin(), broad.end(), f->broadLeaf) == broad.end()) broad.push_back(f->broadLeaf);
    if (broad.empty()) broad.push_back({});
    for (size_t i = 0; i < broad.size(); ++i) {
        SprigAtlas atlas(atlasSize);
        std::vector<std::thread> work;
        for (int k = 0; k < 8; ++k) work.emplace_back([&, k] { paintGrassAtlas(atlas, broad[i], seed, 2, atlasSize * k / 8, atlasSize * (k + 1) / 8); });
        for (auto& t : work) t.join();
        for (const auto* image : {&atlas.colour, &atlas.normal, &atlas.surface}) glb.images.push_back({"image/jpeg", encode(*image, atlasSize, false), "grass" + std::to_string(glb.images.size())});
        for (const char* kind : {"grass", "petal"}) {
            const auto index = [&](int k) { return "{\"index\":" + std::to_string(int(i) * 3 + k) + "}"; };
            glb.materials += (glb.materials.empty() ? "" : ",") + std::string("{\"name\":\"") + kind + "\",\"doubleSided\":true,\"normalTexture\":" + index(1) + ",\"pbrMetallicRoughness\":{\"metallicFactor\":0,\"roughnessFactor\":1,\"baseColorTexture\":" + index(0) +
                ",\"metallicRoughnessTexture\":" + index(2) + "},\"extras\":{\"surface\":\"r transmission, g roughness\",\"albedo\":\"brightness only, multiply by the leaf or petal colour\"}}";
        }
    }
    glb.extras = "{\"units\":\"metres\",\"attributes\":{\"_OPEN\":\"light that reaches the place, 0..1\",\"_SWAY\":\"freedom in the wind, 0..1\",\"_DRY\":\"0 live leaf colour, 1 straw; on petals 1 is the disc\"}}";
    for (const auto* f : group) {
        const int set = f->broadLeaf.empty() ? 0 : int(std::find(broad.begin(), broad.end(), f->broadLeaf) - broad.begin());
        for (int v = 0; v < variants; ++v) for (int level = firstLevel; level < (firstLevel < 0 ? firstLevel + 1 : 3); ++level) {
            const auto mesh = buildGrassTuft(*f, detail::mix64(seed * 1000003 + uint64_t(v) * 7919 + f->name.size() * 104729), grassTuftTier(level));
            const std::string id = std::string(f->name) + "." + std::to_string(v) + "." + std::to_string(std::max(0, level));
            glb.meshes.push_back(plantMesh(id, mesh, set * 2 + 1, set * 2, true));
            std::cout << id << ": " << mesh.indices.size() / 3 << " triangles\n";
        }
    }
    const auto path = out / (name + ".glb");
    glb.write(path.string());
    std::cout << path.filename().string() << ": " << fs::file_size(path) / 1024 << " KB\n";
}

int main(int argc, char** argv) try {
    std::map<std::string, std::string> opt;
    for (int i = 1; i + 1 < argc; i += 2) opt[argv[i]] = argv[i + 1];
    const auto get = [&](const char* k, std::string d) { const auto f = opt.find(k); return f == opt.end() ? d : f->second; };
    const fs::path out = get("--out", ""), materials = get("--materials", "");
    if (out.empty() || argc % 2 == 0) throw std::runtime_error("usage: aiverse_terra_plants --out DIR --species oak,spruce [--variants N] [--seed N] [--materials DIR] [--atlas PX] [--levels game|film] [--height CM] [--crown CM] [--pack NAME]");
    const int variants = std::clamp(std::stoi(get("--variants", "3")), 1, 16), atlasSize = std::clamp(std::stoi(get("--atlas", "2048")), 256, 8192);
    const uint64_t seed = std::stoull(get("--seed", "1"));
    const bool film = get("--levels", "game") == "film";
    const std::string pack = get("--pack", "");
    const int farSize = opt.count("--far") ? std::clamp(std::stoi(opt["--far"]), 256, 4096) / 8 * 8 : 0;
    if (opt.count("--tufts")) {
        std::vector<const GrassTuftForm*> tufts; std::stringstream names(opt["--tufts"]);
        for (std::string n; std::getline(names, n, ',');) { const auto* f = findGrassTuft(n); if (!f) throw std::runtime_error("unknown tuft " + n); tufts.push_back(f); }
        fs::create_directories(out);
        const int size = std::clamp(std::stoi(get("--atlas", "1024")), 256, 8192);
        const int first = film ? -1 : get("--levels", "game") == "macro" ? -2 : 0;
        if (!pack.empty()) writeTufts(tufts, pack, out, variants, seed, size, first);
        else for (const auto* f : tufts) writeTufts({f}, std::string(f->name), out, variants, seed, size, first);
        return 0;
    }
    std::vector<const ArborSpecies*> list;
    std::stringstream names(get("--species", "oak"));
    for (std::string n; std::getline(names, n, ',');) { const auto* s = findArborSpecies(n); if (!s) throw std::runtime_error("unknown species " + n); list.push_back(s); }
    fs::create_directories(out);
    const size_t groups = pack.empty() ? list.size() : 1;
    for (size_t gi = 0; gi < groups; ++gi) {
        const auto group = pack.empty() ? std::vector<const ArborSpecies*>{list[gi]} : list;
        std::vector<std::string> leaves; // species sharing a leaf share its pictures
        for (const auto* s : group) if (std::find(leaves.begin(), leaves.end(), s->leaf) == leaves.end()) leaves.emplace_back(s->leaf);
        uint32_t cells = 2; while (cells * cells < leaves.size() * 4) cells *= 2;
        SprigAtlas atlas(atlasSize);
        std::vector<float> sprigCm(leaves.size());
        const int px = atlasSize / int(cells);
        std::vector<std::thread> work;
        for (size_t l = 0; l < leaves.size(); ++l) {
            sprigCm[l] = makeSprig(leaves[l], 1).sizeCm;
            for (int k = 0; k < 4; ++k) work.emplace_back([&, l, k] {
                const int c = int(l) * 4 + k;
                paintSprig(atlas, makeSprig(leaves[l], seed * 97 + uint64_t(k) + 1), {c % int(cells) * px, c / int(cells) * px, px, px}, sprigCm[l]);
            });
            for (auto& t : work) t.join();
            work.clear();
        }
        bleedSprigAtlas(atlas);
        PlantGlb glb;
        glb.images = {{"image/png", encode(atlas.colour, atlasSize, true), "leaves_colour"}, {"image/jpeg", encode(atlas.normal, atlasSize, false), "leaves_normal"}, {"image/jpeg", encode(atlas.surface, atlasSize, false), "leaves_surface"}};
        glb.materials = "{\"name\":\"foliage\",\"doubleSided\":true,\"alphaMode\":\"MASK\",\"alphaCutoff\":0.4,\"normalTexture\":{\"index\":1},\"pbrMetallicRoughness\":{\"metallicFactor\":0,\"roughnessFactor\":1,"
            "\"baseColorTexture\":{\"index\":0},\"metallicRoughnessTexture\":{\"index\":2}},\"extras\":{\"surface\":\"r transmission, g roughness, b wood\",\"albedo\":\"brightness only, multiply by the leaf colour\"}}";
        glb.extras = "{\"units\":\"metres\",\"attributes\":{\"_OPEN\":\"light that reaches the place, 0..1\",\"_SWAY\":\"freedom in the wind, 0..1\"}}";
        std::vector<std::string> barks; std::ostringstream report; std::string farJson;
        for (const auto* s : group) {
            size_t bark = size_t(std::find(barks.begin(), barks.end(), std::string(s->bark) + "-" + std::string(s->name)) - barks.begin());
            if (bark == barks.size()) {
                barks.push_back(std::string(s->bark) + "-" + std::string(s->name));
                const std::string tint = "\"baseColorFactor\":[" + std::to_string(s->barkTint[0]) + "," + std::to_string(s->barkTint[1]) + "," + std::to_string(s->barkTint[2]) + ",1],";
                std::string m = ",{\"name\":\"" + std::string(s->bark) + "\"";
                if (!materials.empty()) {
                    const auto same = std::find_if(glb.images.begin(), glb.images.end(), [&](const PlantImage& i) { return i.name == std::string(s->bark) + "_basecolor"; });
                    const int first = int(same - glb.images.begin()); // species may share a bark
                    if (same == glb.images.end()) for (const char* suffix : {"_basecolor", "_normal", "_orm"}) { const std::string name = std::string(s->bark) + suffix; glb.images.push_back({"image/png", file(materials / (name + ".png")), name}); }
                    m += ",\"normalTexture\":{\"index\":" + std::to_string(first + 1) + "},\"pbrMetallicRoughness\":{\"metallicFactor\":0," + tint + "\"baseColorTexture\":{\"index\":" + std::to_string(first) + "},\"metallicRoughnessTexture\":{\"index\":" + std::to_string(first + 2) + "}}}";
                } else m += ",\"pbrMetallicRoughness\":{\"metallicFactor\":0,\"roughnessFactor\":0.9,\"baseColorFactor\":[0.28,0.23,0.18,1]}}";
                glb.materials += m;
            }
            const size_t leaf = size_t(std::find(leaves.begin(), leaves.end(), s->leaf) - leaves.begin());
            for (int v = 0; v < variants; ++v) {
                ArborGrowthForm form = s->form;
                const uint64_t h = detail::mix64(seed * 1000003 + uint64_t(v) * 7919 + s->name.size() * 104729);
                if (opt.count("--height")) form.heightCm = std::stoi(opt["--height"]);
                else form.heightCm = int32_t(form.heightCm * int64_t(88 + h % 25) / 100);
                if (opt.count("--crown")) form.crownRadiusCm = std::stoi(opt["--crown"]);
                else form.crownRadiusCm = int32_t(form.crownRadiusCm * int64_t(86 + (h >> 16) % 29) / 100);
                const auto growth = growArbor(form, h);
                std::vector<int32_t> owner;
                (void)growthSkeleton(growth, 1, &owner);
                auto sprigs = growthSprigs(growth, owner);
                for (auto& q : sprigs) q.variant += uint32_t(leaf) * 4;
                for (int level = 0; level < (film ? 1 : 3); ++level) {
                    auto tier = grownTier(TreeLOD(level), sprigCm[leaf] * float(s->sprigPermille) * .001f);
                    tier.cells = cells;
                    if (film) { tier.sides = 28; tier.bends = 3; tier.thinnestCm = 0; }
                    const auto mesh = buildGrownMesh(growth, owner, sprigs, tier);
                    const std::string name = std::string(s->name) + "." + std::to_string(v) + "." + std::to_string(level);
                    if (level == 0 && farSize) farJson += (farJson.empty() ? "" : ",\n") + writeFar(mesh, atlas, out, std::string(s->name) + "." + std::to_string(v), farSize);
                    glb.meshes.push_back(plantMesh(name, mesh, int(bark) + 1, 0));
                    report << name << ": " << mesh.indices.size() / 3 << " triangles, " << form.heightCm / 100.f << " m\n";
                }
            }
        }
        const auto path = out / ((pack.empty() ? std::string(group[0]->name) : pack) + ".glb");
        glb.write(path.string());
        if (farSize) std::ofstream(out / (path.stem().string() + ".far.json")) << "{\"frames\":8,\"units\":\"metres\",\"plants\":{\n" << farJson << "\n}}\n";
        std::cout << report.str() << path.filename().string() << ": " << fs::file_size(path) / 1024 << " KB\n";
    }
    return 0;
} catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
