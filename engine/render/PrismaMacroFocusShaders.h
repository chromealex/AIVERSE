#pragma once
// PRISMA post-temporal far-only macro defocus. Existing native D32 is
// sampled at the correct current jittered centre; HDR colour is already
// on the output grid when canonical temporal resolve succeeded.
namespace aiverse::render::prisma {
inline constexpr const char* kMacroFocusHelpers=R"(
PF_FN float macroFocusViewDepth(float d,vec4 depthInfo){
    if(depthInfo.z>0.5)return mix(depthInfo.x,depthInfo.y,d);
    // Numerically safer than far-near subtraction at macro near planes.
    float den=(1.0-d)+d*(depthInfo.x/depthInfo.y);
    return min(depthInfo.y,depthInfo.x/max(den,1e-12));
}
PF_FN float macroFocusFarCoc(float distance,float focusDistance,float sharpRange,float gradualRange){
    float gap=max(0.0,distance-focusDistance-0.5*sharpRange);
    float t=gradualRange>0.0?gap/(gap+gradualRange):clamp(gap/sharpRange,0.0,1.0);
    return t*t*(3.0-2.0*t);
}
)";
// One pixel per view: filtered/current metric focus, filtered tier cap, validity.
inline constexpr const char* kMacroFocusMeter=R"(
    vec2 lo=px.xy*0.5,hi=vec2(1.0)-lo;
    vec2 anchor=vec2(0.5)+source.xy;
    float d=TEX1(TUV(clamp(anchor,lo,hi))).r;
    float chosen=(d>=0.0&&d<1.0)?d:1.0;
    // Keep an intentional nearer centre hit. Otherwise require two valid
    // probes before a nearer off-centre surface may replace it.
    // Order statistics on monotonic hardware depth avoid 9 linearizations.
    if(source.w>0.0){
        float first=chosen,second=1.0;
        for(int i=0;i<9;++i){
            if(i==4)continue;
            vec2 offset=vec2(float(i%3-1),float(i/3-1))*px.xy*source.w;
            float tap=TEX1(TUV(clamp(anchor+offset,lo,hi))).r;
            if(tap>=0.0&&tap<1.0){
                if(tap<first){second=first;first=tap;}
                else if(tap<second)second=tap;
            }
        }
        chosen=min(chosen,second);
    }
    float raw=lens.x;
    if(chosen<1.0)raw=macroFocusViewDepth(chosen,depthInfo);
    float filtered=raw,cap=focus.x;
    if(source.z>0.5){
        vec4 old=TEX2(vec2(0.5));
        if(old.w>0.5&&old.x>=depthInfo.x&&old.x<=depthInfo.y&&old.z>=0.0&&old.z<=24.0){
            filtered=mix(old.x,raw,focus.w);
            cap=min(focus.x,mix(old.z,focus.x,focus.w));
        }
    }
    RETURN(vec4(filtered,raw,cap,1.0));
)";
// Fixed table, compiled once with the far shader. Identical coordinates
// to the CPU reference in MacroFocus.h. The meter does not include it.
inline constexpr const char* kMacroFocusDiskTable=R"(
#ifdef __METAL_VERSION__
constant vec2 macroFocusDiskTaps[48]={
#else
const vec2 macroFocusDiskTaps[48]=vec2[48](
#endif
    vec2(0.144337567,0.000000000),
    vec2(-0.184342220,0.168872574),
    vec2(0.028216531,-0.321512821),
    vec2(0.232351428,0.303061293),
    vec2(-0.426393447,-0.075422997),
    vec2(0.403917096,-0.256938993),
    vec2(-0.135102365,0.502574059),
    vec2(-0.257654859,-0.496098754),
    vec2(0.559007984,0.204148820),
    vec2(-0.581554660,0.240057308),
    vec2(0.280347776,-0.599086909),
    vec2(0.207169872,0.660490205),
    vec2(-0.624412405,-0.361859755),
    vec2(0.732506831,-0.161039569),
    vec2(-0.447037518,0.635864863),
    vec2(-0.103276014,-0.796973901),
    vec2(0.634013451,0.534347213),
    vec2(-0.853183369,0.035281807),
    vec2(0.622331776,-0.619303232),
    vec2(-0.041636411,0.900425682),
    vec2(-0.592150676,-0.709594422),
    vec2(0.938032059,0.126210892),
    vec2(-0.794792670,0.552996032),
    vec2(0.217183078,-0.965400527),
    vec2(0.052304310,0.134527293),
    vec2(-0.224195706,-0.110617745),
    vec2(0.309885336,-0.090209451),
    vec2(-0.198264628,0.326380867),
    vec2(-0.084217599,-0.424743918),
    vec2(0.385844886,0.283355591),
    vec2(-0.517373023,0.056200435),
    vec2(0.369012473,-0.419916414),
    vec2(0.012297137,0.594991972),
    vec2(-0.434482000,-0.455037059),
    vec2(0.659959418,0.044199164),
    vec2(-0.540525127,0.432434103),
    vec2(0.110993648,-0.713101496),
    vec2(0.415536182,0.624363421),
    vec2(-0.754641841,-0.186232002),
    vec2(0.705380882,-0.385059924),
    vec2(-0.268278373,0.784555106),
    vec2(-0.342056017,-0.782409322),
    vec2(0.802728102,0.355613453),
    vec2(-0.854313921,0.287485172),
    vec2(0.446784473,-0.809042831),
    vec2(0.222286620,0.920011952),
    vec2(-0.803423138,-0.540380663),
    vec2(0.978486287,-0.147415239)
#ifdef __METAL_VERSION__
};
#else
);
#endif
)";
inline constexpr const char* kMacroFocusFar=R"(
    // lens = target/fixed focus, projection Y, minimum sharp range,
    //        fraction of visible metric height in focus.
    // focus = maximum tier radius, full-blur half-height, autofocus, alpha.
    // source = native depth jitter in UV, meter available, spot spacing.
    vec2 lo=px.xy*0.5,hi=vec2(1.0)-lo;
    // Resolve the actual colour texel BEFORE applying the native depth
    // jitter. A fractional tap can otherwise select a neighbouring depth
    // sample even when the colour came from a different nearest texel.
    // px.w = 0 legacy rings, 1 uniform disk, 2 adaptive disk.
    // depthInfo.w = admitted tap cap; focus.w = compact small-radius policy.
    vec2 centerIndex=floor(clamp(TUV(s),lo,hi)/px.xy);
    vec2 centerUV=(centerIndex+vec2(0.5))*px.xy;
    vec4 center=FETCH0(centerIndex);
    float focusDistance=lens.x,rawDistance=lens.x,cap=focus.x;
    if(source.z>0.5){
        vec4 state=TEX2(vec2(0.5));
        focusDistance=state.x;rawDistance=state.y;cap=min(focus.x,state.z);
    }else if(focus.z>0.5){
        float centralDepth=TEX1(TUV(clamp(vec2(0.5)+source.xy,lo,hi))).r;
        // Sky/background does not become an artificial infinite focal plane.
        if(centralDepth>=0.0&&centralDepth<1.0)
            focusDistance=macroFocusViewDepth(centralDepth,depthInfo);
        rawDistance=focusDistance;
    }
    // Never defocus the selected current focal plane because the filter lags.
    float protectedDistance=max(rawDistance,focusDistance);
    float halfHeight=(depthInfo.z>0.5?1.0:focusDistance)/lens.y;
    if(!(halfHeight>0.0))RETURN(center);
    float sharpRange=clamp(2.0*halfHeight*lens.w,lens.z,1e8);
    // A shifted foreground slab protects the subject. Independently scale the
    // far response by focal distance (visible height for orthographic views).
    float gradualRange=plane.z>0.5?max(2.0*halfHeight,depthInfo.z>0.5?0.0:focusDistance):0.0;
    float maxRadius=cap*sqrt(clamp(focus.y/halfHeight,0.0,1.0));
    if(plane.y>0.0)maxRadius*=1.0-smoothstep(plane.y*0.5,plane.y,halfHeight);
    if(!(maxRadius>=0.25))RETURN(center);
    float d=TEX1(clamp(centerUV+TDIR(source.xy),lo,hi)).r;
    float centerDistance=macroFocusViewDepth(clamp(d,0.0,1.0),depthInfo);
    // Signed axial distance to z=focus+slope*y, evaluated at this texel's
    // own view-space height. s is screen-up and TUV maps either backend origin.
    float centerY=(TUV(centerUV).y*2.0-1.0)*(depthInfo.z>0.5?1.0:centerDistance)/lens.y;
    float radius=maxRadius*macroFocusFarCoc(centerDistance,protectedDistance+plane.x*centerY,sharpRange,gradualRange);
    // Preserve foreground and the focal plane EXACTLY, not just with
    // reduced weight. Background taps may never bleed into these pixels.
    if(!(radius>=0.25))RETURN(center);
    bool disk=px.w>0.5;
    bool adaptive=px.w>1.5;
    bool compact=adaptive&&focus.w>0.5;
    float middleWeight=compact?smoothstep(3.0,6.0,radius):1.0;
    if(depthInfo.w<24.0)middleWeight=0.0;
    float extraWeight=adaptive&&depthInfo.w>=48.0?smoothstep(8.0,16.0,radius):0.0;
    int tapCount=extraWeight>0.0?48:(compact&&middleWeight<=0.0?12:24);
    vec3 sum=center.rgb;
    float weight=1.0;
    for(int i=0;i<tapCount;++i){
        float offset=0.0;
        vec2 displacement;
        if(disk){
            // Even sites cover the complete disk with 12 taps; add odd
            // sites with continuous weight, then the rotated second group.
            int site=compact&&i<24?(i%12)*2+i/12:i;
            displacement=radius*macroFocusDiskTaps[site];
        }else{
            float ring=float(i/8)+1.0;
            float angle=float(i-(i/8)*8)*0.7853981634+ring*0.2617993878;
            offset=radius*ring/3.0;
            displacement=offset*vec2(cos(angle),sin(angle));
        }
        vec2 uv=centerUV+TDIR(px.xy*displacement);
        // A clipped disk is renormalized rather than duplicating the
        // outermost colour many times along the image boundary.
        if(disk&&(uv.x<lo.x||uv.y<lo.y||uv.x>hi.x||uv.y>hi.y))continue;
        vec2 tapIndex=floor(clamp(uv,lo,hi)/px.xy);
        vec2 tapUV=(tapIndex+vec2(0.5))*px.xy;
        float tapDepth=TEX1(clamp(tapUV+TDIR(source.xy),lo,hi)).r;
        float tapDistance=macroFocusViewDepth(clamp(tapDepth,0.0,1.0),depthInfo);
        float tapY=(TUV(tapUV).y*2.0-1.0)*(depthInfo.z>0.5?1.0:tapDistance)/lens.y;
        float coc=macroFocusFarCoc(tapDistance,protectedDistance+plane.x*tapY,sharpRange,gradualRange);
        if(!(coc>0.0))continue;
        float sampleOffset=disk?length(tapIndex-centerIndex):offset;
        float reach=clamp(maxRadius*coc-sampleOffset+1.0,0.0,1.0)*coc;
        if(i>=24)reach*=extraWeight;
        else if(compact&&i>=12)reach*=middleWeight;
        if(!(reach>0.0))continue;
        // Same exact colour texel and its jitter-adjusted depth footprint.
        // Never mix an unvalidated foreground neighbour via bilinear colour.
        sum+=FETCH0(tapIndex).rgb*reach;
        weight+=reach;
    }
    vec3 blurred=sum/weight;
    // Subpixel onset: the original sharp copy wins continuously as the
    // circle of confusion approaches the early-out threshold.
    if(disk)blurred=mix(center.rgb,blurred,smoothstep(0.25,1.25,radius));
    RETURN(vec4(blurred,center.a));
)";
} // namespace aiverse::render::prisma
