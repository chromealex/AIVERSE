#include "apps/editor/core/Workspace.h"
#include "apps/editor/core/SimTools.h"
#include "apps/editor/core/WorldInspect.h"
#include "engine/game/Script.h"
#include <random>
#include <cstdio>
using namespace nemi; using namespace nemi::editor;
int main(int c, char** v) {
    const int N = std::atoi(v[1]);
    for (int t = 0; t < 300; ++t) std::printf("%d=%s ", t, simEventName(uint16_t(t)));
    std::printf("\n%s\n%d %d %d\n", simEventNames().c_str(), simEventByName("fortified"), simEventByName(""), simEventByName("boss_enraged"));
    for (int t = 0; t < 25; ++t) std::printf("%s ", orderName(game::OrderType(t)));
    for (int a = 2; a < c; ++a) {
        Workspace ws; ws.engineDir = "@OLD@"; std::string err;
        if (!ws.openGame(v[a], &err)) { std::printf("NO %s\n", err.c_str()); continue; }
        if (a == 2) for (auto& o : ws.ops()) if (o.name.starts_with("play_") || o.name == "scenario_run") std::printf("\n%s | %s | %s", o.name.c_str(), o.description.c_str(), o.schema.dump(-1).c_str());
        const Json map = mapForSim(ws.map.toJson(), ws.project.dir);
        SimConfig sc; sc.seed = 1;
        Simulation sim(sc, std::make_unique<game::GameCore>());
        try { sim.setup(ws.project.simRules(map), map); } catch (const std::exception& e) { std::printf("SETUP %s\n", e.what()); continue; }
        auto& mod = *sim.module().getIf<game::GameCore>();
        std::string p = v[a]; std::printf("\n== %s\n", p.substr(p.rfind('/') + 1).c_str());
        for (auto x : linkMapEntities(sim, mod, ws.map.data)) std::printf("%llu ", (unsigned long long)x);
        Json named = map; { Json l = Json::array(); int i = 0; for (auto o : map["entities"].items()) { if (i++ % 3) o.set("id", Json::string("n" + std::to_string(i))); l.push(o); } if (l.size()) named.set("entities", l); }
        SimRefs refs{sim, mod, mapEntityIds(sim, mod, named)};
        std::printf("\n"); for (auto& [k, e] : refs.ids) std::printf("%s:%llu ", k.c_str(), (unsigned long long)e.packed());
        for (int i = 0; i < 5; ++i) sim.step();
        std::mt19937 R{unsigned(a)}; auto pick = [&](std::vector<std::string> l) { return l[R() % l.size()]; };
        const auto& Q = mod.rules();
        auto q = [](const std::string& s) { return "\"" + s + "\""; };
        std::vector<std::string> types{q("nope"), "5"}, tags{q("nope"), "3"}, techs{q("nope")}, pab{q("no")}, res{q("no")}, rooms{q(""), q("no")}, abil{q("no")}, ids{q("n2"), q("n3"), q("zz")}, cmds;
        for (auto& x : Q.types) { types.push_back(q(x.id)); for (auto& y : x.abilities) abil.push_back(q(y.id)); }
        for (auto& x : Q.tagNames) tags.push_back(q(x)); for (auto& x : Q.techs) techs.push_back(q(x.id));
        for (auto& x : Q.resources) res.push_back(q(x.id)); for (auto& x : Q.playerAbilities) pab.push_back(q(x.id)); for (auto& x : Q.rooms) rooms.push_back(q(x.id));
        std::vector<std::string> scr{q("no")}, argn{"zz"}; if (auto* s = mod.scripts()) for (auto& d : s->commands()) { scr.push_back(q(d.id)); for (auto& g : d.args) { argn.push_back(g.name); } }
        const char* names[] = {"move","attack","stop","hold","patrol","gather","build","train","cancel_train","rally","smart","send","research","place","sell","deploy","ability","reinforce","claim","auto_build","upgrade","surrender","dig","paint_room","pick_up","drop","slap","possess","direct","player_ability","build_road","connect_road","stance","retreat","load","unload","transit","guard","follow","formation","build_line","merge","split","trade","trade_route","tribute","diplomacy","buy_item","use_item","drop_item","pick_item","bounty","rotate","lock","end_turn","script","topdown","topdown_ability","progression","repair","reclaim","self_destruct","nope"};
        const std::vector<std::string> nums{"0","1","2","-1","3","7.5","-2.25","1e3","0.4","255","300","\"x\"","null","true","1099511627776","0.33333333"};
        auto num = [&] { return pick(nums); }; auto pair = [&] { return R() % 9 ? "[" + num() + "," + num() + "]" : num(); };
        auto filter = [&] { std::string s = "{"; auto add = [&](const std::string& k, const std::string& x) { s += (s.size() > 1 ? "," : "") + q(k) + ":" + x; };
            if (R() % 3 == 0) add("type", pick(types)); if (R() % 3 == 0) add("owner", pick({"0","1","2","-1","255","\"1\""})); if (R() % 4 == 0) add("tags", "[" + pick(tags) + (R() % 3 ? "" : "," + pick(tags)) + "]");
            if (R() % 4 == 0) add("kind", pick({q("structure"), q("unit"), "3"})); if (R() % 4 == 0) add("area", "[" + num() + "," + num() + "," + std::to_string(R() % 60) + "," + std::to_string(R() % 60) + "]");
            if (R() % 4 == 0) { add("near", "[" + std::to_string(R() % 60) + "," + std::to_string(R() % 60) + "]"); if (R() % 2) add("radius", std::to_string(R() % 30)); } return s + "}"; };
        auto ref = [&] { switch (R() % 5) { case 0: return std::to_string(R() % 40); case 1: return pick(ids); default: return filter(); } };
        for (int i = 0; i < N; ++i) {
            const std::string cmd = R() % 4 ? names[R() % 63] : pick({"script", "topdown", "topdown_ability", "progression", "rotate", "trade", "tribute", "bounty"});
            std::string s = "{\"command\":" + q(cmd); auto add = [&](const std::string& k, const std::string& x) { s += "," + q(k) + ":" + x; }; auto may = [&](int n) { return R() % n == 0; };
            const bool td = cmd.starts_with("topdown");
            if (!may(4) && !(td && may(2))) add("units", may(3) ? "[" + ref() + "," + ref() + "]" : ref());
            if (may(5)) add("target", ref()); if (may(2)) add("at", pair()); else if (may(3)) { add("x", num()); add("z", num()); } if (may(9)) add("y", num());
            if (may(5)) add("player", num()); if (may(8)) add("param", num()); if (may(6)) add("queue", pick({"true","false","1"})); if (may(9)) add("atPoint", "true");
            if (may(12) || cmd == "send") add("percent", num()); if (may(12) || cmd == "stance") add("stance", pick({q("hold"), q("passive"), q("aggressive"), q("x")}));
            if (may(9) || cmd == "build" || cmd == "train") add("type", pick(types)); if (may(12) || cmd == "research") add("tech", pick(techs)); if (may(14) || cmd == "player_ability") add("player_ability", pick(pab));
            if (may(td ? 2 : 12) || cmd == "ability") add("ability", pick(abil)); if (td) { if (!may(3)) add("move", pair()); if (may(2)) add("aim", pair()); if (may(2)) add("fire", pick({"true","false"})); if (may(2)) add("phase", pick({q("tap"),q("press"),q("release"),q("cancel"),q("k")})); if (may(3)) add("escape", pick({"true","false"})); if (may(2)) add("distance", num()); }
            if ((td && may(2)) || cmd == "rotate") add("dir", td ? pair() : pick({q("e"),q("s"),q("w"),q("n"),q("u"),"3"}));
            if (cmd == "trade" || cmd == "tribute" || cmd == "bounty" || may(20)) { add("resource", pick(res)); if (may(2)) add("amount", num()); if (may(2)) add("to", num()); if (may(2)) add("sell", "true"); }
            if (cmd == "script") { add("id", pick(scr)); std::string g = "{"; for (int k = 0; k < 4; ++k) g += (k ? "," : "") + q(pick(argn)) + ":" + pick({num(), pair(), ref(), pair(), ref(), q("a"), "true"}); if (!may(5)) add("args", g + "}"); }
            if (cmd == "progression") { if (may(2)) add("op", pick({q("choose"),q("reroll"),q("close"),q("open"),q("")})); if (may(2)) add("card", num()); }
            if (may(10) || cmd == "dig" || cmd == "paint_room") { add("rect", pair()); if (may(2)) add("extra", num()); if (may(2)) add("room", pick(rooms)); }
            s += "}";
            Json in; try { in = Json::parse(s); } catch (...) { continue; }
            std::printf("\n%s -> ", s.c_str());
            try { const Command k = commandFromJson(refs, in, uint8_t(R() % 3));
                std::printf("%d p%d f%d u", k.type, k.player, int(k.flags)); for (auto e : k.units) std::printf(" %llu", (unsigned long long)e.packed());
                std::printf(" t%llu @%lld,%lld,%lld = %lld [", (unsigned long long)k.target.packed(), (long long)q16(k.point.x), (long long)q16(k.point.y), (long long)q16(k.point.z), (long long)k.param); for (auto x : k.args) std::printf("%lld ", (long long)x); std::printf("]");
            } catch (const std::exception& e) { std::printf("! %s", e.what()); }
        }
    }
}
