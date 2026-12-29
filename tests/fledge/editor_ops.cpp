// Operations of the editor in Fledge (apps/editor/fledge/EditorOps.h): what they are called, what they ask for, and what they refuse. The
// steps were compared with the C++ operations from before over 43000 random calls.
#include "apps/editor/fledge/EditorOps.h"
#include "engine/mechanics/MechanicDocument.h"
#include "apps/editor/fledge/HeardKeys.h"
#include "apps/editor/fledge/WorldTree.h"
#include "tests/TestCheck.h"
#include <cstdio>
#include <set>
#include <stdexcept>
using namespace nemi;

namespace {
std::string step(const char* group, const char* name, const char* params, const char* around = "{\"dir\":\"/game\"}", const char* file = "") {
    try {
        return fledge::editorStep(group, name, Json::parse(params), Json::parse(around), file).dump(-1);
    } catch (const std::runtime_error& e) {
        return std::string("! ") + e.what();
    }
}

void check(const std::string& got, const std::string& want) {
    if (got != want) std::fprintf(stderr, "got  %s\nwant %s\n", got.c_str(), want.c_str());
    NEMI_TEST_CHECK(got == want);
}
} // namespace

int main() {
    std::set<std::string> names;
    for (const char* group : {"ai", "animation", "bake", "balance", "battle", "branding", "building", "caves", "checks", "cloud", "curves", "documents", "fields", "fog", "fx", "fxfiles", "generator", "geometry", "ground", "haptics", "heat", "language", "lens", "light", "links", "liqua", "map", "mechanics", "modeling", "modelparts", "mods", "motion", "net", "neural", "objects", "online", "overlay", "packages", "planets", "port", "project", "projects", "proxies", "pulse", "raid", "roads", "routes", "scenario", "scene", "schema", "scripts", "shadergraphs", "sound", "strategic", "terrain", "terraweave", "tiles", "time", "ui", "voice", "water", "wizard", "worlds", "xr"})
        for (const auto& op : fledge::editorOps(group)) {
            NEMI_TEST_CHECK(names.insert(op.name).second && !op.about.empty() && op.schema.starts_with("{"));
        }
    NEMI_TEST_CHECK(names.size() == 574);
    NEMI_TEST_CHECK(fledge::editorOps("none").empty());

    check(step("packages", "package_add", R"({"id":"stone@^1.0","force":true})"),
          R"({"tool":"tools/pkg/nemi_pkg.py","args":["add","stone@^1.0","--project","/game","--force"],"note":"Пакет: stone@^1.0"})");
    check(step("packages", "package_add", "{}"), "! id is required (package id, optionally id@range)");
    check(step("packages", "package_status", "{}", R"({"dir":""})"), "! no project is open (or pass project)");
    const char* catalog = R"({"skills":[{"id":"a","path":"skills/x/a/SKILL.md"},{"id":"b","path":"skills/../b"}]})";
    check(step("packages", "skill_read", R"({"id":"a"})", "{}", catalog), R"({"file":"skills/x/a/SKILL.md","result":{"id":"a","path":"skills/x/a/SKILL.md"}})");
    check(step("packages", "skill_read", R"({"id":"b"})", "{}", catalog), "! bad skill path");
    check(step("packages", "skill_read", R"({"id":"c"})", "{}", catalog), "! unknown skill: c (use skill_list or skill_search)");

    check(step("map", "terrain_paint", R"({"kind":"water","rect":[5,1,2,3]})"), R"({"ask":["map.brush",{"layer":"cells","rect":[2,1,5,3],"value":"~"}]})");
    check(step("map", "terrain_level", R"({"level":2})"), R"(! expected "rect": [x0,y0,x1,y1] or "circle": [cx,cy,r])");
    check(step("map", "map_area", R"({"action":"edit","name":"a","newName":"b","rect":[1,2,3,4]})",
               R"({"dir":"/game","map.kind":"flat","map.areas":{"a":[0,0,1,1],"c":[1,1,1,1]},"map.waves":[{"at":1,"route":["a",[2,3]]}]})"),
          R"({"map":["areas","waves"],"value":[{"c":[1,1,1,1],"b":[1,2,3,4]},[{"at":1,"route":["b",[2,3]]}]],"note":"Map area: a","result":{"ok":true}})");
    check(step("map", "map_get", R"({"path":"areas.a[1]"})", R"({"dir":"/game","got":[{"areas":{"a":[7,8]}}]})"), R"({"result":{"value":8}})");
    check(step("objects", "entity_delete", R"({"all":true,"type":"box"})", R"({"dir":"","got":[[{"index":0,"type":"box"},{"index":1,"type":"a"},{"index":2,"type":"box"}]]})"),
          R"({"result":{"ok":true,"removed":2,"summary":"Удалено объектов: 2"},"things":{"remove":[2,0]},"kind":"map","note":"Удалено объектов: 2"})");
    check(step("objects", "player_set", R"({"player":17})", R"({"dir":"","map.players":[]})"), "! player out of range");

    // A change of a document asks for its part, then puts that part back.
    check(step("documents", "rules_set", R"({"path":"types.a.hp","value":5})", R"({"dir":"/game","got":[]})"),
          R"({"ask":["game.part",{"document":"rules","member":"types","resolved":false}]})");
    check(step("documents", "rules_set", R"({"path":"types.a.hp","value":5})", R"({"dir":"/game","got":[{"part":{"types":{"a":{"hp":1,"b":2}}},"files":[]}]})"),
          R"({"ask":["game.put",{"document":"rules","member":"types","history":"Правила: types.a.hp","value":{"a":{"hp":5,"b":2}}}]})");
    check(step("documents", "rules_delete", R"({"path":"types"})", R"({"dir":"/game","got":[{"part":{"types":{}},"files":[]}]})"),
          R"({"ask":["game.put",{"document":"rules","member":"types","history":"Правила: удалено types"}]})");
    check(step("documents", "set_manifest", R"({"path":"name","value":1,"expectedManifest":"{}"})", R"({"dir":"/game","original":"{1}"})"),
          "! Project settings changed; reload before saving");
    check(step("projects", "build_start", R"({"target":"web","protect":true,"markup":true})", R"({"dir":"/game"})"),
          "! protect: protected builds are Release-only (never with MARKUP / Debug)");
    check(step("projects", "build_start", R"({"target":"android","install":true})", R"({"dir":"/game"})"), R"({"ask":["game.build",["android","Release","--install"]]})");
    check(step("terrain", "terrain_sculpt", R"({"body":"luna","op":"smooth","face":1,"x":2,"y":3.5})", R"({"dir":"/game","got":[{"scale":0}]})"),
          R"({"ask":["planet.sculpt",{"body":"luna","op":"smooth","detail":false,"radius":4,"strength":0.5,"hardness":0.3,"seed":1,"face":1,"points":[[2,3.5]]}]})");
    check(step("map", "terrain_paint", R"({"body":"luna","kind":"rock","dir":[0,1,0]})", R"({"dir":"/game"})"),
          R"({"ask":["planet.paint",{"body":"luna","radius":3,"cell":"R","dir":[0,1,0]}]})");
    const char* forest = R"({"dir":"/game","got":[{"mapPath":"m","revision":"4","forest":{"plants":[{"species":1,"key":1,"entity":"a"}]},"catalog":null}]})";
    check(step("planets", "planet_forest_plant", R"({"mapPath":"m","expectedRevision":"4","species":1,"entity":"b"})", forest),
          R"({"ask":["planet.plant",{"forest":{"plants":[{"species":1,"key":1,"entity":"a"},{"species":1,"key":2,"habit":"tree","entity":"b"}]},"catalog":null,"action":"plant"}]})");
    check(step("planets", "planet_forest_remove", R"({"mapPath":"m","expectedRevision":"3","species":1,"key":1})", forest), "! Stale forest removal request");
    check(step("generator", "map_generate", R"({"preset":"islands","seedText":"9223372036854775807","mode":"fixed"})", R"({"dir":"/game","got":[true]})"),
          R"({"map":["generate","generated"],"value":[{"preset":"islands","seed":9223372036854775807,"players":2,"symmetry":"auto"},null],)"
          R"x("note":"Генерация при старте матча: islands","result":{"ok":true,"summary":"Карта будет генерироваться при старте матча (islands)"}})x");
    check(step("generator", "map_generate", R"({"preset":"islands","seedText":"9223372036854775808"})", R"({"dir":"/game"})"),
          "! Seed must be a whole number between 0 and 9223372036854775807");
    // Checks of a game and walks through a replay (check_ops.fdg, time_ops.fdg).
    check(step("checks", "map_softlock_check", R"({"player":300,"budget":5,"destroyWalls":false})"),
          R"({"ask":["check.softlock",{"player":254,"unit":"","destroyWalls":false,"budget":1000,"frames":true,"out":"playtest/softlock"}]})");
    check(step("time", "timetravel_open", R"({"replay":"a.rpl"})", "{}"), R"({"ask":["time.open",{"replay":"a.rpl","compare":"","every":100}]})");
    // Liquids, soft ground, scenery and far stand-ins (liqua_ops.fdg, ground_ops.fdg, geometry_ops.fdg, proxy_ops.fdg).
    check(step("liqua", "liqua_preview", R"({"lattice":{"size":[4,3,2],"source":[1,2,1],"solid":[[3,2,1]],"steps":5}})"),
          R"({"ask":["liqua.lattice",{"size":[4,3,2],"steps":5,"solid":[23],"source":21,"probe":21}]})");
    check(step("liqua", "liqua_delete", R"({"id":"a"})", R"({"dir":"/game","got":[[{"volume":{"id":"a"},"facts":{"id":"a"}}],true]})"),
          R"({"map":"liqua","value":null,"cells":[],"note":"","result":{"ok":true}})");
    check(step("ground", "ground_preview", R"({"ground":{},"path":[[0,0],[0.25,0]],"seconds":1})",
               R"({"dir":"/game","got":[{"wide":10,"deep":10,"cell":0.5,"material":"snow"}]})"),
          R"({"ask":["ground.run",{"ground":{},"field":0,"type":"","walk":[0,0,0.0833,0,0.1667,0,0.25,0],"times":1,"rest":20}]})");
    check(step("geometry", "geometry_strata_set", R"({"id":"b","mode":"lod"})",
               R"({"dir":"/game","manifest.geometryScene":"s.json","got":[{"instances":[{"id":"a"},{"id":"b","strata":true}]},true]})"),
          R"({"ask":["geometry.save",{"file":"s.json","scene":{"instances":[{"id":"a"},{"id":"b","strata":false}]}}]})");
    check(step("proxies", "geometry_proxy_lod", R"({"type":"t.x","source":"a.glb","model":"b.glb","distance":40})",
               R"({"dir":"/game","got":[{"model":"a.glb","lod":[{"model":"c.glb","distance":20}]},true]})"),
          R"({"call":["rules_merge",{"path":"","value":{"types":{"t.x":{"view":{"lod":[{"model":"c.glb","distance":20},{"model":"b.glb","distance":40}]}}}}}]})");
    // Animations (animation_ops.fdg).
    check(step("animation", "animation_graph_edit", R"({"action":"add","kind":"clip","id":"run","graph":{"nodes":[{"id":"bind","kind":"bind","position":[250,50]}],"output":"bind"}})"),
          R"({"result":{"ok":true,"graph":{"nodes":[{"id":"bind","kind":"bind","position":[250,50]},{"id":"run","kind":"clip","position":[250,128],"clip":"","loop":true,"speed":1}],"output":"bind"}}})");
    check(step("animation", "animation_graph_edit", R"({"action":"setSubgraph","scope":"a","id":"s","name":"b","graph":{"nodes":[],"graphs":{"a":{"nodes":[{"id":"s","kind":"subgraph"}]},"b":{"nodes":[{"id":"t","kind":"subgraph","graph":"a"}]}}}})"),
          "! Recursive subgraph reference");
    check(step("animation", "animation_asset_save", R"({"kind":"ragdoll","name":"a","document":{"bodies":[],"joints":[]}})", R"({"dir":"/game","got":[true,{"exists":true,"size":4,"json":{}}]})"),
          "! asset already exists; reload first");
    {
        // The graph that nemi_animation_tests used to build with the C++ of the editor.
        const auto edit = [](Json params, Json graph) {
            params.set("graph", std::move(graph));
            return Json::parse(step("animation", "animation_graph_edit", params.dump(0).c_str()))["result"]["graph"];
        };
        const auto make = [](const char* text) { return Json::parse(text); };
        const auto refused = [](Json params, const Json& graph) {
            params.set("graph", graph);
            return step("animation", "animation_graph_edit", params.dump(0).c_str()).starts_with("! ");
        };
        Json g = edit(make(R"({"action":"new"})"), Json::object());
        g = edit(make(R"({"action":"add","kind":"blend","id":"mix"})"), g);
        g = edit(make(R"({"action":"add","kind":"clip","id":"clip"})"), g);
        g = edit(make(R"({"action":"connect","source":"clip","id":"mix","port":"b"})"), g);
        NEMI_TEST_CHECK(g["nodes"][1].getStr("id") == "clip" && g["nodes"][2].getStr("b") == "clip"); // sorted for the game
        NEMI_TEST_CHECK(refused(make(R"({"action":"connect","source":"mix","id":"mix","port":"a"})"), g));
        g = edit(make(R"({"action":"rename","id":"clip","name":"walk"})"), g);
        NEMI_TEST_CHECK(g["nodes"][2].getStr("b") == "walk");
        NEMI_TEST_CHECK(refused(make(R"({"action":"remove","id":"walk"})"), g)); // connected
        g = edit(make(R"({"action":"connect","source":"bind","id":"mix","port":"b"})"), g);
        g = edit(make(R"({"action":"remove","id":"walk"})"), g);
        NEMI_TEST_CHECK(g["nodes"].size() == 2);
        g = edit(make(R"({"action":"add","kind":"rig","id":"rig"})"), g);
        g = edit(make(R"({"action":"addUnit","kind":"fullBodyIK","id":"rig"})"), g);
        g = edit(make(R"({"action":"addContacts","id":"rig","index":0})"), g);
        for (size_t i = 0; i < g["nodes"].size(); ++i) {
            if (g["nodes"][i].getStr("id") != "rig") continue;
            const Json& unit = g["nodes"][i]["units"][0];
            NEMI_TEST_CHECK(unit["effectors"].size() == 1);
            // The same text is solved in tests/animation/contacts.inc.
            check(unit["contacts"].dump(-1), R"({"world":true,"up":[0,1,0],"maxSlope":45,"rootAdjust":0.5,"collisionWeight":30,"maxCorrection":0.05,"feet":[{"bone":"","offset":[0,0,0],"up":[0,1,0],"radius":0.08,"probeUp":0.3,"probeDown":0.6,"releaseDistance":0.5,"weight":20,"align":0.5}],"capsules":[{"bone":"","offset":[0,0,0],"radius":0.1,"samples":4}],"obstacles":[],"balance":{"strength":0.5,"margin":0.02,"masses":[{"bone":"","mass":1,"offset":[0,0,0]}]}})");
        }
    }
    // Plans of AI, mechanics and recordings (ai_ops.fdg, mechanic_ops.fdg, pulse_ops.fdg).
    check(step("ai", "ai_graph_set", R"({"name":"a","graph":{},"expected":null,"expectedProjectLifetime":"3"})", R"({"dir":"/game","lifetime":"3","got":[{"ok":true,"graph":{"schema":1}}]})"),
          R"({"ask":["ai.publish",{"name":"a","model":false,"document":{"schema":1},"expected":null}]})");
    check(step("ai", "ai_graph_set", R"({"name":"a","graph":{},"expected":null,"expectedProjectLifetime":"2"})", R"({"dir":"/game","lifetime":"3"})"), "! AI project changed; reload graph list");
    check(step("ai", "ai_model_list", "{}", R"({"dir":"/game","lifetime":"3","got":[["b","x y","a"]]})"), R"({"result":{"ok":true,"models":["a","b"],"projectLifetime":"3"}})");
    check(step("mechanics", "mechanic_set", R"({"entityId":"entity:1","componentId":"Fold","map":"m.json","revision":"4","remove":true})",
               R"({"dir":"/game","map.path":"/game/m.json","map.file":"m.json","map.revision":"4","got":[{"known":true,"at":1,"components":{"a":{},"Fold":{}},"collider":false},{"open":1},{"open":0}]})"),
          R"({"result":{"entityId":"entity:1","componentId":"Fold","map":"m.json","revision":"4","present":false,"config":{"open":0}},"revision":"revision","things":{"set":[[1,{"components":{"a":{}}}]]}})");
    check(step("mechanics", "mechanic_apply", R"({"undo":[{}]})", R"({"dir":"/game","rules.types":{"a":1},"rules.statuses":{"s":1},"got":[{"count":2,"types":{"a":1}}]})"),
          R"({"ask":["operation",["rules_delete",{"path":"statuses"},"mechanic"]]})");
    check(step("pulse", "pulse_frame", R"({"frame":7,"fps":30})"), R"({"ask":["pulse",{"needs":["NEMI_PULSE_CAPTURE"],"args":["frame","30","16","5","7"]}]})");
    check(step("pulse", "pulse_frame", R"({"frame":18446744073709551616})"), "! Invalid PULSE integer");
    // Every native mechanic of the engine can be named (the schema is a text of mechanic_ops.fdg).
    for (const auto& op : fledge::editorOps("mechanics"))
        if (op.name == "mechanic_get")
            for (auto group : lib::mechanics::authoring::groups)
                for (const auto& spec : group) NEMI_TEST_CHECK(op.schema.find('"' + std::string(spec.id) + '"') != std::string::npos);
    // Landscapes of TERRAWEAVE (terraweave_ops.fdg).
    check(step("terraweave", "terraweave_excavate", R"({"xCm":100,"zCm":200,"radiusCm":300,"depthCm":50,"mode":"fill"})",
               R"({"dir":"/game","map.kind":"flat","map.terraweave":{"cellSizeCm":200,"originXcm":-400}})"),
          R"({"ask":["terraweave.dig",{"cell":200,"x0":-400,"z0":0,"x":100,"z":200,"radius":300,"depth":50,"dig":false}]})");
    check(step("terraweave", "terraweave_forest_set", R"({"spacingCm":900})", R"({"dir":"/game","map.kind":"flat","map.terraweaveForest":{"enabled":false}})"),
          R"({"map":"terraweaveForest","value":{"version":1,"enabled":false,"spacingCm":900,"densityPermille":780,"maxSlopePermille":1250,"seedOffset":0},)"
          R"("cells":[],"note":"TerraWeave forest recipe","result":{"version":1,"enabled":false,"spacingCm":900,"densityPermille":780,)"
          R"("maxSlopePermille":1250,"seedOffset":0,"ok":true,"summary":"TerraWeave forest: off, spacing 900 cm, density 780 permille"}})");
    check(step("terraweave", "terraweave_sparse_paint", R"({"xCm":0,"zCm":0,"mode":"dig"})", R"({"dir":"/game"})"),
          "! TerraWeave sparse mode must be create/raise/lower");
    check(step("links", "view_pick", "{}"), "! Open HTML5 Studio and connect its agent link to use this tool");

    // A secret is marked, so that the host does not put it into a command line.
    check(step("cloud", "cloud_build_login", R"({"token":"t"})"), R"({"tool":"tools/cloudbuild/cloud_build.py","args":["login","--token-file",{"secret":"t"}]})");
    check(step("cloud", "cloud_build_start", R"({"platforms":["Web","ios"],"protect":true})"),
          R"({"tool":"tools/cloudbuild/cloud_build.py","args":["start","--project","/game","--platforms","web,ios","--config","Release","--protect"]})");
    check(step("cloud", "cloud_build_status", "{}"), "! runId is required (cloud_build_start / cloud_build_runs)");

    check(step("port", "port_import", R"({"path":"p","options":{"scale":2.50,"mode":"3d"},"mode":"2d"})"),
          R"({"port":["import",{"path":"p","options":{"scale":2.50,"mode":"3d"},"mode":"2d","scale":2.50}]})");
    check(step("fog", "fog_preset", R"({"preset":"paper"})", R"({"dir":"/game","rules.fogOfWar":{"memory":"all","color":[1],"preset":"clouds"}})"),
          R"({"call":["rules_set",{"path":"fogOfWar","value":{"memory":"all","preset":"paper"}}]})");
    check(step("fog", "fog_volume", R"({"enabled":true,"fog":1})"), "! unknown key fog");

    const std::string saved = step("haptics", "haptics_set", R"({"haptics":{"rules":[]},"expectedVersion":"null"})");
    NEMI_TEST_CHECK(saved.starts_with(R"({"save":"haptics","value":{"rules":[]},"history":)") && saved.find("\"changed\":true") != std::string::npos);
    check(step("haptics", "haptics_set", R"({"haptics":null,"expectedVersion":"{}"})"), "! Haptic settings changed. Read haptics_get again before saving.");
    check(step("haptics", "haptics_preview", R"({"effect":"none"})"), "! unknown effect 'none': pass effect (an id), definition or event");
    // Two kinds of units, a fight of three rounds and two matches. The first call says what is to be fought, the second what came of it.
    const std::string game = R"("dir":"/game","game.armorTypes":["light","heavy"],"game.types":[
        {"id":"orc","name":"Orc","structure":false,"cost":[["gold",60]],"hp":80,"armor":2,"armorType":0,"speed":2.5,"time":12,"supply":1,"radius":0.5,
         "weapons":[{"damage":9,"cooldown":1.5,"range":1.25,"against":[1,0.5]}]},
        {"id":"tank","name":"Tank","structure":false,"cost":[["gold",100],["oil",50]],"hp":300,"armor":12,"armorType":1,"speed":1,"time":30.25,"supply":0,"radius":1,
         "weapons":[{"damage":40,"cooldown":2,"range":6,"against":[1.5,1]}]},
        {"id":"wall","name":"Wall","structure":true,"cost":[["gold",5]],"hp":500,"armor":0,"armorType":1,"speed":0,"time":1,"supply":0,"radius":1,"weapons":[]}])";
    const char* duel = R"({"a":{"type":"orc","count":5},"b":"tank","equalCost":true,"weights":{"oil":2},"runs":3})";
    const std::string asked = step("balance", "balance_duel", duel, ("{" + game + "}").c_str());
    NEMI_TEST_CHECK(asked.starts_with(R"({"ask":["fights",[{"map":{"name":"arena","size":[36,32],"terrain":{"rows":["....)"));
    NEMI_TEST_CHECK(asked.find(R"({"type":"orc","owner":1,"pos":[10.9,14.9]})") != std::string::npos && asked.ends_with(R"("runs":3,"seconds":120.0}]]})"));
    check(step("balance", "balance_duel", duel, ("{" + game + R"(,"got":[[[[10.5,2,0,1.5,0],[12,0,1,0,0.25],[120,1,1,1,1]]]]})").c_str()),
          R"({"result":{"a":{"type":"orc","count":5,"cost":300,"winRate":0.33,"survivors":1,"hpLeft":0.17,"costEfficiency":1.11,"flawless":false},)"
          R"("b":{"type":"tank","count":2,"cost":400,"winRate":0.33,"survivors":0.7,"hpLeft":0.21,"costEfficiency":0.9,"flawless":false},)"
          R"("draws":1,"seconds":47.5,"runs":3,"summary":"Дуэль 5× orc против 2× tank: сильнее ничья, победы 33% / 33%"}})");
    check(step("balance", "balance_stats", R"({"type":"tank"})", ("{" + game + "}").c_str()).substr(0, 249),
          R"({"result":{"types":[{"type":"tank","name":"Tank","cost":{"gold":100,"oil":50},"costValue":150,"hp":300,"armor":12,"armorType":"heavy","speed":1,"buildTime":30.2,)"
          R"("dps":{"light":30,"heavy":20},"range":6,"dpsPerCost":20,"ehpVs10":1500,"ehpPerCost":10}])");
    const std::string batch = step("balance", "balance_batch", "{}", ("{" + game + R"(,"got":[[
        {"result":1,"seconds":61.5,"players":[{"slot":1,"name":"A","team":1,"faction":"x"},{"slot":2,"name":"B","team":2,"faction":"y"}],"built":[[0,4]],"lost":[[0,1]]},
        {"result":0,"seconds":90,"players":[{"slot":1,"name":"A","team":1,"faction":"y"},{"slot":2,"name":"B","team":2,"faction":"x"}],"built":[],"lost":[]}]]})").c_str());
    NEMI_TEST_CHECK(batch.find(R"("factions":{"x":{"wins":1,"games":2,"winRate":0.5},"y":{"wins":0,"games":2,"winRate":0}},"seconds":{"avg":76,"min":62,"median":90,"max":90})") != std::string::npos);
    NEMI_TEST_CHECK(batch.find(R"~("perGame":{"orc":{"built":2,"lost":0.5}},"neverBuilt":["tank","wall"],"games":[{"seed":1,"winner":"A (x)","seconds":61})~") != std::string::npos);
    if (batch.find("\"games\":[{\"seed\":1") == std::string::npos) std::fprintf(stderr, "%s\n", batch.c_str());
    check(step("balance", "balance_matrix", R"({"types":["orc"]})", ("{" + game + "}").c_str()), "! need at least two combat unit types");
    // A curve of two levels: the script fits it, the director answers for one player, and what comes out goes to the player.
    const char* player = R"({"spec":{"curve":[[1,0.2],[2,0.4]],"presets":[{"id":"easy","losses":4,"matches":20},{"id":"hard","losses":9,"matches":20}],)"
        R"("policy":{"mode":"level"}},"level":1,"observation":{"levelPercent":150}})";
    check(step("curves", "balance_curve_evaluate", player, R"({"dir":"/game"})").substr(0, 95),
          R"({"ask":["tools/balance/studio_curve.py",[{"file":{"curve":[[1,0.2],[2,0.4]],"presets":[{"id":"e)");
    const std::string fitted = R"({"dir":"/game","got":[{"maxStep":1,"levels":[{"preset":"easy","lossRate":0.2,"target":[0.2,0.2]},)"
                               R"({"preset":"hard","lossRate":0.45,"target":[0.4,0.4]}]})";
    const std::string advice = step("curves", "balance_curve_evaluate", player, (fitted + "]}").c_str());
    NEMI_TEST_CHECK(advice.starts_with(R"({"ask":["advice",{"mode":1,"ease":250,"harden":200,"step":50,"minGames":10,"powerShare":600,"weights":[40,20,20,15,5],"levelPercent":150,)"));
    NEMI_TEST_CHECK(advice.ends_with(R"("base":200,"checkpoint":1}]})"));
    const std::string advised = step("curves", "balance_curve_evaluate", player,
        (fitted + R"(,{"state":{},"powerPercent":100,"target":450,"offset":250,"cue":"none","hint":false,"resource":false,"offerEasy":false,"calibrated":false}]})").c_str());
    NEMI_TEST_CHECK(advised.ends_with(R"("matchmakingOnly":false,"excluded":false,"basePreset":"easy","preset":"hard"}})"));
    check(step("curves", "balance_curve_set", R"({"spec":{},"expectedVersion":"old"})", R"({"dir":"/game","unsaved":false})"),
          "! Difficulty changed. Reload before saving.");
    const char* curve = R"({"dir":"/game","manifest.difficultyCurve":{"spec":1,"previous":{"spec":2}}})";
    check(step("curves", "balance_curve_get", "{}", curve), R"({"result":{"version":"{\n  \"spec\": 1,\n  \"previous\": {\"spec\": 2}\n}","spec":1,"presets":null,"canRollback":true}})");
    check(step("curves", "balance_curve_experiment", R"({"action":"rollback","expectedVersion":"{\n  \"spec\": 1,\n  \"previous\": {\"spec\": 2}\n}"})", curve),
          R"({"save":"difficultyCurve","value":{"spec":2},"history":"Edit difficulty curve","note":"difficulty curve","result":{"version":"{\"spec\": 2}","spec":2,"presets":null}})");
    // Files, ground and the campaign: what is asked of the host, and what is made of its answers.
    check(step("project", "game_file_read", R"({"path":"lang/ru.json"})"), R"({"ask":["look",{"path":"lang/ru.json"}]})");
    check(step("project", "game_file_read", R"({"path":"lang/ru.json"})", R"({"dir":"/game","got":[{"path":"lang/ru.json","owner":"","exists":true,"size":9}]})"),
          R"({"read":"lang/ru.json","result":{"path":"lang/ru.json"}})");
    check(step("project", "game_file_write", R"({"path":"a.json","json":{"b":[1,2]}})", R"({"dir":"/game","got":[{"path":"a.json","owner":"","exists":false}]})"),
          R"({"write":"a.json","text":"{\"b\": [1,2]}\n","note":"Создан файл a.json","result":{"ok":true,"summary":"Создан a.json","bytes":13}})");
    check(step("project", "game_file_write", R"({"path":"a.json","text":""})", R"({"dir":"/game","got":[{"path":"a.json","owner":"","exists":true}]})", "{"),
          "! invalid JSON, not saved: JSON error at 1:2: expected key");
    check(step("project", "game_file_write", R"({"path":"a.json","text":""})", R"({"dir":"/game","got":[{"path":"a.json","owner":"","exists":true}]})", "[1]"),
          R"({"write":"a.json","from":"text","note":"Изменён файл a.json","result":{"ok":true,"summary":"Изменён a.json","bytes":3}})");
    check(step("project", "territory_paint", R"({"player":2,"circle":[1,1,1]})", R"({"dir":"","map.size":[4,3],"map.territory":{"rows":["1111"],"kept":true}})"),
          R"({"map":"territory","value":{"rows":["2221","222.","222."],"kept":true},"cells":[0,0,2,2],"note":"Территория игрока 2",)"
          R"("result":{"ok":true,"summary":"Территория: 9 клеток → игрок 2"}})");
    const std::string campaign = R"({"dir":"/game","got":[{"missions":[{"id":"a","map":"a.map","next":"b"},{"id":"b","map":"b.map"}]},[true,true])";
    check(step("project", "campaign_run", R"({"seed":7})", (campaign + "]}").c_str()),
          R"({"ask":["mission",{"mission":{"id":"a","map":"a.map","next":"b"},"carry":{},"seed":7,"seconds":900.0}]})");
    check(step("project", "campaign_run", R"({"seed":7})", (campaign + R"(,{"won":true,"carry":{"gold":5},"next":"b"}]})").c_str()),
          R"({"ask":["mission",{"mission":{"id":"b","map":"b.map"},"carry":{"gold":5},"seed":8,"seconds":900.0}]})");
    check(step("project", "campaign_run", R"({"from":"b"})", (campaign + R"(,{"won":false,"next":""}]})").c_str()),
          R"({"result":{"missions":[{"mission":"b","won":false,"next":""}],"summary":"Кампания: сыграно миссий 1"}})");
    check(step("project", "toolchain_install", R"({"id":"a;b"})"), "! bad id: a;b");
    // The backend of a game: what the client makes of the block is the host's to say, the files of the server are made here.
    check(step("online", "online_project_set", R"({"url":"ftp://x","partyVoice":false})", R"({"dir":"/game","manifest.online":{"map":"duel"}})"),
          R"({"ask":["online",{"map":"duel","url":"ftp://x","partyVoice":false}]})");
    check(step("online", "online_project_set", R"({"url":"ftp://x"})", R"({"dir":"/game","got":[{"error":"no","modes":{}}]})"), R"({"result":{"ok":false,"error":"no"}})");
    check(step("online", "online_project_get", "{}", R"({"dir":"/game","got":[{"configured":false,"modes":{"numericMode":"float"}}]})"),
          R"({"result":{"online":{},"ok":true,"configured":false,"numericMode":"float"}})");
    const std::string rooms = R"("exists":true,"json":{"schema":1,"queues":[{"id":"duel","servers":[]}]}}]})";
    const std::string now = step("online", "online_rooms_get", "{}", (R"({"dir":"/game","got":[{)" + rooms).c_str());
    check(now, R"({"result":{"maxSize":0,"publicRooms":false,"revision":"4485252562778656796","queues":[)"
               R"({"id":"duel","mode":"lockstep","teamSize":1,"teams":2,"managed":false,"external":false}]}})");
    check(step("online", "online_rooms_set", R"({"expectedRevision":"1"})", (R"({"dir":"/game","got":[{)" + rooms).c_str()),
          "! Online configuration changed. Reload lobby settings.");
    check(step("online", "online_fleet_status", "{}", R"({"dir":"/game","got":[{"exists":true,"size":9,"now":20000,"json":{"schema":1,"at":9000,"nodes":[]}}]})"),
          R"({"result":{"fresh":false,"nodes":[]}})");
    // Sounds: the host makes them, audio.json is put together here and the engine sees it before it is saved.
    const char* door = R"({"name":"door","text":"oak door","provider":"my.model","bus":"ui"})";
    check(step("sound", "audio_generate_sound", door), R"({"ask":["sound.make",{"kind":"effect","request":{"text":"oak door"},"provider":"my.model","audio":0,"bake":"sounds/gen/door_"}]})");
    const std::string baked = R"({"dir":"/game","text:audio.json":"{\"sounds\":{\"door\":{\"synth\":[],\"volume\":0.50}}}","got":[{"provider":"my.model","summary":"creak","matched":[],"ignored":[],)"
        R"("stems":[{"file":"sounds/gen/door_1.wav"}]})";
    check(step("sound", "audio_generate_sound", door, (baked + "]}").c_str()),
          R"({"ask":["sound.save",{"bank":{"sounds":{"door":{"volume":0.50,"files":["sounds/gen/door_1.wav"],"bus":"ui"}}},"note":"Звук заменён: door"}]})");
    check(step("sound", "audio_generate_sound", door, (baked + ",true]}").c_str()),
          R"({"result":{"ok":true,"name":"door","mode":"bake","entry":{"volume":0.50,"files":["sounds/gen/door_1.wav"],"bus":"ui"},"files":["sounds/gen/door_1.wav"],)"
          R"("provider":"my.model","matched":[],"ignored":[],"summary":"audio.json: sound 'door' replaced (bake): creak"}})");
    check(step("sound", "audio_generate_sound", R"({"name":"../x","text":"a"})"), "! name: letters, digits, _ - . (<= 64)");
    check(step("sound", "audio_generate_music", R"({"name":"x","text":"a"})", R"({"dir":"/game","text:audio.json":"[1]"})"),
          "! audio.json is not valid JSON, fix it first: audio.json must be an object");
    check(step("sound", "audio_generate_livepatch", R"({"target":"sound","name":"b","synth":[]})", R"({"dir":"","got":[true]})"),
          R"~({"result":{"kind":"Sound","target":"sound-gen:b","payload_base64":"TFBTR0VOMQoMAAAAeyJzeW50aCI6W119","carry_over":[],"summary":"LivePatch sound-gen:b (24 bytes)"}})~");
    check(step("sound", "audio_contact_preview", "{}", R"({"dir":"","got":[{"name":"steel","mass":7.8549,"count":1,"tones":[[440.49,0.5]],"stems":[)"
                                                       R"({"intensity":0,"seconds":1,"channels":1,"sampleRate":44100,"peak":16384,"rms":0.25,"decibels":71.25,"volume":1,"length":1.5}]}]})"),
          R"({"result":{"summary":"steel, 7.85 kg: 1 audible vibrations from 440 Hz, 71 dB at 1 m, 1.50 s","mass":7.8549,"modes":[{"hz":440.5,"seconds":0.5}],)"
          R"("stems":[{"name":"variation 1","intensity":0,"seconds":1,"channels":1,"sampleRate":44100,"peak":0.5,"rms":0.25,"decibels":71.2,"volume":1}],"contact":{}},"kept":["stems","wav_base64"]})");
    check(step("sound", "audio_sound_paths", R"({"listener":[0,1,0],"sources":[[1,2]]})"), "! sources[0]: expected [x, y, z] in metres, y up");
    // Speech and voice chat: a voice is looked at by the engine before it is saved, the chat is saved only when it changed.
    const char* voice = R"({"name":"guard","voice":{"preset":"male"}})";
    check(step("voice", "speech_voice_set", voice, R"({"dir":"/game"})"), R"({"ask":["speech.voice",{"preset":"male"}]})");
    check(step("voice", "speech_voice_set", voice, R"({"dir":"/game","got":[""]})"),
          R"({"ask":["speech.save",{"bank":{"speech":{"voices":{"guard":{"preset":"male"}}}},"name":"guard","note":"Голос добавлен: guard"}]})");
    check(step("voice", "speech_voice_set", R"({"name":"guard","voice":{"baked":"../x"}})", R"({"dir":"/game","got":[""]})"),
          "! baked: a folder inside the game, e.g. speech/guard");
    check(step("voice", "speech_lines", R"({"voice":"guard"})", R"({"dir":"/game"})"),
          R"({"ask":["tools/speech/bake_lines.py",["/game","--dry-run","--voice","guard"]]})");
    check(step("voice", "voice_set", R"({"voice":{"mode":"loud"}})", R"({"dir":"/game"})"), "! voice.mode: open, ptt or muted");
    check(step("voice", "voice_set", R"({"voice":true})", R"({"dir":"/game","manifest.voice":true})"),
          R"({"result":{"changed":false,"resolved":{"enabled":true,"microphoneReason":"Talk to other players with voice chat.","mode":"ptt","channel":"team"},)"
          R"("version":"true","ok":true,"summary":"game.json: voice unchanged"}})");
    check(step("voice", "voice_simulate", R"({"channel":"x"})"), "! channel: team, all or proximity");
    // Buildings and bridges: names of files and numbers are checked before the engine builds.
    const char* styles = R"({"dir":"/game","names:engine/assets/building-styles":["README.md","modern.json"]})";
    check(step("building", "building_generate", R"({"name":"a","style":"old"})", styles), "! unknown building style: 'old'");
    check(step("building", "building_generate", R"({"name":"a","style":"modern","detail":"lod2","windowLighting":"all","seed":-3})", styles),
          R"({"ask":["building.house",{"name":"a","style":"modern","yaw":0,"detail":3,"lods":false,"seed":0,"targetTriangles":0,"windowLighting":2,"structure":"residence"}]})");
    check(step("building", "bridge_generate", R"({"name":"a","scheme":"combined"})", styles),
          R"({"ask":["building.bridge",{"name":"a","scheme":"combined","material":"steel","detail":0,"lods":false,"seed":42,"targetTriangles":0,"yaw":0,"style":"modern"}]})");
    check(step("building", "building_module_list", R"({"sceneId":"9223372036854775808"})"), "! Invalid building scene ID");
    // Neural networks: a file inside of the game, and numbers of the host rounded.
    check(step("neural", "neural_model_info", R"({"model":"../a.onnx"})", R"({"dir":"/game"})"), "! model: use a path relative to the game folder");
    check(step("neural", "neural_benchmark", R"({"model":"a.onnx","runs":4})", R"({"dir":"/game","got":[{"ms":0.0123456,"multiplyAdds":24,"frames":4,"parts":[{"row":"neural.gemm","calls":8,"ns":30000}]}]})"),
          R"({"result":{"runs":4,"cpuMs":0.0123,"multiplyAdds":24,"cpuGmacs":0.002,"gpu":"unavailable in a headless host","profile":[{"row":"neural.gemm","callsPerRun":2,"cpuMs":0.0075,"share":1}],"summary":"0.012346 ms per CPU run"}})");
    // Branding: both blocks of game.json are looked at and saved together.
    const char* icon = R"({"icons":{"padding":null,"image":"b.png"},"merge":true})";
    check(step("branding", "branding_set", icon, R"({"dir":"/game","manifest.icons":{"image":"a.png","padding":0.1}})"),
          R"({"ask":["branding.look",{"icons":{"image":"b.png"},"splash":null}]})");
    check(step("branding", "branding_set", icon, R"({"dir":"/game","manifest.icons":{"image":"a.png"},"got":[{"master":"b.png","warnings":[]}]})"),
          R"({"save":["icons","splash"],"value":[{"image":"b.png"},null],"history":"Edit project branding","note":"иконки и заставка","result":{"resolved":)"
          R"({"iconMaster":"b.png","splashEnabled":false,"splashMode":"none"},"warnings":[],"ok":true,"summary":"game.json: icons / splash updated"}})");
    // Effects: nothing is written before the engine's loader has seen it, and fx.json keeps its comments.
    check(step("fx", "fx_set", R"({"name":"a","text":"{"})"), "! invalid JSON, not saved: JSON error at 1:2: expected key");
    check(step("fx", "fx_set", R"({"name":"a","text":"{}"})", R"({"dir":"/game","got":[{"errors":["e"],"warnings":[],"emitters":0}]})"),
          R"({"result":{"ok":false,"errors":["e"],"warnings":[],"summary":"Не сохранено: 1 ошибок"}})");
    const std::string bound = R"({"dir":"/game","got":[{"exists":true,"cues":["died"],"bindings":"// why\n{\"events\":{\"died\":\"a\"}}","others":[]})";
    check(step("fx", "fx_delete", R"({"name":"a"})", (bound + "]}").c_str()), "! 'a' is bound at events.died: pass unbind: true to remove those bindings too");
    check(step("fx", "fx_delete", R"({"name":"a","unbind":true})", (bound + "]}").c_str()),
          R"({"publish":[["fx/fx.json","// why\n{\n  \"events\": {}\n}\n"]],"lock":"","result":{"ok":true,"unbound":1,"summary":"Эффект удалён: a"},)"
          R"("remove":"fx/a.json","kind":"fx","note":"Удалён эффект a"})");
    check(step("fx", "fx_bind", R"({"effect":"b","cue":"death","category":"unit","scale":1.25})", (bound + R"(,["w"]]})").c_str()),
          R"({"publish":[["fx/fx.json","// why\n{\n  \"events\": {\n    \"died\": \"a\",\n    \"died.unit\": {\"effect\": \"b\", \"scale\": 1.25}\n  }\n}\n"]],)"
          R"("lock":"","result":{"ok":true,"binding":"events.died.unit","warnings":["w"],"summary":"events.died.unit → b"},"kind":"fx",)"
          R"("note":"Привязка: events.died.unit → b"})");
    check(step("fx", "fx_templates", R"({"template":"fire","scale":200})", R"({"dir":"/game","got":[null]})"), "! scale must be in 0.01..100");
    // Screens of a game: the settings that a template needs, and what a document uses.
    check(step("ui", "ui_screen_create", R"({"name":"a b"})"), "! screen name: letters, digits, '_' or '-' (got 'a b')");
    check(step("ui", "ui_screen_create", R"({"name":"ask","template":"dialog","title":"Sure?"})",
               R"({"dir":"/game","text:ui/screens.json":"{\"start\":\"home\"}","got":[["<title>$NAME</title>$TITLE",null]]})"),
          R"({"publish":[["ui/screens/ask.rml","<title>ask</title>Sure?"],["ui/screens.json","{\n  \"start\": \"home\",\n  \"screens\": {\n    \"ask\": {\"popup\": true}\n  }\n}\n"]],)"
          R"("lock":"","result":{"ok":true,"created":["ui/screens/ask.rml","ui/screens.json"],"config":{"start":"home","screens":{"ask":{"popup":true}}},)"
          R"x("summary":"Создан экран ask из шаблона dialog"},"log":"Экран ask (dialog)"})x");
    const std::string page = R"({"dir":"/game","manifest.languages":["en"],"got":[["ui/screens/a.rml"],[)"
                             R"("\n<script>x = = 1</script><a onclick=\"ui.open('b')\">@no.text</a><p>@menu.play</p>","{\"menu\":{\"play\":\"Play\"}}",null])";
    check(step("ui", "ui_validate", "{}", (page + "]}").c_str()),
          R"x({"ask":["lua",[["@ui/screens/a.rml","\nx = = 1"],["=ui/screens/a.rml onclick","ui.open('b')"]]]})x");
    check(step("ui", "ui_validate", "{}", (page + R"(,["wrong",""]]})").c_str()),
          R"({"result":{"issues":[{"file":"ui/screens/a.rml","issue":"Lua <script>: wrong"},)"
          R"({"file":"ui/screens/a.rml","issue":"no data-model: put <div class=\"root\" data-model=\"meta\"> around the content"},)"
          R"({"file":"ui","issue":"screen 'b' is used but ui/screens/b.rml does not exist"},)"
          R"({"file":"ui/screens/a.rml","issue":"text 'no.text' is missing in lang/en.json"}],"screens":1,"summary":"UI: замечаний 4"}})");
    // The Build window (build_window.fdg): a change for game.json, nothing to save, a section that the user has not seen, a start.
    check(step("build_window", "request", R"({"method":"studio.buildSplitMode","project":"/p","game":{},"params":{"project":"/p","target":"web",)"
                                          R"("original":null,"mode":true}})", "{}"),
          R"({"path":"packaging.targets.web","value":{"split":true}})");
    check(step("build_window", "request", R"({"method":"studio.buildMarkup","project":"/p","game":{"markup":{"release":true}},"params":)"
                                          R"({"project":"/p","revision":"{\"release\": true}","release":true}})", "{}"), "{}");
    check(step("build_window", "request", R"({"method":"studio.buildMarkup","project":"/p","game":{},"params":{"project":"/p","revision":"{}"}})", "{}"),
          "! MARKUP settings changed or a build is running. Reload the Build window.");
    check(step("build_window", "request", R"({"method":"studio.buildStart","params":{"target":"android","config":"Debug","markup":true,"install":true}})", "{}"),
          R"({"flags":" --markup --install","config":"Debug","estimate":false})");
    // Replays of effects (replay_presets.fdg): a file that moved gets its new name in the graph; one that is gone stops the plan.
    check(step("replay_presets", "plan", R"({"preset":{"graphSignature":"[\"content/a\"]","dependencies":[{"path":"content/a","content":"1"}]},)"
                                         R"("targets":[{"to":"content/b","state":"missing","detail":"x"}]})", "{}"),
          R"({"changes":[{"from":"content/a","to":"content/b","state":"missing","detail":"x"}],"state":"conflict"})");
    check(step("replay_presets", "targets", R"({"preset":{"dependencies":[{"path":"content/a","guid":"q"}]},"found":{"q":["content/b"]}})", "{}"),
          R"([{"to":"content/b","state":"unchanged","detail":""}])");
    check(step("replay_presets", "check", R"({"project":"/p","preset":{"format":"aiverse.spectrafx.replay","version":1,"projectPath":"/q"}})", "{}"),
          "! Invalid replay preset format or project identity");
    // Edits from the inspector of a project (inspector_edits.fdg): only a control that the script shows, and all edits or none.
    check(step("inspector_edits", "request", R"({"controls":[{"kind":"group","key":"a","children":[{"kind":"int","key":"n"}]}],"key":"a.n","context":{"value":2}})", "{}"),
          R"({"ask":"change"})");
    check(step("inspector_edits", "request", R"({"controls":[{"kind":"int","key":"n","readonly":true}],"key":"n","context":{"value":2}})", "{}"),
          "! Inspector control unavailable");
    check(step("inspector_edits", "request", R"({"controls":[{"kind":"number","key":"n"}],"key":"n","context":{"value":1e999}})", "{}"), "! Invalid inspector number");
    check(step("inspector_edits", "edited", R"({"values":{"a":[1.50]},"edits":[{"path":"b","op":"append","value":7},{"path":"a[1]","op":"remove"}]})", "{}"),
          R"({"a":[],"b":[7]})");
    // Zones of a map (zone_edits.fdg): all of a change or nothing; a copy keeps what nobody knows.
    check(step("zone_edits", "check", R"({"config":{"grid":{},"climate":{}}})", "{}"), "! PHYSIS origin outside supported extent");
    check(step("zone_edits", "pivot", R"({"config":{"storms":[{"id":"a","center":[1,2,3]},{"id":"b","center":[3,2,0.5]}]},"ids":["a","b"],"mode":"mean"})", "{}"),
          R"({"point":[2.0,2.0,1.75]})");
    check(step("zone_edits", "move", R"({"config":{"storms":[{"id":"a","center":[1,2,3]}]},"ids":["a"],"to":[[1,2,3]]})", "{}"), "{}");
    check(step("zone_edits", "move", R"({"config":{"storms":[{"id":"a","center":[1,2,3]}]},"ids":["b"],"to":[[1,2,3]]})", "{}"),
          "! PHYSIS group contains an unknown field ID");
    // Materials (material_rules.fdg): a problem of the engine keeps its place among the others; one that is used stays.
    check(step("material_rules", "check", R"({"material":{"metallic":2,"neural":3,"alpha":"glass"},"found":{"neural":["n"]}})", "{}"),
          R"(["metallic must be a number 0..1","n","alpha must be opaque, mask, blend, additive or additive-unweighted"])");
    check(step("material_rules", "resolved", R"({"library":{"a":{"base":"b","color":[1,1,1]},"b":{"base":"a","color":[0,0,0],"alpha":"mask"}},"name":"a"})", "{}"),
          R"({"material":{"base":"b","color":[1,1,1]},"resolved":{"color":[1,1,1],"alpha":"mask"},"chain":["a","b","a","b","a","b","a","b"]})");
    check(step("material_rules", "leaving", R"({"library":{"a":{},"b":{"use":"a"}},"views":{"tank":{"materials":{"*":"a"}}},"name":"a"})", "{}"),
          "! material 'a' is used by tank and others (force: true deletes it anyway)");
    // Links of a model whose files moved (asset_repairs.fdg): only the ones that are named change, and only if they say what they said.
    check(step("asset_repairs", "model", R"({"images":[{"uri":"a.png","n":1.50},{}],"links":[["/images/0/uri","a.png","b/a.png"]]})", "{}"),
          R"({"images":[{"uri":"b/a.png","n":1.50},{}]})");
    check(step("asset_repairs", "model", R"({"images":[{"uri":"c.png"}],"links":[["/images/0/uri","a.png","b/a.png"]]})", "{}"),
          "! glTF URI changed during repair planning");
    check(step("asset_repairs", "text_files", R"({"path":"content/m/a.mtl","slots":[["2/map_Kd","x/../y.png"],["3/map_Kd","/abs.png"]]})", "{}"),
          R"({"2/map_Kd":"y.png"})");
    // Requests for buildings (building_requests.fdg): what the recipe beside a building starts with, and materials that replace a style's.
    const auto building = [](const char* name, const char* params) {
        try {
            return fledge::buildingStep(name, Json::parse(params)).dump(-1);
        } catch (const std::exception& e) {
            return std::string("! ") + e.what();
        }
    };
    check(building("is_material", R"({"id":"hazardY"})") + building("is_style", R"({"id":"hazardY"})"), "truefalse");
    check(building("building", R"({"style":"scifi","function":"depot","seed":1.5})"), "! Building seed must be an integer from 0 to 2147483647");
    check(building("building", R"({"style":"scifi-space","setting":"scifi","function":"depot","seed":1,"width":9,"height":9,"depth":9})"),
          "! Style does not belong to the selected setting");
    check(building("bridge", R"({"seed":7,"detailMode":"strata"})"), R"({"style":"modern","seed":7,"detailMode":"strata"})");
    check(building("paint", R"({"slots":["wall","hull"],"bindings":{"hull":"a","x":"a"},"library":{"a":{"metallic":0.25,"texture":"content/a.png"}}})"),
          R"([{"slot":1,"set":{"metallic":0.25},"maps":[["texture","content/a.png"]],"error":"Material binding references a missing architecture style slot"}])");
    // Plugins of Studio (studio_plugins.fdg): the next one to load has all that it needs; a disabled one is not in the list of the page.
    check(step("studio_plugins", "next", R"({"from":0,"ready":[],"pending":[{"id":"aa","reason":"","needs":[["bb",">=2.0.0"]],"plan":{}},)"
                                         R"({"id":"bb","reason":"","needs":[],"plan":{}}]})", "{}"), R"({"at":1,"reason":""})");
    check(step("studio_plugins", "next", R"({"from":0,"ready":[{"id":"bb","version":"1.0.0","title":"B","loaded":true}],)"
                                         R"("pending":[{"id":"aa","reason":"","needs":[["bb",">=2.0.0"]],"plan":{}}]})", "{}"),
          R"({"at":0,"reason":"Needs B >=2.0.0; installed 1.0.0."})");
    check(step("studio_plugins", "pages", R"({"state":"{\"disabled\":[\"aa\"]}","found":[{"id":"aa","link":false,"plugin":)"
                                          R"("{\"id\":\"aa\",\"abi\":\"aiverse-studio-plugin-1\",\"version\":\"1.0.0\",\"trust\":\"trusted\",\"entry\":{\"ui\":\"m.js\"}}"}]})",
               "{}"), "[]");
    check(step("studio_plugins", "arguments", R"({"action":"install","id":"A"})", "{}"), "! Invalid plugin id");
    // What a loader asks for (heard_keys.fdg).
    const Json map = Json::parse("{}");
    Json rules = Json::parse(R"({"types":{"a":{"helth":5,"range":2,"speed":1},"b":{"speed":1}}})");
    JsonAccessLog log;
    Json::setAccessLog(&log);
    for (const auto& [name, type] : rules["types"].members()) {
        type.getInt("health", 1);
        type.getInt("speed", 1);
    }
    rules["types"].members()[0].second.getInt("range", 3);
    Json::setAccessLog(nullptr);
    const fledge::HeardKeys heard({&rules, &map}, log);
    const auto issues = heard.unread();
    NEMI_TEST_CHECK(issues.size() == 1 && issues[0].path == "types.a.helth" && issues[0].suggest == "health");
    fledge::HeardKeys::Blocks blocks;
    heard.addTo(blocks);
    const auto keys = fledge::formatKeys(blocks, "types.", "The speed and the range.");
    NEMI_TEST_CHECK(keys.keys.size() == 3 && keys.keys[0].first == "types.*" && keys.unnamed == std::vector<std::string>{"health"});
    Json written = rules;
    const auto dropped = fledge::HeardKeys({&rules}, log).dropUsual(
        written, log, [](const Json& value, const std::string& usual) { return "i" + std::to_string(value.integer(-1)) == usual; }, false);
    NEMI_TEST_CHECK(dropped.size() == 2 && dropped[1].path == "types.b.speed" && dropped[1].value.integer() == 1);
    NEMI_TEST_CHECK(written.dump(-1) == Json::parse(R"({"types":{"a":{"helth":5,"range":2},"b":{}}})").dump(-1));
    // Objects of a running world (world_tree.fdg).
    const std::string one("{\1\0\0\0\0\0\0\0" "s\2\0\0\0\0\0\0\0hpi\7\0\0\0\0\0\0\0", 29);
    NEMI_TEST_CHECK(fledge::scriptData(one).dump(-1) == Json::parse(R"({"hp":7})").dump(-1) && fledge::scriptData(one.substr(0, 20)).size() == 0);
    const auto values = fledge::scriptValues(one);
    NEMI_TEST_CHECK(values.size() == 1 && values[0].first == "hp" && values[0].second == "7");
    const auto matches = [](const char* query) {
        fledge::WorldRowTexts row;
        row.start(query);
        for (const char* text : {"tank", "Tank", "", "Wave #3", "Units", "Blue", "1", "", "9", "", "", "unit", "Unit", "hp", "7"}) row.add(text);
        return row.match(2);
    };
    NEMI_TEST_CHECK(matches("t:tank p:blue") && matches("wave  #3 c:unit d:7") && matches("#9") && !matches("wave #4") && !matches("p:red"));
    check(step("world_tree", "settings", R"({"editor":{"hierarchy":{"label":"name","previewTicks":900,"groupings":[{"title":"A","by":["owner","x"]}]}}})", "{}"),
          R"x({"errors":["editor.hierarchy.groupings: unknown key 'x' (owner, type, kind, category, origin, region, parent, tag, component, data:<key>)"],)x"
          R"("previewTicks":600,"label":"name","categories":[],"groupings":[{"title":"A","by":["owner"]}]})");
    // Saves of worlds (world_save_ops.fdg).
    check(step("worlds", "world_save_retention_preview", R"({"world":"0000000000000000000000000000000a","maxBytes":"007"})", "{}"),
          R"({"ask":["worlds.work",{"do":"retention_preview","world":"0000000000000000000000000000000a","seed":"1","keepPrevious":"2","maxBytes":"7"}]})");
    check(step("worlds", "world_save_status", R"({"world":"00000000000000000000000000000000"})", "{}"), "! zero world UUID");
    check(step("worlds", "world_job_start", R"({"operation":"world_save_page","params":{"world":"q"}})", "{}"),
          R"({"ask":["worlds.start",{"wrong":"world must be a 32-character lowercase hex UUID","name":"world_save_page"}]})");
    // Caves (cave_ops.fdg).
    const char* flat = R"({"dir":"/game","got":[{"volume":{"sourceRevision":4,"settings":{},"stamps":[{"id":7,"xCm":1,"yCm":2,"zCm":3,"radiusCm":5,"mode":"carve"}],"entrances":[]}},true]})";
    check(step("caves", "terraweave_caverns_paint", R"({"mode":"erase","stampId":7})", flat),
          R"({"map":"terraweaveCaverns","value":{"sourceRevision":5,"settings":{},"stamps":[],"entrances":[]},"cells":[],"note":"TerraWeave Caverns authored SDF changed",)"
          R"("result":{"ok":true,"revision":5,"revisionText":"5","stampCount":0,"stampId":7,"stampIdText":"7","changed":true,"fullRebuild":false,)"
          R"("dirtyBounds":{"minXcm":-104,"minYcm":-103,"minZcm":-102,"maxXcm":107,"maxYcm":108,"maxZcm":109},"planetary":false,"summary":"Caverns: 0 SDF stamps, revision 5"}})");
    check(step("caves", "terraweave_caverns_paint", R"({"mode":"erase","stampId":8})", flat), "! Caverns stamp not found");
    // Objects of a scene (scene_objects.fdg).
    check(step("scene_objects", "spot", R"({"kind":"collider","of":{"min":[0,0,0],"max":[2,4,6]}})"), "[1.0,2.0,3.0]");
    check(step("scene_objects", "moved", R"({"kind":"spawn","of":[1,2,3],"by":[1,0,-1]})"), "[2,2,2]");
    check(step("scene_objects", "placed", R"({"of":{"Transform":{"yaw":5}},"key":"rotationX","value":3})"), R"({"Transform":{"rotation":[3,5,0]}})");
    // Drafts of graphs and what they refer to (graph_drafts.fdg, graph_links.fdg).
    const char* graph = R"("graph":{"nodes":[{"id":"a","op":"constant"},{"id":"b","op":"sampleTexture","texture":"x.png","inputs":[""]}],"outputs":{}})";
    check(step("graph_drafts", "edits", (std::string(R"({"family":"shader","edits":[{"action":"connect","from":"a","to":"b","index":0},{"action":"deleteNode","node":"a"}],)") + graph + "}").c_str()),
          R"({"nodes":[{"id":"b","op":"sampleTexture","texture":"x.png","inputs":["a"]}],"outputs":{}})");
    check(step("graph_drafts", "edits", (std::string(R"({"family":"shader","edits":[{"action":"connect","from":"c","to":"b","index":0}],)") + graph + "}").c_str()), "! source node missing");
    check(step("graph_drafts", "sort", R"({"nodes":[{"id":"b","kind":"rig","input":"a"},{"id":"a","kind":"rig","input":"b"}]})"), "! animation document: cycle");
    check(step("graph_links", "links", R"({"family":"texture","graph":{"nodes":[{"id":"b","inputs":["a"]}]}})"), R"([{"from":"a","to":"b","kind":"texture-input"}])");
    check(step("graph_links", "references", (std::string(R"({"family":"shader",)") + graph + "}").c_str()),
          R"({"references":[{"owner":"b","kind":"texture","reference":"x.png","status":""}],"issues":[]})");
    std::puts("editor ops: ok");
}
