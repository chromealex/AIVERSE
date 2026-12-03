#pragma once
// Metric, periodic microstructure masks for the EXISTING Texture Graph.
// No new DAG, mesh, per-grain objects, physics or material/shader owner.
// Coordinates are chart UV; feature scales are metres. Positive [0,1]
// masks can be assigned either raised or recessed height by macroHeight.
#include "engine/render/MacroAppearanceShared.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>
#include <string_view>

namespace aiverse::render::texture_graph {
enum class MacroMorph : int { Grains=0,Fibres,Cells,Veins,Cracks,Pores,Flakes,Scratches };
inline constexpr std::array<std::string_view,8> macroMorphNames{
    "macroGrains","macroFibres","macroCells","macroVeins","macroCracks","macroPores","macroFlakes","macroScratches"};
inline int macroMorphId(std::string_view name)noexcept{
    for(size_t i=0;i<macroMorphNames.size();++i)if(macroMorphNames[i]==name)return int(i);
    return -1;
}
struct MacroMorphSpec {
    int kind=-1,periodU=1,periodV=1;
    float tileU=.01f,tileV=.01f,width=.4f,jitter=.6f,density=1.f;
    uint32_t seed=1;
    bool alongU=true;
};
inline float macroGraphFinite(const Json& p,const char* key,float fallback,float lo,float hi){
    if(!p.has(key))return fallback;
    const auto& j=p[key];const double v=j.toDouble();
    if(!j.isNumber()||!std::isfinite(v)||v<lo||v>hi)throw std::invalid_argument(std::string("invalid metric surface parameter: ")+key);
    return float(v);
}
// The authored repeat is exact. Do not silently rescale a microscopic
// feature to fit a nonintegral number of sites or an unbounded search.
inline int macroGraphPeriod(float tile,float feature){
    const double r=double(tile)/feature,rounded=std::round(r);
    if(!std::isfinite(r)||rounded<1||rounded>256||std::abs(r-rounded)>1e-4*std::max(1.,rounded))
        throw std::invalid_argument("MACRO feature extent must divide the metric tile into 1..256 whole periods");
    return int(rounded);
}
// Finite caps have radius < 0.5 pitches. A centre anywhere inside its
// own cell still needs only the existing 3x3 search on CPU and GPU.
// Keep the tighter bound for continuous ridges and nearest-pair fields.
inline float macroJitterLimit(std::string_view op)noexcept{
    return op=="macroGrains"||op=="macroPores"||op=="macroFlakes"?2.f:1.f;
}
inline MacroMorphSpec macroMorphSpec(std::string_view op,const Json& q){
    MacroMorphSpec s;s.kind=macroMorphId(op);
    if(s.kind<0)return s;
    s.tileU=macroGraphFinite(q,"tileMetresU",.01f,1e-5f,1e4f);
    s.tileV=macroGraphFinite(q,"tileMetresV",.01f,1e-5f,1e4f);
    s.periodU=macroGraphPeriod(s.tileU,macroGraphFinite(q,"featureMetresU",.001f,1e-6f,1e4f));
    s.periodV=macroGraphPeriod(s.tileV,macroGraphFinite(q,"featureMetresV",.001f,1e-6f,1e4f));
    s.width=macroGraphFinite(q,"width",.4f,.02f,.49f);
    s.jitter=macroGraphFinite(q,"jitter",.6f,0.f,macroJitterLimit(op));
    s.density=macroGraphFinite(q,"density",1.f,0.f,1.f);
    if(q.has("seed")){
        const auto& j=q["seed"];const double v=j.toDouble();
        if(!j.isNumber()||!std::isfinite(v)||v<0||v>4294967295.||std::floor(v)!=v)
            throw std::invalid_argument("MACRO seed must be uint32");
        s.seed=uint32_t(v);
    }
    const auto axis=q.getStr("axis","u");
    if((q.has("axis")&&!q["axis"].isString())||(axis!="u"&&axis!="v"))
        throw std::invalid_argument("MACRO direction must be u or v");
    s.alongU=axis=="u";return s;
}
inline float macroGraphSmooth(float a,float b,float x)noexcept{
    const float t=std::clamp((x-a)/(b-a),0.f,1.f);return t*t*(3.f-2.f*t);
}
inline float macroGraphFract(float x)noexcept{return x-std::floor(x);}
inline int macroGraphWrap(int x,int n)noexcept{return ((x%n)+n)%n;}
inline float macroGraphRandom(const MacroMorphSpec& s,int x,int y,uint32_t channel)noexcept{
    return float(macro::appearanceLatticeHash(s.seed,uint32_t(macroGraphWrap(x,s.periodU)),
        uint32_t(macroGraphWrap(y,s.periodV)),channel)>>8u)*(1.f/16777215.f);
}
// Nine neighboring sites, including the periodic edge. These are bounded
// artistic morphology fields, not biological simulation/exact Voronoi SDF.
inline float sampleMacroMorphFiltered(const MacroMorphSpec& s,float u,float v,float fade)noexcept{
    if(s.kind<0||!std::isfinite(u)||!std::isfinite(v)||!(fade>0.f))return 0.f;
    const float x=macroGraphFract(u)*s.periodU,y=macroGraphFract(v)*s.periodV;
    const int ix=int(std::floor(x)),iy=int(std::floor(y));
    const float fx=x-ix,fy=y-iy;
    const auto kind=MacroMorph(s.kind);
    float mask=0.f;
    if(kind==MacroMorph::Fibres||kind==MacroMorph::Scratches||kind==MacroMorph::Veins){
        const float along=s.alongU?x:y,across=s.alongU?y:x;
        const int row=int(std::floor(across));
        // Continuous periodic ridge; vary offset using only the transverse
        // row identity. Search adjacent rows for cross-boundary continuity.
        for(int k=-1;k<=1;++k){
            const int r=row+k;const int a=s.alongU?0:r,b=s.alongU?r:0;
            if(macroGraphRandom(s,a,b,0)>=s.density&&s.density<1.f)continue;
            const float centre=float(r)+.5f+(macroGraphRandom(s,a,b,1)-.5f)*s.jitter*.5f;
            const float wave=std::abs(macroGraphFract(along)-.5f)*2.f;
            const float displacement=kind==MacroMorph::Veins?.35f*wave:kind==MacroMorph::Fibres?.12f*s.jitter*wave:0.f;
            float ridge=1.f-macroGraphSmooth(0.f,s.width,std::abs(across-centre-displacement));
            if(kind==MacroMorph::Veins){
                const float other=1.f-macroGraphSmooth(0.f,s.width*.65f,std::abs(across-centre+displacement));
                ridge=std::max(ridge,other*.75f);
            }
            if(kind==MacroMorph::Scratches){
                const int seg=int(std::floor(along));
                const int sx=s.alongU?seg:r,sy=s.alongU?r:seg;
                const float len=.24f+.24f*macroGraphRandom(s,sx,sy,2);
                const float gate=1.f-macroGraphSmooth(len*.65f,len,std::abs(macroGraphFract(along)-.5f));
                ridge*=gate;
            }
            mask=std::max(mask,ridge);
        }
    }else{
        float d1=10.f,d2=10.f;
        for(int dy=-1;dy<=1;++dy)for(int dx=-1;dx<=1;++dx){
            const int a=ix+dx,b=iy+dy;
            const float cx=float(dx)+.5f+(macroGraphRandom(s,a,b,1)-.5f)*s.jitter*.5f-fx;
            const float cy=float(dy)+.5f+(macroGraphRandom(s,a,b,2)-.5f)*s.jitter*.5f-fy;
            const float d=std::sqrt(cx*cx+cy*cy);
            if(d<d1){d2=d1;d1=d;}else d2=std::min(d2,d);
            if(kind==MacroMorph::Cells||kind==MacroMorph::Cracks)continue;
            if(macroGraphRandom(s,a,b,0)>=s.density&&s.density<1.f)continue;
            const float radius=s.width*(.6f+.4f*macroGraphRandom(s,a,b,3));
            const float q=d/radius;
            const float shape=kind==MacroMorph::Flakes?std::max(0.f,1.f-(std::abs(cx)+std::abs(cy))/radius):
                kind==MacroMorph::Pores?std::max(0.f,1.f-q*q):std::sqrt(std::max(0.f,1.f-q*q));
            mask=std::max(mask,shape*(.55f+.45f*macroGraphRandom(s,a,b,4)));
        }
        if(kind==MacroMorph::Cells||kind==MacroMorph::Cracks){
            const float interior=macroGraphSmooth(0.f,s.width,std::max(0.f,d2-d1));
            mask=(kind==MacroMorph::Cells?interior:1.f-interior)*s.density;
        }
    }
    return std::clamp(mask*fade,0.f,1.f);
}
// The existing texture-bake route retains its original resolution policy.
// A ray uses physical projected footprint instead, independent of bake size.
inline float sampleMacroMorph(const MacroMorphSpec& s,float u,float v,int resolution)noexcept{
    if(resolution<=0)return 0.f;
    const float pixels=float(resolution)/float(std::max(s.periodU,s.periodV))*s.width*2.f;
    return sampleMacroMorphFiltered(s,u,v,macroGraphSmooth(1.f,3.f,pixels));
}
inline float macroMorphFootprintFade(const MacroMorphSpec& s,float footprint)noexcept{
    const float width=2.f*s.width*std::min(s.tileU/float(s.periodU),s.tileV/float(s.periodV));
    return footprint<=0.f?1.f:macroGraphSmooth(1.f,3.f,width/footprint);
}
struct MacroHeightSpec {float amplitude=0,bound=.001f;};
inline MacroHeightSpec macroHeightSpec(const Json& q){
    MacroHeightSpec s;
    s.amplitude=macroGraphFinite(q,"amplitudeMetres",.0001f,-10.f,10.f);
    s.bound=macroGraphFinite(q,"reliefBoundMetres",.001f,1e-9f,10.f);
    if(std::abs(s.amplitude)>s.bound)throw std::invalid_argument("MACRO layer amplitude exceeds signed relief bound");
    return s;
}
inline float macroHeightValue(float mask,MacroHeightSpec h)noexcept{
    return std::clamp(.5f+.5f*mask*(h.amplitude/h.bound),0.f,1.f);
}
struct MetricNormalSpec {bool physical=false;float tileU=.01f,tileV=.01f,bound=.001f;};
inline MetricNormalSpec metricNormalSpec(const Json& q){
    const auto mode=q.getStr("normalMetric","legacy");
    if((q.has("normalMetric")&&!q["normalMetric"].isString())||(mode!="legacy"&&mode!="physical"))
        throw std::invalid_argument("invalid normal metric mode");
    MetricNormalSpec s;s.physical=mode=="physical";
    s.tileU=macroGraphFinite(q,"tileMetresU",.01f,1e-5f,1e4f);
    s.tileV=macroGraphFinite(q,"tileMetresV",.01f,1e-5f,1e4f);
    s.bound=macroGraphFinite(q,"reliefBoundMetres",.001f,1e-9f,10.f);
    return s;
}
inline std::array<float,2> macroNormalFactors(const MetricNormalSpec& s,float legacyStrength,int n)noexcept{
    if(s.physical)return {s.bound*float(n)/s.tileU,s.bound*float(n)/s.tileV};
    const float k=legacyStrength*float(n)/256.f;return {k,-k};
}

// Same bounded scalar field used by the existing Metal and Vulkan graph
// compilers. MSL vector tokens are rewritten by their shared GLSL lowering.
inline constexpr const char* macroMorphShader=R"MSL(
uint mgMix(uint x){x^=x>>16u;x*=0x7feb352du;x^=x>>15u;x*=0x846ca68bu;x^=x>>16u;return x;}
int mgWrap(int x,int n){return ((x%n)+n)%n;}
float mgRandom(int x,int y,int pu,int pv,uint seed,uint channel){
 uint h=mgMix(seed^mgMix(uint(mgWrap(x,pu)))^mgMix(uint(mgWrap(y,pv))^0xa942d51bu)^mgMix(channel));
 return float(h>>8u)*(1.0f/16777215.0f);
}
float mgFract(float x){return x-floor(x);}
float mgMorphField(float2 uv,int kind,int pu,int pv,float width,float jitter,float density,uint seed,bool alongU,float fade){
 float x=mgFract(uv.x)*float(pu),y=mgFract(uv.y)*float(pv);
 if(fade<=0.0f)return 0.0f;
 int ix=int(floor(x)),iy=int(floor(y));float fx=x-float(ix),fy=y-float(iy);
 float mask=0.0f;
 if(kind==1||kind==3||kind==7){
  float along=alongU?x:y,across=alongU?y:x;int row=int(floor(across));
  for(int k=-1;k<=1;++k){
   int r=row+k,a=alongU?0:r,b=alongU?r:0;
   if(density<1.0f&&mgRandom(a,b,pu,pv,seed,0u)>=density)continue;
   float centre=float(r)+.5f+(mgRandom(a,b,pu,pv,seed,1u)-.5f)*jitter*.5f;
   float wave=abs(mgFract(along)-.5f)*2.0f;
   float displacement=kind==3?.35f*wave:kind==1?.12f*jitter*wave:0.0f;
   float ridge=1.0f-smoothstep(0.0f,width,abs(across-centre-displacement));
   if(kind==3)ridge=max(ridge,(1.0f-smoothstep(0.0f,width*.65f,abs(across-centre+displacement)))*.75f);
   if(kind==7){
    int seg=int(floor(along)),sx=alongU?seg:r,sy=alongU?r:seg;
    float len=.24f+.24f*mgRandom(sx,sy,pu,pv,seed,2u);
    ridge*=1.0f-smoothstep(len*.65f,len,abs(mgFract(along)-.5f));
   }
   mask=max(mask,ridge);
  }
 }else{
  float d1=10.0f,d2=10.0f;
  // Compact caps stay in their own cell when even the largest radius
  // plus the maximum centre displacement is below half a period.
  // Cells/cracks need the two nearest sites even outside their support.
  int reach=(kind!=2&&kind!=4&&width+jitter*.25f<.5f)?0:1;
  for(int dy=-reach;dy<=reach;++dy)for(int dx=-reach;dx<=reach;++dx){
   int a=ix+dx,b=iy+dy;
   float cx=float(dx)+.5f+(mgRandom(a,b,pu,pv,seed,1u)-.5f)*jitter*.5f-fx;
   float cy=float(dy)+.5f+(mgRandom(a,b,pu,pv,seed,2u)-.5f)*jitter*.5f-fy;
   float d=sqrt(cx*cx+cy*cy);if(d<d1){d2=d1;d1=d;}else d2=min(d2,d);
   if(kind==2||kind==4)continue;
   if(density<1.0f&&mgRandom(a,b,pu,pv,seed,0u)>=density)continue;
   float radius=width*(.6f+.4f*mgRandom(a,b,pu,pv,seed,3u)),q=d/radius;
   float shape=kind==6?max(0.0f,1.0f-(abs(cx)+abs(cy))/radius):kind==5?max(0.0f,1.0f-q*q):sqrt(max(0.0f,1.0f-q*q));
   mask=max(mask,shape*(.55f+.45f*mgRandom(a,b,pu,pv,seed,4u)));
  }
  if(kind==2||kind==4){
   float interior=smoothstep(0.0f,width,max(0.0f,d2-d1));
   mask=(kind==2?interior:1.0f-interior)*density;
  }
 }
 return clamp(mask*fade,0.0f,1.0f);
}
float mgMorph(float2 uv,int kind,int pu,int pv,float width,float jitter,float density,uint seed,bool alongU,int resolution){
 float fade=smoothstep(1.0f,3.0f,float(resolution)/float(max(pu,pv))*width*2.0f);
 return mgMorphField(uv,kind,pu,pv,width,jitter,density,seed,alongU,fade);
}
)MSL";
} // namespace aiverse::render::texture_graph
