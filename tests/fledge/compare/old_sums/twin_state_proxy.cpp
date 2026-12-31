// Build with the flags and libraries of nemi_livepatch_object_tests.
#include "engine/game/GameCore.h"
#include "engine/game/NativeLua.h"
#include <iostream>

using namespace nemi;

int main() {
    auto gameCore = std::make_unique<game::GameCore>();
    auto* core = gameCore.get();
    auto sim = std::make_unique<Simulation>(SimConfig{7,20,2,true},std::move(gameCore));
    sim->setup(Json::parse(R"({"resources":{"gold":{"kind":"stock","start":17}},"types":{"pawn":{"health":{"max":40}}}})"),
               Json::parse(R"({"size":[12,12],"players":[{"name":"Ann"},{"name":"Bo"}],"entities":[{"type":"pawn","pos":[3,3],"owner":1},{"type":"pawn","pos":[9,9],"owner":2}]})"));
    auto base = std::make_shared<game::NativeModule>();
    auto run = [&](const std::string& body, bool error) {
        std::string why;
        auto twin = game::makeLuaTwin(base,"meter","function tick(s) "+body+" end",&why);
        if (!twin) throw std::runtime_error(why);
        game::NativeState state;
        twin->tick(*core,*sim,state);
        auto status = game::luaTwinStatus(*twin);
        if (status.errors!=unsigned(error)) throw std::runtime_error("unexpected native error count");
        if (error) std::cout << status.lastError << '\n';
        return state;
    };
    auto mixed = run(R"(
        local slot='v'
        local r=twin.resource_name(fx(1,2))
        local t=twin.type_name(0)
        s[slot][r],s['v'][t]=42,7
        s['a'][s['id']]={s.v.gold,s.v.pawn,-3}
        local copy=s['a'].meter
        copy[1]=100
        s['a'].copy=copy
        s['v'].size=#s['a'].meter
        s['v'].first=s.a.meter[1]
        s['v']['x\0y']=11
        s['v'].pawn=nil
        s['a'].copy=nil
        if twin.resource_name(-1)==nil and twin.type_name(4294967296)==nil then s.v.outside=1 end
    )",false);
    if (mixed.values.size()!=5 || mixed.values.at("first")!=42 || mixed.values.at("gold")!=42 ||
        mixed.values.at("size")!=3 || mixed.values.at(std::string("x\0y",3))!=11 ||
        mixed.values.at("outside")!=1 || mixed.arrays.size()!=1 ||
        mixed.arrays.at("meter")!=std::vector<int64_t>({42,7,-3})) return 1;
    auto raw = run("if s[s.v]~=nil or s[s.a]~=nil then error(1) end s.a.from_state=s s.v.size=#s",false);
    if (!raw.arrays.at("from_state").empty() || raw.values.at("size")) return 2;
    const std::string key(129,'x');
    auto bad = run("local function rhs() s.v.ran=1 return 2 end s.v."+key+"=rhs()",true);
    if (bad.values.at("ran")!=1) return 3;
    run("s.v.x=#s.a."+key,true);
    auto invalid = run("s.a.keep={42} s['a'].keep={1,false}",true);
    if (invalid.arrays.at("keep")!=std::vector<int64_t>({42})) return 4;
    run("s['v'][false]=1",true);
    run("s['a']['']={}",true);
    run("s.v.x=twin.resource_name('0')",true);
    run("s.v.x=twin.type_name(false)",true);
    // Lua validates each destination at its write, from right to left.
    const std::string tooLong = "k" + std::string(128,'x');
    auto left = run("s.v."+tooLong+",s.v.other=1,2",true);
    auto right = run("s.v.other,s.v."+tooLong+"=1,2",true);
    if (left.values.size()!=1 || left.values.at("other")!=2 || !right.values.empty()) return 5;
    return 0;
}
