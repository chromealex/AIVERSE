#include "tools/nemibuild/WebExceptions.h"
#include <iostream>
using nemi::Json;
using nemi::build::webExceptionCmakeVars;
int main(){
    for(const char* json:{"{}",R"({"packaging":{"targets":{"web":{"exceptions":"off"}}}})",
                         R"({"packaging":{"targets":{"linux":{"exceptions":"wasm"}}}})"}){
        if(webExceptionCmakeVars(Json::parse(json))!=" -DNEMI_WEB_EXCEPTIONS=off")return 1;
    }
    if(webExceptionCmakeVars(Json::parse(R"({"packaging":{"targets":{"web":{"exceptions":"wasm"}}}})"))
       !=" -DNEMI_WEB_EXCEPTIONS=wasm")return 2;
    for(const char* value:{"null","true","12","[]","{}","\"js\"","\"-fexceptions\"","\"WASM\""}){
        bool rejected=false;
        try{(void)webExceptionCmakeVars(Json::parse(std::string("{\"packaging\":{\"targets\":{\"web\":{\"exceptions\":")+value+"}}}}"));}
        catch(const std::runtime_error&){rejected=true;}
        if(!rejected)return 3;
    }
    std::cout<<"PASS Web exception packaging settings\n";
}
