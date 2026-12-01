// Exact selected-triangle residual over the already uploaded displacement.
// Reuse the canonical signed height fetch and periodic bilinear anchor.
// No full height is added a second time; no depth replacement on a miss.
#pragma once
#include "engine/render/GeometryClipmapMacroReliefShaders.h"

namespace aiverse::render::shaders {
inline constexpr const char* kTerrainMacroResidualGLSL=R"GLSL(
struct TerrainMacroResidualRay {
    vec4 rows;
    vec2 phase;
    ivec2 size;
    vec3 toward,frameNormal;
    int layer;
    float rawBound,scaleHeight,applied,fade,rise,limit;
};
bool terrainMacroPrepareResidual(TerrainControlDecoded c,ivec2 cell,uint slot,
        vec3 position,vec3 n,vec3 px,vec3 py,vec3 reference,
        float originalDx,float originalDy,vec3 eye,TerrainMacroGrainSlot mp,
        out TerrainMacroResidualRay r) {
    // Only the finest regular unmorphed lattice has a reference slice.
    // The slot must have a byte-matched explicit-height certificate.
    if(u_level.w!=0||u_mask.w<=0||u_atlas.w!=0.0||u_mask.x<=0||u_level.z<=0||
       mp.pigment.z!=2.0||mp.keys.w==0u||mp.keys.z<2u||
       !(mp.pigment.w>0.0&&mp.pigment.w<=1.0)||
       !(mp.grain.w>0.0&&mp.grain.y>0.0&&mp.grain.z>0.0)||
       !c.noDetile||(c.weight>0.0&&c.weight<1.0&&c.baseSlot!=c.overlaySlot)||
       n.y<=0.6||u_control.w<=0||!macroFinite3(position)||!macroFinite3(reference)||
       !macroFinite3(n)||!macroFinite3(px)||!macroFinite3(py)||
       !(!isnan(originalDx)&&!isinf(originalDx))||!(!isnan(originalDy)&&!isinf(originalDy)))return false;
    ivec2 rel=cell-u_control.xy;
    if(any(lessThan(rel,ivec2(0)))||any(greaterThanEqual(rel,ivec2(u_control.z))))return false;
    r.size=ivec2(mp.shape.xy);r.layer=int(mp.keys.w)-1;r.rawBound=mp.grain.w;
    if(any(lessThan(r.size,ivec2(2)))||any(greaterThanEqual(r.size,ivec2(513))))return false;
    int seam=int(mp.shape.w),side=int(u_atlas.z);
    if(seam<1||seam>8||side<17)return false;
    ivec2 ij=ivec2(floor(reference.xy));
    // No collapsed border triangles or partially pinned lattice cells.
    if(any(lessThan(ij,ivec2(seam)))||any(greaterThanEqual(ij,ivec2(side-1-seam))))return false;
    int pin=seam*u_level.z;
    ivec2 tilePhase=(u_mask.yz+ij*u_level.z)%u_mask.x;
    if(any(lessThan(tilePhase,ivec2(pin)))||
       any(greaterThanEqual(tilePhase+ivec2(u_level.z),ivec2(u_mask.x-pin+1))))return false;
    uint word=terrainControlRead(tex2,cell,u_control.xy,u_control.z,u_flags.x);
    // Exact integer grid vertices must refer to the same control word and
    // be inside the near-atlas pin envelope. Never remove another
    // material's low-frequency displacement from this selected triangle.
    for(int k=0;k<4;++k){
        ivec2 vcm=u_level.xy+(ij+ivec2(k&1,k>>1))*u_level.z;
        ivec2 local=vcm+u_origin.zw;
        ivec2 vc=u_origin.xy+terrainControlCellFloorDiv(local,u_control.w);
        ivec2 vr=vc-u_control.xy;
        if(any(lessThan(vr,ivec2(0)))||any(greaterThanEqual(vr,ivec2(u_control.z))))return false;
        if(terrainControlRead(tex2,vc,u_control.xy,u_control.z,u_flags.x)!=word)return false;
        vec2 nearCm=vec2(vr)*float(u_control.w)+vec2(terrainControlCellMod(local,u_control.w));
        vec2 edge=min(nearCm,vec2(float(u_control.z)*float(u_control.w))-nearCm);
        if(min(edge.x,edge.y)<float(pin))return false;
    }
    int x=int(c.rotation*8u+c.scaleCode)*3;
    r.rows=texelFetch(tex6,ivec2(x,int(slot)),0);r.phase=texelFetch(tex6,ivec2(x+1,int(slot)),0).xy;
    if(!macroFinite2(r.rows.xy)||!macroFinite2(r.rows.zw)||!macroFinite2(r.phase))return false;
    vec2 uv=r.phase+vec2(dot(r.rows.xy,position.xz),dot(r.rows.zw,position.xz));
    vec2 ux=vec2(dot(r.rows.xy,px.xz),dot(r.rows.zw,px.xz));
    vec2 uy=vec2(dot(r.rows.xy,py.xz),dot(r.rows.zw,py.xz));
    float frequency=max(length(r.rows.xy),length(r.rows.zw));
    if(!macroFinite2(uv)||!macroFinite2(ux)||!macroFinite2(uy)||!(frequency>0.0)||
       max(abs(uv.x),abs(uv.y))>=1024.0||max(length(ux),length(uy))>1.0)return false;
    float pitch=1.0/(frequency*float(max(r.size.x,r.size.y)));
    float precision=max(max(abs(position.x),abs(position.z)),
        max(max(abs(position.y),abs(reference.z)),abs(u_options.x)))*0.0000002384185791015625;
    float amplitude=r.rawBound*mp.pigment.w;
    if(!(pitch>0.0&&amplitude>0.0)||
       precision>=min(pitch,amplitude)*0.0625)return false;
    float footprint=max(length(px),length(py));
    r.fade=1.0-smoothstep(0.25,1.0,max(footprint,precision)/pitch);
    // Keep the entire potential positive ray on the same regular source
    // triangle AND in the same categorical control cell. Fade at edges.
    vec2 localGrid=fract(reference.xy);
    float spacing=float(u_level.z)*0.01;
    float edgeGrid=min(min(localGrid.x,localGrid.y),min(1.0-localGrid.x,1.0-localGrid.y));
    edgeGrid=min(edgeGrid,abs(localGrid.x-localGrid.y)*0.7071067811865475);
    vec2 cellFrac=fract((position.xz*100.0+vec2(u_origin.zw))/float(u_control.w));
    float edgeCell=min(min(cellFrac.x,cellFrac.y),min(1.0-cellFrac.x,1.0-cellFrac.y))*
        float(u_control.w)*0.01;
    float clearance=min(edgeGrid*spacing,edgeCell)-footprint-precision;
    if(!(clearance>0.0))return false;
    r.fade*=smoothstep(0.0,max(2.0*pitch,footprint+precision),clearance);
    if(!(r.fade>0.0))return false;
    // Subtract the actual rasterized displacement (perspective-correct
    // original and displaced Y). D is affine on this selected triangle.
    float jac=px.x*py.z-px.z*py.x;
    if(abs(jac)<max(length(px.xz)*length(py.xz),1e-30)*1e-4)return false;
    float deltaDx=px.y-originalDx,deltaDy=py.y-originalDy;
    vec2 gradD=vec2(deltaDx*py.z-deltaDy*px.z,px.x*deltaDy-py.x*deltaDx)/jac;
    if(!macroFinite2(gradD))return false;
    float displacement=position.y-reference.z;
    if(abs(displacement)>amplitude+4.0*precision)return false;
    r.applied=r.fade*displacement;
    r.scaleHeight=r.fade*mp.pigment.w;
    r.toward=mp.view.xyz;float maxRay=1e6;
    if(mp.view.w<=0.5){
        vec3 ray=eye-position;maxRay=length(ray);
        if(!(maxRay>0.0&&maxRay<1e20))return false;
        r.toward=ray/maxRay;
    }
    if(!macroFinite3(r.toward)||abs(dot(r.toward,r.toward)-1.0)>0.001)return false;
    float front=dot(r.toward,n);
    if(front<0.6)return false;
    float travelRate=length(r.toward.xz);
    // F(t)=fade*strength*H(p+t*d)-fade*D(p)
    //      -(riseBase+fade*gradD*d)*t. No second full displacement.
    r.rise=front/n.y+r.fade*dot(gradD,r.toward.xz);
    float slope=(mp.grain.y+mp.grain.z)*frequency*r.scaleHeight*1.0001;
    if(!(r.rise>1.1*slope*travelRate&&r.rise>0.0))return false;
    r.limit=min((amplitude+abs(displacement)+4.0*precision)*r.fade*1.0001/r.rise,
                maxRay*0.99999);
    if(travelRate>0.0)r.limit=min(r.limit,clearance*0.999/travelRate);
    if(!(r.limit>0.0)||!(!isnan(r.limit)&&!isinf(r.limit))||
       max(abs(uv.x),abs(uv.y))+frequency*travelRate*r.limit>=1024.0)return false;
    vec3 originalN=normalize(cross(vec3(px.x,originalDx,px.z),vec3(py.x,originalDy,py.z)));
    if(originalN.y<0.0)originalN=-originalN;
    if(!macroFinite3(originalN)||originalN.y<=0.6)return false;
    r.frameNormal=normalize(mix(n,originalN,r.fade));
    return macroFinite3(r.frameNormal);
}
bool terrainMacroResidualValue(TerrainMacroResidualRay r,vec3 p,float t,
        out float value) {
    vec2 site=(p+r.toward*t).xz;
    vec2 uv=r.phase+vec2(dot(r.rows.xy,site),dot(r.rows.zw,site));
    float h=0.0;
    if(!terrainMacroAnchorHeight(tex14,r.layer,uv,r.size,r.rawBound,h))return false;
    value=r.scaleHeight*h-r.applied-r.rise*t;
    return (!isnan(value)&&!isinf(value));
}
MacroRayHit terrainMacroTraceResidual(TerrainMacroResidualRay r,
        vec3 p,vec3 normal,float baseDepth,mat4 viewProj,float zeroToOne) {
    MacroRayHit hit;
    hit.position=p;hit.normal=normal;hit.uv=p.xz;hit.depth=baseDepth;
    hit.hit=false;hit.grainHit=false;hit.traceComplete=true;hit.rayMetres=0.0;
    hit.grainCell=ivec2(0);hit.localMetric=vec2(0);hit.localFootprint=0.0;hit.visibility=0.0;
    float f0=0.0,fhi=0.0;
    if(!terrainMacroResidualValue(r,p,0.0,f0)){hit.traceComplete=false;return hit;}
    if(f0<=0.0)return hit;
    float lo=0.0,hi=r.limit;
    if(!terrainMacroResidualValue(r,p,hi,fhi)||fhi>0.0){hit.traceComplete=false;return hit;}
    for(int i=0;i<18;++i){
        float mid=(lo+hi)*0.5,v=0.0;
        if(mid<=lo||mid>=hi)break;
        if(!terrainMacroResidualValue(r,p,mid,v)){hit.traceComplete=false;return hit;}
        if(v>0.0)lo=mid;else hi=mid;
    }
    if(hi-lo>r.limit*0.00001){hit.traceComplete=false;return hit;}
    if(!(lo>0.0))return hit;
    vec3 hp=p+r.toward*lo;
    if(!macroFinite3(hp)||dot(hp-p,hp-p)<=0.0)return hit;
    vec4 clip=viewProj*vec4(hp,1.0);
    if(!macroFinite3(clip.xyz)||!(!isnan(clip.w)&&!isinf(clip.w))||!(clip.w>0.0))return hit;
    float depth=clip.z/clip.w;
    if(zeroToOne<0.5)depth=depth*0.5+0.5;
    if(!(depth>=0.0&&depth<=baseDepth))return hit;
    hit.position=hp;hit.uv=hp.xz;hit.depth=depth;hit.hit=true;
    hit.rayMetres=lo;hit.normal=r.frameNormal;hit.visibility=r.fade;
    return hit;
}
)GLSL";
inline constexpr const char* kTerrainMacroResidualMSL=R"MSL(
struct TerrainMacroResidualRay {
    float4 rows;
    float2 phase;
    int2 size;
    float3 toward,frameNormal;
    int layer;
    float rawBound,scaleHeight,applied,fade,rise,limit;
};
static bool terrainMacroPrepareResidual(constant U0& dr,constant U2& u,texture2d<float,access::read> tex2,texture2d<float,access::read> tex6,TerrainControlDecoded c,int2 cell,uint slot,
        float3 position,float3 n,float3 px,float3 py,float3 reference,
        float originalDx,float originalDy,float3 eye,TerrainMacroGrainSlot mp,
        thread TerrainMacroResidualRay& r) {
    // Only the finest regular unmorphed lattice has a reference slice.
    // The slot must have a byte-matched explicit-height certificate.
    if(dr.level.w!=0||dr.mask.w<=0||dr.atlas.w!=0.0f||dr.mask.x<=0||dr.level.z<=0||
       mp.pigment.z!=2.0f||mp.keys.w==0u||mp.keys.z<2u||
       !(mp.pigment.w>0.0f&&mp.pigment.w<=1.0f)||
       !(mp.grain.w>0.0f&&mp.grain.y>0.0f&&mp.grain.z>0.0f)||
       !c.noDetile||(c.weight>0.0f&&c.weight<1.0f&&c.baseSlot!=c.overlaySlot)||
       n.y<=0.6f||u.control.w<=0||!macroFinite3(position)||!macroFinite3(reference)||
       !macroFinite3(n)||!macroFinite3(px)||!macroFinite3(py)||
       !isfinite(originalDx)||!isfinite(originalDy))return false;
    int2 rel=cell-u.control.xy;
    if(any(rel<int2(0))||any(rel>=int2(u.control.z)))return false;
    r.size=int2(mp.shape.xy);r.layer=int(mp.keys.w)-1;r.rawBound=mp.grain.w;
    if(any(r.size<int2(2))||any(r.size>=int2(513)))return false;
    int seam=int(mp.shape.w),side=int(dr.atlas.z);
    if(seam<1||seam>8||side<17)return false;
    int2 ij=int2(floor(reference.xy));
    // No collapsed border triangles or partially pinned lattice cells.
    if(any(ij<int2(seam))||any(ij>=int2(side-1-seam)))return false;
    int pin=seam*dr.level.z;
    int2 tilePhase=(dr.mask.yz+ij*dr.level.z)%dr.mask.x;
    if(any(tilePhase<int2(pin))||
       any(tilePhase+int2(dr.level.z)>=int2(dr.mask.x-pin+1)))return false;
    uint word=terrainControlRead(tex2,cell,u.control.xy,u.control.z,u.flags.x);
    // Exact integer grid vertices must refer to the same control word and
    // be inside the near-atlas pin envelope. Never remove another
    // material's low-frequency displacement from this selected triangle.
    for(int k=0;k<4;++k){
        int2 vcm=dr.level.xy+(ij+int2(k&1,k>>1))*dr.level.z;
        int2 local=vcm+u.origin.zw;
        int2 vc=u.origin.xy+terrainControlCellFloorDiv(local,u.control.w);
        int2 vr=vc-u.control.xy;
        if(any(vr<int2(0))||any(vr>=int2(u.control.z)))return false;
        if(terrainControlRead(tex2,vc,u.control.xy,u.control.z,u.flags.x)!=word)return false;
        float2 nearCm=float2(vr)*float(u.control.w)+float2(terrainControlCellMod(local,u.control.w));
        float2 edge=min(nearCm,float2(float(u.control.z)*float(u.control.w))-nearCm);
        if(min(edge.x,edge.y)<float(pin))return false;
    }
    int x=int(c.rotation*8u+c.scaleCode)*3;
    r.rows=tex6.read(uint2(x,slot),0);r.phase=tex6.read(uint2(x+1,slot),0).xy;
    if(!macroFinite2(r.rows.xy)||!macroFinite2(r.rows.zw)||!macroFinite2(r.phase))return false;
    float2 uv=r.phase+float2(dot(r.rows.xy,position.xz),dot(r.rows.zw,position.xz));
    float2 ux=float2(dot(r.rows.xy,px.xz),dot(r.rows.zw,px.xz));
    float2 uy=float2(dot(r.rows.xy,py.xz),dot(r.rows.zw,py.xz));
    float frequency=max(length(r.rows.xy),length(r.rows.zw));
    if(!macroFinite2(uv)||!macroFinite2(ux)||!macroFinite2(uy)||!(frequency>0.0f)||
       max(abs(uv.x),abs(uv.y))>=1024.0f||max(length(ux),length(uy))>1.0f)return false;
    float pitch=1.0f/(frequency*float(max(r.size.x,r.size.y)));
    float precision=max(max(abs(position.x),abs(position.z)),
        max(max(abs(position.y),abs(reference.z)),abs(dr.options.x)))*0.0000002384185791015625f;
    float amplitude=r.rawBound*mp.pigment.w;
    if(!(pitch>0.0f&&amplitude>0.0f)||
       precision>=min(pitch,amplitude)*0.0625f)return false;
    float footprint=max(length(px),length(py));
    r.fade=1.0f-smoothstep(0.25f,1.0f,max(footprint,precision)/pitch);
    // Keep the entire potential positive ray on the same regular source
    // triangle AND in the same categorical control cell. Fade at edges.
    float2 localGrid=fract(reference.xy);
    float spacing=float(dr.level.z)*0.01f;
    float edgeGrid=min(min(localGrid.x,localGrid.y),min(1.0f-localGrid.x,1.0f-localGrid.y));
    edgeGrid=min(edgeGrid,abs(localGrid.x-localGrid.y)*0.7071067811865475f);
    float2 cellFrac=fract((position.xz*100.0f+float2(u.origin.zw))/float(u.control.w));
    float edgeCell=min(min(cellFrac.x,cellFrac.y),min(1.0f-cellFrac.x,1.0f-cellFrac.y))*
        float(u.control.w)*0.01f;
    float clearance=min(edgeGrid*spacing,edgeCell)-footprint-precision;
    if(!(clearance>0.0f))return false;
    r.fade*=smoothstep(0.0f,max(2.0f*pitch,footprint+precision),clearance);
    if(!(r.fade>0.0f))return false;
    // Subtract the actual rasterized displacement (perspective-correct
    // original and displaced Y). D is affine on this selected triangle.
    float jac=px.x*py.z-px.z*py.x;
    if(abs(jac)<max(length(px.xz)*length(py.xz),1e-30f)*1e-4f)return false;
    float deltaDx=px.y-originalDx,deltaDy=py.y-originalDy;
    float2 gradD=float2(deltaDx*py.z-deltaDy*px.z,px.x*deltaDy-py.x*deltaDx)/jac;
    if(!macroFinite2(gradD))return false;
    float displacement=position.y-reference.z;
    if(abs(displacement)>amplitude+4.0f*precision)return false;
    r.applied=r.fade*displacement;
    r.scaleHeight=r.fade*mp.pigment.w;
    r.toward=mp.view.xyz;float maxRay=1e6f;
    if(mp.view.w<=0.5f){
        float3 ray=eye-position;maxRay=length(ray);
        if(!(maxRay>0.0f&&maxRay<1e20f))return false;
        r.toward=ray/maxRay;
    }
    if(!macroFinite3(r.toward)||abs(dot(r.toward,r.toward)-1.0f)>0.001f)return false;
    float front=dot(r.toward,n);
    if(front<0.6f)return false;
    float travelRate=length(r.toward.xz);
    // F(t)=fade*strength*H(p+t*d)-fade*D(p)
    //      -(riseBase+fade*gradD*d)*t. No second full displacement.
    r.rise=front/n.y+r.fade*dot(gradD,r.toward.xz);
    float slope=(mp.grain.y+mp.grain.z)*frequency*r.scaleHeight*1.0001f;
    if(!(r.rise>1.1f*slope*travelRate&&r.rise>0.0f))return false;
    r.limit=min((amplitude+abs(displacement)+4.0f*precision)*r.fade*1.0001f/r.rise,
                maxRay*0.99999f);
    if(travelRate>0.0f)r.limit=min(r.limit,clearance*0.999f/travelRate);
    if(!(r.limit>0.0f)||!isfinite(r.limit)||
       max(abs(uv.x),abs(uv.y))+frequency*travelRate*r.limit>=1024.0f)return false;
    float3 originalN=normalize(cross(float3(px.x,originalDx,px.z),float3(py.x,originalDy,py.z)));
    if(originalN.y<0.0f)originalN=-originalN;
    if(!macroFinite3(originalN)||originalN.y<=0.6f)return false;
    r.frameNormal=normalize(mix(n,originalN,r.fade));
    return macroFinite3(r.frameNormal);
}
static bool terrainMacroResidualValue(texture2d_array<float,access::read> tex14,TerrainMacroResidualRay r,float3 p,float t,
        thread float& value) {
    float2 site=(p+r.toward*t).xz;
    float2 uv=r.phase+float2(dot(r.rows.xy,site),dot(r.rows.zw,site));
    float h=0.0f;
    if(!terrainMacroAnchorHeight(tex14,uint(r.layer),uv,r.size,r.rawBound,h))return false;
    value=r.scaleHeight*h-r.applied-r.rise*t;
    return isfinite(value);
}
static MacroRayHit terrainMacroTraceResidual(texture2d_array<float,access::read> tex14,TerrainMacroResidualRay r,
        float3 p,float3 normal,float baseDepth,float4x4 viewProj,float zeroToOne) {
    MacroRayHit hit;
    hit.position=p;hit.normal=normal;hit.uv=p.xz;hit.depth=baseDepth;
    hit.hit=false;hit.grainHit=false;hit.traceComplete=true;hit.rayMetres=0.0f;
    hit.grainCell=int2(0);hit.localMetric=float2(0);hit.localFootprint=0.0f;hit.visibility=0.0f;
    float f0=0.0f,fhi=0.0f;
    if(!terrainMacroResidualValue(tex14,r,p,0.0f,f0)){hit.traceComplete=false;return hit;}
    if(f0<=0.0f)return hit;
    float lo=0.0f,hi=r.limit;
    if(!terrainMacroResidualValue(tex14,r,p,hi,fhi)||fhi>0.0f){hit.traceComplete=false;return hit;}
    for(int i=0;i<18;++i){
        float mid=(lo+hi)*0.5f,v=0.0f;
        if(mid<=lo||mid>=hi)break;
        if(!terrainMacroResidualValue(tex14,r,p,mid,v)){hit.traceComplete=false;return hit;}
        if(v>0.0f)lo=mid;else hi=mid;
    }
    if(hi-lo>r.limit*0.00001f){hit.traceComplete=false;return hit;}
    if(!(lo>0.0f))return hit;
    float3 hp=p+r.toward*lo;
    if(!macroFinite3(hp)||dot(hp-p,hp-p)<=0.0f)return hit;
    float4 clip=viewProj*float4(hp,1.0f);
    if(!macroFinite3(clip.xyz)||!isfinite(clip.w)||!(clip.w>0.0f))return hit;
    float depth=clip.z/clip.w;
    if(zeroToOne<0.5f)depth=depth*0.5f+0.5f;
    if(!(depth>=0.0f&&depth<=baseDepth))return hit;
    hit.position=hp;hit.uv=hp.xz;hit.depth=depth;hit.hit=true;
    hit.rayMetres=lo;hit.normal=r.frameNormal;hit.visibility=r.fade;
    return hit;
}
)MSL";

