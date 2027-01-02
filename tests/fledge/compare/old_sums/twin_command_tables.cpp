// Use the flags and link dependencies of nemi_livepatch_object_tests.
#include "engine/game/GameCore.h"
#include "engine/game/NativeLua.h"
#include "engine/game/Script.h"
#include <iostream>

using namespace nemi;
struct Base {
    static void setup(game::GameCore&, Simulation&, game::NativeState&, const Json&) {}
    static bool filterCommand(game::GameCore&, Simulation&, game::NativeState&, Command&) { return false; }
};

int main() {
    Simulation sim(SimConfig{7,20,2,true},std::make_unique<game::GameCore>());
    sim.setup(Json::parse(R"({"types":{"oak":{"hp":40}}})"),
              Json::parse(R"({"size":[12,12],"players":[{"name":"Ann"},{"name":"Bo"}]})"));
    auto& g=game::hostOf(sim);
    game::NativeState st;
    game::ScriptCommandDef def;
    def.id="probe";
    Command c{};
    c.player=1;
    c.args={11,12};
    c.units={kNullEntity};
    auto twin=game::makeLuaTwin(game::NativeModule::bind<Base>(),"probe",R"(
        function tick(s) s.v.t=1 return false end
        local function inspect(row) return #row.units[1]+#row.z+row.args.tag end
        function command(s,c)
            assert(c.args['1']==nil and c.units[false]==nil and c.args[nil]==nil)
            local function change() c.args[1]=27 c.args={51} return 1 end
            s.v.old=c.args[change()]
            s.v.new=c.args[1]
            assert(c.extra==nil and #c==0)
            c.extra={key='abc'} c.args.tag=21
            s.v.n=#c.extra.key+c.args.tag
            c.units[1]='ok'
            s.v.size=#c.units[1]
            c.z='word'
            assert(#c.z==4 and #c['args']==1 and inspect(c)==27)
            return false
        end
        local function answer(k)
            if k==1 then return nil,true end
            if k==2 then return false,true end
            if k==3 then return 0,false end
            if k==4 then return '' end
            if k==5 then return {} end
            if k==6 then return fx.raw(0) end
            if k==7 then error('refused') end
        end
        function script_command(s,id,c) assert(id=='probe') return answer(c.param) end
        function filter_command(s,c) c.args[1]=99 return answer(c.param) end
    )");
    if (!twin) return 1;
    twin->tick(g,sim,st);
    twin->command(g,sim,st,c);
    std::string script, filter;
    for (int i=0;i<8;++i) {
        c.param=i;
        script+=twin->scriptCommand(g,sim,st,def,c)?'1':'0';
        filter+=twin->filterCommand(g,sim,st,c)?'1':'0';
    }
    auto& v=st.values;
    std::cout << v["t"] << ' ' << v["old"] << ' ' << v["new"] << ' ' << v["n"] << ' ' << v["size"]
              << ' ' << script << ' ' << filter << '\n';
    return v["t"]!=1 || v["old"]!=27 || v["new"]!=51 || v["n"]!=24 || v["size"]!=2 ||
        script!="00011110" || filter!="11011111" || c.args[0]!=11 || c.units[0]!=kNullEntity ||
        game::luaTwinStatus(*twin).errors!=2;
}
