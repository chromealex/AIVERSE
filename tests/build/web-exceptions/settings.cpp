#include "apps/editor/fledge/BuildSettings.h"
#include <iostream>
#include <stdexcept>
using nemi::fledge::webExceptions;
int main(){
    for(const char* json:{"{}",R"({"packaging":{"targets":{"web":{"exceptions":"off"}}}})",
                         R"({"packaging":{"targets":{"linux":{"exceptions":"wasm"}}}})"}){
        if(webExceptions(json)!="off")return 1;
    }
    if(webExceptions(R"({"packaging":{"targets":{"web":{"exceptions":"wasm"}}}})")
       !="wasm")return 2;
    for(const char* value:{"null","true","12","[]","{}","\"js\"","\"-fexceptions\"","\"WASM\""}){
        bool rejected=false;
        try{(void)webExceptions(std::string("{\"packaging\":{\"targets\":{\"web\":{\"exceptions\":")+value+"}}}}");}
        catch(const std::runtime_error&){rejected=true;}
        if(!rejected)return 3;
    }
    std::cout<<"PASS Web exception packaging settings\n";
}
