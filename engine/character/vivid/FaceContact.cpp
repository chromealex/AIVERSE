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
int portraitTouch(render::float2 start,render::float2 current,CheekTouch& touch){
    for(float axis:{start.x,start.y,current.x,current.y})
        if(!(axis>=0 && axis<=1))throw std::invalid_argument("Invalid portrait pointer");
    const int side=vivid_portrait_pick(start.x,start.y);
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
void appendCheekContact(HumanFaceShape& shape,const CheekSample& contact,bool left){
    if(shape.landmarks.size()>=1024)throw std::invalid_argument("No room for cheek contact");
    const auto offset=contact.offset;
    if(!(length(offset)<.04f))throw std::invalid_argument("Invalid cheek displacement");
    const render::float3 point{left?.7f:.3f,.48f,.86f};
    shape.landmarks.push_back({point,point+offset*(1.f/.2f),.21f,1.f});
}
std::vector<CheekSample> sampleCheekGesture(std::span<const CheekTouch> touches,const FaceFrame& expression,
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
    const auto run=cloth::simulateVolume(patch,probes,projectProbe,device);
    std::vector<CheekSample> result;
    result.reserve(run.frames.size());
    float pale=0;
    for(const auto& frame:run.frames){
        const auto d=frame.positions.at(center)-run.rest.at(center);
        pale=float(vivid_blanch(pale,-d.y));
        result.push_back({{d.x,d.z,d.y},pale,frame.reactionN,frame.minRatio});
    }
    return result;
}
}
