#pragma once
#include "compute_gpu_common.h"
#include "engine/fx/SpectraFxGpuEvolution.h"
#include <algorithm>
#include <memory>
#include <numeric>

// fx.particle_evolution: the SpectraFX evolution kernel (one body for Metal, Vulkan and GLES 3.1,
// engine/compute/shaders/particles.fdg) against its C++ twin spectraFxEvolveParticle. Presentation-only float
// work, so the check is a tolerance (no fixed point): GPU compilers may contract a*b+c into one FMA, which moves
// the last bits; ground bounces and expiry flags may flip only for particles that sit exactly on a boundary.
namespace nemi::computegpu::test {
namespace fxevo {
inline float unit(Rng& r){return float(r.next()%1000003u)/1000003.0f;}
}
inline void runFxEvolution(gfx::Device& d){
    using namespace nemi::fx;
    const bool vulkan=d.info().backend==gfx::Backend::Vulkan;
    if(vulkan&&!d.supportsStorageTexture(gfx::PixelFormat::RGBA32F,gfx::TextureDimension::Texture2D)){
        std::cout<<"fx particle evolution: SKIP (no writable RGBA32F on this Vulkan device)\n";return;
    }
    const bool gles=d.info().backend==gfx::Backend::GLES3;
    const bool impacts=!vulkan;   // Vulkan refuses impact feedback (no readback route there)
    Rng r(0x5fe7u);
    // 3000 slots: live, dormant (lifetime 0), nearly expired and fresh particles, a third below the bounce plane.
    std::vector<SpectraFxGpuSeed> seeds(3000);
    for(size_t i=0;i<seeds.size();++i){
        auto& s=seeds[i];
        s.position={fxevo::unit(r)*40-20,fxevo::unit(r)*12-2,fxevo::unit(r)*40-20};
        s.velocity={fxevo::unit(r)*16-8,fxevo::unit(r)*20-6,fxevo::unit(r)*16-8};
        s.lifetime=i%11==0?0.0f:0.05f+fxevo::unit(r)*3;
        s.age=s.lifetime*fxevo::unit(r)*(i%5==0?0.98f:0.5f);
    }
    SpectraFxGpuEvolution gpu;
    require(gpu.init(d,seeds,impacts),"fx evolution init ("+gpu.lastError()+")",d);
    SpectraFxGpuEnvironment env;
    env.acceleration={0.5f,-9.81f,-0.25f};env.damping=0.985f;env.collideGround=true;env.groundHeight=0.25f;
    env.restitution=0.4f;env.tangentRetention=0.75f;env.reportImpacts=impacts;
    SpectraFxEvolutionParams p;
    p.dt=1.0f/60.0f;p.damping=env.damping;p.acceleration=env.acceleration;p.collideGround=true;
    p.groundHeight=env.groundHeight;p.restitution=env.restitution;p.tangentRetention=env.tangentRetention;
    std::vector<render::float4> pos(seeds.size()),vel(seeds.size());
    for(size_t i=0;i<seeds.size();++i){
        pos[i]={seeds[i].position.x,seeds[i].position.y,seeds[i].position.z,seeds[i].age};
        vel[i]={seeds[i].velocity.x,seeds[i].velocity.y,seeds[i].velocity.z,seeds[i].lifetime};
    }
    std::vector<float> remaining(seeds.size());
    std::vector<uint8_t> hit(seeds.size());
    constexpr int kSteps=90;
    for(int step=0;step<kSteps;++step){
        submit(d,[&]{return gpu.step(p.dt,env)||(std::cout<<gpu.lastError()<<'\n',false);});
        for(size_t i=0;i<seeds.size();++i)hit[i]=spectraFxEvolveParticle(pos[i],vel[i],p,remaining[i])?1:0;
    }
    std::vector<render::float4> gp(seeds.size()),gv(seeds.size());
    require(d.readBuffer(gpu.positionBuffer(),gp.data(),gp.size()*sizeof(render::float4)),"read positions",d);
    require(d.readBuffer(gpu.velocityBuffer(),gv.data(),gv.size()*sizeof(render::float4)),"read velocities",d);
    double maxErr=0;size_t over=0;
    auto cmp=[&](float g,float c){
        const double e=std::abs(double(g)-double(c));
        maxErr=std::max(maxErr,e);
        if(!std::isfinite(g)||e>2e-3+2e-4*std::abs(double(c)))++over;
    };
    for(size_t i=0;i<seeds.size();++i){
        cmp(gp[i].x,pos[i].x);cmp(gp[i].y,pos[i].y);cmp(gp[i].z,pos[i].z);cmp(gp[i].w,pos[i].w);
        cmp(gv[i].x,vel[i].x);cmp(gv[i].y,vel[i].y);cmp(gv[i].z,vel[i].z);cmp(gv[i].w,vel[i].w);
    }
    // Boundary particles (a bounce one step apart) may differ; never more than 0.5% of the components.
    if(over>seeds.size()*8/200)
        throw std::runtime_error("fx particle evolution: "+std::to_string(over)+" components beyond tolerance, max error "+std::to_string(maxErr));
    size_t flagDiff=0;
    if(impacts){
        std::vector<render::float4> ev(seeds.size());
        require(d.readBuffer(gpu.impactBuffer(),ev.data(),ev.size()*sizeof(render::float4)),"read impacts",d);
        for(size_t i=0;i<seeds.size();++i)if((ev[i].w>0.5f)!=(hit[i]!=0))++flagDiff;
        if(flagDiff>seeds.size()/200)throw std::runtime_error("fx particle evolution: impact flags differ for "+std::to_string(flagDiff)+" particles");
    }
    double maxRemaining=0;
    if(gles){
        std::vector<render::float4> out(seeds.size());
        require(d.readBuffer(gpu.renderBuffer(),out.data(),out.size()*sizeof(render::float4)),"read render output",d);
        for(size_t i=0;i<seeds.size();++i)maxRemaining=std::max(maxRemaining,std::abs(double(out[i].w)-double(remaining[i])));
        if(maxRemaining>1e-3)throw std::runtime_error("fx particle evolution: render output differs, max "+std::to_string(maxRemaining));
    }
    gpu.shutdown();
    std::cout<<"fx particle evolution: "<<seeds.size()<<" particles x "<<kSteps<<" steps, max error "<<maxErr
             <<", components over tolerance "<<over<<(impacts?", impact flag differences "+std::to_string(flagDiff):std::string())
             <<(gles?", render output max error "+std::to_string(maxRemaining):std::string())<<" OK\n";
}
// Row 0 of a texture of one float4 for each pixel.
inline std::vector<render::float4> readFloats(gfx::Device& d,gfx::TextureHandle texture){
    auto result=std::make_shared<gfx::TextureReadbackResult>();
    submit(d,[&]{return d.readTextureAsync(texture,{},[result](gfx::TextureReadbackResult r){*result=std::move(r);});});
    for(int i=0;i<12&&!result->success();++i){d.beginFrame(8,8);d.endFrame();}
    require(result->success(),"read texture",d);
    std::vector<render::float4> out(result->pixels.size()/sizeof(render::float4));
    std::memcpy(out.data(),result->pixels.data(),out.size()*sizeof(render::float4));
    return out;
}
// The alpha sort and the packing of live particles, that the renderer uses on Metal only, against a stable sort and a plain list.
inline void runFxSortAndPack(gfx::Device& d){
    if(d.info().backend==gfx::Backend::GLES3||!d.supportsStorageTexture(gfx::PixelFormat::RGBA32F,gfx::TextureDimension::Texture2D))return;
    constexpr uint32_t kWidth=256,kCount=1500,kPadded=2048,kCells=kWidth*6;
    Rng r(0x50f7u);
    std::vector<render::float4> drawn(kCells);
    for(uint32_t i=0;i<kCount;++i)
        drawn[i]={fxevo::unit(r)*40-20,fxevo::unit(r)*12-2,float(r.range(-9,9)),i%7==0?0.0f:fxevo::unit(r)}; // many at one depth
    gfx::TextureDesc td{};
    td.width=int(kWidth);td.height=int(kCells/kWidth);td.format=gfx::PixelFormat::RGBA32F;td.filter=gfx::Filter::Nearest;td.data=drawn.data();
    const auto source=d.createTexture(td);
    td.data=nullptr;td.storage=true;
    const auto sorted=d.createTexture(td),packed=d.createTexture(td);
    require(source.valid()&&sorted.valid()&&packed.valid(),"fx sort textures",d);
    const bool metal=d.info().backend==gfx::Backend::Metal;
    const compute::Kernel sortKernel=compute::particles::sortByDepth(),packKernel=compute::particles::packSeen();
    const auto sort=compute::createPipeline(d,sortKernel,"fx sort"),pack=compute::createPipeline(d,packKernel,"fx pack");
    require(sort.valid()&&pack.valid(),"fx sort pipelines",d);
    Buffers b(d);
    const auto items=b.make(kPadded*8),count=b.upload(std::vector<uint32_t>{0,0,0,0}),command=b.make(sizeof(gfx::DrawIndexedIndirectCommand));
    struct alignas(16) Sort{render::float4 eye{},forward{};uint32_t count,padded,width,stage,step,mode,pad[2];} p{};
    p.eye={1,2,3,0};p.forward={0,0,1,0};p.count=kCount;p.padded=kPadded;p.width=kWidth;
    auto run=[&](uint32_t mode,uint32_t stage,uint32_t step,uint32_t threads){
        p.mode=mode;p.stage=stage;p.step=step;
        submit(d,[&]{
            if(!d.beginCompute(sort))return false;
            d.setComputeBuffer(0,items);
            const bool bound=d.bindComputeStorageTexture(0,sorted);
            d.setComputeTexture(int(sortKernel.textureSlot(metal,0)),source);
            d.setComputeUniforms(&p,sizeof p);
            const bool ok=bound&&d.dispatchChecked(threads);d.endCompute();return ok;
        });
    };
    run(0,0,0,kPadded);
    for(uint32_t stage=2;stage<=kPadded;stage<<=1)
        for(uint32_t step=stage>>1;step;step>>=1)run(1,stage,step,kPadded/2);
    run(2,0,0,kCount);
    std::vector<uint32_t> order(kCount);
    std::iota(order.begin(),order.end(),0u);
    std::stable_sort(order.begin(),order.end(),[&](uint32_t x,uint32_t y){
        const bool sx=drawn[x].w>0,sy=drawn[y].w>0;
        return sx!=sy?sx:sx&&drawn[x].z>drawn[y].z;
    });
    const auto got=readFloats(d,sorted);
    for(uint32_t i=0;i<kCount;++i)
        if(uint32_t(got[i].x)!=order[i])throw std::runtime_error("fx sort: place "+std::to_string(i)+" has particle "+std::to_string(got[i].x));
    struct alignas(16) Pack{uint32_t count,width,mode,padding;} q{kCount,kWidth,0,0};
    for(q.mode=0;q.mode<2;++q.mode)submit(d,[&]{
        if(!d.beginCompute(pack))return false;
        d.setComputeBuffer(0,count);d.setComputeBuffer(1,command);
        const bool bound=d.bindComputeStorageTexture(0,packed);
        d.setComputeTexture(int(packKernel.textureSlot(metal,0)),source);
        d.setComputeUniforms(&q,sizeof q);
        const bool ok=bound&&d.dispatchChecked(q.mode?1u:kCount);d.endCompute();return ok;
    });
    const auto args=b.read<uint32_t>(command,5);
    const auto dense=readFloats(d,packed);
    std::vector<uint32_t> live,want;
    for(uint32_t i=0;i<kCount;++i)if(drawn[i].w>0)want.push_back(i);
    if(args!=std::vector<uint32_t>{6,uint32_t(want.size()),0,0,0})throw std::runtime_error("fx pack: wrong draw command");
    for(size_t i=0;i<want.size();++i)live.push_back(uint32_t(dense[i].x));
    std::sort(live.begin(),live.end());
    if(live!=want)throw std::runtime_error("fx pack: not each live particle once");
    for(auto h:{sort,pack})d.destroyCompute(h);
    for(auto h:{source,sorted,packed})d.destroyTexture(h);
    std::cout<<"fx sort and pack: "<<kCount<<" particles, "<<want.size()<<" live OK\n";
}
} // namespace nemi::computegpu::test
