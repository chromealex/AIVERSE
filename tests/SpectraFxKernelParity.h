// Shared readback fixture for the Metal and Vulkan evolution kernels.
#pragma once
#include "engine/fx/SpectraFxGpuEvolution.h"
#include <cstdio>
#include <cstring>

namespace spectra_parity {
namespace fx=aiverse::fx;
using aiverse::render::float4;

inline uint32_t hash(uint32_t x){x^=x>>16;x*=0x7feb352dU;x^=x>>15;x*=0x846ca68bU;x^=x>>16;return x;}
inline float unit(uint32_t i,uint32_t salt){return float(hash(i*977u+salt)&0xffffffu)/float(0xffffff);}

inline std::vector<fx::SpectraFxGpuSeed> makeSeeds(uint32_t n) {
    std::vector<fx::SpectraFxGpuSeed> seeds(n);
    for(uint32_t i=0;i<n;++i) {
        auto& s=seeds[i];
        s.position={unit(i,1)*4-2,unit(i,2)*2+0.5f,unit(i,3)*4-2};
        s.velocity={unit(i,4)*6-3,unit(i,5)*8,unit(i,6)*6-3};
        s.lifetime=0.5f+unit(i,7)*4.0f;
        s.age=0;
        if(i%17==0) s.lifetime=0; // dormant slots stay dormant on both paths
    }
    return seeds;
}
inline fx::SpectraFxGpuEnvironment environment() {
    fx::SpectraFxGpuEnvironment env;
    env.acceleration={0.3f,-9.81f,0};
    env.damping=0.985f;
    env.collideGround=true;
    env.groundHeight=0;
    env.restitution=0.45f;
    env.tangentRetention=0.8f;
    return env;
}

template<class Check> void run(aiverse::gfx::Device* device,Check expect) {
    constexpr int kSide=128;
    constexpr uint32_t kCount=4096;
    constexpr int kFrames=180;
    const auto seeds=makeSeeds(kCount);
    fx::SpectraFxGpuEvolution gpu,cpu;
    expect(gpu.init(*device,seeds,false,{},false) && !gpu.cpuTwin(),
           "GPU evolution initialized on compute device");
    expect(cpu.init(*device,seeds,false,{},true) && cpu.cpuTwin(),
           "CPU twin initialized from the same seeds");
    if(!gpu.ready() || !cpu.ready()) {
        std::fprintf(stderr,"init: %s %s\n",gpu.lastError().c_str(),cpu.lastError().c_str());
        gpu.shutdown();cpu.shutdown();
        return;
    }
    const auto env=environment();
    bool stepped=true;
    for(int f=0;f<kFrames;++f) {
        device->beginFrame(kSide,kSide);
        // Include non-contiguous re-births, plus two writes to the same slot.
        unsigned ordinal=0;
        if(f==90)for(uint32_t slot:{34u,0u,1u,34u}) {
            auto birth=seeds[slot+2];
            birth.position.x+=float(++ordinal)*.25f;
            stepped=gpu.writeSlot(slot,birth)&&cpu.writeSlot(slot,birth)&&stepped;
        }
        stepped=gpu.step(1.0f/60,env)&&cpu.step(1.0f/60,env)&&stepped;
        device->endFrame();
    }
    expect(stepped,"180 frames stepped on both simulators");
    std::vector<uint8_t> pos,vel;
    bool gotP=false,gotV=false;
    device->beginFrame(kSide,kSide);
    const bool asked=device->readBufferAsync(gpu.positionBuffer(),kCount*16,
            [&](std::vector<uint8_t> b){pos=std::move(b);gotP=true;}) &&
        device->readBufferAsync(gpu.velocityBuffer(),kCount*16,
            [&](std::vector<uint8_t> b){vel=std::move(b);gotV=true;});
    device->endFrame();
    device->waitIdle();
    for(int i=0;i<3&&!(gotP&&gotV);++i){device->beginFrame(kSide,kSide);device->endFrame();device->waitIdle();}
    expect(asked&&gotP&&gotV&&pos.size()==kCount*16&&vel.size()==kCount*16,
           "test-only GPU state readback delivered");
    if(gotP&&gotV&&pos.size()==kCount*16&&vel.size()==kCount*16) {
        const auto& cp=cpu.twinPositionAge();
        const auto& cv=cpu.twinVelocityLife();
        std::vector<double> errors;errors.reserve(kCount);
        uint32_t aliveGpu=0,aliveCpu=0,disagree=0;
        double maxAge=0;
        for(uint32_t i=0;i<kCount;++i) {
            float4 g{},gv{};
            std::memcpy(&g,pos.data()+i*16,16);
            std::memcpy(&gv,vel.data()+i*16,16);
            const double dx=g.x-cp[i].x,dy=g.y-cp[i].y,dz=g.z-cp[i].z;
            errors.push_back(std::sqrt(dx*dx+dy*dy+dz*dz));
            maxAge=std::max(maxAge,double(std::fabs(g.w-cp[i].w)));
            if((gv.w>0&&g.w<gv.w)!=(cv[i].w>0&&cp[i].w<cv[i].w))++disagree;
            if(gv.w>0&&g.w<gv.w) ++aliveGpu;
            if(cv[i].w>0&&cp[i].w<cv[i].w) ++aliveCpu;
        }
        std::sort(errors.begin(),errors.end());
        const double p50=errors[kCount/2],p99=errors[kCount*99/100],
                     worst=errors.back();
        std::printf("[spectrafx-cpu-gpu] kernel_parity particles=%u frames=%d "
                    "alive_gpu=%u alive_cpu=%u pos_err_m p50=%.2e p99=%.2e max=%.2e "
                    "age_err_max=%.2e\n",kCount,kFrames,aliveGpu,aliveCpu,
                    p50,p99,worst,maxAge);
        expect(!disagree && aliveGpu==aliveCpu,"alive particle sets are identical");
        expect(maxAge<1e-4,"particle ages agree (|d|<1e-4 s)");
        expect(p99<1e-3,"99% of positions agree within 1 mm after 3 s");
        expect(worst<5e-2,"every position agrees within 5 cm (bounce rounding)");
    }
    gpu.shutdown();cpu.shutdown();
    device->waitIdle();
}
} // namespace spectra_parity
