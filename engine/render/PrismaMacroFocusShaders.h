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
PF_FN float macroFocusFarCoc(float distance,float focusDistance,float sharpRange){
    float t=clamp((distance-focusDistance)/sharpRange-0.5,0.0,1.0);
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
    float maxRadius=cap*sqrt(clamp(focus.y/halfHeight,0.0,1.0));
    float d=TEX1(clamp(centerUV+TDIR(source.xy),lo,hi)).r;
    float centerDistance=macroFocusViewDepth(clamp(d,0.0,1.0),depthInfo);
    float radius=maxRadius*macroFocusFarCoc(centerDistance,protectedDistance,sharpRange);
    // Preserve foreground and the focal plane EXACTLY, not just with
    // reduced weight. Background taps may never bleed into these pixels.
    if(!(radius>=0.25))RETURN(center);
    bool disk=px.w>0.5;
    float extraWeight=px.w>1.5?smoothstep(8.0,16.0,radius):0.0;
    int tapCount=extraWeight>0.0?48:24;
    vec3 sum=center.rgb;
    float weight=1.0;
    for(int i=0;i<tapCount;++i){
        float angle,offset;
        if(disk){
            // Equal-area radial strata with the golden angle, independent
            // of frame/time. The second 24-tap group rotates the first
            // group and fades in as the native circle of confusion grows.
            int site=i%24;
            angle=float(site)*2.39996323+float(i/24)*1.199981615;
            offset=radius*sqrt((float(site)+0.5)/24.0);
        }else{
            float ring=float(i/8)+1.0;
            angle=float(i-(i/8)*8)*0.7853981634+ring*0.2617993878;
            offset=radius*ring/3.0;
        }
        vec2 uv=centerUV+TDIR(px.xy*offset*vec2(cos(angle),sin(angle)));
        // A clipped disk is renormalized rather than duplicating the
        // outermost colour many times along the image boundary.
        if(disk&&(uv.x<lo.x||uv.y<lo.y||uv.x>hi.x||uv.y>hi.y))continue;
        vec2 tapIndex=floor(clamp(uv,lo,hi)/px.xy);
        vec2 tapUV=(tapIndex+vec2(0.5))*px.xy;
        float tapDepth=TEX1(clamp(tapUV+TDIR(source.xy),lo,hi)).r;
        float tapDistance=macroFocusViewDepth(clamp(tapDepth,0.0,1.0),depthInfo);
        float coc=macroFocusFarCoc(tapDistance,protectedDistance,sharpRange);
        if(!(coc>0.0))continue;
        float sampleOffset=disk?length(tapIndex-centerIndex):offset;
        float reach=clamp(maxRadius*coc-sampleOffset+1.0,0.0,1.0)*coc;
        if(i>=24)reach*=extraWeight;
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
