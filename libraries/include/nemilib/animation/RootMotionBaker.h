// Offline bake of float skeletal root motion into deterministic Q16 tick samples.
// Import/authoring ONLY. The numbers and the document are made in engine/fledge/root_track.fdg. Simulation consumes the fixed values, never samples floats.
#pragma once
#include "engine/animation/AnimationPlayback.h"
#include "GenericRetarget.h"
#include "EcsRootMotionSystems.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <span>
#include <vector>
namespace nemi::lib::animation {
inline std::vector<RootMotionFrame> rootFrames(std::span<const int64_t> numbers) {
    std::vector<RootMotionFrame> out;
    out.reserve(numbers.size()/4);
    for(size_t i=0;i+3<numbers.size();i+=4)
        out.push_back({{fromQ16(numbers[i]),fromQ16(numbers[i+1]),fromQ16(numbers[i+2])},fromQ16(numbers[i+3])});
    return out;
}
inline RootMotionTrack bakeRootMotion(const render::Model& model,
        const render::AnimClip& clip,int root,uint32_t id,
        uint32_t tickRate=60,bool loop=false) {
    if(!id || tickRate<10 || tickRate>240 ||
       !std::isfinite(clip.duration) || clip.duration<=0)
        throw std::invalid_argument("root bake: invalid clip/rate");
    const uint64_t count=uint64_t(std::ceil(double(clip.duration)*tickRate));
    if(!count || count>65536)
        throw std::invalid_argument("root bake: clip exceeds 65536 fixed frames");
    RootMotionTrack out;out.id=id;out.rate=tickRate;out.loop=loop;
    std::vector<fledge::RootStep> moved;
    moved.reserve(size_t(count));
    bool whole=true;
    for(uint64_t i=0;i<count;++i) {
        const double t0=double(i)/double(tickRate);
        const double t1=std::min(double(clip.duration),
                                  double(i+1)/double(tickRate));
        const auto delta=extractClipRootDelta(model,clip,root,t0,t1,false);
        if (!delta){whole=false;break;}
        moved.push_back({delta->rotation,delta->position});
    }
    const auto numbers=fledge::rootTrackSteps(moved);
    if (!whole)throw std::invalid_argument("root bake: invalid root transform");
    out.frames=rootFrames(numbers);
    if(!validRootTrack(out,tickRate))
        throw std::invalid_argument("root bake: invalid quantized track");
    return out;
}
inline Json encodeRootMotionTracks(const RootMotionTracksResource& library) {
    std::vector<fledge::RootTrackHead> clips;
    std::vector<int64_t> numbers;
    for(const auto& track:library.clips) {
        if(!validRootTrack(track,track.rate))
            throw std::invalid_argument("root bake: invalid export track");
        clips.push_back({int64_t(track.id),int32_t(track.rate),int32_t(track.frames.size()),track.loop});
        for(const auto& f:track.frames)
            for(const auto raw:{q16(f.local.x),q16(f.local.y),q16(f.local.z),q16(f.yawTurns)})numbers.push_back(int64_t(raw));
    }
    return fledge::rootTrackDocument(clips,numbers);
}
inline RootMotionTracksResource decodeRootMotionTracks(const Json& root) {
    const auto numbers=fledge::rootTrackRead(root);
    RootMotionTracksResource result;
    for(size_t at=0;at<numbers.size();) {
        RootMotionTrack out;out.id=uint32_t(numbers[at]);out.rate=uint32_t(numbers[at+1]);out.loop=numbers[at+2]!=0;
        const size_t size=size_t(numbers[at+3])*4;
        out.frames=rootFrames(std::span(numbers).subspan(at+4,size));
        result.clips.push_back(std::move(out));
        at+=4+size;
    }
    return result;
}
} // namespace nemi::lib::animation
