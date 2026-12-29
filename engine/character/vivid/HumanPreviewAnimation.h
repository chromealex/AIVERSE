#pragma once
// In Fledge: engine/fledge/people_show.fdg, people_motion.fdg.
// Generate presentation clips consumed by the existing Animator/MotionWeave.
#include "engine/render/Animation.h"
#include "engine/character/vivid/FaceIdle.h"
#include "engine/character/vivid/HumanMotion.h"
#include "engine/data/Json.h"
#include <array>
#include <vector>
#include <algorithm>
#include <cmath>
#include <string>
#include <stdexcept>
namespace nemi::vivid {
struct HumanPreviewAnimation {
 std::string pose="relaxed";bool playing=true,faceIdle=true;float speed=1;bool automaticLod=true;std::string expression="idle";std::string clip; // non-empty: play this model clip instead of the preview pose
 int poseIndex()const; // relaxed, a_pose, t_pose, portrait
 Json toJson()const;
 static HumanPreviewAnimation fromJson(const Json& j);
};
// Preserve the face/breath phase when switching pose or toggling facial idle.
// Reuse the host Animator, including its quaternion crossfade and paused behavior.
inline void playHumanPreview(render::Animator& animator,int clip,bool playing){
 const bool previous=animator.clip(0)>=0;
 const float phase=previous?animator.time(0):0;
 render::Animator::Play play;play.restart=true;play.fade=previous&&playing?.65f:0.f;
 play.startTime=phase;
 animator.play(0,clip,play);
}
inline int appendHumanPreviewClips(render::Model& model){const int base=int(model.clips.size());for(int i=0;i<4;++i)for(bool face:{false,true}){model.clips.push_back(humanPreviewClip(model,i,face));render::packClip(model.clips.back());}return base;}

// A per-preview envelope over ARKit channels only. Never cache evaluated node
// weights here: they also contain the current identity, clip and blink.
class HumanExpressionTransition {
public:
 const FaceFrame& sample(const HumanPreviewAnimation& settings,float dt);
private:
 std::string selected_="idle";
 FaceFrame start_{},current_{};
 std::array<float,2> times_{.415f,0}; // seconds since the change, time in the phrase
};

int applyHumanPreviewExpression(const render::Model& model,render::Pose& pose,const FaceFrame& frame);
inline int applyHumanPreviewExpression(const render::Model& model,render::Pose& pose,const std::string& expression,float time){
 return applyHumanPreviewExpression(model,pose,humanPreviewExpressionFrame(expression,time));
}
}
