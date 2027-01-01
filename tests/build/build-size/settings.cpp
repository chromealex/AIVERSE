// Shipped build size settings (apps/editor/fledge/BuildSettings.h, docs/build-size.md).
#include "apps/editor/fledge/BuildSettings.h"
#include <iostream>
#include <stdexcept>
#include <string>
using namespace nemi::fledge;
static bool rejectsSize(const char* json, const char* target){
    try{(void)smallBuild(json,target,"Release");}
    catch(const std::runtime_error&){return true;}
    return false;
}
static bool rejectsAbis(const char* json){
    try{(void)androidAbiFilters(json,"Release");}
    catch(const std::runtime_error&){return true;}
    return false;
}
int main(){
    const std::string none="{}";
    // Release clients are size-optimised by default; Debug never is.
    for(const char* t:{"web","android","ios","macos","windows","linux"}){
        if(!smallBuild(none,t,"Release"))return 1;
        if(smallBuild(none,t,"Debug"))return 2;
    }
    // Shared switch, per-target override wins.
    const std::string off=R"({"packaging":{"optimizeSize":false,"targets":{"android":{"optimizeSize":true}}}})";
    if(smallBuild(off,"linux","Release")||!smallBuild(off,"android","Release"))return 5;
    const std::string targetOff=R"({"packaging":{"targets":{"web":{"optimizeSize":false}}}})";
    if(smallBuild(targetOff,"web","Release")||!smallBuild(targetOff,"ios","Release"))return 6;
    if(smallBuild(R"({"packaging":{"optimizeSize":true}})","web","Debug"))return 7;
    for(const char* bad:{R"({"packaging":{"optimizeSize":1}})",R"({"packaging":{"optimizeSize":"yes"}})",
                         R"({"packaging":{"targets":{"linux":{"optimizeSize":[]}}}})"}){
        if(!rejectsSize(bad,"linux"))return 8;
    }
    // Android: one APK for 64-bit and 32-bit phones and emulators, explicit list wins and keeps its order.
    if(androidAbiFilters(none,"Release")!="'arm64-v8a', 'armeabi-v7a', 'x86_64'")return 9;
    if(androidAbiFilters(none,"Debug")!="'arm64-v8a', 'armeabi-v7a', 'x86_64'")return 10;
    const std::string both=R"({"packaging":{"targets":{"android":{"abis":["x86_64","arm64-v8a","x86_64"]}}}})";
    if(androidAbiFilters(both,"Release")!="'x86_64', 'arm64-v8a'"||androidAbiFilters(both,"Debug")!="'x86_64', 'arm64-v8a'")return 11;
    for(const char* bad:{R"({"packaging":{"targets":{"android":{"abis":[]}}}})",R"({"packaging":{"targets":{"android":{"abis":"arm64-v8a"}}}})",
                         R"({"packaging":{"targets":{"android":{"abis":["arm64"]}}}})",R"({"packaging":{"targets":{"android":{"abis":[64]}}}})"}){
        if(!rejectsAbis(bad))return 12;
    }
    std::cout<<"PASS shipped build size packaging settings\n";
}
