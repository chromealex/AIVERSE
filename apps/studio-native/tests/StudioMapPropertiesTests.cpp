// The window of map properties over random changes, right and wrong ones: what a page is shown and what is in the map after. The sum of all
// answers was the same with the rules in C++, before they moved to apps/editor/fledge/studio_map.fdg.
// With a file name after the folder it writes the answers there, one to a line, to compare two builds.
#include "apps/studio-native/StudioSession.h"
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>

using namespace nemi;

namespace {
uint64_t digest = 14695981039346656037ull;
uint32_t state = 11;
std::ofstream answers;

int below(int n) {
    state = state * 1664525u + 1013904223u;
    return int((state >> 8) % uint32_t(n));
}
template <size_t n> std::string one(const char* const (&list)[n]) { return list[below(int(n))]; }

void add(const std::string& text) {
    for (const char c : text) digest = (digest ^ uint8_t(c)) * 1099511628211ull;
    digest = (digest ^ 255u) * 1099511628211ull;
    if (answers.is_open()) answers << text << '\n';
}

const char* const values[] = {"null", "true", "false", "0", "1", "2", "-1", "1.5", "2.0", "16", "24", "8", "7", "100000", "\"\"", "\"a\"", "\"waves\"", "[]", "[16,16]", "[24,16]", "[24,7]",
    "[1,\"x\"]", "[3.5,4]", "{}", "{\"id\":\"a\"}", "{\"id\":\"b\",\"time\":5}", "{\"time\":3}", "{\"gold\":5}", "{\"gold\":-1}", "{\"none\":1}", "{\"kind\":\"score\"}"};
const char* const keys[] = {"name", "roadsOnly", "size", "victory", "other"};
const char* const player[] = {"name", "team", "waves", "faction", "start", "resources", "other"};
const char* const blocks[] = {"weather", "notes", "areas", "waves", "$more", "list", "none", "victory"};
const char* const groups[] = {"waves", "triggers", "triggers", "areas"};
const char* const texts[] = {"null", "3", "[1,2]", "{\"id\":\"x\"}", "{\"wind\":2}", "{broken", "[{\"id\":\"p\"},{\"name\":\"q\"},{\"z\":1}]"};

Json value() { return Json::parse(one(values)); }
Json index() { return below(5) ? Json::number(int64_t(below(4))) : value(); }

Json change() {
    Json out = Json::object(), part = Json::object();
    switch (below(6)) {
        case 0: out.set("removeRoad", index()); break;
        case 1:
            part.set("group", Json::string(one(groups)));
            part.set("value", value());
            out.set("appendScenario", part);
            break;
        case 2:
            part.set("key", Json::string(one(blocks)));
            if (below(4)) part.set("text", Json::string(one(texts)));
            if (!below(4)) part.set("remove", Json::fromBool(below(4) != 0));
            if (below(2)) part.set("index", index());
            out.set("extraBlock", part);
            break;
        case 3:
            part.set("group", Json::string(one(groups)));
            part.set("index", index());
            if (below(4)) part.set("value", value()); else part.set("remove", Json::fromBool(true));
            out.set("scenarioRecord", part);
            break;
        default:
            for (int n = 1 + below(3); n; --n) out.set(one(keys), value());
            if (below(2)) out.set("name", Json::string(below(2) ? "A map" : "Another"));
            if (below(2)) out.erase("other");
    }
    if (!below(12)) out.set("name", Json::string("both"));
    return out;
}
Json playerChange() {
    Json out = Json::object();
    const char* const actions[] = {"add", "remove", "edit", "edit", "edit", "edit", "none"};
    out.set("action", Json::string(one(actions)));
    out.set("slot", below(6) ? Json::number(int64_t(1 + below(4))) : value());
    Json set = Json::object();
    for (int n = below(3); n; --n) set.set(one(player), value());
    if (below(3)) out.set("changes", set);
    return out;
}
} // namespace

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    if (argc > 2) answers.open(argv[2]);
    const std::filesystem::path root = argv[1];
    std::filesystem::remove_all(root);
    const std::string more = R"("waves":[{"time":5},{"units":1}],"triggers":[{"id":"a"},{"x":1}],"weather":{"wind":1},"notes":"text","$more":1,"list":[{"id":"p"},{"name":"q"}],"areas":{"east":{"x":1}}})";
    const std::string maps[] = {
        R"({"name":"Ground","size":[16,16],"players":[{"team":1},{"team":2,"resources":{"gold":3}}],"entities":[{"type":"unit","x":3,"z":4,"owner":0,"id":"first"},{"type":"unit","x":9,"z":9,"owner":1}],"roads":[[0,1]],)" + more,
        R"({"name":"Planet","world":{"bodies":[{"id":"earth","faceSize":4,"kind":"planet"}]},"players":[{"team":1},{"team":2}],"entities":[{"type":"unit","at":{"body":"earth","face":2,"x":1.5,"y":2},"owner":0,"id":"first"}],)" + more,
        R"({"name":"Room","players":[{"team":1}],"spawns":[[0,1,0]],"colliders":[{"id":1,"min":[-8,-1,-8],"max":[8,0,8]}]})",
    };
    int done = 0, refused = 0;
    for (size_t m = 0; m < std::size(maps); ++m) {
        const auto dir = root / ("map" + std::to_string(m));
        std::filesystem::create_directories(dir / "maps");
        std::ofstream(dir / "game.json") << "{\"name\":\"Map\",\"module\":\"" << (m == 2 ? "actor" : "game") << "\",\"maps\":[{\"file\":\"maps/map.json\"}]}";
        std::ofstream(dir / "rules.json") << R"({"actor":{},"resources":{"gold":{"name":"Gold","start":100}},"factions":{"a":{"name":"A"}},"types":{"unit":{"health":{"max":100},"view":{"shape":"tank"}}}})";
        std::ofstream(dir / "maps" / "map.json") << maps[m];
        studio::StudioSession session(root.string(), dir.string());
        const auto call = [&](const char* method, Json params) {
            Json request = Json::object();
            request.set("id", Json::number(int64_t(1)));
            request.set("method", Json::string(method));
            params.set("scope", session.graphDocumentScope());
            request.set("params", std::move(params));
            return session.dispatch(request);
        };
        auto& map = session.workspace().map;
        for (int round = 0; round < (m == 2 ? 60 : 1200); ++round) {
            const bool ofPlayer = !below(3);
            Json params = Json::object();
            if (ofPlayer) params = playerChange(); else params.set("changes", change());
            const Json answer = call(ofPlayer ? "studio.mapPlayer" : "studio.mapPropertiesSet", params);
            (answer.has("error") ? refused : done) += 1;
            add(answer.has("error") ? answer["error"].dump(-1) : map.toJson().dump(-1));
            const Json steps = call("studio.history", Json::object())["result"]["steps"];
            add(std::to_string(map.undoDepth()) + " " + (steps.size() ? steps[steps.size() - 1].dump(-1) : ""));
            if (round % 8) continue;
            Json ask = Json::parse(R"({"blockIndexList":true,"listBlocks":true,"roadIndex":true,"scenarioIndex":true})");
            if (below(2)) ask.set("blockKey", Json::string(one(blocks)));
            if (below(2)) ask.set("blockIndex", index());
            if (below(2)) ask.set("scenarioGroup", Json::string(one(groups)));
            Json shown = call("studio.mapProperties", ask);
            if (shown.has("result")) shown.member("result").erase("scope");
            add(shown.dump(-1));
        }
    }
    const bool same = digest == 0xff314b9208f13ad6ull;
    std::printf("map properties: %s, %d changes, %d refused, digest %016llx\n", same ? "OK" : "DIFFERENT", done, refused, static_cast<unsigned long long>(digest));
    return same ? 0 : 1;
}
