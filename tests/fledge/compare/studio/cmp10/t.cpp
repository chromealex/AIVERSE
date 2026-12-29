#include "apps/editor/fledge/EditorOps.h"
#include <chrono>
#include <iostream>
using namespace nemi;
int main(){auto time=[](const char* w,int n,auto f){double best=1e9;for(int k=0;k<5;++k){auto a=std::chrono::steady_clock::now();for(int i=0;i<n;++i)f();best=std::min(best,std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-a).count()/n);}std::cout<<w<<" "<<best<<" us\n";};
Json q=Json::object();q.set("op",Json::string("entity_place"));time("policy",20000,[&]{fledge::editorStep("agent_session","policy",q);});
auto f=Json::parse(R"({"project":"p","map":"m","safe":true,"tracked":true,"assetSteps":{},"owners":{"map":{"ids":[],"position":200,"version":"a"},"project":{"ids":[],"position":0,"version":"b"},"assets":{"ids":[],"position":0,"version":"c"}}})");
Json ids=Json::array(),ch=Json::array();for(int i=0;i<200;++i)ids.push(Json::string(std::to_string(i)));for(int i=0;i<2000;++i){auto c=Json::parse(R"({"op":"entity_place","ok":true,"scope":"map","args":"{\"type\":\"tank\",\"x\":12,\"z\":44}","sourceProject":"p","sourceMap":"m"})");c.set("historyId",Json::string(std::to_string(i%200)));ch.push(c);}f.member("owners").member("map").set("ids",ids);f.set("changes",ch);
time("links of 2000 changes",5,[&]{fledge::editorStep("agent_session","links",f);});time("batches of 2000 changes",5,[&]{fledge::editorStep("agent_session","batch",f);});}
