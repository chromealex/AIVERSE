#pragma once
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
inline constexpr std::array<const char*,4> humanPreviewPoses={"relaxed","a_pose","t_pose","portrait"};
struct HumanPreviewAnimation {
 std::string pose="relaxed";bool playing=true,faceIdle=true;float speed=1;bool automaticLod=true;std::string expression="idle";std::string clip; // non-empty: play this model clip instead of the preview pose
 int poseIndex()const{for(size_t i=0;i<humanPreviewPoses.size();++i)if(pose==humanPreviewPoses[i])return int(i);throw std::invalid_argument("Unknown character pose");}
 Json toJson()const{auto j=Json::object();j.set("automaticLod",Json::fromBool(automaticLod));j.set("pose",Json::string(pose));j.set("playing",Json::fromBool(playing));j.set("faceIdle",Json::fromBool(faceIdle));j.set("speed",Json::number(double(speed)));j.set("expression",Json::string(expression));j.set("clip",Json::string(clip));return j;}
 static HumanPreviewAnimation fromJson(const Json& j){if(!j.isObject())throw std::invalid_argument("Invalid preview animation");for(const auto& [k,v]:j.members())if(k!="pose"&&k!="playing"&&k!="faceIdle"&&k!="speed"&&k!="automaticLod"&&k!="expression"&&k!="clip")throw std::invalid_argument("Unknown animation field");HumanPreviewAnimation s;if(j.has("automaticLod")){if(j["automaticLod"].type()!=Json::Type::Bool)throw std::invalid_argument("Invalid LOD toggle");s.automaticLod=j.getBool("automaticLod");}s.pose=j.getStr("pose");(void)s.poseIndex();if(j["playing"].type()!=Json::Type::Bool||j["faceIdle"].type()!=Json::Type::Bool)throw std::invalid_argument("Invalid animation toggle");s.playing=j.getBool("playing");s.faceIdle=j.getBool("faceIdle");if(!j["speed"].isNumber()||!std::isfinite(j["speed"].toDouble())||j["speed"].toDouble()<.25||j["speed"].toDouble()>2)throw std::invalid_argument("Invalid animation speed");s.speed=float(j["speed"].toDouble());if(j.has("expression")){s.expression=j.getStr("expression");if(!humanPreviewExpressionKnown(s.expression))throw std::invalid_argument("Unknown preview expression");}if(j.has("clip")){s.clip=j.getStr("clip");if(s.clip.size()>128)throw std::invalid_argument("Clip name too long");}return s;}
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
 const FaceFrame& sample(const HumanPreviewAnimation& settings,float dt){
  if(!std::isfinite(dt)||dt<0||!std::isfinite(settings.speed)||settings.speed<=0)return current_;
  const bool changed=selected_!=settings.expression;
  if(changed){
   start_=current_;
   selected_=settings.expression;
   elapsed_=0;
   speechTime_=0;
  }
  if(!settings.playing){
   if(changed){
    current_=humanPreviewExpressionFrame(selected_,0);
    elapsed_=duration;
   }
   return current_;
  }
  const float step=dt*settings.speed;
  if(selected_=="talk")speechTime_=std::fmod(speechTime_+step,1.25f);
  elapsed_=std::min(duration,elapsed_+step);
  const auto target=humanPreviewExpressionFrame(selected_,speechTime_);
  if(elapsed_>=duration)return current_=target;
  current_=humanExpressionBetween(start_,target,elapsed_);
  return current_;
 }
private:
 static constexpr float duration=.415f;
 std::string selected_="idle";
 FaceFrame start_{},current_{};
 float elapsed_=duration,speechTime_=0;
};

inline int applyHumanPreviewExpression(const render::Model& model,render::Pose& pose,const FaceFrame& frame){
 if(std::none_of(frame.values.begin(),frame.values.end(),[](float x){return x>0;}))return 0;
 int touched=0;
 for(size_t n=0;n<model.nodes.size()&&n<pose.size();++n){
  const auto& node=model.nodes[n];
  if(node.mesh<0)continue;
  const auto& names=model.meshes.at(size_t(node.mesh)).morphTargetNames;
  const size_t count=std::min(names.size(),size_t(render::kMaxMorphTargets));
  for(size_t k=0;k<count;++k){
   Channel c;
   if(channelFromName(names[k],c)&&frame.value(c)>0){
    pose[n].w[k]=std::max(pose[n].w[k],frame.value(c));
    ++touched;
   }
  }
 }
 return touched;
}
inline int applyHumanPreviewExpression(const render::Model& model,render::Pose& pose,const std::string& expression,float time){
 return applyHumanPreviewExpression(model,pose,humanPreviewExpressionFrame(expression,time));
}
}
