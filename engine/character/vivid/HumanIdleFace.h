#pragma once
// Deterministic idle performance for VIVID presentation hosts (galleries,
// crowds, previews): smooth blinks, eye saccades with fixations and an
// optional expression cycle (emotion layer + speech visemes) written into a
// FaceController, plus a looping head-turn / breathing clip for procedural
// busts that the shared Animator / sampleClip evaluate like any other clip.
// Pure functions of time and seed, so frame-stepped captures reproduce.
// Presentation only: no ECS, gameplay or scheduler state.
#include "Face.h"
#include "HumanPreviewAnimation.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <stdexcept>

namespace aiverse::vivid {

struct HumanIdleFaceSettings {
    std::uint32_t seed=1;
    bool saccades=true;
    bool expressions=false;          // cycle emotions and a short "talk" phrase
    float expressionPeriod=24.0f;    // seconds per full cycle, 12..120
    float expressionIntensity=0.85f; // 0..1
    // "Alive" idle (0 = the original fixed blink / saccade idle): natural blink timing (hashed intervals,
    // double and partial blinks, fast close / slow open), micro-saccades, lids that follow the gaze and a
    // relaxed upper-lid rest, plus slow small brow / mouth / cheek drift and breathing on the jaw.
    float microMotion=0.0f;          // 0..1 amplitude of the drift
    float lidRest=0.0f;              // 0..0.4 resting upper-lid lowering (0.1-0.15: relaxed, no stare)
    bool subtle=false;               // expression cycle only uses mild emotions (no surprise / anger / fear)
    bool valid() const noexcept {
        return std::isfinite(expressionPeriod)&&expressionPeriod>=12&&expressionPeriod<=120&&
               std::isfinite(expressionIntensity)&&expressionIntensity>=0&&expressionIntensity<=1&&
               std::isfinite(microMotion)&&microMotion>=0&&microMotion<=1&&
               std::isfinite(lidRest)&&lidRest>=0&&lidRest<=0.4f;
    }
};

inline float humanIdleHash(std::uint32_t seed,std::uint32_t index) noexcept {
    std::uint32_t h=seed*0x9e3779b1u^(index+0x7f4a7c15u)*0x85ebca6bu;
    h^=h>>16;h*=0x7feb352du;h^=h>>15;h*=0x846ca68bu;h^=h>>16;
    return float(h&0xffffffu)/float(0xffffffu);
}

// Gaze direction (horizontal, vertical) in -1..1 units of the rig's gaze
// limit: fixations of 0.5-2.3 s joined by ~70 ms saccades, mostly near centre.
inline std::array<float,2> humanIdleGaze(float time,std::uint32_t seed) noexcept {
    if(!std::isfinite(time)||time<0)return {0,0};
    // Fixation k starts at the running sum of hashed durations; the cycle of
    // 64 fixations repeats (bounded work per call).
    constexpr std::uint32_t kCount=64;
    float total=0;
    for(std::uint32_t k=0;k<kCount;++k)total+=0.5f+1.8f*humanIdleHash(seed,k*3u);
    float t=std::fmod(time,total),start=0;
    std::uint32_t k=0;
    for(;k<kCount;++k){const float d=0.5f+1.8f*humanIdleHash(seed,k*3u);if(t<start+d)break;start+=d;}
    k%=kCount;
    const auto target=[&](std::uint32_t i)->std::array<float,2>{
        const float h=humanIdleHash(seed,i*3u+1u)*2-1,v=humanIdleHash(seed,i*3u+2u)*2-1;
        // Every third fixation returns to (near) the centre: the visitor.
        if(i%3u==0u)return {0.08f*h,0.05f*v};
        return {0.42f*h,0.22f*v};
    };
    const auto from=target((k+kCount-1u)%kCount),to=target(k);
    const float s=std::clamp((t-start)/0.07f,0.0f,1.0f),e=s*s*(3-2*s);
    return {from[0]+(to[0]-from[0])*e,from[1]+(to[1]-from[1])*e};
}

// Natural blinks (Bentivoglio et al. 1997 timing): intervals 2.2-6.4 s from the seed, ~15 % double blinks,
// ~12 % partial ones; the lid closes in 75 ms, holds 30 ms and opens in 190 ms. 0 open .. 1 closed.
inline float humanIdleNaturalBlink(float time,std::uint32_t seed) noexcept {
    if(!std::isfinite(time)||time<0)return 0;
    constexpr std::uint32_t kCount=64;
    const auto interval=[&](std::uint32_t k){return 2.2f+4.2f*humanIdleHash(seed,5000u+k);};
    float total=0;for(std::uint32_t k=0;k<kCount;++k)total+=interval(k);
    float t=std::fmod(time+humanIdleHash(seed,4999u)*3.0f,total),start=0;
    std::uint32_t k=0;
    for(;k+1<kCount;++k){if(t<start+interval(k))break;start+=interval(k);}
    const float kind=humanIdleHash(seed,6000u+k),amp=kind<0.12f?0.55f+0.3f*humanIdleHash(seed,6100u+k):1.0f;
    const auto shape=[](float x){
        if(x<0)return 0.0f;
        if(x<0.075f){const float a=x/0.075f;return a*a*(3-2*a);}
        if(x<0.105f)return 1.0f;
        if(x<0.295f){const float a=(x-0.105f)/0.19f;return 1.0f-a*a*(3-2*a);}
        return 0.0f;
    };
    float b=shape(t-start)*amp;
    if(kind>0.85f)b=std::max(b,shape(t-start-0.36f));   // double blink
    return b;
}
// Slow smooth drift in -1..1 (three incommensurate sines, phases from the seed): idle micro-expression.
inline float humanIdleDrift(float time,std::uint32_t seed,std::uint32_t channel) noexcept {
    float v=0;
    for(std::uint32_t i=0;i<3;++i){
        const float f=(0.045f+0.11f*humanIdleHash(seed,7000u+channel*8u+i))*float(i+1);
        v+=std::sin(6.2831853f*f*time+6.2831853f*humanIdleHash(seed,7100u+channel*8u+i))/float(i+1);
    }
    return std::clamp(v/1.6f,-1.0f,1.0f);
}

// Mild museum mood ("subtle"): happy / sad weights of the expression cycle, blended ADDITIVELY with the idle
// drift in the Tracking layer (an Emotion-layer channel would replace the drift and step at the ramp start).
inline std::array<float,2> humanIdleMildMood(float time,const HumanIdleFaceSettings& s) noexcept {
    if(!s.expressions)return {0,0};
    const float p=std::fmod(time+humanIdleHash(s.seed,7u)*s.expressionPeriod,s.expressionPeriod)/s.expressionPeriod;
    const auto window=[&](float a,float b){
        const float ramp=1.5f/s.expressionPeriod;   // slower than the full cycle: 1.5 s in and out
        const float up=std::clamp((p-a)/ramp,0.0f,1.0f),down=std::clamp((b-p)/ramp,0.0f,1.0f);
        const float w=std::min(up,down);return w*w*(3-2*w);
    };
    const float wa=window(0.22f,0.42f)*s.expressionIntensity,wb=window(0.58f,0.74f)*s.expressionIntensity;
    // Two of the seed's moods are happy, one sad, one a calm hold.
    switch(s.seed%4u){case 0:return {wa,wb*0.6f};case 1:return {wb,wa};case 2:return {wa+wb,0};default:return {0,wa*0.8f};}
}

// Writes blink and gaze into the Tracking layer, the expression cycle into
// the Emotion and Speech layers. The caller then advances/snaps the
// controller and feeds frame() to the shape binding and HumanRigBinding.
inline bool humanIdleFace(FaceController& face,float time,const HumanIdleFaceSettings& s) noexcept {
    if(!s.valid()||!std::isfinite(time))return false;
    time=std::max(0.0f,time);
    const float phase=humanIdleHash(s.seed,991u)*6.0f;
    const bool alive=s.microMotion>0||s.lidRest>0;
    auto gaze=s.saccades?humanIdleGaze(time,s.seed):std::array<float,2>{0,0};
    if(alive&&s.saccades) {
        // Micro-saccades: ~0.4 s steps of a few hundredths of the gaze range inside a fixation.
        const float step=time/0.43f;const auto i=std::uint32_t(step);
        const float e=std::clamp((step-float(i))*0.43f/0.03f,0.0f,1.0f),w=e*e*(3-2*e);
        for(int a=0;a<2;++a){
            const float from=humanIdleHash(s.seed,8000u+i*2u+std::uint32_t(a))-0.5f,to=humanIdleHash(s.seed,8000u+(i+1u)*2u+std::uint32_t(a))-0.5f;
            gaze[std::size_t(a)]+=0.05f*(a?0.6f:1.0f)*(from+(to-from)*w);
        }
    }
    const float h=gaze[0],v=gaze[1];
    float blink=alive?humanIdleNaturalBlink(time,s.seed):humanIdleBlink(time+phase);
    if(alive)blink=std::clamp(s.lidRest+0.45f*std::max(0.0f,-v)+(1.0f-s.lidRest)*blink,0.0f,1.0f);   // lids follow a downward gaze
    face.set(Layer::Tracking,Channel::EyeBlinkLeft,blink);
    face.set(Layer::Tracking,Channel::EyeBlinkRight,blink);
    face.set(Layer::Tracking,Channel::EyeLookInLeft,std::max(0.0f,h));
    face.set(Layer::Tracking,Channel::EyeLookOutRight,std::max(0.0f,h));
    face.set(Layer::Tracking,Channel::EyeLookOutLeft,std::max(0.0f,-h));
    face.set(Layer::Tracking,Channel::EyeLookInRight,std::max(0.0f,-h));
    face.set(Layer::Tracking,Channel::EyeLookUpLeft,std::max(0.0f,v));
    face.set(Layer::Tracking,Channel::EyeLookUpRight,std::max(0.0f,v));
    // Looking down also lowers the lids a little (no lid-gaze rig yet).
    face.set(Layer::Tracking,Channel::EyeLookDownLeft,std::max(0.0f,-v));
    face.set(Layer::Tracking,Channel::EyeLookDownRight,std::max(0.0f,-v));
    if(s.microMotion>0||s.subtle) {
        const float a=s.microMotion,t=time;
        const auto d=[&](std::uint32_t c){return humanIdleDrift(t,s.seed,c);};
        const float brow=d(1),side=d(2),mouth=d(3),press=d(4);
        const auto mood=s.subtle?humanIdleMildMood(time,s):std::array<float,2>{0,0};
        const float happy=mood[0],sad=mood[1];
        face.set(Layer::Tracking,Channel::MouthFrownLeft,0.8f*sad);
        face.set(Layer::Tracking,Channel::MouthFrownRight,0.8f*sad);
        face.set(Layer::Tracking,Channel::BrowInnerUp,a*std::max(0.0f,0.035f+0.045f*brow)+0.75f*sad);
        face.set(Layer::Tracking,Channel::BrowOuterUpLeft,a*0.03f*std::max(0.0f,brow+0.3f*side));
        face.set(Layer::Tracking,Channel::BrowOuterUpRight,a*0.03f*std::max(0.0f,brow-0.3f*side));
        face.set(Layer::Tracking,Channel::BrowDownLeft,a*0.035f*std::max(0.0f,-brow));
        face.set(Layer::Tracking,Channel::BrowDownRight,a*0.035f*std::max(0.0f,-brow));
        face.set(Layer::Tracking,Channel::MouthSmileLeft,a*std::max(0.0f,0.03f+0.025f*mouth+0.01f*side)+0.9f*happy);
        face.set(Layer::Tracking,Channel::MouthSmileRight,a*std::max(0.0f,0.03f+0.025f*mouth-0.01f*side)+0.9f*happy);
        face.set(Layer::Tracking,Channel::CheekSquintLeft,a*0.025f*std::max(0.0f,mouth)+0.4f*happy);
        face.set(Layer::Tracking,Channel::CheekSquintRight,a*0.025f*std::max(0.0f,mouth)+0.4f*happy);
        face.set(Layer::Tracking,Channel::MouthPressLeft,a*0.05f*std::max(0.0f,press));
        face.set(Layer::Tracking,Channel::MouthPressRight,a*0.05f*std::max(0.0f,press));
        // Breathing through slightly parted lips (4.2 s), never a gape.
        face.set(Layer::Tracking,Channel::JawOpen,a*(0.012f+0.012f*(0.5f-0.5f*std::cos(6.2831853f*t/4.2f))));
    }
    // Subtle faces: mood already blended above; no emotion overrides, no silent "talking".
    if(!s.expressions||s.subtle){face.clear(Layer::Emotion);face.clear(Layer::Speech);return true;}
    // Cycle (fractions of the period): neutral, A, neutral, B, neutral, talk,
    // neutral; A/B rotate with the seed so a gallery is not in lockstep.
    static constexpr Emotion kOrder[]={Emotion::Happy,Emotion::Surprise,Emotion::Sad,Emotion::Angry,Emotion::Happy};
    static constexpr Emotion kMild[]={Emotion::Happy,Emotion::Sad,Emotion::Happy,Emotion::Neutral,Emotion::Happy};
    const auto* order=s.subtle?kMild:kOrder;
    const std::uint32_t pick=s.seed%4u;
    const float p=std::fmod(time+humanIdleHash(s.seed,7u)*s.expressionPeriod,s.expressionPeriod)/s.expressionPeriod;
    const auto window=[&](float a,float b){            // 0..1 with 0.5 s ramps
        const float ramp=0.5f/s.expressionPeriod;
        const float up=std::clamp((p-a)/ramp,0.0f,1.0f),down=std::clamp((b-p)/ramp,0.0f,1.0f);
        const float w=std::min(up,down);return w*w*(3-2*w);
    };
    const float wa=window(0.22f,0.42f),wb=window(0.52f,0.66f),wt=window(0.74f,0.90f);
    if(wa>0)face.setEmotion(order[pick],wa*s.expressionIntensity);
    else if(wb>0)face.setEmotion(order[pick+1u],wb*s.expressionIntensity);
    else face.setEmotion(Emotion::Neutral);
    if(wt>0) {
        // A phrase of visemes at ~7 per second with short closures.
        static constexpr Viseme kPhrase[]={Viseme::Mbp,Viseme::Aa,Viseme::Ee,Viseme::Oh,Viseme::Aa,
                                           Viseme::Fv,Viseme::Ee,Viseme::Aa,Viseme::Mbp,Viseme::Oh};
        const float syllable=time*7.0f;
        const auto index=std::uint32_t(syllable)%10u;
        const float open=std::sin(3.14159265f*(syllable-std::floor(syllable)));
        face.setViseme(kPhrase[index],wt*s.expressionIntensity*(0.55f+0.45f*open));
    } else face.setViseme(Viseme::Silence);
    return true;
}

// Looping idle for a procedural bust (generateHumanPreview): slow head turns
// with holds, a small nod, and breathing (chest/shoulder rise) on the named
// reference parts. Channels are emitted only for nodes that exist. `seed`
// varies phases. 24 s loop, 10 Hz keys.
inline render::AnimClip humanBustIdleClip(const render::Model& model,int headNode,std::uint32_t seed) {
    using namespace render;
    if(headNode<0||std::size_t(headNode)>=model.nodes.size())throw std::invalid_argument("VIVID bust idle: invalid head node");
    constexpr float tau=6.28318530718f,duration=24.0f;
    constexpr int frames=240;
    const float a=humanIdleHash(seed,11u)*tau,b=humanIdleHash(seed,12u)*tau,c=humanIdleHash(seed,13u)*tau;
    AnimClip clip;clip.name="vivid_bust_idle";clip.duration=duration;
    {
        AnimChannel head;head.node=headNode;head.path=AnimChannel::Rotation;head.comps=4;
        const quat bind=model.nodes[std::size_t(headNode)].r;
        for(int f=0;f<=frames;++f) {
            const float t=duration*float(f)/float(frames);
            // Two slow look-arounds (12 s) shaped into holds, plus a faster drift.
            const float turn=std::sin(tau*t/12.0f+a);
            const float held=turn*std::abs(turn)*0.8f+turn*0.2f;
            const float yaw=0.20f*held+0.035f*std::sin(tau*t/4.8f+b);
            const float pitch=-0.02f+0.045f*std::sin(tau*t/8.0f+c);
            const float roll=0.03f*std::sin(tau*t/6.0f+a+b);
            const quat q=qnormalize(bind*quat::axisAngle({0,1,0},yaw)*quat::axisAngle({1,0,0},pitch)*
                                    quat::axisAngle({0,0,1},roll));
            head.times.push_back(t);for(float v:{q.x,q.y,q.z,q.w})head.values.push_back(v);
        }
        clip.channels.push_back(std::move(head));
    }
    const auto breathe=[&](const char* name,bool scale,float amount) {
        const int n=model.findNode(name);if(n<0)return;
        AnimChannel ch;ch.node=n;ch.path=scale?AnimChannel::Scale:AnimChannel::Translation;ch.comps=3;
        const auto& node=model.nodes[std::size_t(n)];
        for(int f=0;f<=frames;++f) {
            const float t=duration*float(f)/float(frames);
            const float breath=0.5f-0.5f*std::cos(tau*t/4.0f);   // 4 s, inhale then exhale
            ch.times.push_back(t);
            if(scale)for(float v:{node.s.x*(1+0.6f*amount*breath),node.s.y*(1+amount*breath),node.s.z*(1+1.4f*amount*breath)})ch.values.push_back(v);
            else for(float v:{node.t.x,node.t.y+amount*breath,node.t.z})ch.values.push_back(v);
        }
        clip.channels.push_back(std::move(ch));
    };
    breathe("torso",true,0.018f);
    const float hs=std::max(0.1f,model.nodes[std::size_t(headNode)].s.y/0.9f);
    breathe("shoulder.L",false,0.018f*hs);
    breathe("shoulder.R",false,0.018f*hs);
    return clip;
}

} // namespace aiverse::vivid
