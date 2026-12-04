#pragma once
#include "StudioPreviewSessions.h"
#include "engine/platform/input/InputFlowCore.h"
#include "engine/platform/Platform.h"
#include <array>
#include <vector>
#include <stdexcept>
namespace aiverse::studio {
namespace pi = aiverse::lib::gameplay::inputflow;
// One InputFlow owner per private preview; no game or main Scene input.
class StudioPreviewInput {
public:
    using Camera=StudioPreviewSessions::Camera;
    using Key=platform::Key;
    struct Sample {
        unsigned buttons=0; // DOM mask: left=1, right=2, middle=4
        std::array<bool,static_cast<size_t>(Key::Count)> keys{};
        double dx=0,dy=0,wheel=0,height=2,seconds=0;
        bool cancel=false;
    };
    struct Result {Camera camera;bool focus=false;};
    StudioPreviewInput(){
        using namespace pi;
        for(const auto* n:{"Left","Right","Middle","Shift","Focus"})def({n,ValueType::Boolean});
        for(const auto* n:{"Pan","Orbit","Look"})def({n,ValueType::Axis2D});
        def({"Zoom",ValueType::Axis1D});
        def({"Move",ValueType::Axis3D,{Modifier::normalize()}});
        InputContext common{"PreviewControls"};
        common.bind("Left",{Device::MouseButton,0},{},{},false);
        common.bind("Right",{Device::MouseButton,1},{},{},false);
        common.bind("Middle",{Device::MouseButton,2},{},{},false);
        for(auto k:{Key::LeftShift,Key::RightShift})common.bind("Shift",{Device::Keyboard,int(k)},{},{},false);
        common.bind("Focus",{Device::Keyboard,int(Key::F)},{},{Trigger::pressed()});
        common.bind("Zoom",{Device::MouseWheel,1});
        common.bind("Move",{Device::Keyboard,int(Key::D)});
        common.bind("Move",{Device::Keyboard,int(Key::A)},{Modifier::negate()});
        common.bind("Move",{Device::Keyboard,int(Key::E)},{Modifier::swapXY()});
        common.bind("Move",{Device::Keyboard,int(Key::Q)},{Modifier::negate(),Modifier::swapXY()});
        Modifier z;z.kind=ModifierKind::Swizzle;z.swizzle={1,2,0};
        common.bind("Move",{Device::Keyboard,int(Key::W)},{z});
        common.bind("Move",{Device::Keyboard,int(Key::S)},{Modifier::negate(),z});
        install(std::move(common));
        for(bool ortho:{false,true}){
            InputContext ctx{ortho?"PreviewOrtho":"PreviewPerspective"};
            auto axes=[&](const char* n,std::vector<Trigger> gates){
                ctx.bind(n,{Device::MouseAxis,0},{},gates,false);
                ctx.bind(n,{Device::MouseAxis,1},{Modifier::swapXY()},gates,false);
            };
            axes("Pan",{Trigger::chord("Middle")});
            std::vector<Trigger> left{Trigger::chord("Left"),Trigger::notChord("Middle")};
            if(ortho)axes("Pan",left);
            else{
                auto pan=left;pan.push_back(Trigger::chord("Shift"));axes("Pan",pan);
                left.push_back(Trigger::notChord("Shift"));axes("Orbit",left);
            }
            axes("Look",{Trigger::chord("Right"),Trigger::notChord("Left"),Trigger::notChord("Middle")});
            install(std::move(ctx));
        }
        flow_.activateContext("PreviewControls");
    }
    void cancel(){flow_.cancelAll();}
    Result apply(Camera c,const std::vector<Sample>& samples){
        using namespace pi;
        if(samples.size()>64)throw std::invalid_argument("Preview input batch limit");
        for(const auto& s:samples)if(s.buttons>7||!bounded(s.dx,4096)||!bounded(s.dy,4096)||!bounded(s.wheel,8192)||
            !std::isfinite(s.height)||s.height<2||s.height>16384||!std::isfinite(s.seconds)||s.seconds<0||s.seconds>.1)
            throw std::invalid_argument("Invalid preview input sample");
        flow_.deactivateContext(c.ortho?"PreviewPerspective":"PreviewOrtho");
        flow_.activateContext(c.ortho?"PreviewOrtho":"PreviewPerspective");
        bool focus=false;
        for(const auto& s:samples){
            if(s.cancel){cancel();focus=false;continue;}
            for(size_t i=1;i<s.keys.size();++i)flow_.setControl({Device::Keyboard,int(i)},s.keys[i]?1.f:0.f);
            for(int i=0;i<3;++i)flow_.setControl({Device::MouseButton,i},(s.buttons&(1u<<i))?1.f:0.f);
            flow_.addDelta({Device::MouseAxis,0},float(s.dx));flow_.addDelta({Device::MouseAxis,1},float(s.dy));
            flow_.addDelta({Device::MouseWheel,1},float(s.wheel));
            for(const auto& event:flow_.update(float(s.seconds)))
                if(event.action=="Focus"&&event.phase==Phase::Triggered)focus=true;
            const auto pan=value("Pan"),orbit=value("Orbit"),look=value("Look"),move=value("Move"),zoom=value("Zoom");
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
        return {c,focus};
    }
private:
    pi::InputFlow flow_;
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
