#pragma once
// Optional canonical temporal variant. Use the same colour history and
// reconstruction as PRISMA, but require validated receiver provenance for
// each history tap. No independent MACRO colour history.
#include "MacroTemporalReceivers.h"
#include "PrismaShaders.h"
#include <string>
#include <vector>

namespace aiverse::render::prisma {
inline const char* kMacroReceiverHelpers=R"(
PF_FN bool macroReceiverDepthAgrees(float a,float b) {
    if(!(a>=0.0&&a<1.0&&b>=0.0&&b<1.0))return false;
#if defined(__METAL_VERSION__)
    uint x=as_type<uint>(a==0.0?0.0:a),y=as_type<uint>(b==0.0?0.0:b);
#else
    uint x=floatBitsToUint(a==0.0?0.0:a),y=floatBitsToUint(b==0.0?0.0:b);
#endif
    return (x>y?x-y:y-x)<=2u;
}
PF_FN bool macroReceiverValid(vec4 r,float depth){
    return macroReceiverDepthAgrees(r.x,depth)&&
        (r.w==1.0||r.w==2.0||r.w==3.0)&&r.y>=0.0&&r.y<=65535.0&&
        r.z>=0.0&&r.z<=65535.0&&floor(r.y)==r.y&&floor(r.z)==r.z&&r.y+r.z>0.0;
}
PF_FN bool macroReceiverSame(vec4 a,vec4 b){
    return a.y==b.y&&a.z==b.z&&a.w==b.w;
}
// 11 + 11 + 10 bits encoded as exact FP16 integer values, with one
// small owner/route tag. Native depth precision is not reduced.
PF_FN vec4 macroReceiverPack(vec4 r){
    if(!(r.x>=0.0&&r.x<1.0&&r.y>=1.0&&r.y<=32.0&&r.z==0.0&&
         floor(r.y)==r.y&&(r.w==1.0||r.w==2.0||r.w==3.0)))return vec4(0.0);
#if defined(__METAL_VERSION__)
    uint bits=as_type<uint>(r.x==0.0?0.0:r.x);
#else
    uint bits=floatBitsToUint(r.x==0.0?0.0:r.x);
#endif
    float tag=r.w==3.0?128.0+r.y:r.y*2.0+r.w-1.0;
    return vec4(float(bits&2047u),float((bits>>11u)&2047u),float(bits>>22u),tag);
}
PF_FN vec4 macroReceiverUnpack(vec4 p){
    if(!(p.x>=0.0&&p.x<=2047.0&&p.y>=0.0&&p.y<=2047.0&&
         p.z>=0.0&&p.z<=1023.0&&p.w>=2.0&&p.w<=160.0&&(p.w<=65.0||p.w>=129.0)&&
         floor(p.x)==p.x&&floor(p.y)==p.y&&floor(p.z)==p.z&&floor(p.w)==p.w))
        return vec4(1.0,0.0,0.0,0.0);
    uint bits=uint(p.x)|(uint(p.y)<<11u)|(uint(p.z)<<22u),tag=uint(p.w);
#if defined(__METAL_VERSION__)
    float d=as_type<float>(bits);
#else
    float d=uintBitsToFloat(bits);
#endif
    if(!(d>=0.0&&d<1.0))return vec4(1.0,0.0,0.0,0.0);
    return tag>=129u?vec4(d,float(tag-128u),0.0,3.0):vec4(d,float(tag>>1u),0.0,float(1u+(tag&1u)));
}
)";
// Shared in resolve and store. A bilinear current HDR footprint that
// spans more than one owner has no certifiable history. Reject it, do
// not smear a nearest owner label over mixed colour. At most four taps.
inline const char* kMacroReceiverCurrent=R"(
    vec4 receiver=TEX5(uv);
    if(inputPx.w>0.5)receiver=macroReceiverUnpack(receiver);
    bool receiverValid=macroReceiverValid(receiver,depth);
    vec2 sourcePixel=sampleS/inputPx.xy-vec2(0.5);
    vec2 sourceBase=floor(sourcePixel),sourceFrac=fract(sourcePixel);
    if(receiverValid){
        for(int ry=0;ry<2;++ry)for(int rx=0;rx<2;++rx){
            float wx=rx==0?1.0-sourceFrac.x:sourceFrac.x;
            float wy=ry==0?1.0-sourceFrac.y:sourceFrac.y;
            if(wx*wy<=0.00001)continue;
            vec2 tap=clamp((sourceBase+vec2(float(rx),float(ry))+vec2(0.5))*inputPx.xy,
                inputPx.xy*0.5,vec2(1.0)-inputPx.xy*0.5);
            vec4 r=TEX5(TUV(tap));
            if(inputPx.w>0.5)r=macroReceiverUnpack(r);
            if(!macroReceiverValid(r,TEX3(TUV(tap)).r)||!macroReceiverSame(r,receiver))
                receiverValid=false;
        }
    }
    if(!receiverValid)receiver=vec4(1.0,0.0,0.0,0.0);
    else receiver.x=depth;
)";
inline std::string macroReceiverStoreBody(){
    return std::string(R"(
    vec2 sampleS=clamp(s+jitter.xy,px.xy*0.5,vec2(1.0)-px.xy*0.5);
    vec2 uv=TUV(sampleS);
    float depth=TEX3(uv).r;
)")+kMacroReceiverCurrent+"\n    RETURN(macroReceiverPack(receiver));\n";
}
// The portable post shader generator exposes named vec4 fields. Generate a
// fixed set of fields and a bounded unrolled lookup; no dynamic buffer or
// texture indexing. Each row is current owner, prior owner, previous clip
// projection columns, in exactly the CPU ReceiverMotionMapping order.
inline void appendMacroReceiverFields(std::vector<std::string>& names){
    for(uint32_t i=0;i<macro::maxTemporalReceiverSources;++i){
        const auto n=std::to_string(i);
        names.push_back("receiverKey"+n);
        for(unsigned c=0;c<4;++c)names.push_back("receiverP"+n+"_"+std::to_string(c));
    }
}
inline bool replaceMacroReceiverAnchor(std::string& body,const std::string& oldText,const std::string& newText){
    const auto at=body.find(oldText);
    if(at==std::string::npos||body.find(oldText,at+oldText.size())!=std::string::npos)return false;
    body.replace(at,oldText.size(),newText);return true;
}
inline std::string macroReceiverResolveBody(){
    std::string body=kTemporalResolve;
    if(!replaceMacroReceiverAnchor(body,"    float depth=TEX3(uv).r;",
            std::string("    float depth=TEX3(uv).r;\n")+kMacroReceiverCurrent))return {};
    const std::string begin="    if(p0.y>0.5 && depth<0.99999) {";
    const std::string end="                vec2 pixel=previousUv/px.xy-vec2(0.5);";
    const auto at=body.find(begin),last=body.find(end);
    if(at==std::string::npos||last==std::string::npos||last<=at)return {};
    std::string mapping=R"(
    if(p0.y>0.5 && receiver.w>0.0) {
        // Reconstruct from the actual native depth texel centre, not the
        // fractional colour sample or the original flat triangle.
        vec2 nativeCentre=(floor(sampleS/inputPx.xy)+vec2(0.5))*inputPx.xy;
        vec4 clip=vec4(nativeCentre*2.0-vec2(1.0),p0.x>0.5?depth:depth*2.0-1.0,1.0);
        vec4 world=inv0*clip.x+inv1*clip.y+inv2*clip.z+inv3*clip.w;
        world=world/max(abs(world.w),0.000001)*(world.w<0.0?-1.0:1.0);
        vec4 prev=vec4(0.0);
        vec2 priorOwner=vec2(0.0);
        bool graphRayHistory=false;
)";
    for(uint32_t i=0;i<macro::maxTemporalReceiverSources;++i){
        const auto n=std::to_string(i),key="receiverKey"+n,p="receiverP"+n+"_";
        mapping+=(i?"        else if(":"        if(")+key+".x==receiver.y&&"+key+".y==receiver.z&&"+
            "abs("+key+".z)+"+key+".w>0.0){\n            graphRayHistory="+key+".z<0.0;\n            priorOwner=vec2(abs("+key+".z),"+key+".w);\n            prev=graphRayHistory?"+p+"0:("+p+"0*world.x+"+
            p+"1*world.y+"+p+"2*world.z+"+p+"3*world.w);\n        }\n";
    }
    mapping+=R"(
        if(priorOwner.x+priorOwner.y>0.0&&prev.w>0.00001&&
           (graphRayHistory?receiver.w==3.0:receiver.w!=3.0)) {
            float expected=graphRayHistory?depth:(p0.x>0.5?prev.z/prev.w:prev.z/prev.w*0.5+0.5);
            // Independent per-receiver motion; camera and rigid object
            // transform are already composed in the previous matrix.
            vec2 velocity=graphRayHistory?-prev.xy*inputPx.xy:nativeCentre-(prev.xy/prev.w*0.5+0.5);
            vec2 previousUv=graphRayHistory?nativeCentre+prev.xy*inputPx.xy:sampleS-velocity-jitter.zw;
            if(expected>=0.0&&expected<1.0&&previousUv.x>px.x*0.5&&previousUv.y>px.y*0.5&&
               previousUv.x<1.0-px.x*0.5&&previousUv.y<1.0-px.y*0.5) {
)";
    body.replace(at,last-at,mapping);
    if(!replaceMacroReceiverAnchor(body,"                vec2 pixel=previousUv/px.xy-vec2(0.5);\n                vec2 base=floor(pixel),fraction=fract(pixel);",
        "                vec2 pixel=graphRayHistory?floor(sampleS/inputPx.xy)+prev.xy:previousUv/px.xy-vec2(0.5);\n                vec2 base=floor(pixel),fraction=graphRayHistory?vec2(0.0):fract(pixel);"))return {};
    if(!replaceMacroReceiverAnchor(body,"                for(int y=0;y<2;++y)for(int x=0;x<2;++x) {",
        "                for(int y=0;y<2;++y)for(int x=0;x<2;++x) {\n                    if(graphRayHistory&&(x!=0||y!=0))continue;"))return {};
    const auto first=body.find("                    float err=abs(previous.a-expected);");
    const auto after=body.find("                    float wx=x==0?1.0-fraction.x:fraction.x;");
    if(first==std::string::npos||after==std::string::npos||after<=first)return {};
    body.replace(first,after-first,R"(
                    // The prior metadata is on the SAME stable output
                    // grid as HDR history. It stores verified D32 bits
                    // losslessly, not the half-float alpha approximation.
                    vec4 oldReceiver=macroReceiverUnpack(TEX6(TUV(q)));
                    if(oldReceiver.y!=priorOwner.x||oldReceiver.z!=priorOwner.y||
                       oldReceiver.w!=receiver.w||!(oldReceiver.x>=0.0&&oldReceiver.x<1.0))continue;
                    float threshold=min(sun.x,0.0001);
                    float err=abs(oldReceiver.x-expected);
                    // Direct graph history is a single corresponding
                    // native texel, never a tolerant depth-neighbour tap.
                    float keep=graphRayHistory?(macroReceiverDepthAgrees(oldReceiver.x,depth)?1.0:0.0):
                        1.0-smoothstep(threshold*0.5,threshold,err);
)");
    return body;
}
} // namespace aiverse::render::prisma
