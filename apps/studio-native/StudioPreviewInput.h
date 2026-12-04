#pragma once
#include "StudioPreviewSessions.h"
#include "engine/platform/input/InputFlowCore.h"
#include "engine/platform/Platform.h"
#include "engine/platform/EnhancedInputConfig.h"
#include <array>
#include <vector>
#include <optional>
#include <stdexcept>
namespace aiverse::studio {
namespace pi = aiverse::lib::gameplay::inputflow;
// One InputFlow owner per private preview; no game or main Scene input.
class StudioPreviewInput {
public:
    using Camera=StudioPreviewSessions::Camera;
    using Key=platform::Key;
    using Profile=platform::enhanced_config::Profile;
    static constexpr std::array<uint64_t,7> keyboardIds{101,102,103,104,105,106,107};
    static constexpr std::array<const char*,7> keyboardLabels{"Forward","Backward","Left","Right","Up","Down","Focus"};
    static constexpr std::array<Key,7> keyboardDefaults{Key::W,Key::S,Key::A,Key::D,Key::E,Key::Q,Key::F};
    struct Sample {
        unsigned buttons=0; // DOM mask: left=1, right=2, middle=4
        std::array<bool,static_cast<size_t>(Key::Count)> keys{};
        double dx=0,dy=0,wheel=0,height=2,seconds=0;
        bool cancel=false;
    };
    struct Result {Camera camera;bool focus=false;std::optional<size_t> pickSample;};
    StudioPreviewInput(){
        using namespace pi;
        for(const auto* n:{"Left","Right","Middle","Shift","Focus","Select"})def({n,ValueType::Boolean});
        for(const auto* n:{"Pan","Orbit","Look","PointerMotion"})def({n,ValueType::Axis2D});
        def({"Zoom",ValueType::Axis1D});
        def({"Move",ValueType::Axis3D,{Modifier::normalize()}});
        InputContext common{"PreviewControls"};
        common.bind("Left",{Device::MouseButton,0},{},{},false);common.mappings.back().id=1;
        common.bind("Select",{Device::MouseButton,0},{},{Trigger::released()},false);common.mappings.back().id=2;
        common.bind("PointerMotion",{Device::MouseAxis,0},{},{},false);common.mappings.back().id=3;
        common.bind("PointerMotion",{Device::MouseAxis,1},{Modifier::swapXY()},{},false);common.mappings.back().id=4;
        common.bind("Right",{Device::MouseButton,1},{},{},false);common.mappings.back().id=5;
        common.bind("Middle",{Device::MouseButton,2},{},{},false);common.mappings.back().id=6;
        for(auto k:{Key::LeftShift,Key::RightShift}){
            common.bind("Shift",{Device::Keyboard,int(k)},{},{},false);
            common.mappings.back().id=k==Key::LeftShift?7:8;
        }
        common.bind("Focus",{Device::Keyboard,int(Key::F)},{},{Trigger::pressed()});common.mappings.back().id=107;
        common.bind("Zoom",{Device::MouseWheel,1});common.mappings.back().id=9;
        common.bind("Move",{Device::Keyboard,int(Key::D)});common.mappings.back().id=104;
        common.bind("Move",{Device::Keyboard,int(Key::A)},{Modifier::negate()});common.mappings.back().id=103;
        common.bind("Move",{Device::Keyboard,int(Key::E)},{Modifier::swapXY()});common.mappings.back().id=105;
        common.bind("Move",{Device::Keyboard,int(Key::Q)},{Modifier::negate(),Modifier::swapXY()});common.mappings.back().id=106;
        Modifier z;z.kind=ModifierKind::Swizzle;z.swizzle={1,2,0};
        common.bind("Move",{Device::Keyboard,int(Key::W)},{z});common.mappings.back().id=101;
        common.bind("Move",{Device::Keyboard,int(Key::S)},{Modifier::negate(),z});common.mappings.back().id=102;
        install(std::move(common));
        for(bool ortho:{false,true}){
            InputContext ctx{ortho?"PreviewOrtho":"PreviewPerspective"};
            auto axes=[&](uint64_t id,const char* n,std::vector<Trigger> gates){
                ctx.bind(n,{Device::MouseAxis,0},{},gates,false);ctx.mappings.back().id=id;
                ctx.bind(n,{Device::MouseAxis,1},{Modifier::swapXY()},gates,false);ctx.mappings.back().id=id+1;
            };
            axes(201,"Pan",{Trigger::chord("Middle")});
            std::vector<Trigger> left{Trigger::chord("Left"),Trigger::notChord("Middle")};
            if(ortho)axes(203,"Pan",left);
            else{
                auto pan=left;pan.push_back(Trigger::chord("Shift"));axes(203,"Pan",pan);
                left.push_back(Trigger::notChord("Shift"));axes(205,"Orbit",left);
            }
            axes(207,"Look",{Trigger::chord("Right"),Trigger::notChord("Left"),Trigger::notChord("Middle")});
            install(std::move(ctx));
        }
        flow_.activateContext("PreviewControls");
    }
    // Only letter-key bindings are exposed until additional device adapters
    // are supported. Stable IDs are persisted in the canonical InputFlow profile.
    std::array<Key,7> keyboardBindings()const{
        auto keys=keyboardDefaults;
        const auto* context=flow_.context("PreviewControls");
        for(const auto& m:context->mappings)
            for(size_t i=0;i<keyboardIds.size();++i)
                if(m.id==keyboardIds[i])keys[i]=Key(m.control.code);
        return keys;
    }
    static Profile keyboardProfile(const std::array<Key,7>& keys){
        Profile p;
        for(size_t i=0;i<keys.size();++i)
            if(keys[i]!=keyboardDefaults[i])p.rebindings.push_back({"PreviewControls",keyboardIds[i],{pi::Device::Keyboard,int(keys[i]),0}});
        return p;
    }
    bool applyKeyboardProfile(const Profile& profile){
        using namespace pi;
        auto keys=keyboardDefaults;
        std::set<uint64_t> seen;
        for(const auto& r:profile.rebindings){
            const auto at=std::find(keyboardIds.begin(),keyboardIds.end(),r.mappingId);
            if(r.context!="PreviewControls"||at==keyboardIds.end()||!seen.insert(r.mappingId).second||
               r.control.device!=Device::Keyboard||r.control.deviceIndex!=0||
               r.control.code<int(Key::A)||r.control.code>int(Key::Z))return false;
            keys[size_t(at-keyboardIds.begin())]=Key(r.control.code);
        }
        std::set<Key> unique;
        for(auto key:keys)if(!unique.insert(key).second)return false;
        // Apply against defaults, not the previous profile; removed overrides
        // restore their default keys. Validate/commit as a complete transaction.
        InputFlow staged=StudioPreviewInput{}.flow_;
        if(!platform::enhanced_config::applyProfile(staged,profile))return false;
        flow_=std::move(staged);cancel();return true;
    }
    void cancelSelection(){selectArmed_=false;}
    void cancel(){flow_.cancelAll();pointerHeld_=false;cancelSelection();travel_=0;}
    Result apply(Camera c,const std::vector<Sample>& samples){
        using namespace pi;
        if(samples.size()>64)throw std::invalid_argument("Preview input batch limit");
        for(const auto& s:samples)if(s.buttons>7||!bounded(s.dx,4096)||!bounded(s.dy,4096)||!bounded(s.wheel,8192)||
            !std::isfinite(s.height)||s.height<2||s.height>16384||!std::isfinite(s.seconds)||s.seconds<0||s.seconds>.1)
            throw std::invalid_argument("Invalid preview input sample");
        flow_.deactivateContext(c.ortho?"PreviewPerspective":"PreviewOrtho");
        flow_.activateContext(c.ortho?"PreviewOrtho":"PreviewPerspective");
        const Camera initial=c;
        bool focus=false;std::optional<size_t> pickSample;
        for(size_t i=0;i<samples.size();++i){
            const auto& s=samples[i];
            if(s.cancel){cancel();focus=false;pickSample.reset();continue;}
            for(size_t i=1;i<s.keys.size();++i)flow_.setControl({Device::Keyboard,int(i)},s.keys[i]?1.f:0.f);
            for(int i=0;i<3;++i)flow_.setControl({Device::MouseButton,i},(s.buttons&(1u<<i))?1.f:0.f);
            flow_.addDelta({Device::MouseAxis,0},float(s.dx));flow_.addDelta({Device::MouseAxis,1},float(s.dy));
            flow_.addDelta({Device::MouseWheel,1},float(s.wheel));
            bool selectStart=false,selectRelease=false;
            for(const auto& event:flow_.update(float(s.seconds))){
                if(event.action=="Focus"&&event.phase==Phase::Triggered)focus=true;
                if(event.action=="Select"&&event.phase==Phase::Started)selectStart=true;
                if(event.action=="Select"&&event.phase==Phase::Triggered)selectRelease=true;
            }
            const bool left=value("Left").actuated(),middle=value("Middle").actuated(),right=value("Right").actuated();
            const bool held=left||middle||right,shift=value("Shift").actuated();
            const auto motion=value("PointerMotion");
            if(held&&!pointerHeld_)travel_=0;
            if(held||pointerHeld_)travel_=std::min(5.,travel_+std::hypot(double(motion.x),double(motion.y)));
            if(selectStart)selectArmed_=left&&!middle&&!right&&!shift&&travel_<=4;
            if(shift||middle||right||travel_>4)selectArmed_=false;
            if(selectRelease){if(selectArmed_)pickSample=i;selectArmed_=false;}
            const bool dragging=held&&travel_>4;
            pointerHeld_=held;
            if(!held)travel_=0;
            const auto pan=dragging?value("Pan"):pi::Value{},orbit=dragging?value("Orbit"):pi::Value{},
                look=dragging?value("Look"):pi::Value{},move=value("Move"),zoom=value("Zoom");
            if(look.actuated()){
                const auto old=offset(c);c.yaw=wrap(c.yaw-look.x*.35);c.pitch=std::clamp(c.pitch+look.y*.35,-89.,89.);
                const auto now=offset(c);c.x+=old[0]-now[0];c.y+=old[1]-now[1];c.z+=old[2]-now[2];
            }
            if(orbit.actuated()){c.yaw=wrap(c.yaw-orbit.x*.35);c.pitch=std::clamp(c.pitch-orbit.y*.35,-89.,89.);}
            const double yaw=c.yaw*rad,pitch=c.pitch*rad,cy=std::cos(yaw),sy=std::sin(yaw),cp=std::cos(pitch),sp=std::sin(pitch);
            if(pan.actuated()){
                const double speed=2*c.distance*std::tan(.75/2)/s.height,x=-pan.x*speed,y=pan.y*speed;
                c.x+=cy*x-sy*sp*y;c.y+=cp*y;c.z+=-sy*x-cy*sp*y;
            }
            if(move.actuated()){
                const double speed=std::max(.5,c.distance*.75)*s.seconds*(value("Shift").actuated()?3:1);
                c.x+=speed*(cy*move.x-sy*cp*move.z);c.y+=speed*(move.y-sp*move.z);c.z+=speed*(-sy*move.x-cy*cp*move.z);
            }
            if(zoom.actuated())c.distance=std::clamp(c.distance*std::exp(std::clamp(zoom.x*.0015,-2.,2.)),.1,1e6);
            c.x=std::clamp(c.x,-1e6,1e6);c.y=std::clamp(c.y,-1e6,1e6);c.z=std::clamp(c.z,-1e6,1e6);
        }
        // A click is valid only on the exact camera that was displayed. Any
        // navigation or focus in this batch invalidates the candidate.
        if(c!=initial||focus)pickSample.reset();
        return {c,focus,pickSample};
    }
private:
    pi::InputFlow flow_;
    bool pointerHeld_=false,selectArmed_=false;
    double travel_=0;
    static constexpr double rad=3.14159265358979323846/180;
    void def(pi::InputAction a){if(!flow_.defineAction(std::move(a)))throw std::logic_error("Preview input action");}
    void install(pi::InputContext c){if(!flow_.registerContext(std::move(c)))throw std::logic_error("Preview input context");}
    pi::Value value(const char* n)const{const auto* s=flow_.state(n);return s&&s->active?s->value:pi::Value{};}
    static bool bounded(double v,double limit){return std::isfinite(v)&&std::abs(v)<=limit;}
    static double wrap(double v){return std::fmod(std::fmod(v,360.)+360.,360.);}
    static std::array<double,3> offset(const Camera& c){
        const double yaw=c.yaw*rad,pitch=c.pitch*rad,cp=std::cos(pitch);
        return {std::sin(yaw)*cp*c.distance,std::sin(pitch)*c.distance,std::cos(yaw)*cp*c.distance};
    }
};
}
