#pragma once
// Direct procedural chart evaluation. Generate shader FUNCTIONS from the
// checked scalar closure, not user shader strings. The compute entry point
// is a bounded diagnostic adapter; future raster/lighting hosts can borrow
// the same functions. No baked texture, descriptor or mesh is read.
#include "MacroSurfaceRayProgram.h"
#include "MacroSurfaceRayReintersection.h"
#include "graph/TextureGraphGpu.h"

namespace nemi::render::macro {
inline constexpr uint32_t maxSurfaceRayBatch=256;
inline std::string surfaceRayShaderFunctions(const SurfaceRayProgram& p){
    using texture_graph::gpu::literal;
    std::string s=texture_graph::gpu::useMacroMorph;
    s+=R"MSL(
float2 srMorph(float2 uv,float2 radius,float footprint,int kind,int pu,int pv,
               float width,float jitter,float density,uint seed,bool alongU,float feature){
 float fade=footprint<=0.0f?1.0f:smoothstep(1.0f,3.0f,feature/footprint);
 float v=morph_field(uv,kind,pu,pv,width,jitter,density,seed,alongU,fade);
 float dx=abs(radius.x)*float(pu),dy=abs(radius.y)*float(pv);
 float d=sqrt(dx*dx+dy*dy),r=.6f*width,e=0.0f;
 if(kind==0){
  float squared=min(1.0f,2.0f*d/r);
  e=sqrt(squared);
  if(v>0.0f)e=min(e,squared*fade/v);
 }
 else if(kind==5)e=2.0f*d/r;
 else if(kind==6)e=1.414214f*d/r;
 else if(kind==2||kind==4)e=3.0f*d/width;
 else e=5.0f*d/width+20.0f*d;
 return float2(v,min(1.0f,e)*fade);
}
)MSL";
    s+="#if defined(__METAL_VERSION__) && defined(NEMI_PAIRED_RAY_FRAGMENT)\n"
       "__attribute__((noinline))\n#endif\n"
       "float2 srField(float2 uv,float2 radius,float footprint){\n";
    for(size_t i=0;i<p.instructions().size();++i){
        const auto& n=p.instructions()[i];
        const auto slot=[&](size_t k){return "sr"+std::to_string(n.inputs[k]);};
        const auto a=slot(0),b=slot(1),c=slot(2);
        std::string value,error,expr;
        switch(n.op){
            case SurfaceRayOp::Morph:{
                const auto& m=n.morph;
                const float feature=2.f*m.width*std::min(m.tileU/float(m.periodU),m.tileV/float(m.periodV));
                expr="srMorph(uv,radius,footprint,"+std::to_string(m.kind)+","+std::to_string(m.periodU)+","+
                    std::to_string(m.periodV)+","+literal(m.width)+","+literal(m.jitter)+","+literal(m.density)+","+
                    std::to_string(m.seed)+"u,"+(m.alongU?"true":"false")+","+literal(feature)+")";
                break;
            }
            case SurfaceRayOp::Constant:value=literal(n.a);error="0.0f";break;
            case SurfaceRayOp::Height:value="0.5f+"+a+".x*"+literal(n.a);error=a+".y*"+literal(std::abs(n.a));break;
            case SurfaceRayOp::Layer:value=a+".x+"+b+".x-0.5f";error=a+".y+"+b+".y";break;
            case SurfaceRayOp::Add:value=a+".x+"+b+".x";error=a+".y+"+b+".y";break;
            case SurfaceRayOp::Subtract:value=a+".x-"+b+".x";error=a+".y+"+b+".y";break;
            case SurfaceRayOp::Multiply:value=a+".x*"+b+".x";error=a+".y+"+b+".y";break;
            case SurfaceRayOp::Min:value="min("+a+".x,"+b+".x)";error="max("+a+".y,"+b+".y)";break;
            case SurfaceRayOp::Max:value="max("+a+".x,"+b+".x)";error="max("+a+".y,"+b+".y)";break;
            case SurfaceRayOp::Invert:value="1.0f-"+a+".x";error=a+".y";break;
            case SurfaceRayOp::Remap:value=literal(n.a)+"+"+literal(n.b)+"*"+a+".x";error=literal(std::abs(n.b))+"*"+a+".y";break;
            case SurfaceRayOp::Blend:value=a+".x+("+b+".x-"+a+".x)*"+c+".x";error="max("+a+".y,"+b+".y)+"+c+".y";break;
        }
        if(expr.empty())expr="float2("+value+","+error+")";
        s+=" float2 sr"+std::to_string(i)+"=clamp("+expr+",0.0f,1.0f);\n";
    }
    s+=" return sr"+std::to_string(p.output())+";\n}\n";
    const auto& m=p.metric();
    s+="float srBound(){return "+literal(m.bound)+";}\n";
    s+="float2 srMetric(){return float2("+literal(m.tileU)+","+literal(m.tileV)+");}\n";
    s+="float2 srPeriods(){return float2("+std::to_string(p.periodU())+".0f,"+std::to_string(p.periodV())+".0f);}\n";
    s+="float srFeature(){return "+literal(p.minFeature())+";}\n";
    s+="float srTransitionFeature(){return "+literal(p.maxMorphFeature())+";}\n";
    s+="bool srFarPositive(){return "+std::string(p.farPositive()?"true":"false")+";}\n";
    s+="float srPresentationWeight(float fp,float cosine){\n"
       " if(!((fp>=0.0f)&&(fp<=3.402823466e38f)))return 0.0f;\n"
       " float angle=smoothstep("+literal(surfaceRayBlendStartCosine)+","+literal(surfaceRayBlendEndCosine)+",cosine);\n"+
       " float feature=srTransitionFeature();\n"
       " float scale=srFarPositive()?1.0f:feature<=0.0f?0.0f:fp<=0.0f?1.0f:smoothstep("+
       literal(surfaceRayBlendStartPixels)+","+literal(surfaceRayBlendEndPixels)+",feature/fp);\n"
       " return angle*scale;\n}\n";
    s+=R"MSL(
struct SurfaceRayShaderResult {float4 hit;float4 normal;};
SurfaceRayShaderResult srFinish(uint status,uint visits){
 SurfaceRayShaderResult r;r.hit=float4(0.0f,float(status),float(visits),0.0f);
 r.normal=float4(0.0f,0.0f,1.0f,0.0f);return r;
}
bool srFinite(float x){return abs(x)<=3.402823466e38f;}
float srHeight(float2 uv,float fp){return (2.0f*srField(uv,float2(0.0f),fp).x-1.0f)*srBound();}
float srResidual(float2 base,float2 velocity,float t,float z,float fp){
 return srHeight(base+velocity*t,fp)-t*z;
}
SurfaceRayShaderResult srContact(float2 base,float2 velocity,float z,float fp,float maxRay,
        float t,uint status,uint visits,float span){
 if(!(t>0.0f&&t<maxRay))return srFinish(3u,visits);
 SurfaceRayShaderResult result=srFinish(status,visits);
 result.hit.x=t;result.hit.w=abs(srResidual(base,velocity,t,z,fp));
 float2 uv=base+velocity*t,metric=srMetric();
 float step=max(srFeature()*.01f,min(fp*.25f,srFeature()*.25f));
 float2 dx=float2(step/metric.x,0.0f),dy=float2(0.0f,step/metric.y);
 float hx=(srHeight(uv+dx,fp)-srHeight(uv-dx,fp))/(2.0f*step);
 float hy=(srHeight(uv+dy,fp)-srHeight(uv-dy,fp))/(2.0f*step);
 float3 n=normalize(float3(-hx,-hy,1.0f));
 if(!srFinite(n.x)||!srFinite(n.y)||!srFinite(n.z))return srFinish(3u,visits);
 result.normal=float4(n,span);return result;
}
#if defined(__METAL_VERSION__) && defined(NEMI_PAIRED_RAY_FRAGMENT)
__attribute__((noinline))
#endif
SurfaceRayShaderResult srTrace(float4 q,float4 d){
 float norm2=dot(d.xyz,d.xyz);float2 periods=srPeriods(),metric=srMetric();
 if(!srFinite(q.x)||!srFinite(q.y)||!srFinite(q.z)||!srFinite(q.w)||q.z<0.0f||q.w<=0.0f||
    !srFinite(norm2)||abs(norm2-1.0f)>1e-3f||d.w!=0.0f||
    abs(q.x)*periods.x>=65536.0f||abs(q.y)*periods.y>=65536.0f)return srFinish(0u,0u);
 if(d.z<.6f)return srFinish(1u,0u);
 float bound=srBound(),tol=max(1e-12f,bound*.0005f),hi=min(bound/d.z,q.w);
 if(!(hi>tol))return srFinish(1u,0u);
 float2 velocity=d.xy/metric;
 if(abs(velocity.x)*hi*periods.x>=4096.0f||abs(velocity.y)*hi*periods.y>=4096.0f)return srFinish(3u,0u);
 float2 base=float2(morph_fract(q.x),morph_fract(q.y));
 float fp=max(q.z,max(abs(q.x)*metric.x+abs(d.x)*hi,
                       abs(q.y)*metric.y+abs(d.y)*hi)*0.0000002384185791015625f);
 float2 stack[24];uint top=1u,visits=0u;stack[0]=float2(tol,hi);
 while(top!=0u&&visits<128u){
  float2 interval=stack[--top];++visits;
  float span=interval.y-interval.x,mid=interval.x+.5f*span;
  float2 f=srField(base+velocity*mid,abs(velocity)*span*.5f,fp);
  float upper=(2.0f*min(1.0f,f.x+f.y)-1.0f)*bound;
  float lower=(2.0f*max(0.0f,f.x-f.y)-1.0f)*bound;
  float roundoff=bound*.00001f;
  if(upper+roundoff<interval.x*d.z||lower-roundoff>interval.y*d.z)continue;
  if(span<=tol){
   float a=srResidual(base,velocity,interval.x,d.z,fp),b=srResidual(base,velocity,interval.y,d.z,fp);
   if((a>=0.0f&&b<=0.0f)||(a<=0.0f&&b>=0.0f)){
    float t=a==b?interval.y:interval.x+span*clamp(a/(a-b),0.0f,1.0f);
    return srContact(base,velocity,d.z,fp,q.w,t,2u,visits,span);
   }
   float m=srResidual(base,velocity,mid,d.z,fp),best=interval.y,e=abs(b);
   if(abs(m)<e){best=mid;e=abs(m);}
   if(abs(a)<e){best=interval.x;e=abs(a);}
   if(e<=tol*d.z)return srContact(base,velocity,d.z,fp,q.w,best,4u,visits,span);
   return srFinish(3u,visits);
  }
  if(top+2u>24u||mid==interval.x||mid==interval.y)return srFinish(3u,visits);
  stack[top++]=float2(interval.x,mid);stack[top++]=float2(mid,interval.y);
 }
 return srFinish(top!=0u?3u:1u,visits);
}
)MSL";
    return s;
}
inline texture_graph::gpu::Source compileSurfaceRayCompute(const SurfaceRayProgram& p,uint32_t count){
    using namespace texture_graph::gpu;
    if(!count||count>maxSurfaceRayBatch)throw std::invalid_argument("MACRO ray batch exceeds 1..256 queries");
    auto common=surfaceRayShaderFunctions(p);
    const auto body="if(tid>="+std::to_string(count)+"u)return; SurfaceRayShaderResult r=srTrace(rays[tid*2u],rays[tid*2u+1u]);\n"
        "results[tid*2u]=r.hit;results[tid*2u+1u]=r.normal;}\n";
    Source out;
    out.msl=metalSource("#include <metal_stdlib>\nusing namespace metal;\n"+common+
        "kernel void cs_main(device float4* results [[buffer(0)]],device const float4* rays [[buffer(1)]],uint tid [[thread_position_in_grid]]){\n"+body);
    out.glsl=materializedGlsl(common+
        "layout(std430,set=0,binding=12) writeonly buffer Results { float4 results[]; };\n"
        "layout(std430,set=0,binding=13) readonly buffer Rays { float4 rays[]; };\n"
        "void main(){uint tid=gl_GlobalInvocationID.x;\n"+body);
    return out;
}

