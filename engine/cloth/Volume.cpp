#include "Volume.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/volume.h"
#include "engine/fledge/Volume.h"
#include "engine/gfx/Gfx.h"
#include <algorithm>
#include <array>
#include <cstring>
#include <stdexcept>

namespace nemi::cloth {
namespace {
namespace rules=fledge::volume;
rules::Layer layer(const Layer& l){return {l.density,l.youngPa,l.viscosity,l.recovery,l.fiberRatio,l.fiber.x,l.fiber.y,l.fiber.z};}

std::vector<rules::Sample> compute(gfx::Device& device,const rules::Block& block,std::span<const Probe> probes){
    if(!device.supportsCompute())throw std::runtime_error("Compute unavailable");
    auto control=rules::control(block);
    std::vector<rules::Sample> samples(control.points*probes.size());
    auto shader=compute::createPipeline(device,compute::volume::press(),"XPBD volume");
    if(!shader.valid())throw std::runtime_error("Volume shader: "+device.lastError());
    auto buffer=[&](const auto& data){
        return device.createBuffer({gfx::BufferType::Storage,gfx::Usage::Immutable,
            data.size()*sizeof(data[0]),data.data(),"XPBD volume"});
    };
    std::array handles{buffer(rules::points(block)),buffer(rules::rules(block)),buffer(rules::groups(block)),buffer(samples)};
    bool ok=std::all_of(handles.begin(),handles.end(),[](auto h){return h.valid();});
    // A backend without offscreen frames gets a small frame of its own, as the neural networks do.
    const auto open=[&]{
        if(device.supportsOffscreenFrames())return device.beginOffscreenFrame();
        device.beginFrame(8,8);
        return true;
    };
    if(ok&&open()){
        ok=device.beginCompute(shader);
        if(ok){
            for(int i=0;i<4;++i)device.setComputeBuffer(i,handles[i]);
            for(unsigned i=0;i<probes.size()&&ok;++i){
                control.frame=i;
                std::memcpy(control.sphere,&probes[i],sizeof control.sphere);
                device.setComputeUniforms(&control,sizeof control);
                device.dispatch(64,1);
                ok=device.computeDispatchSucceeded();
            }
            device.endCompute();
        }
        device.endFrame();
        ok=ok&&device.waitForSubmittedGpuWork()&&device.readBuffer(handles[3],samples.data(),samples.size()*sizeof(samples[0]));
    }else ok=false;
    for(auto h:handles)if(h.valid())device.destroyBuffer(h);
    device.destroyCompute(shader);
    if(!ok)throw std::runtime_error("Volume dispatch or readback failed: "+device.lastError());
    return samples;
}
} // namespace

VolumeRun simulateVolume(const Lattice& l,std::span<const Probe> probes,gfx::Device* device,std::span<const Vec> initial){
    static_assert(sizeof(Vec)==12&&sizeof(Probe)==16&&sizeof(rules::Point)==84&&sizeof(rules::Rule)==28&&sizeof(rules::Sample)==28&&sizeof(rules::Control)==48);
    if(probes.empty()||probes.size()>240)throw std::invalid_argument("Expected 1–240 probe samples");
    for(auto p:probes)if(!(p.radius>=0&&p.radius<=.2f&&render::length(p.center)<1))
        throw std::invalid_argument("Invalid probe");
    const rules::Block block{{int32_t(std::min(l.cells,99u)),l.side,l.bulkPa,l.pinBase,l.selfContact},{layer(l.lower),layer(l.upper)},
        {reinterpret_cast<const float*>(initial.data()),initial.size()*3}};
    if(const auto why=rules::problem(block);!why.empty())throw std::invalid_argument(why);
    const auto samples=device?compute(*device,block,probes):rules::run(block,{reinterpret_cast<const float*>(probes.data()),probes.size()*4});
    const auto frames=rules::frames(block,samples);
    if(frames.empty())throw std::runtime_error("Unstable volume step");
    VolumeRun run;
    for(const auto& p:rules::points(block))run.rest.push_back({p.rest[0],p.rest[1],p.rest[2]});
    const auto solids=rules::solids(block);
    for(size_t i=0;i<solids.size();i+=4)run.tetrahedra.push_back({solids[i],solids[i+1],solids[i+2],solids[i+3]});
    const size_t count=run.rest.size();
    for(size_t i=0;i<frames.size();++i){
        const auto& f=frames[i];
        auto& out=run.frames.emplace_back(VolumeFrame{{},f.force,f.volume,f.least,f.speed,f.hits,f.pairs});
        for(size_t j=0;j<count;++j){const auto& p=samples[i*count+j].place;out.positions.push_back({p[0],p[1],p[2]});}
    }
    return run;
}
} // namespace nemi::cloth
