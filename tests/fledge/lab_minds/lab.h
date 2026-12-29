#pragma once
#include "engine/sim/Simulation.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <functional>
using namespace nemi; using namespace nemi::lib;
using u64=std::uint64_t; using u32=std::uint32_t; using i64=std::int64_t;
struct Lab {
    std::vector<std::string> t; std::size_t at=0; bool dump=getenv("DUMP")!=nullptr; int op=0;
    std::vector<Entity> all; bool ended=false;
    void load(const char* f){std::ifstream in(f);std::string s;while(in>>s)t.push_back(s);}
    bool more()const{return at<t.size();}
    std::string word(){return at<t.size()?t[at++]:std::string("0");}
    i64 i(){auto s=word();return s[0]=='-'?(i64)strtoll(s.c_str(),0,10):(i64)strtoull(s.c_str(),0,10);}
    u64 u(){return (u64)i();}
    Entity e(){auto k=i();return k<0||k>=(i64)all.size()?kNullEntity:all[k];}
    std::ostringstream line;
    template<class...A> void say(A...a){((std::cout<<' '<<a),...);std::cout<<'\n';}
    void head(){std::cout<<op;}
};
inline u64 fnv(const std::string& b){u64 h=14695981039346656037ull;for(unsigned char c:b)h=(h^c)*1099511628211ull;return h;}
inline void show(Lab& l,const char* id,const std::string& b){
    std::cout<<" "<<id<<" "<<b.size()<<" "<<fnv(b);
    if(l.dump){std::cout<<" ";for(unsigned char c:b){char x[3];snprintf(x,3,"%02x",c);std::cout<<x;}}
    std::cout<<"\n";
}
using Chunk=PersistentEcsRegistry::LoadedHash::Chunk;
inline void showAll(Lab& l,Simulation& sim,const std::vector<std::string>& ids){
    for(auto& id:ids){Chunk c;if(!sim.capturePersistentSchema(id,c))std::cout<<" "<<id<<" unsaved\n";else show(l,id.c_str(),c.bytes);}
}
// schema, how many changes, (where, xor), bytes cut off at the end
inline void damage(Lab& l,Simulation& sim,const std::vector<std::string>& ids){
    auto id=ids[l.u()%ids.size()];int n=l.i();std::vector<std::pair<u64,int>> ch;for(int k=0;k<n;++k){u64 w=l.u();ch.push_back({w,(int)l.i()});}int cut=l.i();
    Chunk c;l.head();if(!sim.capturePersistentSchema(id,c)){l.say("unsaved");return;}
    for(auto [w,x]:ch)if(!c.bytes.empty())c.bytes[w%c.bytes.size()]^=(char)x;
    if(cut&&c.bytes.size()>=(size_t)cut)c.bytes.resize(c.bytes.size()-cut);
    World staged=sim.world();
    if(!sim.restorePersistentSchemas(staged,{c})){l.say("broken");return;}
    World keep=sim.world();sim.world()=staged;Chunk d;bool ok=sim.capturePersistentSchema(id,d);sim.world()=keep;
    if(!ok)l.say("unsaved again");else show(l,id.c_str(),d.bytes);
}
template<class C> void put(World& w,Entity e,C c){if(!w.alive(e))return;if(auto* p=w.tryGet<C>(e))*p=std::move(c);else w.add<C>(e,std::move(c));}
template<class C> void drop(World& w,Entity e){if(static_cast<const World&>(w).tryGetConst<C>(e))w.remove<C>(e);}
struct LabHost {
    std::function<void(Simulation&)> begin;
    std::string name()const{return "lab";}
    void setup(Simulation& s,const Json&,const Json&){begin(s);}
    void applyCommand(Simulation&,const Command&){}
    void hashState(Simulation&,Hasher&){}
    bool serializeState(Simulation&,Archive&){return true;}
    int result(Simulation&){return 0;}
};
