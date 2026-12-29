#pragma once
// Idle of VIVID presentation hosts (galleries, crowds, previews): the face (FaceIdle.h) and a looping head-turn / breathing clip for
// procedural busts that the shared Animator / sampleClip evaluate like any other clip. Presentation only.
#include "FaceIdle.h"
#include "HumanPreviewAnimation.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <stdexcept>

namespace nemi::vivid {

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

} // namespace nemi::vivid
