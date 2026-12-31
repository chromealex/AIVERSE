// Original Script.cpp table serializer. Use the GameCore test libraries
// and include directories, adding third_party/lua if needed.
#include "engine/game/ScriptInternal.h"
#include <chrono>
#include <iostream>

using namespace nemi::game::script;

int main() {
    Vm vm;
    if (!vm.open(Mode::Sim, 256u << 20)) return 1;
    auto* L = vm.L;
    if (!lua_checkstack(L,128)) return 10;
    if (luaL_dostring(L, R"lua(
        local a = {[true]=false,[false]=true,[-2]=17,[8]="s\0x",x=fx(-1,2),z={1,2,3}}
        a.z.mark="tag"
        a.deleted = 9
        a.deleted = nil
        local t = {["a\0b"]=a, n=0}
        local bad = {[true]={[3]={bad=print}},[false]={[1]={ok=-7}},z=print}
        local cycle = {k=42}
        cycle.self = cycle
        return t,bad,cycle
    )lua")!=LUA_OK) return 2;
    for (int i=1;i<=3;++i) {
        std::string blob, why;
        if (!serialize(L,i,blob,why,0,true)) return 3;
        uint64_t hash = 14695981039346656037ull;
        for (unsigned char c : blob) hash = (hash^c)*1099511628211ull;
        std::cout << blob.size() << ' ' << hash << ' ' << why << '\n';
        std::string strict, error;
        if (serialize(L,i,strict,error)!=(i==1) || error!=why) return 4;
        if (deserialize(L,blob)!=blob.size()) return 5;
        strict.clear();
        if (!serialize(L,-1,strict,error) || strict!=blob) return 6;
        lua_pop(L,1);
    }
    std::string blob, why;
    if (!serialize(L,1,blob,why)) return 7;
    for (int batch=0;batch<5;++batch) {
        const auto start = std::chrono::steady_clock::now();
        for (int i=0;i<1000;++i) {
            if (deserialize(L,blob)!=blob.size()) return 8;
            std::string out;
            if (!serialize(L,-1,out,why) || out!=blob) return 9;
            lua_pop(L,1);
        }
        std::cout << std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-start).count() << '\n';
    }
}
