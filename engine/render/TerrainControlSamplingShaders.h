// Reusable fragment sampling functions; no implicit shader compilation,
// pipeline/texture ownership or binding slots. Use with linear RGBA8 control
// texelFetch/read, resolved palette arrays and explicit material UV gradients.
// Native terrain pipeline wiring is the next stage.
#pragma once
#include "engine/render/StochasticTileSampling.h"
namespace aiverse::render::shaders {

inline constexpr const char* kTerrainControlGLSL=AIVERSE_STOCHASTIC_TILE_GLSL R"GLSL(
struct TerrainControlDecoded {
    uint baseSlot; uint overlaySlot; float weight;
    uint rotation; uint scaleCode; bool noDetile;
};
uint terrainControlWord(vec4 encoded) {
    uvec4 b=uvec4(floor(clamp(encoded,0.0,1.0)*255.0+0.5));
    return b.x|(b.y<<8u)|(b.z<<16u)|(b.w<<24u);
}
int terrainControlFloorDivScalar(int a,int b) {
    return a>=0?a/b:-1-((-1-a)/b);
}
ivec2 terrainControlCellFloorDiv(ivec2 a,int b) {
    return ivec2(terrainControlFloorDivScalar(a.x,b),terrainControlFloorDivScalar(a.y,b));
}
ivec2 terrainControlCellMod(ivec2 a,int b) {return a-terrainControlCellFloorDiv(a,b)*b;}
uint terrainControlRead(highp sampler2D map,ivec2 cell,ivec2 origin,int side,uint outsideWord) {
    ivec2 delta=cell-origin;
    if(any(lessThan(delta,ivec2(0)))||any(greaterThanEqual(delta,ivec2(side))))
        return outsideWord;
    ivec2 texel=terrainControlCellMod(cell,side);
    return terrainControlWord(texelFetch(map,texel,0));
}
TerrainControlDecoded terrainControlDecode(uint w) {
    TerrainControlDecoded c;
    c.baseSlot=w&31u;c.overlaySlot=(w>>5u)&31u;c.weight=float((w>>10u)&255u)/255.0;
    c.rotation=(w>>18u)&15u;c.scaleCode=(w>>22u)&7u;c.noDetile=((w>>25u)&1u)!=0u;
    return c;
}
float terrainControlHeightBlend(float w,float ha,float hb,float strength) {
    w=clamp(w,0.0,1.0);
    if(w==0.0||w==1.0||strength==0.0)return w;
    float a=(1.0-w)*exp2(strength*clamp(ha,0.0,1.0));
    float b=w*exp2(strength*clamp(hb,0.0,1.0));
    return b/(a+b);
}
uint terrainControlHash(ivec2 patchCell,uint slot) {
    uint v=uint(patchCell.x)*0x9e3779b9u^uint(patchCell.y)*0x85ebca6bu^slot*0xc2b2ae35u;
    v^=v>>16u;v*=0x7feb352du;v^=v>>15u;v*=0x846ca68bu;return v^(v>>16u);
}
vec2 terrainControlQuarterTurn(vec2 p,uint turn) {
    if(turn==1u)return vec2(-p.y,p.x);
    if(turn==2u)return -p;
    if(turn==3u)return vec2(p.y,-p.x);
    return p;
}
struct TerrainControlSurface {
    vec3 base;vec3 normal;float ao;float roughness;float height;
};
TerrainControlSurface terrainControlArraySample(
    highp sampler2DArray baseAo,highp sampler2DArray normalRoughness,highp sampler2DArray heightMap,
    vec3 layers,vec2 uv,vec2 dx,vec2 dy,uint turn) {
    vec4 a=textureGrad(baseAo,vec3(uv,layers.x),dx,dy);
    vec4 n=textureGrad(normalRoughness,vec3(uv,layers.y),dx,dy);
    TerrainControlSurface s;
    s.base=a.rgb;s.ao=a.a;s.roughness=n.a;s.height=textureGrad(heightMap,vec3(uv,layers.z),dx,dy).r;
    s.normal=n.rgb*2.0-1.0;
    s.normal.xy=terrainControlQuarterTurn(s.normal.xy,(4u-turn)&3u);
    return s;
}
vec3 terrainControlSafeNormal(vec3 n) {
    return dot(n,n)>1e-10?normalize(n):vec3(0.0,0.0,1.0);
}
// patchAtOrigin and phaseAtOrigin are computed from the same world UV
// transform in double precision on CPU. localUv includes phase and
// rebased position. Repeat samplers are mandatory. dx/dy are analytic
// gradients of the continuous UV transform, not derivatives of IDs/hash.
TerrainControlSurface terrainControlSampleMaterial(
    highp sampler2DArray baseAo,highp sampler2DArray normalRoughness,highp sampler2DArray heightMap,
    vec3 layers,ivec2 patchAtOrigin,vec2 localUv,vec2 dx,vec2 dy,uint slot,bool noDetile,bool stochastic) {
    ivec2 advance=ivec2(floor(localUv/4.0));
    ivec2 patchCell=patchAtOrigin+advance;
    vec2 phase=localUv-vec2(advance)*4.0;
    if(noDetile) {
        TerrainControlSurface s=terrainControlArraySample(baseAo,normalRoughness,heightMap,layers,phase,dx,dy,0u);
        s.normal=terrainControlSafeNormal(s.normal);return s;
    }
    vec2 f=smoothstep(vec2(0.0),vec2(4.0),phase);
    TerrainControlSurface result;
    result.base=vec3(0.0);result.normal=vec3(0.0);result.ao=0.0;result.roughness=0.0;result.height=0.0;
    for(int i=0;i<4;++i) {
        ivec2 corner=ivec2(i&1,i>>1);
        float w=(corner.x==0?1.0-f.x:f.x)*(corner.y==0?1.0-f.y:f.y);
        uint h=terrainControlHash(patchCell+corner,slot),turn=h&3u;
        vec2 shift=vec2(float((h>>8u)&255u),float((h>>16u)&255u))/256.0;
        vec2 uv=terrainControlQuarterTurn(phase-vec2(corner)*4.0,turn)+shift;
        if(stochastic) {
            // Height keeps the legacy 4-tile taps: relief, displacement,
            // GI and CPU queries read the same height field.
            result.height+=textureGrad(heightMap,vec3(uv,layers.z),
                terrainControlQuarterTurn(dx,turn),terrainControlQuarterTurn(dy,turn)).r*w;
            continue;
        }
        TerrainControlSurface s=terrainControlArraySample(baseAo,normalRoughness,heightMap,layers,uv,
            terrainControlQuarterTurn(dx,turn),terrainControlQuarterTurn(dy,turn),turn);
        result.base+=s.base*w;result.normal+=s.normal*w;result.ao+=s.ao*w;
        result.roughness+=s.roughness*w;result.height+=s.height*w;
    }
    if(stochastic) {
        // Sub-tile lattice for colour/AO/normal/roughness: no tile-period response.
        AvStochasticChart sc=avStochasticChart(avStochasticPatchOrigin(patchAtOrigin),localUv,
            max(length(dx),length(dy)),slot^0x5bd1e995u);
        vec4 a=vec4(0.0),n=vec4(0.0);
        for(int i=0;i<3;++i) {
            vec2 sdx=avStochasticTurn(dx,sc.turn[i]),sdy=avStochasticTurn(dy,sc.turn[i]);
            vec4 ta=textureGrad(baseAo,vec3(sc.uv[i],layers.x),sdx,sdy);
            vec4 tn=textureGrad(normalRoughness,vec3(sc.uv[i],layers.y),sdx,sdy);
            tn.xyz=tn.xyz*2.0-1.0;tn.xy=avStochasticNormalXY(tn.xy,sc.turn[i]);
            a+=ta*sc.weight[i];n+=tn*sc.weight[i];
        }
        vec4 meanA=textureLod(baseAo,vec3(0.5,0.5,layers.x),32.0);
        float meanR=textureLod(normalRoughness,vec3(0.5,0.5,layers.y),32.0).a;
        a=clamp(avStochasticResolve(sc,a,meanA),0.0,1.0);
        result.base=a.rgb;result.ao=a.a;
        result.roughness=clamp(meanR+(n.a-meanR)*sc.gain,0.0,1.0);
        result.normal=vec3(n.xy*sc.gain,n.z);
    }
    result.normal=terrainControlSafeNormal(result.normal);return result;
}
TerrainControlSurface terrainControlBlendSurface(TerrainControlSurface a,TerrainControlSurface b,
                                                  float paintWeight,float strength) {
    float w=terrainControlHeightBlend(paintWeight,a.height,b.height,strength);
    TerrainControlSurface s;
    s.base=mix(a.base,b.base,w);s.ao=mix(a.ao,b.ao,w);s.roughness=mix(a.roughness,b.roughness,w);
    s.height=mix(a.height,b.height,w);s.normal=terrainControlSafeNormal(mix(a.normal,b.normal,w));
    return s;
}
)GLSL";

