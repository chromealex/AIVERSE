// Neural materials (engine/render/neural, docs/neural-materials.md) for agents and Studio: compress the maps of a library
// material, compare the result with the source and with block compression, and find materials whose maps have changed since.
#include "MaterialOps.h"
#include "ReplayProject.h"
#include "engine/core/WorkerPool.h"
#include "engine/render/Model.h"
#include "engine/render/neural/NeuralSurface.h"
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wsign-compare"
#endif
#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STB_IMAGE_WRITE_STATIC
#define STBI_WRITE_NO_STDIO
#include "third_party/stb_image_write/stb_image_write.h"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace aiverse::editor {
namespace {
namespace fs = std::filesystem;
using namespace render::neural;
constexpr const char* kMapKeys[]{"texture", "normalMap", "metallicRoughnessMap", "occlusionMap"};

struct Sources { std::array<std::string, 4> files; SurfaceMaps maps; };
std::vector<uint8_t> pixels(Workspace& ws, const std::string& path, SurfaceMaps& maps) {
    std::ifstream in(inProject(ws, path), std::ios::binary);
    if (!in) throw std::runtime_error("neural material: '" + path + "' is not in the project");
    const std::string bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    render::Image image;
    if (!render::decodeImage(bytes, image) || image.rgba.empty()) throw std::runtime_error("neural material: '" + path + "' is not an image the engine reads");
    if (maps.width && (maps.width != image.width || maps.height != image.height))
        throw std::runtime_error("neural material: '" + path + "' is " + std::to_string(image.width) + "x" + std::to_string(image.height) + ", the other maps are " + std::to_string(maps.width) + "x" + std::to_string(maps.height));
    maps.width = image.width; maps.height = image.height;
    return std::move(image.rgba);
}
Sources load(Workspace& ws, const std::array<std::string, 4>& files) {
    if (files[0].empty() && files[1].empty() && files[2].empty()) throw std::runtime_error("neural material: there are no maps to compress");
    Sources s{files, {}};
    if (!files[0].empty()) s.maps.color = pixels(ws, files[0], s.maps);
    if (!files[1].empty()) s.maps.normal = pixels(ws, files[1], s.maps);
    if (!files[2].empty()) s.maps.orm = pixels(ws, files[2], s.maps);
    if (!files[3].empty()) {
        const auto light = files[3] == files[2] ? s.maps.orm : pixels(ws, files[3], s.maps);
        if (s.maps.orm.empty()) throw std::runtime_error("neural material: an occlusionMap needs a metallicRoughnessMap beside it");
        for (size_t i = 0; i < light.size(); i += 4) s.maps.orm[i] = light[i];
    } else for (size_t i = 0; i < s.maps.orm.size(); i += 4) s.maps.orm[i] = 255;   // a glTF map without occlusion leaves red undefined
    for (size_t i = 3; i < s.maps.color.size(); i += 4)
        if (s.maps.color[i] != 255) throw std::runtime_error("neural material: '" + files[0] + "' has transparency; only opaque surfaces can be compressed");
    return s;
}
// The maps a material was made of: its own, or the ones remembered in the block.
std::array<std::string, 4> mapFiles(const Json& material) {
    std::array<std::string, 4> f;
    for (size_t i = 0; i < 4; ++i) f[i] = material["neural"]["from"].isArray() ? material["neural"]["from"][i].str() : material.getStr(kMapKeys[i]);
    return f;
}
void save(const fs::path& path, int w, int h, const std::vector<uint8_t>& rgba) {
    std::string bytes;
    stbi_write_png_to_func([](void* to, void* data, int size) { static_cast<std::string*>(to)->append(static_cast<const char*>(data), size_t(size)); }, &bytes, w, h, 4, rgba.data(), w * 4);
    fs::create_directories(path.parent_path());
    std::ofstream out(path, std::ios::binary);
    if (!out || bytes.empty() || !out.write(bytes.data(), std::streamsize(bytes.size()))) throw std::runtime_error("neural material: could not write " + path.filename().string());
}
NeuralSurface stored(Workspace& ws, const Json& block) {
    NeuralSurface s = fromJson(block);
    for (size_t i = 0; i < 2; ++i) { SurfaceMaps size; s.features[i] = pixels(ws, block["features"][i].str(), size); }
    return s;
}
} // namespace

