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
    // Exact native colour texel: foreground is a copy, not a resample.
    vec4 center=FETCH0(floor(clamp(TUV(s),lo,hi)/px.xy));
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
    float d=TEX1(TUV(clamp(s+source.xy,lo,hi))).r;
    float centerDistance=macroFocusViewDepth(clamp(d,0.0,1.0),depthInfo);
    float radius=maxRadius*macroFocusFarCoc(centerDistance,protectedDistance,sharpRange);
    // Preserve foreground and the focal plane EXACTLY, not just with
    // reduced weight. Background taps may never bleed into these pixels.
    if(!(radius>=0.25))RETURN(center);
    vec3 sum=center.rgb;
    float weight=1.0;
    for(int i=0;i<24;++i){
        float ring=float(i/8)+1.0;
        float angle=float(i-(i/8)*8)*0.7853981634+ring*0.2617993878;
        float offset=radius*ring/3.0;
        vec2 tapS=clamp(s+px.xy*offset*vec2(cos(angle),sin(angle)),lo,hi);
        float tapDepth=TEX1(TUV(clamp(tapS+source.xy,lo,hi))).r;
        float tapDistance=macroFocusViewDepth(clamp(tapDepth,0.0,1.0),depthInfo);
        float coc=macroFocusFarCoc(tapDistance,protectedDistance,sharpRange);
        if(coc<=0.0)continue;
        float reach=clamp(maxRadius*coc-offset+1.0,0.0,1.0)*coc;
        if(reach<=0.0)continue;
        // A bilinear tap could mix a sharp foreground neighbour even
        // when its nearest depth is far. Use the same exact colour texel
        // as the depth sample, preserving the depth rejection contract.
        sum+=FETCH0(floor(clamp(TUV(tapS),lo,hi)/px.xy)).rgb*reach;
        weight+=reach;
    }
    RETURN(vec4(sum/weight,center.a));
)";
} // namespace aiverse::render::prisma
