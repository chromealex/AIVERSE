#pragma once
#include "engine/platform/EnhancedInputConfig.h"
#include <array>
#include <set>

namespace aiverse::studio {
namespace nav_profile = aiverse::platform::enhanced_config;
namespace nav_control = aiverse::lib::gameplay::inputflow;

// Shared editor navigation preferences. Persisted in the existing InputFlow
// version-1 profile; these are validated groups of compatible physical controls.
struct StudioNavigationDevices {
    bool swapMouse=false,swapSticks=false,swapTriggers=false;
    // Up, Down, Focus; engine PadButton enum, not browser indices.
    std::array<int,3> padButtons{int(platform::PadButton::RB),int(platform::PadButton::LB),int(platform::PadButton::Y)};
    bool operator==(const StudioNavigationDevices&)const=default;
    int lookButton()const{return swapMouse?2:1;}
    int panButton()const{return swapMouse?1:2;}
    bool valid()const{
        std::set<int> unique;
        for(int b:padButtons)if(b<0||b>=int(platform::PadButton::Count)||!unique.insert(b).second)return false;
        return true;
    }
    void appendProfile(nav_profile::Profile& p)const{
        using namespace nav_control;
        auto add=[&](uint64_t id,Device device,int code){p.rebindings.push_back({"PreviewControls",id,{device,code,0}});};
        if(swapMouse){add(5,Device::MouseButton,2);add(6,Device::MouseButton,1);}
        if(swapSticks){
            add(401,Device::GamepadAxis,2);add(402,Device::GamepadAxis,3);
            add(405,Device::GamepadAxis,0);add(406,Device::GamepadAxis,1);
        }
        if(swapTriggers){add(407,Device::GamepadAxis,5);add(408,Device::GamepadAxis,4);}
        constexpr std::array<uint64_t,3> ids{403,404,409};
        const StudioNavigationDevices defaults;
        for(size_t i=0;i<ids.size();++i)if(padButtons[i]!=defaults.padButtons[i])add(ids[i],Device::GamepadButton,padButtons[i]);
    }
};

// Decodes the persisted device rows as atomic groups. Partial swaps and
// duplicate physical buttons are invalid rather than silently shadowing.
struct StudioNavigationDeviceDecoder {
    std::array<int,2> mouse{1,2};
    std::array<int,4> sticks{0,1,2,3};
    std::array<int,2> triggers{4,5};
    StudioNavigationDevices devices;
    bool add(const nav_profile::Rebind& r){
        using namespace nav_control;
        if(r.context!="PreviewControls"||r.control.deviceIndex!=0)return false;
        const auto id=r.mappingId;const int code=r.control.code;
        if(id==5||id==6){
            if(r.control.device!=Device::MouseButton||(code!=1&&code!=2))return false;
            mouse[id==5?0:1]=code;return true;
        }
        constexpr std::array<uint64_t,4> stickIds{401,402,405,406};
        for(size_t i=0;i<stickIds.size();++i)if(id==stickIds[i]){
            if(r.control.device!=Device::GamepadAxis||code<0||code>3)return false;
            sticks[i]=code;return true;
        }
        if(id==407||id==408){
            if(r.control.device!=Device::GamepadAxis||(code!=4&&code!=5))return false;
            triggers[id==407?0:1]=code;return true;
        }
        constexpr std::array<uint64_t,3> buttonIds{403,404,409};
        for(size_t i=0;i<buttonIds.size();++i)if(id==buttonIds[i]){
            if(r.control.device!=Device::GamepadButton||code<0||code>=int(platform::PadButton::Count))return false;
            devices.padButtons[i]=code;return true;
        }
        return false;
    }
    bool finish(){
        if(mouse!=std::array{1,2}&&mouse!=std::array{2,1})return false;
        if(sticks!=std::array{0,1,2,3}&&sticks!=std::array{2,3,0,1})return false;
        if(triggers!=std::array{4,5}&&triggers!=std::array{5,4})return false;
        devices.swapMouse=mouse[0]==2;devices.swapSticks=sticks[0]==2;devices.swapTriggers=triggers[0]==5;
        return devices.valid();
    }
};
}