inline constexpr const char* kTerrainControlMSL=AIVERSE_STOCHASTIC_TILE_MSL R"MSL(
struct TerrainControlDecoded {
    uint baseSlot; uint overlaySlot; float weight;
    uint rotation; uint scaleCode; bool noDetile;
};
static uint terrainControlWord(float4 encoded) {
    uint4 b=uint4(floor(clamp(encoded,0.0,1.0)*255.0+0.5));
    return b.x|(b.y<<8u)|(b.z<<16u)|(b.w<<24u);
}
static int terrainControlFloorDivScalar(int a,int b) {
    return a>=0?a/b:-1-((-1-a)/b);
}
static int2 terrainControlCellFloorDiv(int2 a,int b) {
    return int2(terrainControlFloorDivScalar(a.x,b),terrainControlFloorDivScalar(a.y,b));
}
static int2 terrainControlCellMod(int2 a,int b) {return a-terrainControlCellFloorDiv(a,b)*b;}
static uint terrainControlRead(texture2d<float,access::read> map,int2 cell,int2 origin,int side,uint outsideWord) {
    int2 delta=cell-origin;
    if(any(delta<int2(0))||any(delta>=int2(side)))return outsideWord;
    int2 texel=terrainControlCellMod(cell,side);
    return terrainControlWord(map.read(uint2(texel),0));
}
static TerrainControlDecoded terrainControlDecode(uint w) {
    TerrainControlDecoded c;
    c.baseSlot=w&31u;c.overlaySlot=(w>>5u)&31u;c.weight=float((w>>10u)&255u)/255.0;
    c.rotation=(w>>18u)&15u;c.scaleCode=(w>>22u)&7u;c.noDetile=((w>>25u)&1u)!=0u;
    return c;
}
static float terrainControlHeightBlend(float w,float ha,float hb,float strength) {
    w=clamp(w,0.0,1.0);
    if(w==0.0||w==1.0||strength==0.0)return w;
    float a=(1.0-w)*exp2(strength*clamp(ha,0.0,1.0));
    float b=w*exp2(strength*clamp(hb,0.0,1.0));
    return b/(a+b);
}
static uint terrainControlHash(int2 patchCell,uint slot) {
    uint v=uint(patchCell.x)*0x9e3779b9u^uint(patchCell.y)*0x85ebca6bu^slot*0xc2b2ae35u;
    v^=v>>16u;v*=0x7feb352du;v^=v>>15u;v*=0x846ca68bu;return v^(v>>16u);
}
static float2 terrainControlQuarterTurn(float2 p,uint turn) {
    if(turn==1u)return float2(-p.y,p.x);
    if(turn==2u)return -p;
    if(turn==3u)return float2(p.y,-p.x);
    return p;
}
struct TerrainControlSurface {
    float3 base;float3 normal;float ao;float roughness;float height;
};
static TerrainControlSurface terrainControlArraySample(
    texture2d_array<float> baseAo,texture2d_array<float> normalRoughness,texture2d_array<float> heightMap,
    sampler repeatSampler,float3 layers,float2 uv,float2 dx,float2 dy,uint turn) {
    float4 a=baseAo.sample(repeatSampler,uv,uint(layers.x),gradient2d(dx,dy));
    float4 n=normalRoughness.sample(repeatSampler,uv,uint(layers.y),gradient2d(dx,dy));
    TerrainControlSurface s;
    s.base=a.rgb;s.ao=a.a;s.roughness=n.a;
    s.height=heightMap.sample(repeatSampler,uv,uint(layers.z),gradient2d(dx,dy)).r;
    s.normal=n.rgb*2.0-1.0;
    s.normal.xy=terrainControlQuarterTurn(s.normal.xy,(4u-turn)&3u);
    return s;
}
static float3 terrainControlSafeNormal(float3 n) {
    return dot(n,n)>1e-10?normalize(n):float3(0.0,0.0,1.0);
}
static TerrainControlSurface terrainControlSampleMaterial(
    texture2d_array<float> baseAo,texture2d_array<float> normalRoughness,texture2d_array<float> heightMap,
    sampler repeatSampler,float3 layers,int2 patchAtOrigin,float2 localUv,float2 dx,float2 dy,uint slot,bool noDetile,bool stochastic) {
    int2 advance=int2(floor(localUv/4.0));
    int2 patchCell=patchAtOrigin+advance;
    float2 phase=localUv-float2(advance)*4.0;
    if(noDetile) {
        TerrainControlSurface s=terrainControlArraySample(baseAo,normalRoughness,heightMap,repeatSampler,layers,phase,dx,dy,0u);
        s.normal=terrainControlSafeNormal(s.normal);return s;
    }
    float2 f=smoothstep(float2(0.0),float2(4.0),phase);
    TerrainControlSurface result;
    result.base=float3(0.0);result.normal=float3(0.0);result.ao=0.0;result.roughness=0.0;result.height=0.0;
    for(int i=0;i<4;++i) {
        int2 corner=int2(i&1,i>>1);
        float w=(corner.x==0?1.0-f.x:f.x)*(corner.y==0?1.0-f.y:f.y);
        uint h=terrainControlHash(patchCell+corner,slot),turn=h&3u;
        float2 shift=float2(float((h>>8u)&255u),float((h>>16u)&255u))/256.0;
        float2 uv=terrainControlQuarterTurn(phase-float2(corner)*4.0,turn)+shift;
        if(stochastic) {
            result.height+=heightMap.sample(repeatSampler,uv,uint(layers.z),
                gradient2d(terrainControlQuarterTurn(dx,turn),terrainControlQuarterTurn(dy,turn))).r*w;
            continue;
        }
        TerrainControlSurface s=terrainControlArraySample(baseAo,normalRoughness,heightMap,repeatSampler,layers,uv,
            terrainControlQuarterTurn(dx,turn),terrainControlQuarterTurn(dy,turn),turn);
        result.base+=s.base*w;result.normal+=s.normal*w;result.ao+=s.ao*w;
        result.roughness+=s.roughness*w;result.height+=s.height*w;
    }
    if(stochastic) {
        AvStochasticChart sc=avStochasticChart(avStochasticPatchOrigin(patchAtOrigin),localUv,
            max(length(dx),length(dy)),slot^0x5bd1e995u);
        float4 a=float4(0.0),n=float4(0.0);
        for(int i=0;i<3;++i) {
            float2 sdx=avStochasticTurn(dx,sc.turn[i]),sdy=avStochasticTurn(dy,sc.turn[i]);
            float4 ta=baseAo.sample(repeatSampler,sc.uv[i],uint(layers.x),gradient2d(sdx,sdy));
            float4 tn=normalRoughness.sample(repeatSampler,sc.uv[i],uint(layers.y),gradient2d(sdx,sdy));
            tn.xyz=tn.xyz*2.0-1.0;tn.xy=avStochasticNormalXY(tn.xy,sc.turn[i]);
            a+=ta*sc.weight[i];n+=tn*sc.weight[i];
        }
        float4 meanA=baseAo.sample(repeatSampler,float2(0.5),uint(layers.x),level(32.0));
        float meanR=normalRoughness.sample(repeatSampler,float2(0.5),uint(layers.y),level(32.0)).a;
        a=clamp(avStochasticResolve(sc,a,meanA),0.0,1.0);
        result.base=a.rgb;result.ao=a.a;
        result.roughness=clamp(meanR+(n.a-meanR)*sc.gain,0.0,1.0);
        result.normal=float3(n.xy*sc.gain,n.z);
    }
    result.normal=terrainControlSafeNormal(result.normal);return result;
}
static TerrainControlSurface terrainControlBlendSurface(TerrainControlSurface a,TerrainControlSurface b,
                                                         float paintWeight,float strength) {
    float w=terrainControlHeightBlend(paintWeight,a.height,b.height,strength);
    TerrainControlSurface s;
    s.base=mix(a.base,b.base,w);s.ao=mix(a.ao,b.ao,w);s.roughness=mix(a.roughness,b.roughness,w);
    s.height=mix(a.height,b.height,w);s.normal=terrainControlSafeNormal(mix(a.normal,b.normal,w));
    return s;
}
)MSL";
} // namespace aiverse::render::shaders
