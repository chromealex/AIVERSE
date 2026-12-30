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
CheekSample previewCheek(float pressure,bool left){
    std::array<float,12> held;
    held.fill(pressure);
    return sampleCheek(held,FaceFrame{},left).back();
}
std::vector<CheekSample> sampleCheek(std::span<const float> pressure,const FaceFrame& expression,
                                     bool left,gfx::Device* device){
    if(pressure.empty() || pressure.size()>240)throw std::invalid_argument("Expected 1 to 240 cheek samples");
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
    probes.reserve(pressure.size());
    for(float amount:pressure){
        if(!(amount>=0 && amount<=1))throw std::invalid_argument("Invalid cheek pressure");
        probes.push_back({{0,float(vivid_probe_height(amount)),0},amount>0?.02f:0.f});
    }
    const auto run=cloth::simulateVolume(patch,probes,projectProbe,device);
    // Middle of the top surface in Volume's x + m*(y + m*z) layout.
    constexpr unsigned center=2+5*(4+5*2);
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
