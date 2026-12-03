#pragma once
// Lower a pure scalar closure of the existing Texture Graph into an
// immutable, bounded point-query program. No texture, mesh or new graph
// asset format. Unsupported operations keep the existing baked path.
#include "MacroSurfaceGraphMetric.h"
#include "MacroSurfaceRayTransition.h"
#include <bit>
#include <array>
#include <optional>
#include <span>
#include <utility>
#include <limits>

namespace aiverse::render::macro {
inline constexpr uint32_t maxSurfaceRayInstructions=24,maxSurfaceRayMorphs=6;
inline constexpr uint32_t maxSurfaceRayIntervals=128,maxSurfaceRayStack=24;
enum class SurfaceRayOp:uint8_t{
    Morph,Constant,Height,Layer,Add,Subtract,Multiply,Min,Max,Invert,Remap,Blend
};
struct SurfaceRayInstruction {
    SurfaceRayOp op=SurfaceRayOp::Constant;
    std::array<uint8_t,3> inputs{};
    float a=0,b=0;
    texture_graph::MacroMorphSpec morph{};
};
struct SurfaceRayRange {float value=0,error=0;}; // normalized signed-height encoding
enum class SurfaceRayStatus:uint32_t {Invalid=0,Miss=1,Hit=2,Indeterminate=3,NearContact=4};
struct alignas(16) SurfaceRayQuery {
    float4 chart{}; // canonical UV, projected footprint metres, maximum ray metres
    float4 toward{0,0,1,0}; // normalized metric chart ray, w reserved zero
};
struct alignas(16) SurfaceRayResult {
    float4 hit{}; // positive ray metres, SurfaceRayStatus as exact float, visited intervals, residual metres
    float4 normal{0,0,1,0}; // chart-local geometric normal; w = conservative ray interval width
    SurfaceRayStatus status()const noexcept{return SurfaceRayStatus(uint32_t(hit.y));}
};
static_assert(sizeof(SurfaceRayQuery)==32&&sizeof(SurfaceRayResult)==32);
static_assert(alignof(SurfaceRayQuery)==16&&alignof(SurfaceRayResult)==16);

class SurfaceRayProgram {
public:
    static std::optional<SurfaceRayProgram> compile(const texture_graph::Program& source,
            std::string* error=nullptr){
        using namespace texture_graph;
        const auto fail=[&](const char* why)->std::optional<SurfaceRayProgram>{if(error)*error=why;return {};};
        try{
            SurfaceRayProgram p;
            if(!surfaceGraphMetric(source,p.metric_,error))return {};
            const size_t count=source.nodes.size(),target=source.outputs.at("height");
            std::vector<uint8_t> needed(count),done(count);
            std::vector<int> remap(count,-1);needed[target]=1;
            for(auto it=source.order.rbegin();it!=source.order.rend();++it){
                if(*it>=count)return fail("invalid MACRO ray graph order");
                if(needed[*it])for(auto dep:source.nodes[*it].inputs){
                    if(dep>=count)return fail("invalid MACRO ray dependency");
                    needed[dep]=1;
                }
            }
            p.minFeature_=std::min(p.metric_.tileU,p.metric_.tileV)*.5f;
            unsigned morphs=0;
            for(auto i:source.order){
                if(i>=count||done[i])return fail("invalid MACRO ray graph order");
                done[i]=1;
                if(!needed[i])continue;
                if(p.code_.size()>=maxSurfaceRayInstructions)return fail("MACRO ray instruction budget exceeded");
                const auto& node=source.nodes[i];if(!node.info||node.inputs.size()>3)return fail("invalid MACRO ray instruction");
                SurfaceRayInstruction ins;
                for(size_t j=0;j<node.inputs.size();++j){
                    const auto dep=node.inputs[j];
                    if(dep>=count||remap[dep]<0)return fail("MACRO ray graph is not topological");
                    ins.inputs[j]=uint8_t(remap[dep]);
                }
                const std::string_view id=node.info->id;
                const auto& q=node.parameters;
                if(macroMorphId(id)>=0){
                    if(++morphs>maxSurfaceRayMorphs)return fail("MACRO ray morphology budget exceeded");
                    ins.op=SurfaceRayOp::Morph;ins.morph=macroMorphSpec(id,q);
                    const auto& m=ins.morph;
                    p.periodU_=std::max(p.periodU_,m.periodU);p.periodV_=std::max(p.periodV_,m.periodV);
                    const float pitch=std::min(m.tileU/m.periodU,m.tileV/m.periodV);
                    p.minFeature_=std::min(p.minFeature_,.6f*m.width*pitch);
                    p.maxMorphFeature_=std::max(p.maxMorphFeature_,2.f*m.width*pitch);
                }else if(id=="constant"){ins.op=SurfaceRayOp::Constant;ins.a=scalar(q["value"],.5f);}
                else if(id=="macroHeight"){ins.op=SurfaceRayOp::Height;const auto h=macroHeightSpec(q);ins.a=.5f*h.amplitude/h.bound;}
                else if(id=="macroLayer")ins.op=SurfaceRayOp::Layer;
                else if(id=="add")ins.op=SurfaceRayOp::Add;
                else if(id=="subtract")ins.op=SurfaceRayOp::Subtract;
                else if(id=="multiply")ins.op=SurfaceRayOp::Multiply;
                else if(id=="min")ins.op=SurfaceRayOp::Min;
                else if(id=="max")ins.op=SurfaceRayOp::Max;
                else if(id=="invert")ins.op=SurfaceRayOp::Invert;
                else if(id=="remap"){ins.op=SurfaceRayOp::Remap;ins.a=scalar(q["low"],0);ins.b=scalar(q["high"],1)-ins.a;}
                else if(id=="blend")ins.op=SurfaceRayOp::Blend;
                else return fail("MACRO ray graph contains an unsupported scalar operation; use baked relief");
                if(node.inputs.size()!=node.info->inputs.size()||node.info->output!=Kind::Scalar)
                    return fail("MACRO ray graph requires scalar closure");
                remap[i]=int(p.code_.size());p.code_.push_back(ins);
            }
            if(p.code_.empty()||remap[target]<0)return fail("MACRO ray height output is unreachable");
            p.output_=uint8_t(remap[target]);
            // Evaluate the constant closure left when every morphology has
            // faded out. A positive authored baseline must not disappear
            // because the camera can no longer resolve a tiny feature.
            p.farPositive_=p.field({0,0},{},std::numeric_limits<float>::max()).value>.5f;
            if(error)error->clear();return p;
        }catch(const std::exception& e){if(error)*error=e.what();return {};}
    }
    const texture_graph::MetricNormalSpec& metric()const noexcept{return metric_;}
    std::span<const SurfaceRayInstruction> instructions()const noexcept{return code_;}
    uint8_t output()const noexcept{return output_;}
    int periodU()const noexcept{return periodU_;}int periodV()const noexcept{return periodV_;}
    float minFeature()const noexcept{return minFeature_;}
    float maxMorphFeature()const noexcept{return maxMorphFeature_;}
    bool farPositive()const noexcept{return farPositive_;}
    float presentationBlendWeight(float footprint,float cosine)const noexcept{
        return surfaceRayBlendWeight(footprint,maxMorphFeature_,farPositive_,cosine);
    }
    // Conservative early admission, before the physical shader fade starts.
    // Use the LARGEST contributing morphology, not the smallest normal
    // differentiation step. Unknown screen scale keeps the candidate.
    bool potentiallyVisible(double pixelsPerMetre)const noexcept{
        return farPositive_||!std::isfinite(pixelsPerMetre)||pixelsPerMetre<=0.||
            (maxMorphFeature_>0.f&&pixelsPerMetre*maxMorphFeature_>=surfaceRayAdmissionPixels);
    }
    // Exact specialization identity. No hash collision, node name, JSON
    // spelling, graph pointer, authored bake resolution or object padding.
    std::string specializationKey()const{
        std::string key;key.reserve(64+64*code_.size());
        const auto word=[&](uint32_t x){for(unsigned i=0;i<4;++i)key.push_back(char((x>>(8*i))&255u));};
        const auto f=[&](float x){word(std::bit_cast<uint32_t>(x));};
        word(2); // source specialization ABI revision: continuous presentation transition
        f(metric_.tileU);f(metric_.tileV);f(metric_.bound);
        word(uint32_t(periodU_));word(uint32_t(periodV_));f(minFeature_);
        word(output_);word(uint32_t(code_.size()));
        for(const auto& n:code_){
            word(uint32_t(n.op));for(auto i:n.inputs)word(i);f(n.a);f(n.b);
            if(n.op==SurfaceRayOp::Morph){
                const auto& m=n.morph;
                word(uint32_t(m.kind));word(uint32_t(m.periodU));word(uint32_t(m.periodV));
                f(m.tileU);f(m.tileV);f(m.width);f(m.jitter);f(m.density);
                word(m.seed);word(m.alongU?1u:0u);
            }
        }
        return key;
    }
    // Conservative variation of the periodic field in a centered UV box.
    // The sqrt ellipsoid edge is Holder-continuous, NOT Lipschitz.
    // Smooth distance-difference cells and periodic ridge/gate branches have
    // bounded slopes. Treat numeric error separately at the ray interval.
    static float morphError(const texture_graph::MacroMorphSpec& s,float2 radius,float fade,float value=0.f)noexcept{
        using texture_graph::MacroMorph;
        const float dx=std::abs(radius.x)*s.periodU,dy=std::abs(radius.y)*s.periodV;
        const float d=std::sqrt(dx*dx+dy*dy),r=.6f*s.width;
        float e=0;
        switch(MacroMorph(s.kind)){
            case MacroMorph::Grains:{
                // The squared grain cap is Lipschitz even at the rim. Away
                // from zero, |a-b|=|a²-b²|/(a+b) <= |a²-b²|/a.
                // Taking the maximum over sites preserves the squared bound.
                const float squared=std::min(1.f,2.f*d/r);
                e=std::sqrt(squared);
                if(value>0.f)e=std::min(e,squared*fade/value);
                break;
            }
            case MacroMorph::Pores:e=2.f*d/r;break;
            case MacroMorph::Flakes:e=1.414214f*d/r;break;
            case MacroMorph::Cells:case MacroMorph::Cracks:e=3.f*d/s.width;break;
            case MacroMorph::Fibres:case MacroMorph::Veins:case MacroMorph::Scratches:
                e=5.f*d/s.width+20.f*d;break;
        }
        return std::min(1.f,e)*fade;
    }
    SurfaceRayRange field(float2 uv,float2 radius,float footprint)const noexcept{
        std::array<SurfaceRayRange,maxSurfaceRayInstructions> values{};
        for(size_t i=0;i<code_.size();++i){
            const auto& n=code_[i];const auto a=values[n.inputs[0]],b=values[n.inputs[1]],c=values[n.inputs[2]];
            SurfaceRayRange r;
            switch(n.op){
                case SurfaceRayOp::Morph:{
                    const float fade=texture_graph::macroMorphFootprintFade(n.morph,footprint);
                    r.value=texture_graph::sampleMacroMorphFiltered(n.morph,uv.x,uv.y,fade);
                    r.error=morphError(n.morph,radius,fade,r.value);break;
                }
                case SurfaceRayOp::Constant:r={n.a,0};break;
                case SurfaceRayOp::Height:r={.5f+a.value*n.a,a.error*std::abs(n.a)};break;
                case SurfaceRayOp::Layer:r={a.value+b.value-.5f,a.error+b.error};break;
                case SurfaceRayOp::Add:r={a.value+b.value,a.error+b.error};break;
                case SurfaceRayOp::Subtract:r={a.value-b.value,a.error+b.error};break;
                case SurfaceRayOp::Multiply:r={a.value*b.value,a.error+b.error};break;
                case SurfaceRayOp::Min:r={std::min(a.value,b.value),std::max(a.error,b.error)};break;
                case SurfaceRayOp::Max:r={std::max(a.value,b.value),std::max(a.error,b.error)};break;
                case SurfaceRayOp::Invert:r={1.f-a.value,a.error};break;
                case SurfaceRayOp::Remap:r={n.a+n.b*a.value,std::abs(n.b)*a.error};break;
                case SurfaceRayOp::Blend:r={a.value+(b.value-a.value)*c.value,std::max(a.error,b.error)+c.error};break;
            }
            values[i]={std::clamp(r.value,0.f,1.f),std::clamp(r.error,0.f,1.f)};
        }
        return values[output_];
    }
    // Local positive ray on the original metric chart. Traverse intervals
    // from the greatest ray displacement toward base, not fixed steps.
    // A nonempty uncertainty interval without a bracket/contact cannot be
    // discarded. Return Indeterminate instead of a potentially farther hit.
    SurfaceRayResult trace(const SurfaceRayQuery& ray)const noexcept{
        const auto finish=[](SurfaceRayStatus s,uint32_t visits){
            SurfaceRayResult r;r.hit.y=float(s);r.hit.z=float(visits);return r;
        };
        const auto finite=[](float f){return std::isfinite(f);};
        const auto q=ray.chart,d=ray.toward;
        const float norm2=d.x*d.x+d.y*d.y+d.z*d.z;
        if(!finite(q.x)||!finite(q.y)||!finite(q.z)||!finite(q.w)||q.z<0||q.w<=0||
           !finite(norm2)||std::abs(norm2-1.f)>1e-3f||d.w!=0||
           std::abs(q.x)*periodU_>=65536.f||std::abs(q.y)*periodV_>=65536.f)
            return finish(SurfaceRayStatus::Invalid,0);
        if(d.z<.6f)return finish(SurfaceRayStatus::Miss,0);
        const float bound=metric_.bound,tol=std::max(1e-12f,bound*.0005f);
        const float hi=std::min(bound/d.z,q.w);
        if(!(hi>tol))return finish(SurfaceRayStatus::Miss,0);
        const float2 velocity{d.x/metric_.tileU,d.y/metric_.tileV};
        if(std::abs(velocity.x)*hi*periodU_>=4096.f||std::abs(velocity.y)*hi*periodV_>=4096.f)
            return finish(SurfaceRayStatus::Indeterminate,0);
        const float2 base{texture_graph::macroGraphFract(q.x),texture_graph::macroGraphFract(q.y)};
        const float fp=std::max(q.z,std::max(std::abs(q.x)*metric_.tileU+std::abs(d.x)*hi,
            std::abs(q.y)*metric_.tileV+std::abs(d.y)*hi)*0.0000002384185791015625f);
        const auto uv=[&](float t){return float2{base.x+velocity.x*t,base.y+velocity.y*t};};
        const auto height=[&](float2 p){return (2.f*field(p,{},fp).value-1.f)*bound;};
        const auto residual=[&](float t){return height(uv(t))-t*d.z;};
        const auto contact=[&](float t,SurfaceRayStatus status,uint32_t visits,float span){
            if(!(t>0.f&&t<q.w))return finish(SurfaceRayStatus::Indeterminate,visits);
            auto result=finish(status,visits);result.hit.x=t;result.hit.w=std::abs(residual(t));
            const auto p=uv(t);
            const float step=std::max(minFeature_*.01f,std::min(fp*.25f,minFeature_*.25f));
            const float hx=(height({p.x+step/metric_.tileU,p.y})-height({p.x-step/metric_.tileU,p.y}))/(2.f*step);
            const float hy=(height({p.x,p.y+step/metric_.tileV})-height({p.x,p.y-step/metric_.tileV}))/(2.f*step);
            const auto n=normalize(float3{-hx,-hy,1.f});
            if(!finite(n.x)||!finite(n.y)||!finite(n.z))return finish(SurfaceRayStatus::Indeterminate,visits);
            result.normal={n.x,n.y,n.z,span};return result;
        };
        struct Interval{float lo,hi;};
        std::array<Interval,maxSurfaceRayStack> stack{};
        uint32_t top=1,visits=0;stack[0]={tol,hi};
        while(top&&visits<maxSurfaceRayIntervals){
            const auto interval=stack[--top];++visits;
            const float span=interval.hi-interval.lo,mid=interval.lo+.5f*span;
            const auto f=field(uv(mid),{std::abs(velocity.x)*span*.5f,std::abs(velocity.y)*span*.5f},fp);
            const float upper=(2.f*std::min(1.f,f.value+f.error)-1.f)*bound;
            const float lower=(2.f*std::max(0.f,f.value-f.error)-1.f)*bound;
            const float round=bound*0.00001f;
            if(upper+round<interval.lo*d.z||lower-round>interval.hi*d.z)continue;
            if(span<=tol){
                const float a=residual(interval.lo),b=residual(interval.hi);
                if((a>=0&&b<=0)||(a<=0&&b>=0)){
                    const float t=a==b?interval.hi:interval.lo+span*std::clamp(a/(a-b),0.f,1.f);
                    return contact(t,SurfaceRayStatus::Hit,visits,span);
                }
                // A near-contact is explicitly distinct from a bracketed
                // root, including tangent hits and the terminal clip.
                const float m=residual(mid);
                float best=interval.hi,e=std::abs(b);
                if(std::abs(m)<e){best=mid;e=std::abs(m);}
                if(std::abs(a)<e){best=interval.lo;e=std::abs(a);}
                if(e<=tol*d.z)return contact(best,SurfaceRayStatus::NearContact,visits,span);
                return finish(SurfaceRayStatus::Indeterminate,visits);
            }
            if(top+2>maxSurfaceRayStack||mid==interval.lo||mid==interval.hi)
                return finish(SurfaceRayStatus::Indeterminate,visits);
            stack[top++]={interval.lo,mid};stack[top++]={mid,interval.hi};
        }
        return finish(top?SurfaceRayStatus::Indeterminate:SurfaceRayStatus::Miss,visits);
    }
private:
    SurfaceRayProgram()=default;
    texture_graph::MetricNormalSpec metric_{};
    std::vector<SurfaceRayInstruction> code_;
    uint8_t output_=0;int periodU_=1,periodV_=1;float minFeature_=0,maxMorphFeature_=0;
    bool farPositive_=false;
};
} // namespace aiverse::render::macro