void registerNeuralMaterialOps(Workspace& ws) {
    ws.registerOp({"neural_material_compress",
        "Compress the maps of a library material (texture, normalMap, metallicRoughnessMap, occlusionMap) into two small feature images and a tiny network that the material shader runs. "
        "Tells the memory and the loss per map in dB against the source, next to ordinary block compression. Without apply nothing is saved. With apply the images go to content/textures/neural/ and the material "
        "gets the block \"neural\" instead of the maps; the original images stay in the project. tier: detail (about 10 times smaller) or small (about 38 times).",
        Json::parse(R"({"type":"object","properties":{"material":{"type":"string","description":"name in materials.json"},"tier":{"type":"string","enum":["detail","small"]},"steps":{"type":"integer","minimum":100,"maximum":60000,"description":"training steps, 6000 unless given: half a minute for 2048 x 2048"},"keepNormalMap":{"type":"boolean","description":"leave the normal map as it is: for fine relief in moving shine"},"apply":{"type":"boolean"}},"required":["material"],"additionalProperties":false})"),
        [&ws](const Json& p) {
            const std::string name = p.getStr("material");
            Json material = ws.call("material_get", Json::parse("{\"name\":" + Json::string(name).dump(-1) + "}"))["resolved"];
            auto files = mapFiles(material);
            if (p.getBool("keepNormalMap")) files[1].clear();
            const auto source = load(ws, files);
            WorkerPool pool;
            CompressOptions o;
            o.tier = p.getStr("tier", "detail") == "small" ? Tier::Small : Tier::Detail;
            o.steps = int(p.getInt("steps", 6000)); o.pool = &pool;
            const NeuralSurface s = compress(source.maps, o);
            Json r = Json::object();
            r.set("material", Json::string(name)); r.set("comparison", comparisonJson(compare(source.maps, s)));
            r.set("applied", Json::fromBool(p.getBool("apply")));
            if (!p.getBool("apply")) return r;
            std::array<std::string, 2> made;
            for (size_t i = 0; i < 2; ++i) {
                made[i] = "content/textures/neural/" + name + (i ? "_b.png" : "_a.png");
                save(inProject(ws, made[i]), s.featureWidth(int(i)), s.featureHeight(int(i)), s.features[i]);
            }
            Json block = toJson(s, made[0], made[1]), from = Json::array();
            for (auto& f : source.files) from.push(Json::string(f));
            block.set("from", std::move(from));
            for (size_t i = 0; i < 4; ++i) if (!files[i].empty()) material.erase(kMapKeys[i]);
            material.erase("base"); material.set("neural", std::move(block));
            Json set = Json::object();
            set.set("name", Json::string(name)); set.set("material", std::move(material));
            r.set("saved", ws.call("material_set", set)); r.set("features", Json::array());
            for (auto& f : made) r.member("features").push(Json::string(f));
            return r;
        }});
    ws.registerOp({"neural_material_check",
        "Every compressed material of the library: whether its original maps have changed since (stale), and how it compares with them now.",
        Json::parse(R"({"type":"object","properties":{"material":{"type":"string","description":"only this one"}},"additionalProperties":false})"),
        [&ws](const Json& p) {
            const Json library = ws.call("material_list", Json::object())["library"];
            Json list = Json::array();
            bool ok = true;
            for (auto& [name, m] : library.members()) {
                if (!m["neural"].isObject() || (p.has("material") && p.getStr("material") != name)) continue;
                Json one = Json::object();
                one.set("material", Json::string(name));
                try {
                    const NeuralSurface s = stored(ws, m["neural"]);
                    const auto source = load(ws, mapFiles(m));
                    const bool stale = sourceHash(source.maps) != s.source;
                    one.set("stale", Json::fromBool(stale)); ok &= !stale;
                    one.set("comparison", comparisonJson(compare(source.maps, s)));
                } catch (const std::exception& e) { one.set("problem", Json::string(e.what())); ok = false; }
                list.push(std::move(one));
            }
            Json r = Json::object();
            r.set("ok", Json::fromBool(ok)); r.set("materials", std::move(list));
            return r;
        }});
    ws.registerOp({"neural_material_restore",
        "Give a compressed material its original maps back. The feature images stay on disk.",
        Json::parse(R"({"type":"object","properties":{"material":{"type":"string"}},"required":["material"],"additionalProperties":false})"),
        [&ws](const Json& p) {
            const std::string name = p.getStr("material");
            Json material = ws.call("material_get", Json::parse("{\"name\":" + Json::string(name).dump(-1) + "}"))["material"];
            if (!material["neural"]["from"].isArray()) throw std::runtime_error("neural material: '" + name + "' is not compressed");
            const auto files = mapFiles(material);
            material.erase("neural");
            for (size_t i = 0; i < 4; ++i) if (!files[i].empty()) material.set(kMapKeys[i], Json::string(files[i]));
            Json set = Json::object();
            set.set("name", Json::string(name)); set.set("material", std::move(material));
            return ws.call("material_set", set);
        }});
}
} // namespace aiverse::editor