inline std::string terrainMacroResidualAnchorGlsl(){
    auto a=terrainMacroCompositeGlsl();
    const auto end=a.find("MacroRayHit terrainMacroTraceAnchoredGrains(");
    if(end==std::string::npos)throw std::logic_error("Terrain residual height anchor");
    a.resize(end);return a;
}
inline std::string terrainMacroResidualAnchorMsl(){
    auto a=terrainMacroCompositeMsl();
    const auto end=a.find("MacroRayHit terrainMacroTraceAnchoredGrains(");
    if(end==std::string::npos)throw std::logic_error("Terrain residual height anchor");
    a.resize(end);return a;
}

inline GeometryClipmapPbrShaderSource geometryClipmapMacroResidualShaderSource(
        bool transition,bool vt,bool far,macro::TileModelPass phase) {
    if(transition)throw std::logic_error("Terrain residual requires regular lattice");
    auto s=geometryClipmapMacroGrainShaderSource(false,vt,far,phase);
    using Phase=macro::TileModelPass;
    const bool main=phase==Phase::None,native=phase==Phase::NativeCentre,trace=phase!=Phase::Base;
    // Same exact clip position and index ranges. The additional varying
    // is the original finest height and integer-lattice coordinate.
    terrainVirtualReplace(s.vertex,"out highp vec3 v_position;",
        "out highp vec3 v_position;\nout highp vec3 v_residualReference;");
    terrainVirtualReplace(s.vertex,"    v_position=vec3(xz.x,h-u_options.x,xz.y);",
        "    v_position=vec3(xz.x,h-u_options.x,xz.y);\n"
        "    float original=v_position.y;\n"
        "    if(u_level.w==0&&u_mask.w>0&&u_atlas.w==0.0)\n"
        "        original=sampleHeight(grid,ivec2(u_atlas.xy),u_mask.w,side)-u_options.x;\n"
        "    v_residualReference=vec3(vec2(grid),original);");
    terrainVirtualReplace(s.metal,"float3 world; };","float3 world; float3 residualReference; };");
    terrainVirtualReplace(s.metal,"    o.world=float3(xz.x,h-u.options.x,xz.y);",
        "    o.world=float3(xz.x,h-u.options.x,xz.y);\n"
        "    float original=o.world.y;\n"
        "    if(u.level.w==0&&u.mask.w>0&&u.atlas.w==0.0f)\n"
        "        original=sampleHeight(tex0,grid,int2(u.atlas.xy),u.mask.w,side)-u.options.x;\n"
        "    o.residualReference=float3(float2(grid),original);");
    // PBR remaps the height parameter's binding to texture(1), not its
    // local identifier tex0. Read the same bound array at the extra slice.
    const std::string block=
        "layout(std140) uniform U0 { mat4 u_vp; ivec4 u_level; vec4 u_atlas; "
        "vec4 u_parent; vec4 u_options; ivec4 u_mask; };\n"
        "in highp vec3 v_residualReference;\n";
    terrainVirtualReplace(s.fragment,"void main() {",
        block+terrainMacroHeightGlsl()+terrainMacroResidualAnchorGlsl()+kTerrainMacroResidualGLSL+"\nvoid main() {");
    const std::string marker=main?"struct TerrainMacroMainOut {":native?"struct TerrainMacroNativeOut {":
        "fragment TerrainMacroTileOut fs_main(VOut in [[stage_in]],";
    terrainVirtualReplace(s.metal,marker,
        terrainMacroHeightMsl()+terrainMacroResidualAnchorMsl()+kTerrainMacroResidualMSL+marker);
    terrainVirtualReplace(s.metal,"constant TerrainMacroGrainU& macroGrains [[buffer(7)]],",
        "constant TerrainMacroGrainU& macroGrains [[buffer(7)]],constant U0& residualDraw [[buffer(1)]],"
        "texture2d_array<float,access::read> tex14 [[texture(14)]],");
    terrainVirtualReplace(s.fragment,
        "bool macroTerrainEligible=macroControlValid&&terrainMacroGrainEligible(c,cell,p,dx,dy,macroGeom,mg);",
        R"GLSL(float originalDx=dFdx(v_residualReference.z),originalDy=dFdy(v_residualReference.z);
    TerrainMacroResidualRay residualRay;
    bool macroTerrainEligible=false;
    if(macroControlValid)macroTerrainEligible=terrainMacroPrepareResidual(c,cell,macroSlot,
        v_position,macroGeom,px,py,v_residualReference,originalDx,originalDy,u_camPos.xyz,mg,residualRay);)GLSL");
    terrainVirtualReplace(s.metal,
        "bool macroTerrainEligible=macroControlValid&&terrainMacroGrainEligible(u,c,cell,p,dx,dy,macroGeom,mg,\n        macroTerrain.chartOffset.xy);",
        R"MSL(float originalDx=dfdx(in.residualReference.z),originalDy=dfdy(in.residualReference.z);
    TerrainMacroResidualRay residualRay;
    bool macroTerrainEligible=false;
    if(macroControlValid)macroTerrainEligible=terrainMacroPrepareResidual(residualDraw,u,tex2,tex6,c,cell,macroSlot,
        in.world,macroGeom,px,py,in.residualReference,originalDx,originalDy,f.camPos.xyz,mg,residualRay);)MSL");
    if(trace){
        terrainVirtualReplace(s.fragment,
            "MacroRayHit hit=macroTraceGrains(v_position,macroGeom,p+u_macroChartOffset.xy,px,py,dx,dy,\n"
            "            u_camPos.xyz,true,gl_FragCoord.z,u_viewProj,mg.metric,mg.keys,mg.grain,mg.shape,mg.view);",
            "MacroRayHit hit=terrainMacroTraceResidual(residualRay,v_position,macroGeom,gl_FragCoord.z,u_viewProj,mg.shape.z);");
        terrainVirtualReplace(s.metal,
            "MacroRayHit hit=macroTraceGrains(in.world,macroGeom,p+macroTerrain.chartOffset.xy,px,py,dx,dy,\n"
            "            f.camPos.xyz,true,in.position.z,f.viewProj,mg.metric,mg.keys,mg.grain,mg.shape,mg.view);",
            "MacroRayHit hit=terrainMacroTraceResidual(tex14,residualRay,in.world,macroGeom,in.position.z,f.viewProj,mg.shape.z);");
        terrainVirtualReplace(s.fragment,"macroTerrainHit=hit.hit&&hit.grainHit&&hit.traceComplete;",
            "macroTerrainHit=hit.hit&&hit.traceComplete;");
        terrainVirtualReplace(s.metal,"macroTerrainHit=hit.hit&&hit.grainHit&&hit.traceComplete;",
            "macroTerrainHit=hit.hit&&hit.traceComplete;");
        terrainVirtualReplace(s.fragment,"dx*=stretch;dy*=stretch;","// Residual uses the original explicit material gradients.");
        terrainVirtualReplace(s.metal,"dx*=stretch;dy*=stretch;","// Residual uses the original explicit material gradients.");
    }
    // Avoid reapplying the displaced-frame slope to a full authored map.
    // Blend the material tangent frame toward the original plane on a hit.
    terrainVirtualReplace(s.fragment,"if(macroTerrainHit)normal=macroRotateNormal(normal,g,macroTerrainNormal);","");
    terrainVirtualReplace(s.metal,"if(macroTerrainHit)normal=macroRotateNormal(normal,g,macroTerrainNormal);","");
    terrainVirtualReplace(s.fragment,"    vec3 tangent=vec3(1.0,0.0,0.0)-g*g.x;",
        "    if(macroTerrainHit)g=macroTerrainNormal;\n    vec3 tangent=vec3(1.0,0.0,0.0)-g*g.x;");
    terrainVirtualReplace(s.metal,"    float3 tangent=float3(1.0,0.0,0.0)-g*g.x;",
        "    if(macroTerrainHit)g=macroTerrainNormal;\n    float3 tangent=float3(1.0,0.0,0.0)-g*g.x;");
    return s;
}
} // namespace aiverse::render::shaders
