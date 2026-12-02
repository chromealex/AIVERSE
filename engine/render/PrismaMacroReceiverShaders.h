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
PF_FN vec2 macroReceiverPointDepthInterval(float d){
#if defined(__METAL_VERSION__)
    uint b=as_type<uint>(d==0.0?0.0:d);
    return vec2(as_type<float>(b>2u?b-2u:0u),as_type<float>(min(b+2u,0x3f800000u)));
#else
    uint b=floatBitsToUint(d==0.0?0.0:d);
    return vec2(uintBitsToFloat(b>2u?b-2u:0u),uintBitsToFloat(min(b+2u,0x3f800000u)));
#endif
}
PF_FN vec4 macroReceiverPointUnproject(vec2 uv,float depth,float zeroToOne,vec4 a,vec4 b,vec4 c,vec4 d){
    vec4 clip=vec4(uv*2.0-vec2(1.0),zeroToOne>0.5?depth:depth*2.0-1.0,1.0);
    vec4 q=a*clip.x+b*clip.y+c*clip.z+d;
    if(!(q.w>0.000001&&q.w<=3.402823466e38&&abs(q.x)<=3.402823466e38&&
         abs(q.y)<=3.402823466e38&&abs(q.z)<=3.402823466e38))return vec4(0.0,0.0,0.0,-1.0);
    #if defined(__METAL_VERSION__) && defined(AIVERSE_PAIRED_RAY_FRAGMENT)
    vec3 position=metal::precise::divide(q.xyz,vec3(q.w));
#else
    vec3 position=q.xyz/q.w;
#endif
    // Inverse projection can subtract large terms to reconstruct a
    // near-zero world position. Retain the intermediate magnitudes.
    vec4 terms=abs(a*clip.x)+abs(b*clip.y)+abs(c*clip.z)+abs(d);
    float den=q.w-0.000001*terms.w;
    if(!(den>0.000001))return vec4(0.0,0.0,0.0,-1.0);
    float m=max(abs(position.x),max(abs(position.y),abs(position.z)));
    float reserve=0.000002*(max(terms.x,max(terms.y,terms.z))+m*terms.w)/den;
    if(!(reserve>=0.0&&reserve<=3.402823466e38))return vec4(0.0,0.0,0.0,-1.0);
    return vec4(position,reserve);
}
PF_FN float macroReceiverPointMagnitude(vec3 v){return max(abs(v.x),max(abs(v.y),abs(v.z)));}
PF_FN bool macroReceiverPointAgrees(vec2 currentUv,vec2 priorUv,float depth,float oldDepth,float zeroToOne,float limit,
        vec4 a,vec4 b,vec4 c,vec4 d,vec4 e,vec4 f,vec4 g,vec4 h){
    if(!(limit>0.0&&depth>=0.0&&depth<1.0&&oldDepth>=0.0&&oldDepth<1.0))return false;
    vec2 cd=macroReceiverPointDepthInterval(depth),pd=macroReceiverPointDepthInterval(oldDepth);
    if(!(cd.y<1.0&&pd.y<1.0))return false;
    vec4 now=macroReceiverPointUnproject(currentUv,depth,zeroToOne,a,b,c,d);
    vec4 old=macroReceiverPointUnproject(priorUv,oldDepth,zeroToOne,e,f,g,h);
    vec4 cl=macroReceiverPointUnproject(currentUv,cd.x,zeroToOne,a,b,c,d);
    vec4 ch=macroReceiverPointUnproject(currentUv,cd.y,zeroToOne,a,b,c,d);
    vec4 ol=macroReceiverPointUnproject(priorUv,pd.x,zeroToOne,e,f,g,h);
    vec4 oh=macroReceiverPointUnproject(priorUv,pd.y,zeroToOne,e,f,g,h);
    if(now.w<0.0||old.w<0.0||cl.w<0.0||ch.w<0.0||ol.w<0.0||oh.w<0.0)return false;
    float uncertainty=max(length(cl.xyz-now.xyz),length(ch.xyz-now.xyz))+
        max(length(ol.xyz-old.xyz),length(oh.xyz-old.xyz));
    float rounding=max(macroReceiverPointMagnitude(now.xyz),macroReceiverPointMagnitude(old.xyz))*0.000001+
        2.0*(now.w+old.w)+max(cl.w,ch.w)+max(ol.w,oh.w);
    return length(now.xyz-old.xyz)+uncertainty+rounding<=limit;
}
PF_FN bool macroReceiverValid(vec4 r,float depth){
    return macroReceiverDepthAgrees(r.x,depth)&&
        (r.w==1.0||r.w==2.0||r.w==3.0||r.w==4.0)&&r.y>=0.0&&r.y<=65535.0&&
        r.z>=0.0&&r.z<=65535.0&&floor(r.y)==r.y&&floor(r.z)==r.z&&r.y+r.z>0.0;
}
PF_FN bool macroReceiverNativeJitterPhase(vec2 phase,vec2 texel){
    return (abs(phase.x)+abs(phase.y)>0.0)&&
        abs(phase.x)<0.499*texel.x&&abs(phase.y)<0.499*texel.y;
}
// Preserve the integer raster index through a Y flip instead of
// dividing a flipped floating UV by a rounded reciprocal extent.
PF_FN vec2 macroReceiverStoragePixel(vec2 pixel,vec2 texel,float flipY){
    return vec2(pixel.x,flipY>0.5?floor(1.0/texel.y+0.5)-1.0-pixel.y:pixel.y);
}
PF_FN bool macroReceiverSame(vec4 a,vec4 b){
    return a.y==b.y&&a.z==b.z&&a.w==b.w;
}
// 11 + 11 + 10 bits encoded as exact FP16 integer values, with one
// small owner/route tag. Native depth precision is not reduced.
PF_FN vec4 macroReceiverPack(vec4 r){
    if(!(r.x>=0.0&&r.x<1.0&&r.y>=1.0&&r.y<=32.0&&r.z==0.0&&
         floor(r.y)==r.y&&(r.w==1.0||r.w==2.0||r.w==3.0||r.w==4.0)))return vec4(0.0);
#if defined(__METAL_VERSION__)
    uint bits=as_type<uint>(r.x==0.0?0.0:r.x);
#else
    uint bits=floatBitsToUint(r.x==0.0?0.0:r.x);
#endif
    float tag=r.w==4.0?192.0+r.y:(r.w==3.0?128.0+r.y:r.y*2.0+r.w-1.0);
    return vec4(float(bits&2047u),float((bits>>11u)&2047u),float(bits>>22u),tag);
}
PF_FN vec4 macroReceiverUnpack(vec4 p){
    if(!(p.x>=0.0&&p.x<=2047.0&&p.y>=0.0&&p.y<=2047.0&&
         p.z>=0.0&&p.z<=1023.0&&p.w>=2.0&&p.w<=224.0&&
         (p.w<=65.0||(p.w>=129.0&&p.w<=160.0)||p.w>=193.0)&&
         floor(p.x)==p.x&&floor(p.y)==p.y&&floor(p.z)==p.z&&floor(p.w)==p.w))
        return vec4(1.0,0.0,0.0,0.0);
    uint bits=uint(p.x)|(uint(p.y)<<11u)|(uint(p.z)<<22u),tag=uint(p.w);
#if defined(__METAL_VERSION__)
    float d=as_type<float>(bits);
#else
    float d=uintBitsToFloat(bits);
#endif
    if(!(d>=0.0&&d<1.0))return vec4(1.0,0.0,0.0,0.0);
    return tag>=193u?vec4(d,float(tag-192u),0.0,4.0):
        (tag>=129u?vec4(d,float(tag-128u),0.0,3.0):vec4(d,float(tag>>1u),0.0,float(1u+(tag&1u))));
}
)";
// Shared in resolve and store. A bilinear current HDR footprint that
// spans more than one owner has no certifiable history. Reject it, do
// not smear a nearest owner label over mixed colour. At most four taps.
inline const char* kMacroReceiverCurrent=R"(
    // Stage 20N3: the dedicated raw route 4 labels a native graph hit.
    // Its colour, depth and label are taken from the SAME native texel.
    // At 1:1 extent with strictly sub-half-pixel jitter the stable output
    // slot and native raster slot are the same index, not the same ray.
    bool nativeGraphSample=false;
    vec2 stableGraphPixel=floor(s/px.xy);
    vec2 nativeGraphPixel=floor(sampleS/inputPx.xy);
    if(px.w>0.5&&inputPx.w<0.5&&px.x==inputPx.x&&px.y==inputPx.y&&
       nativeGraphPixel.x==stableGraphPixel.x&&nativeGraphPixel.y==stableGraphPixel.y&&
       macroReceiverNativeJitterPhase(jitter.xy,inputPx.xy)){
        vec2 graphCentre=(nativeGraphPixel+vec2(0.5))*inputPx.xy;
        vec4 graphReceiver=FETCH5(macroReceiverStoragePixel(nativeGraphPixel,inputPx.xy,px.z));
        float graphDepth=TEX3(TUV(graphCentre)).r;
        if(graphReceiver.w==4.0&&macroReceiverValid(graphReceiver,graphDepth)){
            nativeGraphSample=true;
            sampleS=graphCentre;
            uv=TUV(graphCentre);
            depth=graphDepth;
        }
    }
    vec4 receiver=nativeGraphSample?FETCH5(macroReceiverStoragePixel(nativeGraphPixel,inputPx.xy,px.z)):TEX5(uv);
    if(inputPx.w>0.5)receiver=macroReceiverUnpack(receiver);
    bool receiverValid=macroReceiverValid(receiver,depth)&&(receiver.w!=4.0||nativeGraphSample);
    vec2 sourcePixel=sampleS/inputPx.xy-vec2(0.5);
    vec2 sourceBase=floor(sourcePixel),sourceFrac=fract(sourcePixel);
    if(receiverValid&&!nativeGraphSample){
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
inline void appendMacroReceiverFields(std::vector<std::string>& names,uint32_t rowCount=macro::maxTemporalReceiverSources){
    if(!rowCount||rowCount>macro::maxTemporalReceiverSources)return;
    for(uint32_t i=0;i<rowCount;++i){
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
inline std::string macroReceiverResolveBody(uint32_t rowCount=macro::maxTemporalReceiverSources){
    if(!rowCount||rowCount>macro::maxTemporalReceiverSources)return {};
    std::string body=kTemporalResolve;
    if(!replaceMacroReceiverAnchor(body,"    float depth=TEX3(uv).r;",
            std::string("    float depth=TEX3(uv).r;\n")+kMacroReceiverCurrent+
            "\n    if(nativeGraphSample&&receiverValid)current=prismaHistoryCompress(FETCH0(macroReceiverStoragePixel(nativeGraphPixel,inputPx.xy,px.z)).rgb);\n"))return {};
    const std::string begin="    if(p0.y>0.5 && depth<0.99999) {";
    const std::string end="                vec2 pixel=previousUv/px.xy-vec2(0.5);";
    const auto at=body.find(begin),last=body.find(end);
    if(at==std::string::npos||last==std::string::npos||last<=at)return {};
    std::string mapping=R"(
    if(p0.y>0.5 && receiver.w>0.0) {
        // Reconstruct from the actual native depth texel centre, not the
        // fractional colour sample or the original flat triangle.
        vec2 nativeCentre=((nativeGraphSample?nativeGraphPixel:floor(sampleS/inputPx.xy))+vec2(0.5))*inputPx.xy;
        vec4 clip=vec4(nativeCentre*2.0-vec2(1.0),p0.x>0.5?depth:depth*2.0-1.0,1.0);
        vec4 world=inv0*clip.x+inv1*clip.y+inv2*clip.z+inv3*clip.w;
        world=world/max(abs(world.w),0.000001)*(world.w<0.0?-1.0:1.0);
        vec4 prev=vec4(0.0);
        vec2 priorOwner=vec2(0.0);
        bool graphRayHistory=false,graphPointHistory=false;
        float pointLimit=0.0;
        vec4 pointInv0=vec4(0.0),pointInv1=vec4(0.0),pointInv2=vec4(0.0),pointInv3=vec4(0.0);
)";
    for(uint32_t i=0;i<rowCount;++i){
        const auto n=std::to_string(i),key="receiverKey"+n,p="receiverP"+n+"_";
        mapping+=(i?"        else if(":"        if(")+key+".x==receiver.y&&"+key+".y==receiver.z&&"+
            "abs("+key+".z)+abs("+key+".w)>0.0){\n            graphRayHistory="+key+".z<0.0;\n"+
            "            graphPointHistory=graphRayHistory&&"+key+".w<0.0;\n"+
            "            priorOwner=vec2(abs("+key+".z),max("+key+".w,0.0));\n"+
            "            vec4 source=graphPointHistory?clip:world;\n"+
            "            prev=(graphRayHistory&&!graphPointHistory)?"+p+"0:("+p+"0*source.x+"+
            p+"1*source.y+"+p+"2*source.z+"+p+"3*source.w);\n";
        if(i+1<rowCount){
            const auto aux="receiverP"+std::to_string(i+1)+"_";
            mapping+="            if(graphPointHistory){pointLimit=-"+key+".w;pointInv0="+aux+"0;pointInv1="+aux+
                "1;pointInv2="+aux+"2;pointInv3="+aux+"3;}\n";
        }
        mapping+="        }\n";
    }
    mapping+=R"(
        vec2 pointDelta=prev.zw;
        if(graphPointHistory)prev+=clip;
        if(priorOwner.x+priorOwner.y>0.0&&prev.w>0.00001&&
           (graphRayHistory?
              (jitteredFrame?(graphPointHistory&&nativeGraphSample&&receiver.w==4.0&&
                  macroReceiverNativeJitterPhase(jitter.zw,px.xy)):receiver.w==3.0):
              (receiver.w==1.0||receiver.w==2.0))) {
            bool graphGridHistory=graphRayHistory&&!graphPointHistory;
            // Evaluate a small depth change before adding native depth so
            // reciprocal rounding cannot use up the two-ULP ownership gate.
            float priorZ=graphPointHistory?clip.z+(pointDelta.x-clip.z*pointDelta.y)/prev.w:prev.z/prev.w;
            float expected=graphGridHistory?depth:(p0.x>0.5?priorZ:priorZ*0.5+0.5);
            // Independent per-receiver motion; camera and rigid object
            // transform are already composed in the previous matrix.
            vec2 velocity=graphGridHistory?-prev.xy*inputPx.xy:nativeCentre-(prev.xy/prev.w*0.5+0.5);
            // The approximate graph route uses the actual projected native hit.
            // Unlike ordinary colour reconstruction, sampleS must not shift it.
            vec2 previousUv=graphGridHistory?nativeCentre+prev.xy*inputPx.xy:
                (graphPointHistory?prev.xy/prev.w*0.5+0.5:sampleS-velocity-jitter.zw);
            if(expected>=0.0&&expected<1.0&&previousUv.x>px.x*0.5&&previousUv.y>px.y*0.5&&
               previousUv.x<1.0-px.x*0.5&&previousUv.y<1.0-px.y*0.5) {
)";
    body.replace(at,last-at,mapping);
    if(!replaceMacroReceiverAnchor(body,"                vec2 pixel=previousUv/px.xy-vec2(0.5);\n                vec2 base=floor(pixel),fraction=fract(pixel);",
        "                vec2 pixel=graphGridHistory?floor(sampleS/inputPx.xy)+prev.xy:previousUv/px.xy-vec2(0.5);\n                vec2 base=graphPointHistory?floor(pixel+vec2(0.5)):floor(pixel),fraction=graphRayHistory?vec2(0.0):fract(pixel);"))return {};
    if(!replaceMacroReceiverAnchor(body,"                for(int y=0;y<2;++y)for(int x=0;x<2;++x) {",
        "                for(int y=0;y<2;++y)for(int x=0;x<2;++x) {\n                    if(graphRayHistory&&(x!=0||y!=0))continue;"))return {};
    // Both labelled graph routes consume the SAME exact integer prior
    // slot for colour and packed D32/owner. Ordinary taps stay unchanged.
    if(!replaceMacroReceiverAnchor(body,"                    vec4 previous=TEX1(TUV(q));",
        R"(                    vec2 priorStorage=vec2(0.0);
                    if(graphRayHistory){
                        vec2 extent=floor(vec2(1.0)/px.xy+0.5);
                        if(!(base.x>=0.0&&base.y>=0.0&&base.x<extent.x&&base.y<extent.y))continue;
                        priorStorage=macroReceiverStoragePixel(base,px.xy,px.z);
                    }
                    vec4 previous=graphRayHistory?FETCH1(priorStorage):TEX1(TUV(q));)"))return {};
    const auto first=body.find("                    float err=abs(previous.a-expected);");
    const auto after=body.find("                    float wx=x==0?1.0-fraction.x:fraction.x;");
    if(first==std::string::npos||after==std::string::npos||after<=first)return {};
    body.replace(first,after-first,R"(
                    // The prior metadata is on the SAME stable output
                    // grid as HDR history. It stores verified D32 bits
                    // losslessly, not the half-float alpha approximation.
                    vec4 oldReceiver=macroReceiverUnpack(graphRayHistory?FETCH6(priorStorage):TEX6(TUV(q)));
                    if(oldReceiver.y!=priorOwner.x||oldReceiver.z!=priorOwner.y||
                       oldReceiver.w!=receiver.w||!(oldReceiver.x>=0.0&&oldReceiver.x<1.0))continue;
                    float threshold=min(sun.x,0.0001);
                    float err=abs(oldReceiver.x-expected);
                    // Direct graph history is a single corresponding
                    // native texel, never a tolerant depth-neighbour tap.
                    float keep=graphRayHistory?(graphPointHistory?
                        (macroReceiverDepthAgrees(oldReceiver.x,expected)&&macroReceiverPointAgrees(
                            nativeCentre,q,depth,oldReceiver.x,p0.x,pointLimit,inv0,inv1,inv2,inv3,
                            pointInv0,pointInv1,pointInv2,pointInv3)?1.0:0.0):
                        (macroReceiverDepthAgrees(oldReceiver.x,depth)?1.0:0.0)):
                        1.0-smoothstep(threshold*0.5,threshold,err);
)");
    // Limit recursive colour drift from approximate near-point matches.
    if(!replaceMacroReceiverAnchor(body,"                    resolved=mix(current,old,clamp(historyWeight,0.0,0.98));",
        "                    resolved=mix(current,old,clamp(historyWeight,0.0,graphPointHistory?0.25:0.98));"))return {};
    return body;
}
} // namespace aiverse::render::prisma
