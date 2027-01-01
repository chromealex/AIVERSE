// Buildings as .glb files (engine/fledge/glb_out.fdg behind engine/buildings/BuildingGlbWriter.h): what the file says about meshes, looks, pictures,
// levels and lights, and that each number of the data is where the file says it is. With an argument it writes the files there.
#include "engine/buildings/BuildingGlbWriter.h"
#include "engine/data/Json.h"
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <string>

using namespace nemi;
using namespace nemi::lib::systems;
namespace {
int failed = 0;
void check(bool ok, const char* what) {
    if (!ok) std::printf("FAILED %s\n", what), ++failed;
}
struct File {
    Json doc;
    std::vector<uint8_t> data;
    File(const std::vector<uint8_t>& all) {
        uint32_t h[5], tail[2];
        std::memcpy(h, all.data(), sizeof h);
        check(h[0] == 0x46546C67 && h[1] == 2 && h[2] == all.size() && h[3] % 4 == 0 && h[4] == 0x4E4F534A, "head");
        doc = Json::parse(std::string(all.begin() + 20, all.begin() + 20 + h[3]));
        std::memcpy(tail, all.data() + 20 + h[3], sizeof tail);
        data.assign(all.begin() + 28 + h[3], all.end());
        check(tail[0] == data.size() && tail[1] == 0x004E4942 && uint64_t(doc["buffers"][0].getInt("byteLength")) == data.size(), "data");
    }
    template <class T> std::vector<T> row(int64_t accessor, size_t numbers) const {
        const Json& a = doc["accessors"][size_t(accessor)];
        const Json& v = doc["bufferViews"][size_t(a.getInt("bufferView"))];
        std::vector<T> out(size_t(a.getInt("count")) * numbers);
        const size_t from = size_t(v.getInt("byteOffset")), n = out.size() * sizeof(T);
        check(from % 4 == 0 && size_t(v.getInt("byteLength")) == n && from + n <= data.size(), "a row of the data");
        if (from + n <= data.size()) std::memcpy(out.data(), data.data() + from, n);
        return out;
    }
};
template <class F> bool fails(const F& f) {
    try {
        f();
    } catch (const std::exception&) {
        return true;
    }
    return false;
}
StyledMesh box() {
    StyledMesh m;
    m.materials.resize(3);
    m.materials[0].id = "wall \"é\"", m.materials[0].surfacePattern = "brick", m.materials[0].surfaceResolution = 128;
    m.materials[1].id = "nobody";
    m.materials[2].id = "lamp", m.materials[2].emissive = {1, 0.1f, 0}, m.materials[2].emissiveStrength = 3.5f, m.materials[2].textures.emissive = "guid";
    m.materials[2].uvScale = {2, 0.3f}, m.materials[2].uvRotation = 0.25f;
    for (int i = 0; i < 8; ++i) m.vertices.push_back({{float(i & 1), float(i >> 1 & 1), 0.1f * float(i >> 2)}, {0, 1, 0}, {float(i) / 3, 0}});
    m.boundsMax[0] = m.boundsMax[1] = 1, m.boundsMax[2] = 0.1f;
    m.parts = {{0, {0, 1, 2, 1, 2, 3}}, {1, {}}, {2, {4, 5, 6}}, {0, {5, 6, 7}}};
    return m;
}
} // namespace

