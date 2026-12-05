#pragma once
#include "engine/platform/input/InputFlowCore.h"
#include "engine/platform/Platform.h"
#include <cmath>
#include <stdexcept>
namespace aiverse::studio {
namespace edit_input=aiverse::lib::gameplay::inputflow;

// Persistent primary-pointer InputFlow context. Geometry and authored-tool
// priority stay in StudioHost, not in OS/DOM adapters or the gameplay world.
class StudioSceneEditInput {
public:
    enum class Phase {Idle,Begin,Update,End};
    struct Result {
        Phase phase=Phase::Idle;
        bool edit=false,click=false,drag=false,shift=false,toggle=false,invert=false;
        const char* selectionMode()const{return toggle?"toggle":shift?"add":"replace";}
    };
    StudioSceneEditInput(){
        using namespace edit_input;
        for(auto name:{"Primary","EditPress","PrimaryRelease","Alt","Shift","Command","Ctrl"})
            if(!flow_.defineAction({name,ValueType::Boolean}))throw std::logic_error("Scene edit action");
        InputContext context{"SceneEdit"};
        context.bind("Primary",{Device::MouseButton,0},{},{},false);
        context.bind("EditPress",{Device::MouseButton,0},{},{Trigger::pressed(),Trigger::notChord("Alt")},false);
        context.bind("PrimaryRelease",{Device::MouseButton,0},{},{Trigger::released()},false);
        context.bind("Alt",{Device::Keyboard,int(platform::Key::LeftAlt)},{},{},false);
        context.bind("Shift",{Device::Keyboard,int(platform::Key::LeftShift)},{},{},false);
        context.bind("Command",{Device::Keyboard,int(platform::Key::LeftSuper)},{},{},false);
        context.bind("Ctrl",{Device::Keyboard,int(platform::Key::LeftCtrl)},{},{},false);
        if(!flow_.registerContext(std::move(context)))throw std::logic_error("Scene edit context");
        flow_.activateContext("SceneEdit");
    }
    void cancel(){flow_.cancelAll();held_=false;edit_=false;drag_=false;}
    bool held()const{return held_;}
    Result sample(int physicalPhase,double x,double y,bool alt,bool shift,bool command,bool ctrl){
        using namespace edit_input;
        if(physicalPhase<0||physicalPhase>2||!std::isfinite(x)||!std::isfinite(y))
            throw std::invalid_argument("Invalid Scene primary sample");
        if(physicalPhase==0&&held_)return {};
        if(physicalPhase!=0&&!held_)return {};
        auto key=[&](platform::Key k,bool v){flow_.setControl({Device::Keyboard,int(k)},v?1.f:0.f);};
        key(platform::Key::LeftAlt,alt);key(platform::Key::LeftShift,shift);
        key(platform::Key::LeftSuper,command);key(platform::Key::LeftCtrl,ctrl);
        flow_.setControl({Device::MouseButton,0},physicalPhase==2?0.f:1.f);
        Result out;
        bool started=false,ended=false,editPress=false;
        for(const auto& e:flow_.update(0)){
            if(e.action=="Primary"&&e.phase==edit_input::Phase::Started)started=true;
            if(e.action=="PrimaryRelease"&&e.phase==edit_input::Phase::Triggered)ended=true;
            if(e.action=="EditPress"&&e.phase==edit_input::Phase::Triggered)editPress=true;
        }
        out.shift=active("Shift");out.toggle=active("Command");out.invert=out.toggle||active("Ctrl");
        if(started&&physicalPhase==0){
            held_=true;edit_=editPress;drag_=false;x_=x;y_=y;
            out.phase=Phase::Begin;out.edit=edit_;return out;
        }
        if(!held_)return out;
        drag_=drag_||std::hypot(x-x_,y-y_)>=5.;
        out.edit=edit_;out.drag=drag_;
        if(ended&&physicalPhase==2){
            out.phase=Phase::End;out.click=edit_&&!drag_&&!active("Alt");
            held_=false;edit_=false;drag_=false;
        }else if(physicalPhase==1&&active("Primary"))out.phase=Phase::Update;
        return out;
    }
private:
    edit_input::InputFlow flow_;
    bool held_=false,edit_=false,drag_=false;
    double x_=0,y_=0;
    bool active(const char* n)const{auto* s=flow_.state(n);return s&&s->active&&s->value.actuated();}
};
}
