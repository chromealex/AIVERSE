#pragma once
// InputFlow bindings of the voxel sandbox: keyboard, mouse and gamepad. A project replaces the whole scheme with
// input/actions.json; mapping ids stay stable.
#include "engine/platform/InputFlow.h"
#include <cstdio>
#include <exception>
#include <functional>
#include <string>
namespace aiverse::voxelgame::view {
inline platform::InputFlowAsset inputReference(){
    using namespace lib::gameplay::inputflow;using K=platform::Key;using B=platform::PadButton;using A=platform::PadAxis;
    platform::InputFlowAsset asset;
    for(const char* name:{"Move","Look","LookStick"})asset.actions.push_back({name,ValueType::Axis2D});
    asset.actions.push_back({"Scroll",ValueType::Axis1D});
    for(const char* name:{"Jump","Sprint","Sneak","Break","Place","NextSlot","PreviousSlot","Debug"})asset.actions.push_back({name,ValueType::Boolean});
    for(int i=1;i<=9;++i)asset.actions.push_back({"Slot"+std::to_string(i),ValueType::Boolean});
    const auto key=[](K k){return Control{Device::Keyboard,int(k)};};
    const auto pad=[](B b){return Control{Device::GamepadButton,int(b)};};
    const auto axis=[](A a){return Control{Device::GamepadAxis,int(a)};};
    MappingContext c{"Voxel"};
    c.bind("Move",key(K::W),{Modifier::swapXY()});c.bind("Move",key(K::S),{Modifier::swapXY(),Modifier::negate()});
    c.bind("Move",key(K::A),{Modifier::negate()});c.bind("Move",key(K::D));
    c.bind("Move",axis(A::LX),{Modifier::deadZone(0.13f)});
    c.bind("Move",axis(A::LY),{Modifier::deadZone(0.13f),Modifier::swapXY(),Modifier::negate()});
    c.bind("Look",{Device::MouseAxis,0});c.bind("Look",{Device::MouseAxis,1},{Modifier::swapXY()});
    c.bind("LookStick",axis(A::RX),{Modifier::deadZone(0.13f)});
    c.bind("LookStick",axis(A::RY),{Modifier::deadZone(0.13f),Modifier::swapXY()});
    c.bind("Jump",key(K::Space));c.bind("Jump",pad(B::A));
    c.bind("Sprint",key(K::LeftShift));c.bind("Sprint",pad(B::LStick));
    c.bind("Sneak",key(K::LeftCtrl));c.bind("Sneak",pad(B::B));
    c.bind("Break",{Device::MouseButton,0});c.bind("Break",axis(A::RT),{Modifier::deadZone(0.1f)});
    c.bind("Place",{Device::MouseButton,1});c.bind("Place",axis(A::LT),{Modifier::deadZone(0.1f)});
    c.bind("Scroll",{Device::MouseWheel,1});
    c.bind("NextSlot",pad(B::RB),{},{Trigger::pressed()});c.bind("PreviousSlot",pad(B::LB),{},{Trigger::pressed()});
    c.bind("Debug",key(K::F3),{},{Trigger::pressed()});
    for(int i=0;i<9;++i)c.bind("Slot"+std::to_string(i+1),key(K(int(K::Num1)+i)),{},{Trigger::pressed()});
    std::uint64_t id=1;for(auto& m:c.mappings)m.id=id++;
    asset.contexts.push_back({std::move(c),0,true});
    return asset;
}
inline void installInput(lib::gameplay::inputflow::InputFlow& input,const std::function<bool(const std::string&,std::string&)>& read){
    namespace cfg=platform::inputflow_config;std::string error,text;
    if(!cfg::installAsset(input,inputReference(),&error))std::fprintf(stderr,"voxel input: %s\n",error.c_str());
    if(!read("input/actions.json",text))return;
    try{
        cfg::Asset asset;
        if(!cfg::readAsset(Json::parse(text),asset,&error)||!cfg::installAsset(input,asset,&error))std::fprintf(stderr,"input/actions.json ignored: %s\n",error.c_str());
    }catch(const std::exception& e){std::fprintf(stderr,"input/actions.json ignored: %s\n",e.what());}
}
}