int main(int argc, char** argv) {
    const std::vector<uint8_t> small{137, 80, 78, 71, 13, 10, 26, 10, 7};
    const auto reader = [&](const std::string& guid, std::vector<uint8_t>& out, std::string&) { return out = small, guid == "guid"; };
    const StyledMesh m = box();
    {
        buildingExport::Glb glb;
        glb.textureReader = reader;
        glb.add(m, "a");
        glb.add(StyledMesh{}, "nothing");
        StyledBuildingLight light{};
        light.id = "l", light.position[1] = 2.5f, light.intensity = 40, light.range = 6;
        glb.addLights({light});
        if (argc > 1) glb.write(std::string(argv[1]) + "/building.glb");
        const File f(glb.file());
        const Json& d = f.doc;
        check(d["nodes"].size() == 2 && d["nodes"][0].getStr("name") == "a" && d["scenes"][0]["nodes"].size() == 2, "nodes");
        check(d["nodes"][1]["translation"][1].toDouble() == 2.5 && d["extensions"]["KHR_lights_punctual"]["lights"][0]["range"].toDouble() == 6, "a light");
        const Json& parts = d["meshes"][0]["primitives"];
        check(d["meshes"].size() == 1 && parts.size() == 3 && d["materials"].size() == 2, "only materials in use");
        check(parts[0].getInt("material") == parts[2].getInt("material") && f.row<uint32_t>(parts[2].getInt("indices"), 1) == m.parts[3].indices, "corners");
        const auto places = f.row<float>(parts[0]["attributes"].getInt("POSITION"), 3), uv = f.row<float>(parts[0]["attributes"].getInt("TEXCOORD_0"), 2);
        check(places.size() == 24 && places[5 * 3 + 2] == 0.1f && uv[5 * 2] == 5.0f / 3, "places");
        const Json& low = d["accessors"][size_t(parts[0]["attributes"].getInt("POSITION"))];
        check(float(low["max"][2].toDouble()) == 0.1f && low["min"].size() == 3, "bounds are those of the data");
        const Json &wall = d["materials"][0], &lamp = d["materials"][1];
        check(wall.getStr("name") == "wall \"é\"" && wall["normalTexture"].getInt("index") == 2 && wall["occlusionTexture"].getInt("index") == 3 &&
                  !wall["pbrMetallicRoughness"]["baseColorTexture"].has("extensions") && !wall.has("emissiveFactor"), "a look with pictures");
        const Json& turn = lamp["emissiveTexture"]["extensions"]["KHR_texture_transform"];
        check(lamp["emissiveTexture"].getInt("index") == 4 && float(turn["scale"][1].toDouble()) == 0.3f && turn["rotation"].toDouble() == 0.25 &&
                  lamp["extensions"]["KHR_materials_emissive_strength"]["emissiveStrength"].toDouble() == 3.5, "a look that shines");
        check(d["images"].size() == 5 && d["textures"].size() == 5 && d["extensionsUsed"].size() == 3, "pictures");
        const Json& view = d["bufferViews"][size_t(d["images"][4].getInt("bufferView"))];
        check(size_t(view.getInt("byteLength")) == small.size() && !std::memcmp(f.data.data() + view.getInt("byteOffset"), small.data(), small.size()), "bytes of a picture");
    }
    {
        StyledStructure s;
        s.mesh = m;
        s.roomVisualRanges.push_back({"room", 4, 4});
        s.mesh.parts[3].indices = {4, 6, 7};
        buildingExport::Glb glb;
        glb.textureReader = reader;
        glb.add(s.mesh, "a", &s);
        const File f(glb.file());
        const Json& shapes = f.doc["meshes"];
        check(shapes.size() == 2 && shapes[0].getStr("name") == "building-shell" && shapes[1].getStr("name") == "room" && shapes[1]["primitives"].size() == 2 &&
                  shapes[0]["primitives"][0]["attributes"].getInt("POSITION") == shapes[1]["primitives"][0]["attributes"].getInt("POSITION"), "rooms share their points");
    }
    {
        StyledStructure s;
        s.mesh = m;
        for (uint32_t i = 1; i < 3; ++i) {
            auto& l = s.visualLods.emplace_back();
            l.mesh = m, l.mesh.parts.resize(1), l.mesh.parts[0].indices.resize(i == 1 ? 6 : 3), l.detailLevel = i, l.maxPixels = 200.f / float(i);
        }
        buildingExport::Glb glb;
        glb.textureReader = reader;
        glb.add(m, "before");
        glb.addSemanticLods(s, "b");
        const File f(glb.file());
        const Json& lods = f.doc["meshes"][1]["extras"]["aiverseLods"];
        check(f.doc["meshes"].size() == 4 && f.doc["nodes"].size() == 2 && lods.size() == 2 && lods[0].getInt("mesh") == 2 && lods[1].getInt("mesh") == 3 &&
                  lods[1]["maxPixels"].toDouble() == 100 && f.doc["meshes"][3].getStr("name") == "b/lod2", "levels");
        s.visualLods[1].maxPixels = 300;
        check(fails([&] { glb.addSemanticLods(s, "c"); }), "levels in a wrong order");
    }
    check(fails([&] { buildingExport::Glb glb; glb.add(m, "a"); }), "nobody reads the texture");
    check(fails([&] {
              buildingExport::Glb glb;
              glb.textureReader = [](const std::string&, std::vector<uint8_t>& out, std::string&) { return out = {1, 2, 3}, true; };
              glb.add(m, "a"), glb.file();
          }), "not a picture");
    check(fails([&] { auto bad = m; bad.parts[0].indices[2] = 8; buildingExport::Glb glb; glb.textureReader = reader; glb.add(bad, "a"), glb.file(); }), "no such point");
    check(fails([&] { auto bad = m; bad.parts[0].material = 3; buildingExport::Glb glb; glb.add(bad, "a"), glb.file(); }), "no such material");
    std::printf(failed ? "%d failed\n" : "glb_out: ok\n", failed);
    return failed != 0;
}
