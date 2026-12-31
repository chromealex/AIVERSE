#include "Volume.h"
#include "Xpbd.h"
#include "VolumeMetal.h"
#include "engine/gfx/Gfx.h"
#include <algorithm>
#include <bit>
#include <set>
#include <stdexcept>

namespace nemi::cloth {
namespace {
using uint=unsigned;
using Packed=Vec;
#include "VolumeTypes.inc"
static_assert(sizeof(Node)==84&&sizeof(Constraint)==28&&sizeof(Sample)==28&&sizeof(Control)==64);
struct Mesh {
    std::vector<Node> nodes;
    std::vector<Constraint> rules;
    std::vector<uint> offsets{0};
    Control ctrl{};
    // Extend the cloth coloring to constraints with up to four endpoints.
    void color(const std::vector<Constraint>& list){
        std::vector<uint64_t> used(nodes.size());
        std::array<std::vector<Constraint>,64> groups;
        for(auto e:list){
            auto mask=used[e.a]|used[e.b];
            if(e.c!=e.d)mask|=used[e.c]|used[e.d];
            const unsigned color=std::countr_one(mask);
            if(color>=groups.size())throw std::runtime_error("Too many volume constraint colors");
            groups[color].push_back(e);
            uint64_t bit=uint64_t{1}<<color;
            used[e.a]|=bit;used[e.b]|=bit;
            if(e.c!=e.d){used[e.c]|=bit;used[e.d]|=bit;}
        }
        for(auto& g:groups)if(!g.empty()){
            rules.insert(rules.end(),g.begin(),g.end());offsets.push_back(uint(rules.size()));
        }
    }
};
float six(Vec a,Vec b,Vec c,Vec d){return dot(b-a,cross(c-a,d-a));}
Mesh prepare(const Lattice& l,VolumeRun& run,std::span<const Vec> initial){
    Mesh mesh;
    const uint n=l.cells,m=n+1;
    if((n!=2&&n!=4)||!(l.side>=.04f&&l.side<=.2f&&l.bulkPa>=10000&&l.bulkPa<=1e7f))
        throw std::invalid_argument("Invalid volume resolution, side or bulk modulus");
    for(auto& layer:{l.lower,l.upper})
        if(!(layer.youngPa>=1000&&layer.youngPa<=2e5f&&layer.density>=100&&layer.density<=3000&&
             layer.viscosity>=0&&layer.viscosity<=100&&layer.recovery>=0&&layer.recovery<=500&&
             layer.fiberRatio>=1&&layer.fiberRatio<=10&&length(layer.fiber)>.001f&&length(layer.fiber)<1e4f))
            throw std::invalid_argument("Invalid volume material");
    auto& u=mesh.ctrl;
    u.count=m*m*m;u.h=1.f/120;
    const float dx=l.side/n;
    u.scale=1/(dx*dx);u.separation=l.selfContact?.6f*dx:0;u.exclude2=3.01f*dx*dx;
    if(!initial.empty()&&initial.size()!=u.count)throw std::invalid_argument("Wrong initial particle count");
    auto index=[m](uint x,uint y,uint z){return x+m*(y+m*z);};
    std::vector<float> mass(u.count);
    for(uint z=0;z<m;++z)for(uint y=0;y<m;++y)for(uint x=0;x<m;++x){
        auto& node=mesh.nodes.emplace_back();
        auto& layer=y*2>=n?l.upper:l.lower;
        node.rest={dx*x-l.side*.5f,dx*y,dx*z-l.side*.5f};
        node.p=initial.empty()?node.rest:initial[index(x,y,z)];
        if(!(length(node.p)<1))throw std::invalid_argument("Invalid initial coordinate");
        node.drag=std::exp(-layer.viscosity*u.h);node.returnK=layer.recovery;
        run.rest.push_back(node.rest);
    }
    std::vector<Constraint> volumes,edges;
    std::set<std::pair<uint,uint>> seen;
    for(uint z=0;z<n;++z)for(uint y=0;y<n;++y)for(uint x=0;x<n;++x){
        uint a=index(x,y,z),d=index(x+1,y+1,z+1);
        std::array<uint,3> step{1,m,m*m};
        do{
            uint b=a+step[0],c=b+step[1];
            auto& p=run.rest;
            if(six(p[a],p[b],p[c],p[d])<0)std::swap(b,c);
            std::array<uint,4> ids{a,b,c,d};
            run.tetrahedra.push_back(ids);
            volumes.push_back({a,b,c,d,six(p[a],p[b],p[c],p[d])*u.scale,6/(l.bulkPa*dx*u.h*u.h),0});
            for(uint i:ids){
                mass[i]+=(y*2>=n?l.upper:l.lower).density*dx*dx*dx/24;
                for(uint j:ids)if(i<j&&seen.emplace(i,j).second){
                    auto& layer=p[i].y+p[j].y>=l.side?l.upper:l.lower;
                    auto v=p[i]-p[j];float f=dot(normalize(v),normalize(layer.fiber));
                    float k=layer.youngPa*dx*(1+(layer.fiberRatio-1)*f*f);
                    edges.push_back({i,j,0,0,length(v),1/(k*u.h*u.h),0});
                }
            }
        }while(std::next_permutation(step.begin(),step.end()));
    }
    for(uint i=0;i<u.count;++i)mesh.nodes[i].w=l.pinBase&&run.rest[i].y==0?0:1/mass[i];
    mesh.color(edges);mesh.color(volumes);
    u.total=uint(mesh.rules.size());u.groups=uint(mesh.offsets.size()-1);
    return mesh;
}
void cpu(Mesh& mesh,Sample* output,SphereCorrection contact){
    constexpr uint lane=0,stride=1;
    auto* nodes=mesh.nodes.data();auto* constraints=mesh.rules.data();
    const auto& offsets=mesh.offsets;const auto& u=mesh.ctrl;
#define SYNC() ((void)0)
#include "VolumeStep.inc"
#undef SYNC
}
void bindProbe(Control& u,Probe p,uint frame){
    u.frame=frame;u.x=p.center.x;u.y=p.center.y;u.z=p.center.z;u.radius=p.radius;
    u.attached=p.attached;u.tx=p.target.x;u.ty=p.target.y;u.tz=p.target.z;
}
void compute(gfx::Device& device,Mesh& mesh,std::span<const Probe> probes,std::vector<Sample>& samples){
    if(!device.supportsCompute()||!device.supportsOffscreenFrames())throw std::runtime_error("Offscreen compute unavailable");
    auto shader=device.createCompute({volumeMetal,nullptr,"XPBD volume"});
    if(!shader.valid())throw std::runtime_error("Volume shader: "+device.lastError());
    auto buffer=[&](const auto& data){
        return device.createBuffer({gfx::BufferType::Storage,gfx::Usage::Immutable,
            data.size()*sizeof(data[0]),data.data(),"XPBD volume"});
    };
    std::array handles{buffer(mesh.nodes),buffer(mesh.rules),buffer(mesh.offsets),buffer(samples)};
    bool ok=std::all_of(handles.begin(),handles.end(),[](auto h){return h.valid();});
    if(ok&&device.beginOffscreenFrame()){
        ok=device.beginCompute(shader);
        if(ok){
            for(int i=0;i<4;++i)device.setComputeBuffer(i,handles[i]);
            for(uint i=0;i<probes.size()&&ok;++i){
                bindProbe(mesh.ctrl,probes[i],i);
                device.setComputeUniforms(&mesh.ctrl,sizeof(Control));
                device.dispatch(64,1);
                ok=device.computeDispatchSucceeded();
            }
            device.endCompute();
        }
        device.endFrame();
        ok=ok&&device.readBuffer(handles[3],samples.data(),samples.size()*sizeof(Sample));
    }else ok=false;
    for(auto h:handles)if(h.valid())device.destroyBuffer(h);
    device.destroyCompute(shader);
    if(!ok)throw std::runtime_error("Volume dispatch or readback failed: "+device.lastError());
}
} // namespace
static VolumeRun integrate(VolumeMotion* motion,const Lattice& l,std::span<const Probe> probes,SphereCorrection contact,
                         gfx::Device* device,std::span<const Vec> initial){
    if(!contact||probes.empty()||probes.size()>240)throw std::invalid_argument("Expected 1–240 probe samples");
    for(auto p:probes)if(!(p.radius>=0&&p.radius<=.2f&&length(p.center)<1))
        throw std::invalid_argument("Invalid probe");
    VolumeRun run;
    auto mesh=prepare(l,run,initial);
    auto count=mesh.ctrl.count;
    if(motion){
        if(motion->previous.size()!=initial.size())
            throw std::invalid_argument("Incomplete volume motion");
        for(size_t i=0;i<initial.size();++i){
            auto& node=mesh.nodes[i];
            node.v=(node.p-motion->previous[i])*(1.f/mesh.ctrl.h);
            if(!(length(node.v)<100))throw std::invalid_argument("Invalid initial velocity");
        }
    }
    for(const auto& p:probes)if(p.attached>=0 &&
       (uint(p.attached)>=count || mesh.nodes[p.attached].w==0 || !(length(p.target)<1) || p.radius<=0))
        throw std::invalid_argument("Invalid probe attachment");
    std::vector<Sample> samples(count*probes.size());
    if(device)compute(*device,mesh,probes,samples);
    else for(uint i=0;i<probes.size();++i){
        bindProbe(mesh.ctrl,probes[i],i);cpu(mesh,samples.data(),contact);
    }
    for(uint i=0;i<probes.size();++i){
        auto& f=run.frames.emplace_back();
        for(uint j=0;j<count;++j){
            auto& s=samples[i*count+j];
            if(!(length(s.p)<1&&s.speed<100&&s.force>=0&&s.force<1e6f))
                throw std::runtime_error("Unstable volume step");
            f.positions.push_back(s.p);f.reactionN+=s.force;
            f.peakSpeed=std::max(f.peakSpeed,s.speed);f.contacts+=s.hits;f.selfPairs+=s.pairs;
        }
        double sum=0;
        for(auto [a,b,c,d]:run.tetrahedra){
            auto& p=f.positions;auto& r=run.rest;
            float ratio=six(p[a],p[b],p[c],p[d])/six(r[a],r[b],r[c],r[d]);
            sum+=ratio;f.minRatio=std::min(f.minRatio,ratio);
        }
        f.volumeRatio=float(sum/run.tetrahedra.size());
    }
    if(motion){
        auto previous=run.frames.size()>1 ? run.frames[run.frames.size()-2].positions :
                      initial.empty() ? run.rest : motion->current;
        *motion={std::move(previous),run.frames.back().positions};
    }
    return run;
}
VolumeRun simulateVolume(const Lattice& l,std::span<const Probe> probes,SphereCorrection contact,
                         gfx::Device* device,std::span<const Vec> initial){
    return integrate(nullptr,l,probes,contact,device,initial);
}
VolumeRun advanceVolume(VolumeMotion& motion,const Lattice& l,std::span<const Probe> probes,
                        SphereCorrection contact,gfx::Device* device){
    return integrate(&motion,l,probes,contact,device,motion.current);
}
} // namespace nemi::cloth
