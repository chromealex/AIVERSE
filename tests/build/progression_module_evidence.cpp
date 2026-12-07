#include "tools/aiversebuild/SimModuleEvidence.h"
#include <iostream>
using aiverse::Json;
using aiverse::build::progressionModuleUsed;
int main(){
    for(const char* json:{"{}",R"({"progression":null})",R"({"topDown":{}})"})
        if(progressionModuleUsed(Json::parse(json)))return 1;
    for(const char* json:{R"({"progression":{}})",R"({"progression":{"enabled":false}})",
                         R"({"progression":false})",R"({"progression":[]})"})
        if(!progressionModuleUsed(Json::parse(json)))return 2;
    const auto map=Json::parse(R"({"rules":{"progression":{}}})");
    if(!progressionModuleUsed(map["rules"]))return 3;
    using aiverse::build::builtinComputerModuleUsed;
    for(const char* json:{"{}",R"({"players":[]})",R"({"players":[{}]})",
                          R"({"players":[{"controller":"computer"}]})",
                          R"({"players":[{"controller":"unknown"}]})",
                          R"({"players":[{"controller":"human"}],"generate":{}})",
                          R"({"players":[{"controller":"human"}],"world":{"bodies":[{"generate":{}}]}})"})
        if(!builtinComputerModuleUsed(Json::parse(json)))return 4;
    if(builtinComputerModuleUsed(Json::parse(R"({"players":[{"controller":"human"},{"controller":"empty"}]})")))return 5;
    std::cout<<"PASS progression and built-in computer player module evidence\n";
}
