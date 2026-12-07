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
    std::cout<<"PASS progression module evidence\n";
}
