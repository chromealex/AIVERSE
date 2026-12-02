// GLSL 450 ALR3 terrain adapter, matching GiGpuBvhMetalTerrainShader.h.
// Share the existing bounded interval state machine and ALR2 height decoder.
#pragma once
#include "MacroBoundedReliefSearchShaders.h"
#define AIVERSE_GLSL_GI_BVH_TERRAIN_PREFIX \
    "#if defined(LUMAWEAVE_TERRAIN_RELIEF_VISIBILITY)\n" \
    AIVERSE_GLSL_MACRO_BOUNDED_RELIEF_SEARCH
#define AIVERSE_GLSL_GI_BVH_TERRAIN_BODY R"GLSL(
// ALR3 terrain wire offsets are defined by LumaTerrainReliefWire.h.
struct LumaTerrainHeader {
    uint control,side,spacing,used,slots,phases,flags,detail;
    ivec2 cellOrigin,renderCell;
    vec2 phaseCm;
    float strength,padding;
};
struct LumaTerrainSlot {
    LumaReliefDesc height;
    uint flags,index,mips,mipCount,detail;
    vec2 slope,grainPhase;
    uvec2 grainOrigin;
    float frequency,amplitude,bound,slopeMetres,blendSlope,lod;
    vec4 rows;
    vec2 phase;
    uvec2 detilePatch;
};
bool lumaTerrainPacketValid(){
    uint logical=p.control.x,n=uint(nodes.length());
    if(logical==0u||logical>2u*65536u+4096u||logical>=n)return false;
#if defined(LUMAWEAVE_GPU_CASTER_STATUS)
    // The existing status mirror occupies the first physical service node.
    // Refuse incomplete/invalid status before touching the ALR3 header.
    if(nodes[logical].meta.x!=0x80000000u)return false;
#endif
    uint at=alphaHeaderNode();
    if(at>=n)return false;
    uvec4 h=nodes[at].meta;
    if(h.x!=0x414c5233u||h.y==0u||h.y>65536u||h.y>uint(triangles.length())||
       h.z>256u||h.w>6000000u||h.y>h.w/12u||h.z>(h.w-h.y*12u)/4u)return false;
    uint tailNodes=h.w/4u+(h.w%4u==0u?0u:1u);
    // No relative payload read until the complete declared tail fits in
    // the actual descriptor range of this storage buffer.
    return tailNodes<=n-at-1u&&lumaReliefFinite(nodes[at].lo.x)&&
        nodes[at].lo.x>=0.0&&nodes[at].lo.x<=20.0;
}
bool lumaTerrainHeader(uint at,out LumaTerrainHeader result){
    uint words=nodes[alphaHeaderNode()].meta.w;
    if(!lumaReliefRange(at,24u,words)||alphaWord(at)!=1u)return false;
    LumaTerrainHeader h;
    h.control=alphaWord(at+1u);uint count=alphaWord(at+2u);
    h.side=alphaWord(at+3u);
    h.cellOrigin=ivec2(int(alphaWord(at+4u)),int(alphaWord(at+5u)));
    h.spacing=alphaWord(at+6u);
    h.renderCell=ivec2(int(alphaWord(at+7u)),int(alphaWord(at+8u)));
    h.phaseCm=vec2(alphaWord(at+9u),alphaWord(at+10u));
    h.used=alphaWord(at+12u);h.strength=alphaFloat(at+13u);
    h.detail=alphaWord(at+14u);h.slots=alphaWord(at+15u);
    h.phases=alphaWord(at+18u);h.flags=alphaWord(at+21u);
    h.padding=alphaFloat(at+22u);
    if(h.side<8u||h.side>1024u||count!=h.side*h.side||h.spacing<10u||h.spacing>100000u||
       any(lessThan(h.cellOrigin,ivec2(-100000001)))||any(greaterThan(h.cellOrigin,ivec2(100000001)))||
       any(lessThan(h.renderCell,ivec2(-100000001)))||any(greaterThan(h.renderCell,ivec2(100000001)))||
       any(greaterThanEqual(h.phaseCm,vec2(h.spacing)))||h.used==0u||!lumaReliefFinite(h.strength)||h.strength<0.0||h.strength>8.0||
       h.detail<2u||h.detail>3u||h.flags>1u||!lumaReliefFinite(h.padding)||h.padding<=0.0||
       h.padding>nodes[alphaHeaderNode()].lo.x||alphaWord(at+23u)!=0u||
       alphaWord(at+16u)!=32u||alphaWord(at+17u)!=28u||
       alphaWord(at+19u)!=4096u||alphaWord(at+20u)!=8u||
       !lumaReliefRange(h.control,count,words)||!lumaReliefRange(h.slots,32u*28u,words)||
       !lumaReliefRange(h.phases,4096u*8u,words))return false;
    result=h;return true;
}
vec2 lumaTerrainLinear(vec4 rows,vec2 p){
    return vec2(dot(rows.xy,p),dot(rows.zw,p));
}
vec2 lumaTerrainUv(LumaTerrainSlot s,vec2 p){return s.phase+lumaTerrainLinear(s.rows,p);}
bool lumaTerrainDetailed(LumaTerrainSlot s,vec2 p,float fp,float travel){
    vec2 uv=lumaTerrainUv(s,p);
    return all(lumaReliefFinite(uv))&&max(abs(uv.x),abs(uv.y))+travel*s.frequency<1024.0&&fp*s.frequency<=1.0;
}
bool lumaTerrainSlot(LumaTerrainHeader h,uint index,
        uint rotation,uint scale,out LumaTerrainSlot result){
    if(index>=32u||(h.used&(1u<<index))==0u)return false;
    uint at=h.slots+index*28u,words=nodes[alphaHeaderNode()].meta.w;
    LumaTerrainSlot s;
    s.grainOrigin=uvec2(0u);s.grainPhase=vec2(0.0);s.amplitude=0.0;s.bound=0.0;
    s.slopeMetres=0.0;s.blendSlope=0.0;s.lod=0.0;
    s.index=index;s.flags=alphaWord(at);s.detail=alphaWord(at+23u);
    if((s.flags&~31u)!=0u||(s.flags&3u)==0u||s.detail<2u||s.detail>h.detail||
       (((s.flags&4u)!=0u)!=((s.flags&3u)==3u))||
       ((s.flags&2u)!=0u&&s.detail!=3u)||((s.flags&24u)!=0u&&(s.flags&1u)==0u))return false;
    LumaReliefDesc d;
    d.seed=0u;d.cell=0.0;d.minDiameter=0.0;d.maxDiameter=0.0;
    d.grainHeight=0.0;d.aspect=0.0;d.density=0.0;
    d.encoding=1u;d.mode=(s.flags&4u)!=0u?1u:0u;
    d.width=alphaWord(at+1u);d.height=alphaWord(at+2u);
    d.data=alphaWord(at+3u);
    d.metric=vec2(alphaFloat(at+5u),alphaFloat(at+6u));
    d.bound=alphaFloat(at+7u);
    s.slope=vec2(alphaFloat(at+8u),alphaFloat(at+9u));
    if(!all(lumaReliefFinite(d.metric))||any(lessThan(d.metric,vec2(1e-5)))||any(greaterThan(d.metric,vec2(1e4)))||
       !lumaReliefFinite(d.bound)||d.bound<=0.0||d.bound>10.0||2.0*d.bound>h.padding)return false;
    if((s.flags&1u)!=0u){
        if(d.width<2u||d.height<2u||d.width>512u||d.height>512u||
           !all(lumaReliefFinite(s.slope))||any(lessThanEqual(s.slope,vec2(0.0))))return false;
        uint bytes=d.width*d.height*2u;
        if(alphaWord(at+4u)!=bytes||!lumaReliefRange(d.data,(bytes+3u)/4u,words))return false;
    }
    if((s.flags&2u)!=0u){
        d.seed=alphaWord(at+10u);d.cell=alphaFloat(at+11u);
        d.minDiameter=alphaFloat(at+12u);d.maxDiameter=alphaFloat(at+13u);
        d.grainHeight=alphaFloat(at+14u);d.aspect=alphaFloat(at+15u);
        d.density=alphaFloat(at+16u);
        s.grainOrigin=uvec2(alphaWord(at+17u),alphaWord(at+18u));
        s.grainPhase=vec2(alphaFloat(at+19u),alphaFloat(at+20u));
        if(!all(lumaReliefFinite(vec4(d.cell,d.minDiameter,d.maxDiameter,d.grainHeight)))||
           !lumaReliefFinite(d.aspect)||!lumaReliefFinite(d.density)||d.cell<1e-6||d.cell>1e3||
           d.minDiameter<=0.0||d.maxDiameter<d.minDiameter||d.maxDiameter>d.cell||
           d.grainHeight<=0.0||d.grainHeight>min(d.bound,.5*d.cell)||
           d.aspect<=0.0||d.aspect>1.0||d.density<=0.0||d.density>1.0||
           !all(lumaReliefFinite(s.grainPhase))||any(lessThan(s.grainPhase,vec2(0.0)))||any(greaterThanEqual(s.grainPhase,vec2(1.0))))return false;
    }
    s.mips=alphaWord(at+21u);s.mipCount=alphaWord(at+22u);
    if((s.flags&8u)!=0u){
        if(h.flags!=1u||s.mipCount==0u||s.mipCount>14u||!lumaReliefRange(s.mips,s.mipCount*4u,words))return false;
        uint w=alphaWord(s.mips),v=alphaWord(s.mips+1u);
        if(w==0u||v==0u||w>8192u||v>8192u)return false;
        // Every mip range is certified before any contrast sample.
        for(uint i=0u;i<s.mipCount;++i){
            uint row=s.mips+4u*i,bytes=w*v;
            if(alphaWord(row)!=w||alphaWord(row+1u)!=v||
               alphaWord(row+3u)!=bytes||
               !lumaReliefRange(alphaWord(row+2u),(bytes+3u)/4u,words)||
               ((w==1u&&v==1u)!=(i+1u==s.mipCount)))return false;
            w=max(1u,w/2u);v=max(1u,v/2u);
        }
    }else if(s.mipCount!=0u)return false;
    uint ph=h.phases+(index*128u+rotation*8u+scale)*8u;
    s.rows=vec4(alphaFloat(ph),alphaFloat(ph+1u),
                  alphaFloat(ph+2u),alphaFloat(ph+3u));
    s.phase=vec2(alphaFloat(ph+4u),alphaFloat(ph+5u));
    s.detilePatch=uvec2(alphaWord(ph+6u),alphaWord(ph+7u));
    s.frequency=length(s.rows.xy);
    if(!all(lumaReliefFinite(s.rows))||!all(lumaReliefFinite(s.phase))||any(lessThan(s.phase,vec2(0.0)))||
       any(greaterThanEqual(s.phase,vec2(4.0)))||!lumaReliefFinite(s.frequency)||s.frequency<=0.0)return false;
    s.height=d;result=s;return true;
}
bool lumaTerrainMargin(vec2 frac,float metres,float spacing){
    float margin=metres/spacing;
    return margin<.5&&all(greaterThan(frac,vec2(margin)))&&all(lessThan(frac,vec2(1.0-margin)));
}
bool lumaTerrainPrepare(inout LumaTerrainSlot s,
        uint scale,bool noDetile,vec2 p,float footprint,float precisionFloor){
    if((s.flags&1u)==0u||!lumaTerrainDetailed(s,p,footprint,0.0))return false;
    LumaReliefDesc d=s.height;
    vec2 uv=lumaTerrainUv(s,p);
    float factor=exp2((3.0-float(scale))*.5);
    float pitch=min(d.metric.x/float(d.width),d.metric.y/float(d.height))*factor;
    if(!(pitch>0.0)||precisionFloor>=pitch*.125||
       max(abs(uv.x),abs(uv.y))*0.0000002384185791015625*float(max(d.width,d.height))>=.125)return false;
    s.amplitude=factor*(1.0-smoothstep(.25,1.0,max(footprint,precisionFloor)/pitch));
    s.bound=d.bound*min(1.0,s.amplitude);
    s.slopeMetres=((s.slope.x+s.slope.y)*s.amplitude+(noDetile?0.0:1.5*s.bound))*s.frequency*1.0001;
    if((s.flags&8u)!=0u){
        float extent=float(max(alphaWord(s.mips),alphaWord(s.mips+1u)));
        s.blendSlope=(2.0*extent+(noDetile?0.0:.75))*s.frequency*1.0001;
        s.lod=clamp(log2(max(1.0,footprint*s.frequency*extent)),0.0,float(s.mipCount-1u));
    }
    return lumaReliefFinite(s.bound)&&lumaReliefFinite(s.slopeMetres)&&lumaReliefFinite(s.blendSlope)&&lumaReliefFinite(s.lod);
}
uint lumaTerrainDetileHash(uvec2 detilePatch,uint slot){
    return lumaGrainMix(detilePatch.x*0x9e3779b9u^detilePatch.y*0x85ebca6bu^slot*0xc2b2ae35u);
}
vec2 lumaTerrainQuarterTurn(vec2 uv,uint turn){
    if(turn==1u)return vec2(-uv.y,uv.x);
    if(turn==2u)return -uv;
    if(turn==3u)return vec2(uv.y,-uv.x);
    return uv;
}
float lumaTerrainContrast(LumaTerrainSlot s,vec2 uv){
    uint lo=uint(floor(s.lod)),hi=min(lo+1u,s.mipCount-1u);
    // Reuse the canonical UNORM8 repeat bilinear/trilinear decoder.
    float a=alphaLevel(s.mips+lo*4u,uv,13u);
    if(hi==lo)return a;
    return mix(a,alphaLevel(s.mips+hi*4u,uv,13u),s.lod-float(lo));
}
vec2 lumaTerrainSample(LumaTerrainSlot s,
        bool noDetile,bool blend,vec2 p){
    vec2 uv=lumaTerrainUv(s,p),advance=floor(uv*.25),phase=uv-4.0*advance;
    uvec2 detilePatch=s.detilePatch+uvec2(ivec2(advance));
    vec2 f=smoothstep(vec2(0.0),vec2(4.0),phase);
    float h=0.0,b=0.0;
    for(uint i=0u;i<4u;++i){
        uvec2 corner=uvec2(i&1u,i>>1u);
        float weight=noDetile?(i==0u?1.0:0.0):(corner.x!=0u?f.x:1.0-f.x)*(corner.y!=0u?f.y:1.0-f.y);
        if(weight<=0.0)continue;
        uint hash=noDetile?0u:lumaTerrainDetileHash(detilePatch+corner,s.index);
        vec2 at=lumaTerrainQuarterTurn(phase-4.0*vec2(corner),hash&3u)+
            vec2(float((hash>>8u)&255u),float((hash>>16u)&255u))/256.0;
        h+=weight*clamp(lumaReliefBilinear(s.height,at)*s.amplitude,-s.bound,s.bound);
        if(blend)b+=weight*lumaTerrainContrast(s,at);
    }
    return vec2(clamp(h,-s.bound,s.bound),clamp(b,0.0,1.0));
}
float lumaTerrainField(LumaTerrainSlot a,LumaTerrainSlot b,
        bool mixed,bool noDetile,float weight,float strength,vec2 p,float bound){
    vec2 x=lumaTerrainSample(a,noDetile,strength>0.0,p);
    if(!mixed)return x.x;
    vec2 y=lumaTerrainSample(b,noDetile,strength>0.0,p);
    if(strength>0.0){
        float lo=(1.0-weight)*exp2(strength*x.y),hi=weight*exp2(strength*y.y);
        weight=hi/(lo+hi);
    }
    return clamp(mix(x.x,y.x,weight),-bound,bound);
}
float lumaTerrainCombined(LumaTerrainSlot a,LumaTerrainSlot b,
        bool mixed,bool noDetile,uint scale,float weight,float strength,vec2 p,vec3 toward,float rise,
        float footprint,float precisionFloor,vec2 frac,float spacing,float maxRay){
    if(!lumaTerrainPrepare(a,scale,noDetile,p,footprint,precisionFloor))return 0.0;
    if(mixed){if(!lumaTerrainPrepare(b,scale,noDetile,p,footprint,precisionFloor))return 0.0;}
    else b=a;
    if(strength>0.0&&((a.flags&8u)==0u||(b.flags&8u)==0u))return 0.0;
    float bound=max(a.bound,b.bound),slope=max(a.slopeMetres,b.slopeMetres)+
        (a.bound+b.bound)*.174*strength*(a.blendSlope+b.blendSlope);
    float rate=length(toward.xz);
    if(!(bound>0.0)||!lumaReliefFinite(slope)||!lumaReliefFinite(rate)||!lumaReliefFinite(rise)||rise<=0.0)return 0.0;
    bool monotone=rise>1.1*slope*rate;
    vec4 searchParams=vec4(0.0);
    float extent=0.0;
    if(monotone)extent=min(bound*1.0001/rise,maxRay*.99999);
    else{
        float error=bound*2e-6+(4.0*precisionFloor+2e-6/min(a.frequency,b.frequency))*slope+4.0*precisionFloor*rise;
        if(!macroPrepareBoundedRelief(bound,slope,rise,rate,maxRay,error,searchParams))return 0.0;
        extent=searchParams.x;
    }
    if(!(extent>0.0)||!lumaReliefFinite(extent)||!lumaTerrainMargin(frac,extent*rate+footprint+precisionFloor,spacing)||
       !lumaTerrainDetailed(a,p,footprint,extent*rate)||!lumaTerrainDetailed(b,p,footprint,extent*rate))return 0.0;
    float f0=lumaTerrainField(a,b,mixed,noDetile,weight,strength,p,bound);
    if(!lumaReliefFinite(f0)||(monotone&&f0<=0.0))return 0.0;
    float hi=extent,lo=0.0;
    float fhi=lumaTerrainField(a,b,mixed,noDetile,weight,strength,p+toward.xz*hi,bound)-rise*hi;
    if(!lumaReliefFinite(fhi)||fhi>0.0)return 0.0;
    if(monotone){
        for(int i=0;i<18;++i){
            float mid=(lo+hi)*.5;
            if(mid<=lo||mid>=hi)break;
            float f=lumaTerrainField(a,b,mixed,noDetile,weight,strength,p+toward.xz*mid,bound)-rise*mid;
            if(!lumaReliefFinite(f))return 0.0;
            if(f>0.0)lo=mid;else hi=mid;
        }
        return hi-lo<=extent*.00001?lo:0.0;
    }
    MacroBoundedReliefSearch search;
    if(!macroBeginBoundedRelief(searchParams,f0,fhi,search))return 0.0;
    for(int node=0;node<128;++node){
        float mid,witness;
        int action=macroStepBoundedRelief(search,mid,witness);
        if(action==2)return witness;
        if(action==3||action==4)return 0.0;
        if(action==0){
            float f=lumaTerrainField(a,b,mixed,noDetile,weight,strength,p+toward.xz*mid,bound)-rise*mid;
            if(!macroSplitBoundedRelief(search,mid,f))return 0.0;
        }
    }
    return 0.0;
}
)GLSL" R"GLSL(bool lumaTerrainAxes(vec3 e1,vec3 e2,vec2 du,vec2 dv,vec3 n,
        out vec3 U,out vec3 V){
    float jac=du.x*dv.y-du.y*dv.x;
    if(!lumaReliefFinite(jac)||abs(jac)<max(length(du)*length(dv),1e-30)*1e-4)return false;
    U=(e1*dv.y-e2*du.y)/jac;V=(e2*du.x-e1*dv.x)/jac;
    if(!all(lumaReliefFinite(U))||!all(lumaReliefFinite(V))||abs(dot(U,U)-1.0)>.02||
       abs(dot(V,V)-1.0)>.02||abs(dot(U,V))>.02)return false;
    U=normalize(U);V=normalize(V-U*dot(U,V));
    return abs(dot(normalize(cross(U,V)),n))>=.995;
}
// Terrain grain keys are modulo 2^32 absolute cells. Anchor heights use
// the relative world-centre displacement, never a float-cast global key.
float lumaTerrainGrains(LumaTerrainSlot s,
        vec2 p,vec2 baseUv,vec3 dir,vec3 U,vec3 V,float fp,float substrateFade,float maxRay,float substrate){
    LumaReliefDesc d=s.height;
    bool composite=(s.flags&4u)!=0u;
    vec2 lattice=p/d.cell+s.grainPhase;
    if(!all(lumaReliefFinite(lattice))||max(abs(lattice.x),abs(lattice.y))>=1048576.0||
       !all(lumaReliefFinite(dir))||dir.z<.6||abs(dot(dir,dir)-1.0)>1e-3)return substrate;
    float footprint=max(max(fp/d.cell,max(abs(lattice.x),abs(lattice.y))*0.0000002384185791015625),1e-8);
    float baseH=d.grainHeight/d.cell*smoothstep(2.0,8.0,d.maxDiameter/d.cell/footprint);
    if(!(baseH>1e-6))return substrate;
    vec2 floored=floor(lattice),frac=lattice-floored;
    ivec2 origin=ivec2(floored),lo=ivec2(-1),hi=ivec2(1);
    float total=d.bound/d.cell,rayCells=maxRay/d.cell;
    if(composite){
        vec2 sweep=dir.xy*min(rayCells,min(total,total*substrateFade+baseH)/dir.z);
        if(!all(lumaReliefFinite(sweep))||any(greaterThan(abs(sweep),vec2(64.0))))return substrate;
        lo=ivec2(floor(min(frac,frac+sweep)-.5));hi=ivec2(floor(max(frac,frac+sweep)+.5));
        ivec2 span=hi-lo+1;
        if(any(lessThanEqual(span,ivec2(0)))||span.x*span.y>64)return substrate;
    }
    float best=substrate/d.cell;
    for(int y=lo.y;y<=hi.y;++y)for(int x=lo.x;x<=hi.x;++x){
        ivec2 key=ivec2(s.grainOrigin+uvec2(origin+ivec2(x,y)));
        if(d.density<1.0&&lumaGrainRandom(d.seed,key,0u)>=d.density)continue;
        vec2 jitter=.35+.3*vec2(lumaGrainRandom(d.seed,key,1u),lumaGrainRandom(d.seed,key,2u));
        vec2 centre=vec2(x,y)+jitter-frac;
        float z=0.0;
        if(composite&&substrateFade>0.0){
            vec2 offset=(U.xz*centre.x+V.xz*centre.y)*d.cell;
            vec2 anchor=baseUv+lumaTerrainLinear(s.rows,offset);
            vec2 texels=anchor*vec2(d.width,d.height);
            if(!all(lumaReliefFinite(texels))||max(abs(texels.x),abs(texels.y))>=1048576.0)return substrate;
            float h=lumaReliefBilinear(d,anchor);
            if(!lumaReliefFinite(h)||abs(h)>d.bound*(1.0+1e-6))return substrate;
            z=clamp(h*substrateFade/d.cell,-total,total);
        }
        float h=composite?min(baseH,total-z):baseH;
        if(h<=1e-6||z+h<=0.0)continue;
        float ru=.5*(d.minDiameter+(d.maxDiameter-d.minDiameter)*lumaGrainRandom(d.seed,key,3u))/d.cell;
        float rv=ru*(d.aspect+(1.0-d.aspect)*lumaGrainRandom(d.seed,key,4u));
        if(ru<=1e-6||rv<=1e-6)continue;
        float start=z/dir.z;
        if(start>=rayCells)continue;
        vec3 q=vec3((dir.xy*start-centre)/vec2(ru,rv),0.0),rd=dir/vec3(ru,rv,h);
        float a=dot(rd,rd),b=dot(q,rd),c=dot(q,q)-1.0,disc=b*b-a*c;
        if(!lumaReliefFinite(disc)||!(disc>=0.0&&a>0.0))continue;
        float localT=(-b+sqrt(disc))/a,t=start+localT;
        if(!lumaReliefFinite(t)||t<=best||t>=rayCells||
           (composite&&t*dir.z>total*(1.0+1e-6))||(q+rd*localT).z<0.0)continue;
        best=t;
    }
    return best*d.cell;
}
float lumaTerrainDistance(uint triangle,
        float u,float v,float baseHit,float limit,vec2 cone,vec3 a,vec3 e1,vec3 e2,vec3 direction){
    uvec4 header=nodes[alphaHeaderNode()].meta;
    if(triangle>=header.y)return baseHit;
    uint at=triangle*12u;
    if(!lumaReliefRange(at,12u,header.w)||alphaWord(at)!=0xfffffffcu)return baseHit;
    LumaTerrainHeader h;
    if(!lumaTerrainHeader(alphaWord(at+7u),h))return baseHit;
    vec3 face=cross(e1,e2);float n2=dot(face,face);
    if(!lumaReliefFinite(n2)||n2<=1e-20)return baseHit;
    vec3 n=face/sqrt(n2),toward=-direction;
    float nd=dot(toward,n);
    if(n.y<=.99||nd<.6||!all(lumaReliefFinite(toward))||abs(dot(toward,toward)-1.0)>1e-3)return baseHit;
    vec2 p=(a+e1*u+e2*v).xz;
    float spacing=float(h.spacing)*.01;
    vec2 localCoord=(p+h.phaseCm*.01)/spacing,cell=floor(localCoord),frac=localCoord-cell;
    // Keep integer origin subtraction exact. Bound the float-to-int
    // conversion before reading a near control word.
    if(!all(lumaReliefFinite(localCoord))||any(greaterThan(abs(cell),vec2(200001024.0))))return baseHit;
    ivec2 rel=ivec2(cell)+(h.renderCell-h.cellOrigin);
    if(any(lessThan(rel,ivec2(0)))||any(greaterThanEqual(rel,ivec2(h.side))))return baseHit;
    uint word=alphaWord(h.control+uint(rel.y)*h.side+uint(rel.x));
    if((word&~0x03ffffffu)!=0u)return baseHit;
    uint base=word&31u,overlay=(word>>5u)&31u,weight=(word>>10u)&255u;
    uint rotation=(word>>18u)&15u,scale=(word>>22u)&7u;
    bool noDetile=(word&(1u<<25u))!=0u,mixed=weight>0u&&weight<255u&&base!=overlay;
    if((h.used&(1u<<base))==0u||(h.used&(1u<<overlay))==0u)return baseHit;
    uint primary=weight==255u?overlay:base;
    LumaTerrainSlot s;
    if(!lumaTerrainSlot(h,primary,rotation,scale,s))return baseHit;
    float precisionFloor=max(abs(p.x),abs(p.y))*0.0000002384185791015625;
    float fp=max(2.0*mix(cone.x,cone.y,clamp(baseHit/max(limit,1e-6),0.0,1.0))/nd,precisionFloor);
    float maxRay=baseHit-.001,positive=0.0;
    if(!lumaReliefFinite(fp)||fp<0.0||maxRay<=0.0)return baseHit;
    if(mixed||!noDetile||scale!=3u){
        LumaTerrainSlot b=s;
        if(mixed&&!lumaTerrainSlot(h,overlay,rotation,scale,b))return baseHit;
        positive=lumaTerrainCombined(s,b,mixed,noDetile,scale,float(weight)/255.0,
            mixed?h.strength:0.0,p,toward,nd/n.y,fp,precisionFloor,frac,spacing,maxRay);
    }else{
        LumaReliefDesc d=s.height;
        vec2 uv=lumaTerrainUv(s,p);float substrateFade=0.0;
        vec3 U,V;
        if((s.flags&1u)!=0u){
            float pitch=min(d.metric.x/float(d.width),d.metric.y/float(d.height));
            if(precisionFloor>=pitch*.125||!lumaTerrainMargin(frac,d.bound/.6+fp+precisionFloor,spacing)||
               !lumaTerrainDetailed(s,p,fp,d.bound/.6))return baseHit;
            if(!lumaTerrainAxes(e1,e2,lumaTerrainLinear(s.rows,e1.xz)*d.metric,
                lumaTerrainLinear(s.rows,e2.xz)*d.metric,n,U,V))return baseHit;
            vec3 dir=vec3(dot(toward,U),dot(toward,V),nd);
            float heightFp=max(fp,max(abs(uv.x*d.metric.x),abs(uv.y*d.metric.y))*0.0000002384185791015625);
            substrateFade=1.0-smoothstep(.25,1.0,heightFp/pitch);
            if(!lumaReliefSubstrate(d,uv,dir,substrateFade,maxRay,positive))return baseHit;
        }
        if((s.flags&2u)!=0u&&rotation==0u&&n.y>.99999){
            float guard=2.0*d.cell+((s.flags&4u)!=0u?d.bound/.6:0.0);
            if(precisionFloor<d.cell*.125&&lumaTerrainMargin(frac,guard+fp+precisionFloor,spacing)&&
               lumaTerrainAxes(e1,e2,e1.xz,e2.xz,n,U,V)){
                vec3 dir=vec3(dot(toward,U),dot(toward,V),nd);
                positive=lumaTerrainGrains(s,p,uv,dir,U,V,fp,substrateFade,maxRay,positive);
            }
        }
    }
    if(!lumaReliefFinite(positive)||positive<=0.0||positive>h.padding)return baseHit;
    float corrected=baseHit-positive;
    return corrected>.001&&corrected<=baseHit?corrected:baseHit;
}
#endif
)GLSL"
#define AIVERSE_GLSL_GI_BVH_TERRAIN \
    AIVERSE_GLSL_GI_BVH_TERRAIN_PREFIX AIVERSE_GLSL_GI_BVH_TERRAIN_BODY
