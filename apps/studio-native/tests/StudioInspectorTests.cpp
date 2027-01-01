// The inspector of Studio over random objects: what a page is shown and offered, and what a change of the look does to the map. The sum of
// all answers was the same with the inspector in C++ before it moved to apps/editor/fledge/studio_inspector.fdg. The differences that
// were wanted are named in docs/fledge/apps.md; their cases are not among these.
// With a file name after the folder it writes the answers there, one to a line, to compare two builds.
#include "apps/studio-native/StudioSession.h"
#include "engine/mechanics/MechanicDocument.h"
#include "engine/mechanics/TransmuteDocument.h"
#include "engine/render/splat/SplatSceneDocument.h"
#include "libraries/include/nemilib/world/WorldProcessesAuthoring.h"
#include "libraries/include/nemilib/world/WorldProcessesExtendedAuthoring.h"
#include "libraries/include/nemilib/world/WorldProcessesExtendedLinks.h"
#include "libraries/include/nemilib/world/WorldProcessesLinkedAuthoring.h"
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>

using namespace nemi;
namespace wp = nemi::lib::worldprocess;

namespace {
uint64_t digest = 14695981039346656037ull;
uint32_t state = 5;
std::ofstream answers;

int below(int n) {
    state = state * 1664525u + 1013904223u;
    return int((state >> 8) % uint32_t(n));
}
template <size_t n> const char* one(const char* const (&list)[n]) { return list[below(int(n))]; }

// Numbers by value, without the paths of the project.
void write(const Json& at, std::string& out) {
    if (at.isNumber()) {
        char text[40];
        std::snprintf(text, sizeof text, "%.9g", at.toDouble() + 0.0);
        out += text;
    } else if (at.isArray()) {
        out += '[';
        for (const auto& item : at.items()) { write(item, out); out += ','; }
        out += ']';
    } else if (at.isObject()) {
        out += '{';
        for (const auto& [name, value] : at.members()) {
            out += name + ':';
            if (name == "scope") out += value.has("projectPath") ? "scope" : "none"; else write(value, out);
            out += ',';
        }
        out += '}';
    } else out += at.dump(-1);
}
void add(const Json& answer) {
    std::string text;
    write(answer.has("error") ? answer["error"] : answer["result"], text);
    for (const char c : text) digest = (digest ^ uint8_t(c)) * 1099511628211ull;
    digest = (digest ^ 255u) * 1099511628211ull;
    if (answers.is_open()) answers << text << '\n';
}

const char* const processes[] = {"EchoZone", "FractureMember", "AetherGasCell", "EchoPortal", "EchoEmitter", "EchoReceiver", "FractureBond", "AetherDuct", "AetherFlux", "MorphNode", "CrowdAgent", "ImprintCell", "CircuitNode", "GranularField", "EvolveRegion", "EvolveArea", "SocietyPerson", "MorphSpring", "MorphForce", "CrowdSlot", "CrowdPreference", "ImprintLink", "ImprintDeposit", "ImprintTracker", "CircuitWire", "CircuitGate", "CircuitSwitch", "CircuitDevice", "GranularSource", "EvolvePressure", "SocietyContact", "SocietyMessage", "SocietyNpcTrigger"};
const char* const odd[] = {"null", "7", "-2.5", "true", "\"text\"", "[1,\"a\"]", "{\"x\":1,\"y\":[2],\"on\":false,\"no\":null}", "{}", "1e3"};
const char* const types[] = {"unit", "house", "mine", "tree", "rock", "nothing"};
const char* const meshes[] = {"", "builtin:cube", "builtin:sphere", "content/a.glb", "content/b.obj", "content/../a.glb", "content/a.png", "content/none.glb", "a.glb", "0123456789abcdef0123456789abcdef", "content/.glb", "content/A.GLB"};
const char* const slots[] = {"asset", "material:*", "material:body", "material:roof", "material:", "other", "materials"};

Json oddOne() { return Json::parse(one(odd)); }
Json process(std::string_view id) {
    Json out = wp::authoring::supports(id) ? wp::authoring::defaults(id) : wp::linked::supports(id) ? wp::linked::defaults(id)
        : wp::extended::supports(id) ? wp::extended::defaults(id) : wp::extendedLinks::defaults(id);
    if (!below(8)) return oddOne();
    if (!below(8)) out.set(below(2) ? "enabled" : "more", oddOne());
    if (!below(6)) out.erase(below(2) ? "gravityRelative" : "offsetXcm");
    return out;
}
Json look() {
    Json out = Json::object();
    if (below(3)) out.set("asset", Json::string(one(meshes)));
    if (below(2)) out.set("materials", Json::parse(below(3) ? R"({"body":"steel","*":""})" : R"({"roof":{"base":"steel"},"body":null})"));
    return out;
}
Json parts() {
    Json out = Json::object();
    if (below(2)) out.set("Transform", Json::parse(below(3) ? R"({"y":1.23456,"yaw":30,"scale":2})" : R"({"rotation":[10,20.5,-30],"scale":[1,2,0.5]})"));
    if (below(2)) out.set("StaticModel", look());
    if (!below(9)) out.set("NereidWater", Json::object());
    for (int n = below(4); n; --n) {
        const std::string id = one(processes);
        out.set(id, process(id));
    }
    if (!below(4)) out.set(lib::mechanics::transmute::kBodyKey, below(4) ? lib::mechanics::transmute::writeBodyConfig({}) : oddOne());
    if (!below(4)) out.set(render::splat::kSplatSceneDocumentKey, Json::parse(below(4) ? R"({"path":"content/scans/a.spz","offset":[1,2,3],"scale":2})" : "{}"));
    if (!below(4)) {
        namespace doc = lib::mechanics::authoring;
        const auto& group = doc::groups[size_t(below(int(std::size(doc::groups))))];
        const auto& spec = group[size_t(below(int(group.size())))];
        out.set(spec.id, below(4) ? doc::defaults(spec) : oddOne());
    }
    if (!below(4)) out.set("SpectraSource", Json::parse(below(3) ? R"({"effect":"spark","scale":1.5,"enabled":true,"killOnDetach":false,"parameters":{"heat":0.75},"revision":3})" : R"({"effect":"../spark","scale":1})"));
    if (!below(6)) out.set("Custom", oddOne());
    return out;
}

void project(const std::filesystem::path& dir, const char* genre, const std::string& map) {
    std::filesystem::create_directories(dir / "maps");
    std::filesystem::create_directories(dir / "content");
    std::filesystem::create_directories(dir / "fx" / "graphs");
    std::ofstream(dir / "content" / "a.glb") << "glTF";
    std::ofstream(dir / "content" / "b.obj") << "o b\n";
    std::ofstream(dir / "content" / "A.GLB") << "glTF";
    std::ofstream(dir / "materials.json") << R"({"steel":{"metallic":1},"wood":{"roughness":0.9}})";
    std::ofstream(dir / "fx" / "graphs" / "spark.vfx.json") << R"({"version":2,"instanceParameters":{"heat":{"default":0.5,"min":0,"max":2},"size":{"default":1,"min":0.1,"max":4}}})";
    std::ofstream(dir / "game.json") << "{\"name\":\"Inspector\",\"module\":\"" << genre << "\",\"maps\":[{\"file\":\"maps/map.json\"}]}";
    std::ofstream(dir / "rules.json") << R"({"actor":{},"resources":{"ore":{}},"types":{
        "unit":{"health":{"max":100},"view":{"shape":"tank"}},
        "house":{"structure":{"footprint":[2,2]},"view":{"model":"content/a.glb","materials":{"body":"wood","roof":"steel"}}},
        "mine":{"structure":{"footprint":[2,2]},"resourceNode":{"resource":"ore","amount":5}},
        "tree":{"view":{"model":[{"file":"content/b.obj"},"content/a.glb"]}},
        "rock":{"structure":false,"view":{"model":["content/a.glb"]}}}})";
    std::ofstream(dir / "maps" / "map.json") << map;
}
} // namespace

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    if (argc > 2) answers.open(argv[2]);
    const std::filesystem::path root = argv[1];
    std::filesystem::remove_all(root);
    const std::string light = R"("lights":[{"id":"lamp","name":"Lamp","x":1.23456,"z":2,"radius":3,"type":"spot","electric":true},{"id":"sun","height":"4","nightOnly":1}])";
    const std::string maps[] = {
        R"({"name":"Ground","size":[32,32],"players":[{"team":1},{"team":2}],"entities":[{"type":"unit","x":3,"z":4,"owner":0,"id":"first"},{"type":"house","x":9,"z":9,"owner":1,"id":"second","facing":90},{"type":"tree","x":12.5,"z":7,"owner":-1,"id":"third","displayName":"Oak"},{"type":"rock","x":15,"z":15,"owner":0}],)" + light + "}",
        R"({"name":"Planet","world":{"bodies":[{"id":"earth","faceSize":4,"kind":"planet"}]},"players":[{"team":1}],"entities":[{"type":"unit","at":{"body":"earth","face":2,"x":1.5,"y":2},"owner":0,"id":"first"},{"type":"tree","at":{"body":"earth","face":0,"x":1,"y":2},"owner":0,"id":"second"}]})",
        R"({"name":"Room","players":[{"team":1}],"spawns":[[0,1,0],[1.23456,2,3]],"colliders":[{"id":1,"min":[-8,-1,-8],"max":[8,0,8]},{"id":2,"min":[0,0,0],"max":[1,2.5,1],"ledge":true},{"id":3,"center":[1,2,3],"halfExtents":[1,2,3],"yaw":30}],)" + light + "}",
    };
    int shown = 0, looks = 0;
    for (size_t m = 0; m < std::size(maps); ++m) {
        const auto dir = root / ("map" + std::to_string(m));
        project(dir, m == 2 ? "actor" : "game", maps[m]);
        studio::StudioSession session(root.string(), dir.string());
        session.setMaterialSlotProvider([](const std::string& path) { return path == "content/a.glb" ? std::vector<std::string>{"body", "door"} : std::vector<std::string>{}; });
        const auto call = [&](const char* method, Json params) {
            Json request = Json::object();
            request.set("id", Json::number(int64_t(1)));
            request.set("method", Json::string(method));
            request.set("params", std::move(params));
            return session.dispatch(request);
        };
        std::vector<std::string> ids;
        const Json shot = call("studio.snapshot", Json::object());
        for (const auto& row : shot["result"]["scene"]["entities"].items()) ids.push_back(row.getStr("id"));
        if (ids.size() < 2) {
            std::cerr << "no objects in map " << m << ": " << shot.dump().substr(0, 400) << '\n';
            return 1;
        }
        auto& map = session.workspace().map;
        for (int round = 0; round < (m == 2 ? 2 : 220); ++round) {
            for (auto& e : map.data.entities) {
                e.extra.set("components", parts());
                if (!below(4)) e.type = one(types);
                if (!below(3)) e.extra.set("facing", below(5) ? Json::number(double(below(9000)) / 10.0 - 400.0) : oddOne());
            }
            map.touched();
            for (const auto& id : ids) {
                Json params = Json::object();
                params.set("entityId", Json::string(id));
                for (const char* method : {"studio.inspect", "studio.propertiesFor", "studio.componentCatalog"}) {
                    const Json answer = call(method, params);
                    shown += answer.has("result");
                    add(answer);
                }
                if (id.rfind("entity:", 0) != 0 || m == 2) continue;
                params.set("componentId", Json::string("MeshRenderer"));
                params.set("key", Json::string(one(slots)));
                params.set("value", below(12) ? Json::string(below(2) ? one(meshes) : below(2) ? "steel" : "wood") : oddOne());
                Json answer = call("studio.setProperty", params);
                looks += answer.has("result");
                if (answer.has("result")) answer.set("result", map.toJson()["entities"]);
                add(answer);
            }
        }
    }
    const bool same = digest == 0x2e3ade11697dd5efull;
    std::printf("inspector: %s, %d answers, %d changes of the look, digest %016llx\n", same ? "OK" : "DIFFERENT", shown, looks, static_cast<unsigned long long>(digest));
    return same ? 0 : 1;
}
