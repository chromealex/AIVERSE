// What the data of a game needs of the engine (tools/nemibuild/fledge/BuildModules.h), and the options of CMake for it.
#include "tools/nemibuild/fledge/BuildModules.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
using namespace nemi::fledge;
static bool rules(const char* json,int part){return (modulesOfRules(json)&part)!=0;}
static bool map(const char* json,int part){return (modulesOfMap(json)&part)!=0;}
static bool refused(const char* game,const ShownModules& shown){
    try{moduleOptions(game,"linux",shown);return false;}catch(const std::runtime_error&){return true;}
}
enum{Progression=32,DirectControl=64,Raid=128,Driving=256,UserScripts=512,ComputerPlayer=1024,ActorSystems=2048,
     VoxelSystems=4096,Roads=16384,View2D=32768};
// A game in a folder, read by ProjectUse.
static int folderFails(){
    namespace fs=std::filesystem;
    const fs::path root=fs::temp_directory_path()/u8"nemi_project_use_тест";
    std::error_code ec;
    const auto put=[&](const char* file,const std::string& text){
        fs::create_directories((root/file).parent_path());std::ofstream(root/file,std::ios::binary)<<text;};
    const auto fresh=[&]{fs::remove_all(root,ec);put("rules.json","{}");
        put("maps/a.json",R"({"players":[{"controller":"human"}]})");};
    const auto use=[&](const char* game="{}"){const auto at=root.generic_u8string();
        ProjectUse u(std::string(at.begin(),at.end()),game);u.target("linux");return u;};
    const auto on=[&](const char* option,const char* game="{}"){
        return use(game).modules().flags.find(std::string(option)+"=ON")!=std::string::npos;};
    fresh();
    if(auto u=use();u.engineMaterials()||u.physisFx()||u.meshPhysics()||u.roads())return 40;
    if(on("NEMI_GAME_WITH_ROADS")||on("NEMI_FBX")||on("NEMI_GAME_WITH_COMPUTER_PLAYER"))return 41;
    // What is made by a build, or belongs to a tool, does not count.
    put("Builds/x.json","engine/materials/ physis");put("node_modules/a/y.fbx","");
    put("native/c.cpp","engine/materials/");
    if(auto u=use();u.engineMaterials()||u.physisFx())return 42;
    if(on("NEMI_FBX")||on("NEMI_GAME_WITH_ROADS"))return 43;
    put("native/c.cpp","// physis");put("ui/x.rml","engine/materials/a.png");put("b.json",R"({"k":"box3dMesh"})");
    if(auto u=use();!u.engineMaterials()||!u.physisFx()||!u.meshPhysics())return 44;
    fresh();put("m/tank.FBX","");put("m/car.obj","");
    std::string glb("glTF\2\0\0\0\24\0\0\0",12);glb.resize(20);put("m/car.obj.glb",glb);
    if(!on("NEMI_FBX")||on("NEMI_OBJ"))return 45;
    glb[8]=21;put("m/car.obj.glb",glb);
    if(!on("NEMI_OBJ"))return 46;
    // Rules in several files; a file that is missing leaves everything in.
    fresh();put("rules.json",R"({"include":"rules/roads.json"})");put("rules/roads.json",R"({"roadTypes":{}})");
    if(!use().roads()||on("NEMI_GAME_WITH_RAID"))return 47;
    fs::remove(root/"rules/roads.json");
    if(!use().roads()||!on("NEMI_GAME_WITH_RAID"))return 48;
    fresh();put("maps/deep/b.json",R"({"players":[{"controller":"human"}],"roadNetwork":{}})");
    if(!use().roads()||!on("NEMI_GAME_WITH_ROADS"))return 49;
    try{(void)use(R"({"packaging":{"engineModules":["zz"]}})").modules();return 50;}catch(const std::runtime_error&){}
    fs::remove_all(root,ec);
    return 0;
}
int main(){
    for(const char* json:{"{}",R"({"progression":null})",R"({"topDown":{}})"})
        if(rules(json,Progression))return 1;
    for(const char* json:{R"({"progression":{}})",R"({"progression":{"enabled":false}})",
                         R"({"progression":false})",R"({"progression":[]})"})
        if(!rules(json,Progression))return 2;
    if(!map(R"({"rules":{"progression":{}}})",Progression))return 3;
    for(const char* json:{"{}",R"({"players":[]})",R"({"players":[{}]})",
                          R"({"players":[{"controller":"computer"}]})",
                          R"({"players":[{"controller":"unknown"}]})",
                          R"({"players":[{"controller":"human"}],"generate":{}})",
                          R"({"players":[{"controller":"human"}],"world":{"bodies":[{"generate":{}}]}})"})
        if(!map(json,ComputerPlayer))return 4;
    if(map(R"({"players":[{"controller":"human"},{"controller":"empty"}]})",ComputerPlayer))return 5;
    for(const char* json:{"{}",R"({"players":[{"controller":"human"}],"tiles":[]})"})
        if(map(json,ActorSystems))return 6;
    for(const char* json:{"null",R"({"colliders":[],"spawns":[]})",R"({"spawns":[]})",
                          R"({"colliders":false})",R"({"generate":{}})",
                          R"({"world":{"bodies":[{"generate":{}}]}})"})
        if(!map(json,ActorSystems))return 7;
    for(const char* json:{"{}",R"({"voxelGame":null})",R"({"progression":{}})"})
        if(rules(json,VoxelSystems))return 8;
    for(const char* json:{"null",R"({"voxelGame":{}})",R"({"voxelGame":{"enabled":false}})",
                          R"({"voxelGame":false})",R"({"voxelGame":[]})"})
        if(!rules(json,VoxelSystems))return 9;
    for(const char* json:{"{}",R"({"topDown":null})",R"({"progression":{}})"})
        if(rules(json,DirectControl))return 10;
    for(const char* json:{"null",R"({"topDown":{}})",R"({"topDown":false})",R"({"topDown":[]})"})
        if(!rules(json,DirectControl))return 11;
    for(const char* json:{"{}",R"({"scripts":[],"viewScripts":[],"commands":{},"$scriptSources":{}})",R"({"waves":[{"tick":1}],"triggers":[{"actions":[{"type":"win"}]}]})"})
        if(map(json,UserScripts))return 12;
    for(const char* json:{"null",R"({"scripts":["scripts/main.lua"]})",R"({"scripts":false})",
                         R"({"viewScripts":["scripts/ui.lua"]})",R"({"$scriptSources":{"scripts/std/victory.lua":"..."}})",
                         R"({"commands":{"use":{"native":"n"}}})",R"({"nativeModules":["n"]})",
                         R"({"rules":{"abilities":[{"effects":[{"type":"script"}]}]}})",
                         R"({"triggers":[{"actions":[{"type":"script","fn":"event"}]}]})",
                         R"({"raid":{"points":[{"fn":"veto"}]}})"})
        if(!map(json,UserScripts))return 13;
    for(const char* json:{"{}",R"({"raid":null,"items":[]})",R"({"inventory":{}})"})
        if(rules(json,Raid)||map(json,Raid))return 14;
    for(const char* json:{"null",R"({"raid":{}})",R"({"raid":false})",R"({"raid":[]})"})
        if(!rules(json,Raid)||!map(json,Raid))return 15;
    for(const char* json:{R"({"generate":{}})",R"({"world":{"bodies":[{"generate":{}}]}})"})
        if(!map(json,Raid))return 16;
    for(const char* json:{"{}",R"({"driving":null})",R"({"roadNetwork":{},"decks":[],"surfaces":[]})",R"({"vehicles":{},"vehicleTypes":{}})"})
        if(rules(json,Driving)||map(json,Driving))return 17;
    for(const char* json:{"null",R"({"driving":{}})",R"({"driving":false})",R"({"traffic":{}})",R"({"race":{}})"})
        if(!rules(json,Driving)||!map(json,Driving))return 18;
    for(const char* json:{R"({"race":null})",R"({"generate":{}})",R"({"world":{"bodies":[{"generate":{}}]}})"})
        if(!map(json,Driving))return 19;
    for(const char* json:{"{}",R"({"rules":{"roadNetwork":{}}})",R"({"roadNetwork":null,"tiles":{}})"})
        if(map(json,Roads))return 20;
    for(const char* json:{"null",R"({"roadNetwork":{}})",R"({"roadNetwork":[]})",R"({"generate":{}})",
                          R"({"world":{"bodies":[{"generate":{}}]}})"})
        if(!map(json,Roads))return 21;
    for(const char* json:{"{}",R"({"types":{"tank":{"view":{"model":"tank.glb"}}}})",R"({"types":{"a":{"sprite":null}}})"})
        if(rules(json,View2D))return 22;
    for(const char* json:{"null",R"({"types":[]})",R"({"types":{"a":{"sprite":{"sheet":"a.png"}}}})",
                          R"({"types":{"a":{"view":{"sprite":{}}}}})",R"({"types":{"a":{"sprite":false}}})"})
        if(!rules(json,View2D))return 23;
    for(const char* json:{"{}",R"({"tiles":null,"roadNetwork":{}})"})
        if(map(json,View2D))return 24;
    for(const char* json:{"null",R"({"tiles":{"tileset":"t.json"}})",R"({"tiles":[]})",R"({"generate":{}})",
                          R"({"world":{"bodies":[{"generate":{}}]}})"})
        if(!map(json,View2D))return 25;
    if(modulesOfRules("{")!=kUnknownModules||modulesOfMap("")!=kUnknownModules||!namesFx(R"([{"fx":["a"]}])")||namesFx(R"({"fx":{}})"))return 26;
    const auto options=moduleOptions(R"({"graphics":{"linux":"vulkan"}})","linux",{Raid,1,0,0,0,0,0});
    for(const char* on:{"NEMI_VULKAN=ON","NEMI_CLIENT_WITH_FX=ON","NEMI_GAME_WITH_RAID=ON","NEMI_GAME_WITH_2D_VIEW=OFF","NEMI_OBJ=OFF"})
        if(options.flags.find(on)==std::string::npos)return 27;
    if(moduleOptions(R"({"graphics":{"windows":"vulkan"}})","linux",{}).flags.find("NEMI_VULKAN=OFF")==std::string::npos||
       moduleOptions(R"({"graphics":"vulkan"})","web",{}).flags.find("NEMI_VULKAN=OFF")==std::string::npos)return 28;
    if(!refused(R"({"packaging":{"engineModules":["bogus"]}})",{})||!refused(R"({"packaging":{"engineModules":[]}})",{1})||
       !refused(R"({"packaging":{"engineModules":[]},"spine":{"a":1}})",{})||refused(R"({"packaging":{"engineModules":["traffic"]}})",{1}))return 29;
    if(modulesAsked(R"({"packaging":{"engineModules":["all"]}})","web")!=ModuleList::All||modulesAsked("{}","web")!=ModuleList::Automatic)return 30;
    if(const int at=folderFails())return at;
    std::cout<<"PASS progression, built-in computer player, actor, voxel, direct-control, user-script, raid, driving, roads and 2d-view module evidence\n";
}
