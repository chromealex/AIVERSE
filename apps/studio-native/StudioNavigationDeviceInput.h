#pragma once
#include "StudioNavigationProfile.h"
#include "engine/platform/EnhancedInputAdapter.h"
#include <array>
#include <cmath>

namespace aiverse::studio {
// Shared physical standard-pad adapter. The browser layout differs from the
// engine's PadButton enum after RB. Native state is normalized to this layout.
struct StudioNavigationPad {
    bool connected=false;
    std::array<double,4> axes{};
    std::array<double,17> buttons{};
    bool valid()const{
        for(auto v:axes)if(!std::isfinite(v)||std::abs(v)>1)return false;
        for(auto v:buttons)if(!std::isfinite(v)||v<0||v>1)return false;
        return true;
    }
    static constexpr std::array<int,15> index{0,1,2,3,4,5,8,9,10,11,12,13,14,15,16};
    static StudioNavigationPad fromNative(const platform::GamepadState& state){
        StudioNavigationPad p;p.connected=state.connected;
        if(!p.connected)return p;
        for(size_t i=0;i<p.axes.size();++i)p.axes[i]=state.axes[i];
        for(size_t i=0;i<index.size();++i)p.buttons[size_t(index[i])]=state.buttons[i]?1.:0.;
        p.buttons[6]=state.axis(platform::PadAxis::LT);
        p.buttons[7]=state.axis(platform::PadAxis::RT);
        return p;
    }
    void feed(nav_control::InputFlow& flow,bool& ready)const{
        using namespace nav_control;
        if(!connected||!valid()){
            flow.cancelDevices({Device::GamepadAxis,Device::GamepadButton},0);ready=false;return;
        }
        // Neutral acquisition: a controller held when a different viewport
        // owned it cannot immediately cause motion or a focus action.
        if(!ready){
            for(auto v:axes)if(std::abs(v)>.15)return;
            for(auto v:buttons)if(v>.15)return;
            ready=true;
        }
        for(int i=0;i<4;++i)flow.setControl({Device::GamepadAxis,i,0},float(axes[size_t(i)]));
        flow.setControl({Device::GamepadAxis,int(platform::PadAxis::LT),0},float(buttons[6]));
        flow.setControl({Device::GamepadAxis,int(platform::PadAxis::RT),0},float(buttons[7]));
        for(size_t i=0;i<index.size();++i)
            flow.setControl({Device::GamepadButton,int(i),0},buttons[size_t(index[i])]>.5?1.f:0.f);
    }
};
struct StudioNavigationTouch {
    enum class Phase {Begin,Move,End,Cancel};
    Phase phase=Phase::Begin;
    int64_t id=0;
    double x=0,y=0;
    bool valid()const{return id>=0&&id<=2147483647&&std::isfinite(x)&&std::isfinite(y)&&std::abs(x)<=32768&&std::abs(y)<=32768;}
    platform::Event event()const{
        using E=platform::EventType;
        platform::Event e;e.type=phase==Phase::Begin?E::TouchBegin:phase==Phase::Move?E::TouchMove:phase==Phase::End?E::TouchEnd:E::TouchCancel;
        e.touchId=id;e.x=float(x);e.y=float(y);return e;
    }
};
// One declaration of the gamepad action mappings for all editor cameras.
// Profile IDs match the existing saved PreviewControls schema.
inline void bindStudioNavigationPad(nav_control::InputContext& context){
    using namespace nav_control;
    Modifier z;z.kind=ModifierKind::Swizzle;z.swizzle={1,2,0};
    auto axis=[&](uint64_t id,const char* action,platform::PadAxis a,std::vector<Modifier> mods={}){
        mods.insert(mods.begin(),Modifier::deadZone(.15f));
        context.bind(action,{Device::GamepadAxis,int(a),0},mods);context.mappings.back().id=id;
    };
    auto button=[&](uint64_t id,const char* action,platform::PadButton b,std::vector<Modifier> mods={},std::vector<Trigger> triggers={}){
        context.bind(action,{Device::GamepadButton,int(b),0},mods,triggers);context.mappings.back().id=id;
    };
    axis(401,"PadMove",platform::PadAxis::LX);
    axis(402,"PadMove",platform::PadAxis::LY,{Modifier::negate(),z});
    button(403,"PadMove",platform::PadButton::RB,{Modifier::swapXY()});
    button(404,"PadMove",platform::PadButton::LB,{Modifier::negate(),Modifier::swapXY()});
    axis(405,"PadLook",platform::PadAxis::RX);
    axis(406,"PadLook",platform::PadAxis::RY,{Modifier::swapXY()});
    axis(407,"PadZoom",platform::PadAxis::LT);
    axis(408,"PadZoom",platform::PadAxis::RT,{Modifier::negate()});
    button(409,"PadFocus",platform::PadButton::Y,{}, {Trigger::pressed()});
}
}
