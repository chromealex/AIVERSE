// The two opaque PBR evaluations share this source and the undisplaced surface UV.
// An unresolved footprint integrates both fully shaded endpoints in the HDR target.
#pragma once
#include <string>
namespace aiverse::render::macro {
inline constexpr char particleMixKernel[]=R"(
uint mixSiteHash(MIX_I2 c, uint seed) {
    uint h=(uint(c.x)*0x9e3779b9u)^(uint(c.y)*0x85ebca6bu)^seed;
    h^=h>>16u; h*=0x7feb352du; h^=h>>15u; h*=0x846ca68bu; return h^(h>>16u);
}
float mixSiteRank(uint h,float fraction,float weightFootprint) {
    float rank=(float(h>>12u)+0.5)/1048576.0;
    if(weightFootprint<=0.000001)return float(rank<fraction);
    return smoothstep(rank-weightFootprint,rank+weightFootprint,fraction);
}
float particleCoverage(MIX_F2 uv, MIX_F4 params, float vertexAlpha) {
    float fraction=params.z<0.0?(-params.z-1.0)*vertexAlpha:params.z;
    float weightFootprint=0.5*(abs(MIX_DX(fraction))+abs(MIX_DY(fraction)));
    MIX_F2 p=uv*params.xy;
    float footprint=max(length(MIX_DX(p)),length(MIX_DY(p)));
    if(fraction<=0.0||fraction>=1.0||footprint>=1.25)return clamp(fraction,0.0,1.0);
    uint seed=MIX_BITS(params.w);
    MIX_I2 origin=MIX_I2(floor(p));
    MIX_F2 local=fract(p);
    float d1=9.0,d2=9.0,r1=0.0,r2=0.0;
    for(int y=-1;y<=1;++y)for(int x=-1;x<=1;++x){
        MIX_I2 offset=MIX_I2(x,y);
        uint h=mixSiteHash(origin+offset,seed);
        MIX_F2 jitter=MIX_F2(float(h&1023u),float((h>>10u)&1023u))/1023.0;
        MIX_F2 delta=MIX_F2(offset)+0.25+0.5*jitter-local;
        float d=dot(delta,delta);
        float rank=mixSiteRank(mixSiteHash(origin+offset,seed^0xad90777du),fraction,weightFootprint);
        if(d<d1){d2=d1;r2=r1;d1=d;r1=rank;}
        else if(d<d2){d2=d;r2=rank;}
    }
    float edge=smoothstep(0.0,max(footprint,0.00001),sqrt(d2)-sqrt(d1));
    float resolved=mix(0.5*(r1+r2),r1,edge);
    return mix(resolved,fraction,smoothstep(0.35,1.25,footprint));
}
)";
inline bool injectParticleMix(std::string& vs,std::string& fs,std::string& msl){
    const auto replace=[](std::string& s,const char* old,const std::string& value){
        const auto i=s.find(old);if(i==std::string::npos)return false;
        s.replace(i,std::char_traits<char>::length(old),value);return true;
    };
    const std::string gl="#define MIX_I2 ivec2\n#define MIX_F2 vec2\n#define MIX_F4 vec4\n#define MIX_DX dFdx\n#define MIX_DY dFdy\n#define MIX_BITS floatBitsToUint\n";
    const std::string metal="#define MIX_I2 int2\n#define MIX_F2 float2\n#define MIX_F4 float4\n#define MIX_DX dfdx\n#define MIX_DY dfdy\n#define MIX_BITS as_type<uint>\n";
    const auto fragment=msl.rfind("\nfragment ");if(fragment==std::string::npos)return false;
    msl.insert(fragment,"\n"+metal+particleMixKernel);
    if(!replace(vs,"out vec4 v_col;","out vec4 v_col; out vec2 particleUv;")||
       !replace(vs,"v_col = a_col;","v_col = a_col; particleUv=a_uv;")||
       !replace(fs,"in vec4 v_col;","in vec4 v_col; in vec2 particleUv;")||
       !replace(fs,"void main() {",gl+particleMixKernel+"\nvoid main() {")||
       !replace(msl,"float3 wpos; float3 opos; float3 nrm; float2 uv;","float3 wpos; float3 opos; float3 nrm; float2 uv; float2 particleUv;")||
       !replace(msl,"o.col = in.col;","o.col = in.col; o.particleUv=in.uv;"))return false;
    for(const bool isMetal:{false,true}){
        auto& source=isMetal?msl:fs;
        const std::string weight=isMetal?"particleCoverage(in.particleUv,m.eyeOptics,in.col.a)":
            "particleCoverage(particleUv,m_eyeOptics,v_col.a)";
        const std::string discard=isMetal?"discard_fragment();":"discard;";
        if(!replace(source,"// Actor aperture:", "float particleWeight="+weight+";\n"
            "#if MACRO_PARTICLE_SIDE == 1\n    if(particleWeight>=1.0) "+discard+"\n"
            "#else\n    if(particleWeight<=0.0) "+discard+"\n#endif\n    // Actor aperture:"))return false;
        const char* depth=isMetal?"macroDepth = macroHit.depth;":"gl_FragDepth = macroHit.depth;";
        if(source.find(depth)!=std::string::npos)
            replace(source,depth,std::string(depth)+"\n    if(particleWeight>0.0 && particleWeight<1.0) "+
                (isMetal?"macroDepth=in.pos.z;":"gl_FragDepth=gl_FragCoord.z;"));
        const char* alpha=isMetal?"base.a * in.tint.a":"base.a * v_tint.a";
        if(!replace(source,alpha,"(MACRO_PARTICLE_SIDE==2 ? particleWeight : 1.0)"))return false;
    }
    return true;
}
} // namespace aiverse::render::macro
