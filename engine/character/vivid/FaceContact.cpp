#include "FaceContact.h"
#include "engine/cloth/Volume.h"
#include "vivid_face.h"

namespace nemi::vivid {
namespace {
cloth::Vec projectProbe(cloth::Vec p,cloth::Probe probe){
    const auto d=p-probe.center;
    const auto distance=length(d);
    if(distance<=1e-12f)return {0,probe.radius,0};
    return d*float(vivid_contact_scale(distance,probe.radius));
}
}
int portraitTouch(render::float2 start,render::float2 current,CheekTouch& touch,bool studio){
    for(float axis:{start.x,start.y,current.x,current.y})
        if(!(axis>=0 && axis<=1))throw std::invalid_argument("Invalid portrait pointer");
    const int side=studio?vivid_studio_pick(start.x,start.y):vivid_portrait_pick(start.x,start.y);
    touch=side?CheekTouch{1.f,float(vivid_portrait_pull(current.x-start.x)),
                          float(vivid_portrait_pull(start.y-current.y)),true}:CheekTouch{};
    return side;
}
CheekSample previewCheek(float pressure,bool left){
    std::array<float,12> held;
    held.fill(pressure);
    return sampleCheek(held,FaceFrame{},left).back();
}
std::vector<CheekSample> sampleCheek(std::span<const float> pressure,const FaceFrame& expression,
                                     bool left,gfx::Device* device){
    if(pressure.empty() || pressure.size()>240)throw std::invalid_argument("Expected 1 to 240 cheek samples");
    std::array<CheekTouch,240> samples{};
    for(size_t i=0;i<pressure.size();++i)samples[i].pressure=pressure[i];
    return sampleCheekGesture({samples.data(),pressure.size()},expression,left,device);
}
void appendCheekContact(HumanFaceShape& shape,const CheekSample& contact,bool left,float measuredAge){
    if(shape.landmarks.size()>=1024)throw std::invalid_argument("No room for cheek contact");
    const auto offset=contact.offset;
    if(!(length(offset)<.04f))throw std::invalid_argument("Invalid cheek displacement");
    if(measuredAge>0){
        // Skin UVs (.402/.598, .574) in the normalized head bounds. The
        // exported shoulder span is about twice the generic face width.
        const auto w=[&](int age){return float(vivid_age_weight(age,measuredAge));};
        const auto y=.534f*w(8)+.57f*w(24)+.592f*w(58)+.565f*w(90);
        const render::float3 point{left?.58f:.422f,y,.884f+.016f*w(8)};
        const auto delta=render::float3{offset.x/.396f,offset.y/.369f,offset.z/.282f};
        shape.landmarks.push_back({point,point+delta,.084f,1.f});
        return;
    }
    const render::float3 point{left?.7f:.3f,.48f,.86f};
    shape.landmarks.push_back({point,point+offset*(1.f/.2f),.21f,1.f});
}
static std::vector<CheekSample> integrateCheek(CheekMotion& motion,std::span<const CheekTouch> touches,const FaceFrame& expression,
                                           bool left,gfx::Device* device){
    if(touches.empty() || touches.size()>240)throw std::invalid_argument("Expected 1 to 240 cheek samples");
    for(auto weight:expression.values)
        if(!std::isfinite(weight))throw std::invalid_argument("Non-finite facial expression");
    cloth::Lattice patch;
    patch.cells=4;
    patch.side=.04f;
    patch.upper.youngPa=11000;
    patch.lower.youngPa=float(vivid_cheek_stiffness(
        expression.value(left?Channel::MouthSmileLeft:Channel::MouthSmileRight),
        expression.value(left?Channel::CheekSquintLeft:Channel::CheekSquintRight),
        expression.value(Channel::CheekPuff)));
    std::vector<cloth::Probe> probes;
    // Middle of the top surface in Volume's x + m*(y + m*z) layout.
    constexpr unsigned center=2+5*(4+5*2);
    probes.reserve(touches.size());
    for(const auto& touch:touches){
        const auto [amount,x,y,held]=touch;
        if(!(amount>=0 && amount<=1 && std::abs(x)<=1 && std::abs(y)<=1))
            throw std::invalid_argument("Invalid cheek touch");
        cloth::Probe probe{{0,float(vivid_probe_height(amount)),0},amount>0?.02f:0.f};
        if(held && amount>0){
            probe.center.x=float(vivid_grip_axis(x,y,amount));
            probe.center.z=float(vivid_grip_axis(y,x,amount));
            probe.attached=center;
            probe.target=probe.center-cloth::Vec{0,probe.radius,0};
        }
        probes.push_back(probe);
    }
    const auto run=cloth::advanceVolume(motion.tissue,patch,probes,projectProbe,device);
    std::vector<CheekSample> result;
    result.reserve(run.frames.size());
    float pale=motion.sample.blanch;
    for(const auto& frame:run.frames){
        const auto d=frame.positions.at(center)-run.rest.at(center);
        pale=float(vivid_blanch(pale,-d.y));
        result.push_back({{d.x,d.z,d.y},pale,frame.reactionN,frame.minRatio});
    }
    motion.sample=result.back();
    return result;
}
std::vector<CheekSample> sampleCheekGesture(std::span<const CheekTouch> touches,const FaceFrame& expression,
                                           bool left,gfx::Device* device){
    CheekMotion motion;
    return integrateCheek(motion,touches,expression,left,device);
}
bool advanceCheek(CheekMotion& motion,CheekTouch touch,const FaceFrame& expression,bool left,
                  double seconds,gfx::Device* device){
    if(!(std::isfinite(seconds) && seconds>=0 && motion.remainder>=0 && motion.remainder<1 &&
         touch.pressure>=0 && touch.pressure<=1 && std::abs(touch.x)<=1 && std::abs(touch.y)<=1))
        throw std::invalid_argument("Invalid cheek playback");
    for(auto weight:expression.values)
        if(!std::isfinite(weight))throw std::invalid_argument("Non-finite facial expression");
    if(!touch.held && !motion.remaining)return false;
    const double time=vivid_touch_time(motion.remainder,seconds);
    const unsigned ticks=unsigned(time);
    if(!ticks){motion.remainder=time;return false;}
    const unsigned tail=unsigned(vivid_touch_tail(motion.remaining,ticks,touch.held?1.:0.));
    if(!tail){motion={};return true;}
    std::array<CheekTouch,12> batch;
    std::fill_n(batch.begin(),ticks,touch);
    integrateCheek(motion,{batch.data(),ticks},expression,left,device);
    motion.remainder=time-ticks;
    motion.remaining=tail;
    return true;
}
}
