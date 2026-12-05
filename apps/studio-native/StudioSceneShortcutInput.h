#pragma once
#include "engine/platform/input/InputFlowCore.h"
#include "engine/platform/Platform.h"
#include <stdexcept>
#include <array>
#include <utility>
namespace aiverse::studio {
namespace shortcut_input=aiverse::lib::gameplay::inputflow;

// Snapshot-based shortcut resolver. Shells forward physical keys and modifiers;
// action precedence is defined here, not in OS or DOM handlers.
class StudioSceneShortcutInput {
public:
    using Key=platform::Key;
    enum class Action {None,Cancel,Delete,Duplicate,Hand,Move,Rotate,Scale,PivotOn,PivotOff,BrushSmaller,BrushLarger,BrushDisarm};
    struct Sample {
        Key key=Key::Unknown;
        bool down=true,shift=false,ctrl=false,alt=false,command=false;
        bool fly=false,brush=false,captured=false,focusKey=false,repeat=false;
    };
    StudioSceneShortcutInput(){
        using namespace shortcut_input;
        for(auto n:{"Shift","Ctrl","Alt","Command","Fly","Brush","Captured","FocusKey",
                    "Cancel","Delete","Duplicate","Hand","Move","Rotate","Scale","Pivot",
                    "BrushSmaller","BrushLarger","BrushDisarm"})
            if(!flow_.defineAction({n,ValueType::Boolean}))throw std::logic_error("Scene shortcut action");
        InputContext base{"SceneShortcuts"};
        auto level=[&](const char* n,Key key){base.bind(n,{Device::Keyboard,int(key)},{},{},false);};
        level("Shift",Key::LeftShift);level("Ctrl",Key::LeftCtrl);
        level("Alt",Key::LeftAlt);level("Command",Key::LeftSuper);
        // Reserved virtual controls inside this local context. No global
        // physical bindings or gameplay state is modified.
        for(int i=0;i<4;++i)base.bind(std::array<const char*,4>{"Fly","Brush","Captured","FocusKey"}[i],
            {Device::Keyboard,10000+i},{},{},false);
        const std::vector<Trigger> plain{Trigger::notChord("Ctrl"),Trigger::notChord("Alt"),Trigger::notChord("Command")};
        auto idle=plain;idle.push_back(Trigger::notChord("Captured"));
        auto tool=idle;tool.push_back(Trigger::notChord("Fly"));tool.push_back(Trigger::notChord("FocusKey"));tool.push_back(Trigger::notChord("Shift"));
        base.bind("Cancel",{Device::Keyboard,int(Key::Escape)},{},{},false);
        base.bind("Delete",{Device::Keyboard,int(Key::Delete)},{},idle);
        base.bind("Duplicate",{Device::Keyboard,int(Key::D)},{},{Trigger::chord("Command"),Trigger::notChord("Alt"),Trigger::notChord("Shift"),Trigger::notChord("Captured")});
        base.bind("Hand",{Device::Keyboard,int(Key::Q)},{},tool);
        base.bind("Move",{Device::Keyboard,int(Key::W)},{},tool);
        base.bind("Rotate",{Device::Keyboard,int(Key::E)},{},tool);
        base.bind("Scale",{Device::Keyboard,int(Key::R)},{},tool);
        auto pivot=plain;pivot.push_back(Trigger::notChord("Fly"));pivot.push_back(Trigger::notChord("Shift"));pivot.push_back(Trigger::notChord("FocusKey"));
        base.bind("Pivot",{Device::Keyboard,int(Key::V)},{},pivot);
        auto brush=idle;brush.push_back(Trigger::chord("Brush"));
        base.bind("BrushSmaller",{Device::Keyboard,int(Key::LeftBracket)},{},brush);
        base.bind("BrushLarger",{Device::Keyboard,int(Key::RightBracket)},{},brush);
        base.bind("BrushDisarm",{Device::Keyboard,int(Key::Escape)},{},brush,false);
        if(!flow_.registerContext(std::move(base)))throw std::logic_error("Scene shortcut context");
        flow_.activateContext("SceneShortcuts");
    }
    void cancel(){flow_.cancelAll();pivot_=false;}
    Action resolve(const Sample& s){
        using namespace shortcut_input;
        // Hold-to-snap release is unconditional, even after modifier changes.
        if(!s.down){if(s.key==Key::V&&pivot_){pivot_=false;return Action::PivotOff;}return Action::None;}
        flow_.cancelAll();
        auto level=[&](Key k,bool v){flow_.setControl({Device::Keyboard,int(k)},v?1.f:0.f);};
        level(Key::LeftShift,s.shift);level(Key::LeftCtrl,s.ctrl);level(Key::LeftAlt,s.alt);level(Key::LeftSuper,s.command);
        for(int i=0;i<4;++i)flow_.setControl({Device::Keyboard,10000+i},std::array<bool,4>{s.fly,s.brush,s.captured,s.focusKey}[i]?1.f:0.f);
        if(s.key!=Key::Unknown)level(s.key,true);
        flow_.update(0);
        auto active=[&](const char* name){const auto* v=flow_.state(name);return v&&v->active&&v->value.actuated();};
        if(active("Cancel"))return s.repeat?Action::None:active("BrushDisarm")?Action::BrushDisarm:Action::Cancel;
        if(active("Pivot")){if(pivot_)return Action::None;pivot_=true;return Action::PivotOn;}
        if(active("BrushSmaller"))return Action::BrushSmaller;
        if(active("BrushLarger"))return Action::BrushLarger;
        if(s.repeat)return Action::None; // never repeat destructive edits or tool changes
        for(const auto& [name,a]:std::initializer_list<std::pair<const char*,Action>>{
            {"Delete",Action::Delete},{"Duplicate",Action::Duplicate},{"Hand",Action::Hand},{"Move",Action::Move},
            {"Rotate",Action::Rotate},{"Scale",Action::Scale}})
            if(active(name))return a;
        return Action::None;
    }
private:
    shortcut_input::InputFlow flow_;
    bool pivot_=false;
};
}
