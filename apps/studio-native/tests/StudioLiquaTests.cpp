#include "apps/studio-native/StudioSession.h"
#include "tests/AlwaysCheck.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>

using namespace aiverse;
namespace fs = std::filesystem;

int main() {
    const auto root = fs::temp_directory_path() /
        ("liqua-session-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    AIVERSE_TEST_CHECK(fs::create_directory(root));
    const auto project = root / "fixture";
    fs::create_directories(project / "maps");
    std::ofstream(project / "game.json") << R"({"module":"game","rules":"rules.json","maps":[{"file":"maps/a.json"}]})";
    std::ofstream(project / "rules.json") << R"({"types":{"unit":{"health":{"max":100}}}})";
    editor::MapDoc map;
    map.reset(16,16);
    map.data.name = "Flow";
    AIVERSE_TEST_CHECK(map.save((project / "maps/a.json").string(),nullptr));
    {
        studio::StudioSession session(root.string(),project.string());
        auto call = [&](const char* method, Json args) {
            Json r = Json::object();
            r.set("id",Json::number(int64_t(1)));
            r.set("method",Json::string(method));
            r.set("params",std::move(args));
            return session.dispatch(r);
        };
        auto op = [&](const char* name, Json args) {
            Json p = Json::object();
            p.set("op",Json::string(name));
            p.set("params",std::move(args));
            p.set("expectedProject",Json::string(session.workspace().project.dir));
            p.set("expectedDocumentRevision",Json::string(std::to_string(session.workspace().map.revision)));
            return call("studio.op",std::move(p));
        };
        const auto open = Json::parse(R"({"file":"maps/a.json"})");
        AIVERSE_TEST_CHECK(!call("studio.openMap",open).has("error"));
        const auto panel = call("studio.ops",Json::parse(R"({"panel":"liqua"})"));
        bool advertised = false;
        for (const auto& entry : panel["result"]["ops"].items()) {
            if (entry.getStr("name") != "liqua_preview") continue;
            const auto& fields = entry["schema"]["properties"];
            advertised = entry.getBool("readOnly") && fields.has("solver") && fields.has("lattice");
        }
        AIVERSE_TEST_CHECK(advertised);
        const auto pulse = Json::parse(R"({"lattice":{"size":[9,5,3],"source":[2,2,1],"probe":[3,2,1],"solid":[[4,2,1]],"steps":1,"smoke":1}})");
        const auto initial = session.workspace().map.revision;
        const auto a = op("liqua_preview",pulse);
        AIVERSE_TEST_CHECK(a["result"]["result"].getStr("solver") == "D3Q19" &&
                           a["result"]["result"]["velocity"][0].toDouble() > 0);
        AIVERSE_TEST_CHECK(a["result"]["result"]["smokeMass"].toDouble() == 1 &&
                           a["result"]["result"]["smoke"].toDouble() > 0);
        AIVERSE_TEST_CHECK(!a["result"].getBool("changed",true) && initial == session.workspace().map.revision);
        AIVERSE_TEST_CHECK(a["result"]["result"] == op("liqua_preview",pulse)["result"]["result"]);
        auto set = Json::parse(R"({"volume":{"id":"jet","solver":"flip","box":{"lo":[0,0,0],"hi":[0.6,0.5,0.4]},
              "materials":[{"preset":"water"}],"fills":[{"lo":[0,0,0],"hi":[0.2,0.4,0.4]}]}})");
        auto invalid = set["volume"];
        invalid.set("solver",Json::string("unsupported"));
        Json bad = Json::object();
        bad.set("volume",invalid);
        AIVERSE_TEST_CHECK(op("liqua_set",bad).has("error") && initial == session.workspace().map.revision);
        const auto written = op("liqua_set",set);
        AIVERSE_TEST_CHECK(written["result"].getBool("changed"));
        const auto get = Json::parse(R"({"id":"jet"})");
        auto chosen = [&]{ return op("liqua_get",get)["result"]["result"].getStr("solver"); };
        AIVERSE_TEST_CHECK(chosen() == "flip");
        AIVERSE_TEST_CHECK(!call("studio.undo",Json::object()).has("error") && op("liqua_get",get).has("error"));
        AIVERSE_TEST_CHECK(!call("studio.redo",Json::object()).has("error") && chosen() == "flip");
        const auto preview = Json::parse(R"({"id":"jet","seconds":0.1})");
        const auto before = op("liqua_preview",preview);
        AIVERSE_TEST_CHECK(before["result"]["result"].getStr("solver") == "flip" && !before["result"].getBool("changed",true));
        auto override = preview;
        override.set("solver",Json::string("pbf"));
        AIVERSE_TEST_CHECK(op("liqua_preview",override)["result"]["result"].getStr("solver") == "pbf");
        AIVERSE_TEST_CHECK(chosen() == "flip" && !call("studio.save",Json::object()).has("error"));
        AIVERSE_TEST_CHECK(!call("studio.openMap",open).has("error") && chosen() == "flip");
        AIVERSE_TEST_CHECK(op("liqua_preview",preview)["result"]["result"] == before["result"]["result"]);
        AIVERSE_TEST_CHECK(op("liqua_preview",pulse)["result"]["result"] == a["result"]["result"]);
        auto affine = set["volume"];
        affine.set("solver",Json::string("apic"));
        set.set("volume",affine);
        AIVERSE_TEST_CHECK(op("liqua_set",set)["result"].getBool("changed") && chosen()=="apic");
        AIVERSE_TEST_CHECK(!call("studio.undo",Json::object()).has("error") && chosen()=="flip");
        AIVERSE_TEST_CHECK(!call("studio.redo",Json::object()).has("error") && chosen()=="apic");
        const auto apic = op("liqua_preview",preview);
        AIVERSE_TEST_CHECK(apic["result"]["result"].getStr("solver")=="apic");
        AIVERSE_TEST_CHECK(!call("studio.save",Json::object()).has("error"));
        AIVERSE_TEST_CHECK(!call("studio.openMap",open).has("error") && chosen()=="apic");
        AIVERSE_TEST_CHECK(op("liqua_preview",preview)["result"]["result"]==apic["result"]["result"]);
    }
    fs::remove_all(root);
    std::cout << "LIQUA native StudioSession PASS: panel schema, lattice and smoke probe, FLIP and APIC selection, undo, redo, save, reopen, preview\n";
}
