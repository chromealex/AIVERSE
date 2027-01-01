#include "tests/fledge/random_model.h"
#include "engine/animation/AnimationPlayback.h"
#include "engine/render/ModelClips.h"
#include "log.h"
using namespace modeldigest;
static int clipOf(const Model&m){return below(int(m.clips.size())+2)-1;}
int main(int c,char**v){open("play");int N=atoi(v[1]);state=88172645463325252ull;for(int i=0;i<N;i++){fprintf(S,"new play\n");fprintf(R,"new %d\n",i);
 Model m=random(1+below(14),1+below(4),below(12),i%2);for(size_t k=0;k<m.nodes.size();++k)m.nodes[k].name="b"+std::to_string(below(3)?k:below(4));for(size_t k=0;k<m.clips.size();++k)m.clips[k].name="c"+std::to_string(k);packClips(m);model(m);
 {fprintf(S,"S");auto&k=m.skins[0];s(int(k.joints.size()));for(int j:k.joints)s(j);for(auto&b:k.inverseBind)s(b);fprintf(S,"\n");}
 {float fps=float(5+below(40));int most=40+below(300);op("B",fps,most);Model q=m;bool ok=prepareAnimationBake(q,fps,most);fprintf(R,"bake");r(ok);if(ok){r(q.baked.skin);r(q.baked.joints);r(q.baked.rows);r(q.baked.fps);for(auto&k:q.baked.clips){r(k.firstRow);r(k.frames);}r(q.baked.pending);}fprintf(R,"\n");}
 Animator a;a.setModel(&m);Pose pose;
 for(int f=0;f<40;f++){int l=below(5)-1;switch(below(12)){
  case 0:case 1:case 2:{Animator::Play p;p.loop=below(3);p.speed=unit()*2;p.fade=below(3)?std::fabs(unit()):0;p.restart=!below(3);p.startTime=below(3)?0:unit()*2;int k=clipOf(m);op("play",l,k,int(p.loop),p.speed,p.fade,int(p.restart),p.startTime);a.play(l,k,p);break;}
  case 3:{float x=std::fabs(unit());op("stop",l,x);a.stop(l,x);break;}
  case 4:{float x=unit()*2;op("speed",l,x);a.setSpeed(l,x);break;}
  case 5:{int n=below(int(m.nodes.size())+1)-1;op("mask",l,n);a.setMask(l,n);break;}
  case 6:{int k=clipOf(m);float x=unit();op("mix",l,k,x);a.setBlend(l,k,x);break;}
  case 7:{int k=clipOf(m),z=below(4)-1;float x=unit(),y=std::fabs(unit());op("add",z,k,x,y);a.setAdditive(z,k,x,y);break;}
  case 8:{float x=unit()*3;op("seek",l,x);out("seek",a.seek(l,x));break;}
  case 9:{op("twin");Animator b=a;a=b;break;}
  default:break;}
  float dt=std::fabs(unit())*.3f;op("u",dt);a.update(dt);op("r");a.evaluate(pose);out("pose",pose);auto b=a.baseSample();fprintf(R,"at");for(int k=-1;k<4;k++){r(a.clip(k));r(a.finished(k));}r(b.clipA);r(b.clipB);r(b.timeA);r(b.timeB);r(b.w);r(b.loopA);r(b.loopB);fprintf(R,"\n");}
 using namespace nemi::lib::animation;
 for(int k=0;k<4;k++){int z=below(int(m.clips.size()));auto&cl=m.clips[z];int b=below(int(m.nodes.size())+1)-1;double x=double(std::fabs(unit()))*4,y=double(std::fabs(unit()))*4;bool loop=below(2);float fx=float(x),fy=float(y);
  op("root",z,b,fx,fy,int(loop));auto q=extractClipRootDelta(m,cl,b,fx,fy,loop);fprintf(R,"root");r(bool(q));if(q){r(q->position);r(q->rotation.x);r(q->rotation.y);r(q->rotation.z);r(q->rotation.w);}fprintf(R,"\n");
  std::vector<AnimationNotifyKey>keys;int n=below(4);for(int j=0;j<n;j++)keys.push_back({std::fabs(unit())*cl.duration,below(20)?"k"+std::to_string(j):""});std::sort(keys.begin(),keys.end(),[](auto&a,auto&b){return a.time<b.time;});
  float from=unit(),to=from+unit()*3;fprintf(S,"told");s(z);s(from);s(to);s(int(loop));s(n);for(auto&j:keys){s(j.time);s(j.name);}fprintf(S,"\n");auto e=clipNotifies(keys,cl.duration,from,to,loop,8);fprintf(R,"told");r(bool(e));if(e)for(auto&j:*e){r(j.name);r(j.absoluteTime);r(int(j.cycle));r(j.keyIndex);}fprintf(R,"\n");}
 for(int k=0;k<4;k++){std::string w;for(int j=below(3)+1;j>0;j--)w+=(w.empty()?"":"/")+("b"+std::to_string(below(6)));op("path",w);out("path",findNodePath(m,w));}
 }}