// Shared material-local reintersection kernel. The two ray queries are
// explicit inputs: this diagnostic neither fetches geometry nor invents
// a previous camera ray. At most two existing 128-interval searches.
inline std::string surfaceRayPairShaderFunctions(const SurfaceRayProgram& p){
    auto s=surfaceRayShaderFunctions(p);
    s+=R"MSL(
struct SurfaceRayPairShaderResult {
 SurfaceRayShaderResult current; SurfaceRayShaderResult previous; float4 match;
};
bool srPairValid(float4 q,float4 d){
 float norm2=dot(d.xyz,d.xyz);float2 periods=srPeriods();
 return srFinite(q.x)&&srFinite(q.y)&&srFinite(q.z)&&srFinite(q.w)&&q.z>=0.0f&&q.w>0.0f&&
    srFinite(norm2)&&abs(norm2-1.0f)<=1e-3f&&d.w==0.0f&&
    abs(q.x)*periods.x<65536.0f&&abs(q.y)*periods.y<65536.0f;
}
bool srPairResolved(float4 q,float4 d){
 if(d.z<.8f)return false;
 float2 m=srMetric();float hi=min(srBound()/d.z,q.w);
 float fp=max(q.z,max(abs(q.x)*m.x+abs(d.x)*hi,
    abs(q.y)*m.y+abs(d.y)*hi)*0.0000002384185791015625f);
 return srFinite(fp)&&srFeature()>0.0f&&fp<=srFeature()&&srPresentationWeight(fp,d.z)==1.0f;
}
bool srPairRoot(SurfaceRayShaderResult r){
 float tol=max(1e-12f,srBound()*.0005f);
 return r.hit.y==2.0f&&srFinite(r.hit.x)&&r.hit.x>0.0f&&
    r.hit.z>=1.0f&&r.hit.z<=128.0f&&r.hit.w>=0.0f&&r.hit.w<=srBound()*.001f&&
    r.normal.w>0.0f&&r.normal.w<=tol&&
    srFinite(r.normal.x)&&srFinite(r.normal.y)&&srFinite(r.normal.z);
}
SurfaceRayPairShaderResult srReintersect(float4 a,float4 da,float4 b,float4 db){
 SurfaceRayPairShaderResult r;
 r.current=srFinish(0u,0u);r.previous=srFinish(0u,0u);r.match=float4(0.0f);
 if(!srPairValid(a,da)||!srPairValid(b,db))return r;
 r.match.x=1.0f;
 if(!srPairResolved(a,da)||!srPairResolved(b,db))return r;
 r.current=srTrace(a,da);r.match.x=2.0f;
 if(!srPairRoot(r.current))return r;
 r.previous=srTrace(b,db);r.match.x=3.0f;
 if(!srPairRoot(r.previous))return r;
 float ta=r.current.hit.x,tb=r.previous.hit.x;float2 m=srMetric();
 float3 delta=float3((b.x-a.x)*m.x+db.x*tb-da.x*ta,
    (b.y-a.y)*m.y+db.y*tb-da.y*ta,db.z*tb-da.z*ta);
 float coordinateMagnitude=max((abs(a.x)+abs(b.x))*m.x,(abs(a.y)+abs(b.y))*m.y);
 float reserve=r.current.normal.w+r.previous.normal.w+0.000002f*(coordinateMagnitude+ta+tb);
 float separation=length(delta),limit=min(.00005f,srFeature()/64.0f);
 r.match=float4(4.0f,separation,reserve,limit);
 if(srFinite(separation)&&srFinite(reserve)&&limit>0.0f&&
    separation+reserve<=limit&&dot(r.current.normal.xyz,r.previous.normal.xyz)>=.99f)r.match.x=5.0f;
 return r;
}
)MSL";
    return s;
}
inline texture_graph::gpu::Source compileSurfaceRayPairCompute(const SurfaceRayProgram& p,uint32_t count){
    using namespace texture_graph::gpu;
    if(!count||count>maxSurfaceRayPairBatch)throw std::invalid_argument("MACRO ray pair batch exceeds 1..128 pairs");
    auto common=surfaceRayPairShaderFunctions(p);
    const auto body="if(tid>="+std::to_string(count)+"u)return; uint a=tid*4u,b=tid*5u;\n"
        "SurfaceRayPairShaderResult r=srReintersect(rays[a],rays[a+1u],rays[a+2u],rays[a+3u]);\n"
        "results[b]=r.current.hit;results[b+1u]=r.current.normal;results[b+2u]=r.previous.hit;"
        "results[b+3u]=r.previous.normal;results[b+4u]=r.match;}\n";
    Source out;
    out.msl=metalSource("#include <metal_stdlib>\nusing namespace metal;\n"+common+
        "kernel void cs_main(device float4* results [[buffer(0)]],device const float4* rays [[buffer(1)]],uint tid [[thread_position_in_grid]]){\n"+body);
    out.glsl=materializedGlsl(common+
        "layout(std430,set=0,binding=12) writeonly buffer Results { float4 results[]; };\n"
        "layout(std430,set=0,binding=13) readonly buffer Rays { float4 rays[]; };\n"
        "void main(){uint tid=gl_GlobalInvocationID.x;\n"+body);
    return out;
}
} // namespace nemi::render::macro
