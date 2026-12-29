#pragma once
#include <bitset>
#include <cstdint>
#include <string>
#include <vector>
#include <algorithm>
#include "engine/data/Json.h"
#include "apps/editor/fledge/EditorOps.h"
namespace nemi{struct Entity{uint64_t v=0;};struct Parent{Entity value;};struct World{std::vector<std::pair<uint64_t,uint64_t>> up;Parent kept;template<class T>const T* tryGetConst(Entity e)const{for(auto&x:up)if(x.first==e.v){const_cast<World*>(this)->kept.value.v=x.second;return &kept;}return nullptr;}};}
namespace nemi::game{struct Rules{};}
namespace nemi::editor{inline uint64_t worldRef(Entity e){return e.v;}
struct WorldConfig{struct Grouping{std::string title;std::vector<std::string> by;};std::vector<Grouping> groupings;};
inline WorldConfig parseWorldConfig(const Json& m){WorldConfig c;for(auto&g:m["groupings"].items()){auto&k=c.groupings.emplace_back();k.title=g.getStr("title");for(auto&x:g["by"].items())k.by.push_back(x.str());}return c;}
struct WorldRow{Entity e;uint64_t ref=0,parent=0;std::bitset<4> comps;template<class F>void eachComp(F&&f)const{for(size_t i=0;i<4;++i)if(comps[i])f(int(i));}};struct WorldModel{};struct WC{std::string title;};inline const std::vector<WC>& worldComponents(){static std::vector<WC> v{{"A"},{"B"},{"C"},{"D"}};return v;}
inline std::string worldGroupValue(const WorldModel&,const game::Rules&,const WorldRow&,const std::string&k){return "v"+k;}}
