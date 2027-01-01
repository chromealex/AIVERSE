// The decisions of the game wizard (wizard_work.fdg): template, what a file becomes, tutorial, levels, menus, shop, texts.
#include "apps/editor/fledge/EditorOps.h"
#include "engine/data/Json.h"
#include "tests/TestCheck.h"
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace {
using nemi::Json;
std::string wizardPart(std::string_view part, const std::string& game) {
    Json with = Json::object();
    with.set("part", Json::string(std::string(part)));
    with.set("game", Json::parse(game));
    return nemi::fledge::editorStep("wizard_work", "decision", with)["result"].dump(-1);
}
Json wizardSkin(const std::vector<uint8_t>& px, const char* key, const char* menu) {
    Json with = Json::object();
    with.set("key", Json::string(key));
    with.set("menu", Json::string(menu));
    return nemi::fledge::editorStep("wizard_work", "skin", with, Json::object(), {reinterpret_cast<const char*>(px.data()), px.size()})["result"];
}
bool has(const std::string& text, std::string_view part) { return text.find(part) != std::string::npos; }

const std::string kRules = R"("rules":{"resources":{"gold":{"start":100}},"types":{
    "town":{"name":"Town","structure":{},"produces":["worker"],"supply":4},
    "worker":{"name":"Worker","move":{},"gather":{"gold":1},"builds":["hall","town"],"cost":{"gold":50,"time":3,"supply":1}},
    "hall":{"name":"Hall","structure":{"footprint":[3,3]},"produces":["knight"],"cost":{"gold":120}},
    "knight":{"name":"Knight","move":{},"weapons":[],"cost":{"gold":60,"supply":2}},
    "mine":{"name":"Mine","resourceNode":{"resource":"gold"}}}})";
const std::string kMap = R"("hasMap":true,"map":{"size":[64,64],"players":[{},{}],"entities":[{"type":"town","owner":1},
    {"type":"worker","owner":1},{"type":"mine","owner":0}]})";

std::string game(const std::string& spec, const std::string& more = "") {
    return R"({"lang":"en","spec":{"title":"T",)" + spec + "}," + kRules + "," + kMap + more + "}";
}
} // namespace

int main() {
    const std::string idea = R"({"installed":["skirmish","mushrooms","lastcolony"],"idea":"ГРИБЫ захватывают деревни",
        "spec":{"idea":"ГРИБЫ","genre":"auto","orientation":"auto"}})";
    NEMI_TEST_CHECK(has(wizardPart("pick", idea), R"("template":"mushrooms","reason":"в идее: грибы, )"));

    const std::string lesson = wizardPart("tutorial", game(R"("tutorial":"both","tutorialDim":true)"));
    NEMI_TEST_CHECK(has(lesson, "id = \\\"gather\\\", focus = { type = \\\"worker\\\" }"));
    NEMI_TEST_CHECK(has(lesson, "param = \\\"hall\\\", give = { gold = 120 }"));
    NEMI_TEST_CHECK(has(lesson, "id = \\\"train\\\", focus = { type = \\\"hall\\\" }"));
    NEMI_TEST_CHECK(has(lesson, R"("maps":{"maps/wiz_tutorial.json":{"generate":null,"name":"Tutorial","scripts":["scripts/wizard/tutorial.lua"])"));
    NEMI_TEST_CHECK(!has(wizardPart("tutorial", game(R"("tutorial":"soft")")), "tutorial_steps"));

    const std::string levels = wizardPart("levels", game(R"("levels":2,"bossEvery":2,"seed":5,"mapSize":"small","currencies":["gold","gems"])",
                                                         R"(,"plan":{"levelPreset":"classic"},"mapFile":"maps/a.json")"));
    NEMI_TEST_CHECK(has(levels, R"("generate":{"preset":"classic","seed":7924,"players":2,"template":"maps/a.json","params":{"size":[48,48]}})"));
    NEMI_TEST_CHECK(has(levels, R"({"map":2,"difficulty":2,"boss":true,"reward":{"gold":80,"gems":3},"firstReward":{"gold":160,"gems":10},"stars":[300,600]})"));

    const std::string shop = wizardPart("meta", game(R"("currencies":["gold","gems"],"purchases":true,"upgrades":true)"));
    NEMI_TEST_CHECK(has(shop, R"("products":[{"id":"hard_small","name":"@wiz.shop.hard_small","give":{"gems":50}})"));
    NEMI_TEST_CHECK(has(shop, R"("cost":{"gold":120},"growth":90,"max":5)"));

    const std::string content = wizardPart("import", game(R"("a":0)", R"(,"files":[{"path":"My Knight.glb","size":9},{"path":"key art.png","size":9,
        "w":64,"h":32},{"path":"a/click.wav","size":9},{"path":"b.ogg","size":9,"lost":true}])"));
    NEMI_TEST_CHECK(has(content, R"("copies":[["My Knight.glb","content/models/My Knight.glb"],["key art.png","content/models/key art.png"])"));
    NEMI_TEST_CHECK(has(content, R"("to":"types.knight.view.model")"));
    NEMI_TEST_CHECK(has(content, R"("events":{"click":"wiz_click"})"));
    NEMI_TEST_CHECK(!has(content, "b.ogg"));

    std::vector<uint8_t> px;
    for (int i = 0; i < 64; ++i) px.insert(px.end(), {uint8_t(i < 40 ? 240 : 20), uint8_t(i < 40 ? 120 : 20), 30, 255});
    NEMI_TEST_CHECK(wizardSkin(px, "a.png", "wiz_bg.png").getStr("accent") == "#f0781e");
    NEMI_TEST_CHECK(wizardSkin(std::vector<uint8_t>(64, 128), "a", "b").size() == 0);

    for (const char* wrong : {"no such part", "pick"}) {
        bool refused = false;
        try { wizardPart(wrong, R"({"spec":{"genre":"none"}})"); } catch (const std::runtime_error&) { refused = true; }
        NEMI_TEST_CHECK(refused);
    }
}
