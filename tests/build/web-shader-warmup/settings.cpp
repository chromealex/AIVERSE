#include "apps/editor/fledge/BuildSettings.h"
#include <iostream>
#include <stdexcept>
using nemi::fledge::webShaderWarmup;
static std::string web(const std::string& value){
    return "{\"packaging\":{\"targets\":{\"web\":{\"shaderWarmup\":"+value+"}}}}";
}
static bool rejects(const std::string& game,const std::string& override){
    try{(void)webShaderWarmup(game,override);}
    catch(const std::runtime_error&){return true;}
    return false;
}
int main(){
    // No setting, or a setting for another target: the default (all, #427).
    for(const char* json:{"{}",R"({"packaging":{"targets":{"linux":{"shaderWarmup":"visible"}}}})"}){
        if(webShaderWarmup(json,"")!="all")return 1;
    }
    for(const char* mode:{"all","visible","after-first-frame"}){
        if(webShaderWarmup(web(std::string("\"")+mode+"\""),"")!=mode)return 2;
        // --shader-warmup wins over game.json.
        if(webShaderWarmup(web("\"all\""),mode)!=mode)return 3;
        if(webShaderWarmup("{}",mode)!=mode)return 4;
    }
    for(const char* value:{"null","true","1","[]","{}","\"\"","\"none\"","\"All\"","\"first-frame\""}){
        if(!rejects(web(value),""))return 7;
    }
    for(const char* override:{"none","VISIBLE","all "}){
        if(!rejects("{}",override))return 8;
    }
    std::cout<<"PASS Web shader warmup packaging settings\n";
}
