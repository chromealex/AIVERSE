#pragma once
#include "engine/platform/input/InputFlowCore.h"
#include "engine/platform/Platform.h"
#include "engine/platform/EnhancedInputConfig.h"
#include "StudioNavigationProfile.h"
#include "StudioNavigationDeviceInput.h"
#include <array>
#include <algorithm>
#include <cmath>
#include <stdexcept>
namespace aiverse::studio {
namespace scene_input = aiverse::lib::gameplay::inputflow;

// Resolve physical camera navigation only. Authored tool capture, picking,
// undo and gizmo operations remain with StudioHost. Camera math stays in StudioScene.
class StudioSceneNavigationInput {
public:
    using Key=platform::Key;
    static constexpr std::array<Key,7> keyboardDefaults{Key::W,Key::S,Key::A,Key::D,Key::E,Key::Q,Key::F};
    static constexpr std::array<uint64_t,7> keyboardIds{101,102,103,104,105,106,107};
    struct Sample {
        unsigned buttons=0; // platform bit order: left=1, right=2, middle=4
        bool alt=false,command=false,ctrl=false,shift=false;
        bool hand=false,globe=false;
        std::array<bool,size_t(Key::Count)> keys{};
        float dx=0,dy=0,wheel=0,step=0;
        bool webWheel=false,webTick=false;
        float elapsedMs=0;
    };
    struct Actions {
        scene_input::Value pan,orbit,look,move;
        float zoom=0;
        bool focus=false,frameAll=false,reset=false,speedChanged=false;
        bool handled()const{return pan.actuated()||orbit.actuated()||look.actuated()||move.actuated()||
            zoom!=0||focus||frameAll||reset||speedChanged;}
    };
    StudioSceneNavigationInput():deviceAdapter_(deviceFlow_){
        initDeviceFlow();
        using namespace scene_input;
        for(auto n:{"Left","Right","Middle","Alt","Command","Ctrl","Shift","Focus","FrameAll","Reset"})define({n,ValueType::Boolean});
        for(auto n:{"Pan","Orbit","Look"})define({n,ValueType::Axis2D});
        define({"Zoom",ValueType::Axis1D});define({"FlySpeed",ValueType::Axis1D});
        define({"Move",ValueType::Axis3D});
        InputContext base{"SceneCommon"};
        auto btn=[&](const char* n,int code){base.bind(n,{Device::MouseButton,code},{},{},false);base.mappings.back().id=uint64_t(code+1);};
        auto key=[&](const char* n,Key code){base.bind(n,{Device::Keyboard,int(code)},{},{},false);};
        btn("Left",0);btn("Right",1);btn("Middle",2);
        key("Alt",Key::LeftAlt);key("Ctrl",Key::LeftCtrl);key("Command",Key::LeftSuper);key("Shift",Key::LeftShift);
        const std::vector<Trigger> plain{Trigger::notChord("Alt"),Trigger::notChord("Ctrl"),Trigger::notChord("Command")};
        auto gates=plain;gates.push_back(Trigger::notChord("Right"));gates.push_back(Trigger::notChord("Shift"));
        base.bind("Focus",{Device::Keyboard,int(Key::F)},{},gates);base.mappings.back().id=107;
        gates=plain;gates.push_back(Trigger::chord("Shift"));
        base.bind("FrameAll",{Device::Keyboard,int(Key::F)},{},gates);base.mappings.back().id=108;
        base.bind("Reset",{Device::Keyboard,int(Key::Home)},{},plain);
        Modifier z;z.kind=ModifierKind::Swizzle;z.swizzle={1,2,0};
        auto fly=plain;fly.push_back(Trigger::chord("Right"));
        auto move=[&](Key k,std::vector<Modifier> mods,std::vector<Trigger> conditions){base.bind("Move",{Device::Keyboard,int(k)},mods,conditions);};
        move(Key::Right,{},plain);move(Key::Left,{Modifier::negate()},plain);
        move(Key::Up,{z},plain);move(Key::Down,{Modifier::negate(),z},plain);
        move(Key::D,{},fly);base.mappings.back().id=104;move(Key::A,{Modifier::negate()},fly);base.mappings.back().id=103;
        move(Key::E,{Modifier::swapXY()},fly);base.mappings.back().id=105;move(Key::Q,{Modifier::negate(),Modifier::swapXY()},fly);base.mappings.back().id=106;
        move(Key::W,{z},fly);base.mappings.back().id=101;move(Key::S,{Modifier::negate(),z},fly);base.mappings.back().id=102;
        base.bind("Zoom",{Device::MouseWheel,1});
        // Reserve stable IDs for the fixed, non-remappable mappings too.
        uint64_t fixed=4;for(auto& mapping:base.mappings)if(!mapping.id)mapping.id=fixed++;
        install(std::move(base));
        InputContext webWheel{"SceneWebWheel"};
        webWheel.bind("FlySpeed",{Device::MouseWheel,1},{},{Trigger::chord("Right"),Trigger::notChord("Alt")});
        install(std::move(webWheel));
        for(const auto* name:{"SceneMap","SceneHand","SceneGlobe"}){
            InputContext ctx{name};
            auto axes=[&](const char* action,std::vector<Trigger> conditions){
                ctx.bind(action,{Device::MouseAxis,0},{},conditions,false);
                ctx.bind(action,{Device::MouseAxis,1},{Modifier::swapXY()},conditions,false);
            };
            const bool globe=std::string(name)=="SceneGlobe";
            const bool hand=std::string(name)=="SceneHand";
            axes(globe?"Orbit":"Look",{Trigger::chord("Right"),Trigger::notChord("Alt")});
            // Alt+RMB: sum axes, same sensitivity as existing Scene camera.
            for(int axis=0;axis<2;++axis)ctx.bind("Zoom",{Device::MouseAxis,axis},{Modifier::scale(.6f)},
                {Trigger::chord("Right"),Trigger::chord("Alt")},false);
            if(!globe)axes("Pan",{Trigger::chord("Middle")});
            if(globe)axes("Orbit",{Trigger::chord("Left")});
            else{
                axes("Orbit",{Trigger::chord("Left"),Trigger::chord("Alt"),Trigger::notChord("Command")});
                axes("Pan",{Trigger::chord("Left"),Trigger::chord("Alt"),Trigger::chord("Command")});
                if(hand)axes("Pan",{Trigger::chord("Left"),Trigger::notChord("Alt")});
            }
            install(std::move(ctx));
        }
    }
    const std::array<Key,7>& keyboardBindings()const{return keys_;}
    const StudioNavigationDevices& deviceBindings()const{return devices_;}
    bool applyKeyboardBindings(const std::array<Key,7>& keys){return applyNavigationBindings(keys,devices_);}
    bool applyNavigationBindings(const std::array<Key,7>& keys,const StudioNavigationDevices& devices){
        using namespace scene_input;
        if(!devices.valid())return false;
        std::set<Key> unique;
        for(auto key:keys)if(key<Key::A||key>Key::Z||!unique.insert(key).second)return false;
        // A single saved navigation profile supplies both consumers. Scene
        // maps its own context IDs; Shift+Focus follows the same key.
        platform::enhanced_config::Profile profile;
        for(size_t i=0;i<keys.size();++i)
            profile.rebindings.push_back({"SceneCommon",keyboardIds[i],{Device::Keyboard,int(keys[i]),0}});
        profile.rebindings.push_back({"SceneCommon",108,{Device::Keyboard,int(keys[6]),0}});
        profile.rebindings.push_back({"SceneCommon",2,{Device::MouseButton,devices.lookButton(),0}});
        profile.rebindings.push_back({"SceneCommon",3,{Device::MouseButton,devices.panButton(),0}});
        auto staged=StudioSceneNavigationInput{}.flow_;
        if(!platform::enhanced_config::applyProfile(staged,profile))return false;
        nav_profile::Profile deviceProfile;devices.appendProfile(deviceProfile);
        nav_profile::Profile padProfile;
        for(auto r:deviceProfile.rebindings)if(r.mappingId>=401&&r.mappingId<=409){
            r.context="SceneDevices";padProfile.rebindings.push_back(std::move(r));
        }
        StudioSceneNavigationInput defaults;
        auto deviceStaged=std::move(defaults.deviceFlow_);
        if(!nav_profile::applyProfile(deviceStaged,padProfile))return false;
        cancelMotion();
        flow_=std::move(staged);deviceFlow_=std::move(deviceStaged);keys_=keys;devices_=devices;return true;
    }
    float flySpeed()const{return flySpeed_;}
    void cancelMotion(){heldMs_=0;flow_.cancelAll();cancelDevices();}
    void cancelDevices(){
        deviceAdapter_.focusLost();contacts_.clear();padReady_=false;
    }
    void cancelPad(){StudioNavigationPad{}.feed(deviceFlow_,padReady_);}
    bool touchActive()const{return !contacts_.empty();}
    Actions resolveTouch(const StudioNavigationTouch& t,bool ortho,bool globe){
        using namespace scene_input;
        Actions out;
        if(!t.valid())throw std::invalid_argument("Invalid Scene touch");
        using P=StudioNavigationTouch::Phase;
        if(t.phase==P::Cancel){deviceAdapter_.cancelTouch();contacts_.clear();return out;}
        if(t.phase==P::Begin){
            if(contacts_.size()>=2||!contacts_.insert(t.id).second)return out;
            // Retire pad acquisition even if it is not sampled during touch.
            if(contacts_.size()==1){cancelPad();heldMs_=0;}
        }else if(!contacts_.contains(t.id))return out;
        deviceAdapter_.onEvent(t.event());
        if(t.phase==P::End)contacts_.erase(t.id);
        deviceFlow_.update(0);
        // Joining/leaving a gesture only changes the baseline, never the camera.
        if(t.phase!=P::Move)return out;
        const auto single=deviceValue("TouchSingle"),centroid=deviceValue("TouchPan");
        if(globe){out.orbit=single;out.orbit+=centroid;}
        else if(ortho){out.pan=single;out.pan+=centroid;}
        else{out.orbit=single;out.pan=centroid;}
        out.zoom=std::clamp(deviceValue("TouchZoom").x*.12f,-1000.f,1000.f);
        return out;
    }
    // AppKit provides an already-normalized magnification delta rather than
    // absolute contact coordinates; route that physical gesture via InputFlow.
    Actions resolveMagnify(double magnification){
        if(!std::isfinite(magnification)||std::abs(magnification)>2)
            throw std::invalid_argument("Invalid Scene magnification");
        Actions out;
        if(touchActive())return out;
        deviceFlow_.addDelta({scene_input::Device::Touch,7,0},float(magnification));
        deviceFlow_.update(0);
        out.zoom=deviceValue("TrackpadMagnify").x*28.f;
        return out;
    }
    Actions resolvePad(const StudioNavigationPad& p,float seconds,bool globe){
        using namespace scene_input;
        if(!p.valid()||!std::isfinite(seconds)||seconds<0||seconds>.1f)
            throw std::invalid_argument("Invalid Scene gamepad sample");
        // Require fresh neutral acquisition after the touch owner releases.
        if(touchActive()){cancelPad();return {};}
        p.feed(deviceFlow_,padReady_);
        bool focus=false;
        for(const auto& e:deviceFlow_.update(seconds))
            if(e.action=="PadFocus"&&e.phase==Phase::Triggered)focus=true;
        Actions out;
        if(!p.connected||!padReady_||touchActive())return out;
        const auto padMove=deviceValue("PadMove"),padLook=deviceValue("PadLook");
        if(!globe){out.move=padMove;out.move.x*=seconds*30;out.move.y*=seconds*30;out.move.z*=seconds*30;}
        auto look=padLook;look.x*=seconds*300;look.y*=-seconds*300;
        if(globe)out.orbit=look;else out.look=look;
        out.zoom=-deviceValue("PadZoom").x*seconds*20;
        out.focus=focus&&!globe;
        return out;
    }
    Actions resolve(const Sample& s){
        using namespace scene_input;
        if(touchActive()){heldMs_=0;return {};}
        // A sample is a complete physical snapshot. No held state leaks between
        // native pointer/key events and web ticks; timed gestures are owned elsewhere.
        flow_.cancelAll();flow_.clearContexts();
        flow_.activateContext("SceneCommon");
        flow_.activateContext(s.globe?"SceneGlobe":s.hand?"SceneHand":"SceneMap");
        if(s.webWheel)flow_.activateContext("SceneWebWheel",10);
        for(size_t i=1;i<s.keys.size();++i)if(s.keys[i])flow_.setControl({Device::Keyboard,int(i)},1);
        for(int i=0;i<3;++i)if(s.buttons&(1u<<i))flow_.setControl({Device::MouseButton,i},1);
        if(s.alt)flow_.setControl({Device::Keyboard,int(Key::LeftAlt)},1);
        if(s.ctrl)flow_.setControl({Device::Keyboard,int(Key::LeftCtrl)},1);
        if(s.command)flow_.setControl({Device::Keyboard,int(Key::LeftSuper)},1);
        if(s.shift)flow_.setControl({Device::Keyboard,int(Key::LeftShift)},1);
        flow_.addDelta({Device::MouseAxis,0},s.dx);flow_.addDelta({Device::MouseAxis,1},s.dy);
        flow_.addDelta({Device::MouseWheel,1},s.wheel);
        flow_.update(0);
        auto move=value("Move");
        float step=s.step;
        if(s.webTick){
            if(move.actuated())heldMs_=std::min(2000.f,heldMs_+s.elapsedMs);
            else heldMs_=0;
            step=std::min(3.f,s.elapsedMs/33.333f)*flySpeed_*(1.f+heldMs_/1000.f);
        }
        const float scale=step*(value("Shift").actuated()?3.f:1.f);
        move.x=std::clamp(move.x*scale,-50.f,50.f);move.y=std::clamp(move.y*scale,-50.f,50.f);move.z=std::clamp(move.z*scale,-50.f,50.f);
        const auto speed=value("FlySpeed");
        if(speed.actuated()){
            const float steps=std::clamp(-speed.x/100.f,-10.f,10.f);
            flySpeed_=std::clamp(std::round(flySpeed_*std::pow(1.25f,steps)*1000.f)/1000.f,.05f,20.f);
        }
        const float zoom=std::clamp(value("Zoom").x*(s.webWheel?(s.ctrl?-.6f:-.12f):1.f),-1000.f,1000.f);
        return {value("Pan"),value("Orbit"),value("Look"),move,zoom,
            !s.webTick&&value("Focus").actuated(),!s.webTick&&value("FrameAll").actuated(),!s.webTick&&value("Reset").actuated(),speed.actuated()};
    }
private:
    scene_input::InputFlow flow_,deviceFlow_;
    platform::InputFlowAdapter deviceAdapter_;
    std::set<int64_t> contacts_;
    bool padReady_=false;
    void initDeviceFlow(){
        using namespace scene_input;
        auto def=[&](InputAction a){if(!deviceFlow_.defineAction(std::move(a)))throw std::logic_error("Scene device action");};
        for(auto n:{"Finger0","Finger1","PadFocus"})def({n,ValueType::Boolean});
        for(auto n:{"TouchSingle","TouchPan","PadLook"})def({n,ValueType::Axis2D});
        def({"TouchZoom",ValueType::Axis1D});def({"TrackpadMagnify",ValueType::Axis1D});def({"PadZoom",ValueType::Axis1D});
        def({"PadMove",ValueType::Axis3D,{Modifier::normalize()}});
        InputContext ctx{"SceneDevices"};
        for(int slot=0;slot<2;++slot){
            const auto finger=slot?"Finger1":"Finger0";
            ctx.bind(finger,{Device::Touch,0,slot},{},{},false);
            const std::vector<Trigger> gates{Trigger::chord(finger),Trigger::notChord(slot?"Finger0":"Finger1")};
            ctx.bind("TouchSingle",{Device::Touch,1,slot},{},gates,false);
            ctx.bind("TouchSingle",{Device::Touch,2,slot},{Modifier::swapXY()},gates,false);
        }
        ctx.bind("TouchPan",{Device::Touch,4,0});
        ctx.bind("TouchPan",{Device::Touch,5,0},{Modifier::swapXY()});
        ctx.bind("TouchZoom",{Device::Touch,3,0});
        ctx.bind("TrackpadMagnify",{Device::Touch,7,0});
        bindStudioNavigationPad(ctx);
        if(!deviceFlow_.registerContext(std::move(ctx)))throw std::logic_error("Scene device context");
        deviceFlow_.activateContext("SceneDevices");
    }
    scene_input::Value deviceValue(const char* n)const{
        const auto* s=deviceFlow_.state(n);return s&&s->active?s->value:scene_input::Value{};
    }
    float flySpeed_=1,heldMs_=0;
    std::array<Key,7> keys_=keyboardDefaults;
    StudioNavigationDevices devices_{};
    void define(scene_input::InputAction a){if(!flow_.defineAction(std::move(a)))throw std::logic_error("Scene input action");}
    void install(scene_input::InputContext c){if(!flow_.registerContext(std::move(c)))throw std::logic_error("Scene input context");}
    scene_input::Value value(const char* n)const{auto* s=flow_.state(n);return s&&s->active?s->value:scene_input::Value{};}
};
}
