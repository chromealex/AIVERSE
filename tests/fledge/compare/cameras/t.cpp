PROTO
#define main old_main
#define timed old_timed
#include "tests/fledge/walks.cpp"
#undef near
#undef main
#include "engine/render/CameraDirector.h"
#include <random>
using namespace nemi;
struct Out { std::vector<uint32_t> v; std::vector<std::string> s;
  void f(float x){ uint32_t u; if(x==0)x=0; if(x!=x){u=0x7fc00000;}else memcpy(&u,&x,4); v.push_back(u);} void i(int x){v.push_back(uint32_t(x)^0x5a5a0000u);} };
static void sf(void* e,float x){static_cast<Out*>(e)->f(x);} static void si(void* e,int32_t x){static_cast<Out*>(e)->i(x);} static void ss(void* e,fl_str x){static_cast<Out*>(e)->s.push_back(std::string(x.ptr,size_t(x.len)));}
static void three(Out& o,float3 v){o.f(v.x);o.f(v.y);o.f(v.z);}
static void shot(Out& o,const Camera& c){three(o,c.position);o.f(c.rotation.x);o.f(c.rotation.y);o.f(c.rotation.z);o.f(c.rotation.w);three(o,c.target);o.f(c.fovY);o.f(c.orthoHalfHeightOverride);o.f(c.zNear);o.f(c.zFar);}
static int diff(const Out& a,const Out& b,const char* what,int seed){
  if(a.v==b.v&&a.s==b.s)return 0; size_t k=0; while(k<a.v.size()&&k<b.v.size()&&a.v[k]==b.v[k])++k;
  float x=0,y=0; if(k<a.v.size())memcpy(&x,&a.v[k],4); if(k<b.v.size())memcpy(&y,&b.v[k],4);
  if(getenv("V"))for(size_t q=k<16?0:k-16;q<k+16&&q<a.v.size()&&q<b.v.size();++q){float x,y;memcpy(&x,&a.v[q],4);memcpy(&y,&b.v[q],4);if((a.v[q]>>16)-0x5a59u<3)printf("%zu i %d %d\n",q,int(a.v[q]^0x5a5a0000u),int(b.v[q]^0x5a5a0000u));else printf("%zu %.9g %.9g\n",q,x,y);}
  printf("%s %d differs at %zu of %zu/%zu: %g %g  %s | %s\n",what,seed,k,a.v.size(),b.v.size(),x,y,a.s.empty()?"":a.s.back().c_str(),b.s.empty()?"":b.s.back().c_str()); return 1; }
static long hits[16];
static int cameras(int seed){
  std::mt19937 g{unsigned(seed)}; auto u=[&](double a,double b){return a+(b-a)*double(g())/4294967296.0;}; auto n=[&](int k){return int(g()%unsigned(k));};
  std::vector<double> f; auto R=[&](double a,double b){const Real r=Real::fromRatio(int64_t(std::llround(u(a,b)*65536)),65536);f.push_back(r.toDouble());return r;}; auto B=[&](int k){const bool b=n(k)!=0;f.push_back(b);return b;}; auto I=[&](int x){f.push_back(x);return x;};
  auto V=[&](double s){Vec3 v;v.x=R(-s,s);v.y=R(-s,s);v.z=R(-s,s);return v;};
  Out o; World w; CameraRigEvaluator ev; const float blend=float(n(3)?u(0,.5):0); f.push_back(blend); CameraDirector dir; dir.setBlendDuration(blend);
  std::vector<Entity> es; for(int k=0;k<6;++k)es.push_back(w.create());
  const int frames=I(30); double t=u(-1,3); const bool calm=n(2);
  const int big=n(3)?20:4000;
  for(int fr=0;fr<frames;++fr){
    t+=u(0,.1); f.push_back(t); const float dt=n(40)?float(u(0,.1)):n(2)?-1.f:NAN; if(dt!=dt){f.push_back(0.0/0.0);}else f.push_back(dt);
    const Vec3 origin=V(n(4)?0:big); const int gone=I(n(12)?-1:n(6)); if(gone>=0){w.destroy(es[size_t(gone)]);es[size_t(gone)]=w.create();}
    const int mode=I(n(3)); const float pull=float(n(8)?u(0,1.5):n(2)?-1:0); f.push_back(pull);
    if(!mode)ev.shoulderSweep=nullptr; else ev.shoulderSweep=[pull](auto a,auto b,float most,float radius){return std::min(most,std::abs(a.x)*0.37f+b.y+radius)*pull;};
    ev.shoulderLookX=float(n(3)?u(-50,50):0);f.push_back(ev.shoulderLookX);ev.shoulderLookY=float(u(-50,50));f.push_back(ev.shoulderLookY);ev.shoulderMoving=B(2);
    if(!B(7)){ev.targetResolver=nullptr;}else {f.back()=1; if(n(3)){f.back()=0;ev.targetResolver=nullptr;}else ev.targetResolver=[](Entity e,float3& p,float3& a){if(e.index==4)return false;p={1,2,float(int(e.index))};a={.6f,0,-.8f};return true;};}
    if(I(!n(40)))dir.reset(); if(I(!n(40)))dir.cut(); if(I(!n(60)))ev.reset();
    for(size_t k=0;k<6;++k){ const Entity e=es[k]; const bool again=fr==0||gone>=0||!(calm?n(12):n(4));
      auto put=[&](auto def,int chance,auto make){using C=decltype(def);
        static thread_local std::map<std::pair<size_t,std::string>,std::vector<double>> last; const auto key=std::make_pair(k,std::string(typeid(C).name()));
        if(again){ const size_t at=f.size(); if(n(chance)){f.push_back(1);{const C made=make();if(C* had=w.tryGet<C>(e))*had=made;else w.add<C>(e,made);}}else {f.push_back(0);w.remove<C>(e);} last[key].assign(f.begin()+long(at),f.end()); }
        else {const auto& l=last[key];f.insert(f.end(),l.begin(),l.end());}};
      put(WorldTransform{},9,[&]{WorldTransform x;x.position=V(big);x.rotation.x=R(-1,1);x.rotation.y=R(-1,1);x.rotation.z=R(-1,1);x.rotation.w=R(-1,1);return x;});
      put(CameraComponent{},7,[&]{CameraComponent x;x.projection=B(2)?CameraProjection::Orthographic:CameraProjection::Perspective;x.verticalFov=R(-.05,3.2);x.orthographicHalfHeight=R(-.1,10);x.nearPlane=R(0,1);x.farPlane=R(.8,900);x.priority=I(n(3));x.enabled=B(12);return x;});
      put(CameraOutputComponent{},4,[&]{CameraOutputComponent x;x.kind=B(4)?CameraOutputKind::Screen:CameraOutputKind::Texture;return x;});
      put(CameraRigComponent{},9,[&]{CameraRigComponent x;x.mode=CameraRigMode(I(n(8)));const int to=I(n(8)?n(6):-1);x.target=to<0?kNullEntity:es[size_t(to)];x.offset=V(4);x.distance=R(-1,9);x.yaw=R(-4,4);x.pitch=R(-1.5,1.5);x.smoothing=R(-2,12);x.trackTarget=B(3);x.enabled=B(12);return x;});
      put(CameraFollowComponent{},3,[&]{CameraFollowComponent x;x.pitch=R(-10,100);x.yaw=R(-200,200);x.distance=R(1,50);x.minDistance=R(0,20);x.maxDistance=R(10,60);x.smoothing=R(-1,9);x.lookAheadSmoothing=R(0,9);x.velocityLookAhead=R(-.2,1);x.maxLookAhead=R(-1,5);x.speedFrom=R(0,5);x.speedTo=R(0,30);x.speedDistance=R(0,60);x.speedSmoothing=R(0,4);x.fov=R(-20,90);x.bounds=B(2);x.minX=R(-50,0);x.minZ=R(-50,0);x.maxX=R(-5,50);x.maxZ=R(-5,50);x.margin=R(0,5);return x;});
      put(CameraShoulderComponent{},3,[&]{CameraShoulderComponent x;x.minDistance=R(0,2);x.probeRadius=R(-.02,.5);x.minPitch=R(-90,0);x.maxPitch=R(-1,89);x.pitch=R(-40,40);x.pullInResponse=R(0,40);x.pushOutResponse=R(0,9);x.angleResponse=R(0,20);x.headingResponse=n(2)?R(0,9):R(0,0);x.recenterAfter=R(0,.3);x.recenterResponse=R(0,5);x.returnWhileMoving=B(2);x.orbitSensitivity=R(0,1);x.pitchSensitivity=R(0,1);x.fov=R(-40,120);return x;});
      put(CameraRailComponent{},4,[&]{CameraRailComponent x;x.count=uint8_t(I(n(9)));for(size_t q=0;q<x.count;++q)x.points[q]=V(30);x.duration=R(-1,5);x.loop=B(2);x.constantSpeed=B(2)&&true;x.interpolation=CameraRailInterpolation(I(n(2)));x.ease=CameraRailEase(I(n(2)));return x;});
      put(CameraShakeComponent{},3,[&]{CameraShakeComponent x;x.positionAmplitude=R(0,1);x.rotationAmplitude=R(0,.3);x.frequency=R(0,20);x.startTime=R(-1,4);x.duration=R(0,5);x.fadeExponent=R(0,3);x.style=CameraShakeStyle(I(n(2)));x.seed=uint32_t(I(n(100000)));return x;});
      put(CameraLensComponent{},3,[&]{CameraLensComponent x;x.sensorHeightMm=R(-1,40);x.focalLengthMm=R(-1,100);x.fNumber=R(-.1,9);x.focusDistance=R(-.1,30);x.shutterSeconds=R(-.01,.5);x.iso=R(-10,900);x.physicalFov=B(2);return x;});
    }
    std::vector<EcsCameraView> list; visitEcsCameras(w,[&](const EcsCameraView& v){list.push_back(v);},origin);
    o.i(int(list.size())); for(auto& v:list){ auto* rg=w.tryGetConst<CameraRigComponent>(v.entity); const Camera before=v.camera; const bool ok=ev.apply(w,v,t,dt,origin); if(rg&&ok&&before.position.x!=v.camera.position.x)++hits[int(rg->mode)]; o.i(ok);o.i(int(v.entity.index));shot(o,v.camera);}
    const auto s=dir.evaluate(list,dt); o.i((s.valid?1:0)+(s.cut?2:0)); o.f(s.blendWeight); if(s.valid){if(s.blendWeight<1)++hits[9];o.i(int(s.source.index));shot(o,s.camera);}
  }
  Out p; gi_trial_cameras({f.data(),int64_t(f.size())},{sf,&p},{si,&p}); hits[15]+=long(o.v.size()); return diff(o,p,"cameras",seed);
}
static void clip(Out& o,const AnimClip& c){o.s.push_back(c.name);o.f(c.duration);o.i(int(c.channels.size()));for(auto& a:c.channels){o.i(a.node);o.i(a.path==AnimChannel::Rotation?1:0);o.i(int(a.times.size()));for(float x:a.times)o.f(x);for(float x:a.values)o.f(x);}}
static fl_str T(const std::string& s){return {s.data(),int64_t(s.size())};}
static int walk(int seed){
  for(int k=0;k<seed*37%1000;++k)below(3); Rig r=rig(seed%4?1:0,seed%3==2); const int kind=seed%5==0?0:seed%5==1?2:1; Actor a; std::string text,bs,ln; std::vector<int32_t> N; std::vector<float> F; Out o,p;
  a.period=between(.8f,1.5f);a.speed=between(60,160);a.heading=between(-180,180);a.shake=seed%3?between(0,2):0;a.bones=seed%2?2.f:0.f;a.step=seed%2?1/60.f:1/30.f;a.frames=int(between(2,5)/a.step); if(!kind)a.frames=2+int(below(60));
  const auto& b=r.b;
  if(kind==2){ WalkRig w{b.root,b.thigh[0],b.shin[0],b.foot[0],b.thigh[1],b.shin[1],b.foot[1],b.upperArm[0],b.upperArm[1]}; auto maybe=[&](int n){return below(6)?n:-1;}; w.leftElbow=b.foreArm[0];w.rightElbow=maybe(b.foreArm[1]);w.neck=maybe(b.neck);w.head=maybe(b.head);w.torso=maybe(b.upperChest);if(!below(12))w.leftKnee=w.rightKnee;
    WalkCycleSettings s; s.duration=between(.5f,2);s.hipSwing=between(0,1.25f);s.kneeLift=between(0,1.5f);s.armSwing=between(0,1);s.rootBob=between(0,.05f);s.rootSpeed=below(3)?between(0,3):0;s.samples=5+int(below(60));
    N={w.root,w.leftHip,w.leftKnee,w.leftAnkle,w.rightHip,w.rightKnee,w.rightAnkle,w.leftShoulder,w.rightShoulder,w.leftElbow,w.rightElbow,w.neck,w.head,w.torso,s.samples};F={s.duration,s.hipSwing,s.kneeLift,s.armSwing,s.rootBob,s.rootSpeed};
    o.i(int(classifyWalkArmRestPose(r.model,w.leftShoulder,w.leftElbow))); try{clip(o,generateWalkCycle(r.model,w,s));}catch(const std::invalid_argument& e){o.s.push_back(e.what());}
  } else { text=capture(a); if(!below(12))text.resize(below(uint32_t(text.size()))); try{ const BvhMotion m=parseBvhMotion(text);
    if(!kind){ std::map<std::string,int> map{{"Hips",b.hips}}; const char* names[]={"UpLeg","Leg","Foot","Arm","ForeArm"}; for(size_t s=0;s<2;++s){const int to[]={b.thigh[s],b.shin[s],b.foot[s],b.upperArm[s],b.foreArm[s]};for(int k=0;k<5;++k)if(below(16))map[std::string(s?"Right":"Left")+names[k]]=to[k];} if(below(2))map["Neck"]=b.neck; if(below(2))map["Head"]=below(3)?b.head:b.neck;
      for(auto& [k,v]:map)bs+=k+","+std::to_string(v)+";"; N={b.root}; clip(o,retargetBvhMotion(m,r.model,b.root,map)); }
    else { auto map=bones(r); for(auto& x:map)bs+=x.source+","+std::to_string(x.target)+","+x.sourceAim+","+std::to_string(x.targetAim)+","+x.sourceSideL+","+x.sourceSideR+","+std::to_string(x.targetSideL)+","+std::to_string(x.targetSideR)+";";
      std::array<BvhWalkLeg,2> legs; const bool ball=below(2); for(size_t s=0;s<2;++s){const std::string q=s?"Right":"Left";legs[s]={b.thigh[s],b.shin[s],b.foot[s],ball?b.toe[s]:-1,q+"Foot",below(4)?q+"ToeBase":""};ln+=legs[s].sourceAnkle+","+legs[s].sourceBall+(s?"":",");}
      BvhWalkCycleOptions c; c.cycles=1+int(below(3));c.lockStanceFeet=below(6);c.lockToes=below(4);c.groundHeels=below(3);c.loopBlendSeconds=below(4)?.25f:0;c.lockFullAt=below(3)?.5f:1; if(below(2))c.trunkBase=b.spine,c.trunkTop=b.upperChest; if(below(2))c.neckBase=b.neck,c.head=b.head; if(below(2))c.meanRelative={b.upperArm[0],b.upperArm[1]};
      WalkLoopQualityOptions q; F={c.loopBlendSeconds,c.lockFullAt,r.model.boundsMin.x,r.model.boundsMin.y,r.model.boundsMin.z,r.model.boundsMax.x,r.model.boundsMax.y,r.model.boundsMax.z,q.contactHeight,q.floorY,q.plantedWeight,between(0,1)};
      N={b.root,b.hips,c.cycles,c.lockStanceFeet,c.lockToes,c.groundHeels,c.trunkBase,c.trunkTop,c.neckBase,c.head}; for(auto& l:legs)N.insert(N.end(),{l.hip,l.knee,l.ankle,l.ball}); N.insert(N.end(),c.meanRelative.begin(),c.meanRelative.end());
      const auto k=retargetBvhWalkCycle(m,r.model,b.root,b.hips,map,legs,c); clip(o,k.clip); for(float x:{k.strideLength,k.speed,k.loopMismatch,k.trunkLeanCorrection,k.gazeCorrection,k.gazePitchMin,k.gazePitchMax,k.keyTime,k.maxStanceSlide})o.f(x); for(int x:{k.firstFrame,k.lastFrame,k.mappedBones,k.cycles,k.seamBlendKeys,k.toeNode[0],k.toeNode[1]})o.i(x);
      for(size_t s=0;s<2;++s){o.i(int(k.stance[s].size()));for(float x:k.stance[s])o.f(x);o.i(int(k.toeStance[s].size()));for(float x:k.toeStance[s])o.f(x);} three(o,k.toeLocal[0]);three(o,k.toeLocal[1]);
      q.toeNode=k.toeNode;q.toeLocal=k.toeLocal; const auto g=measureWalkLoop(r.model,k.clip,legs,k.stance,k.keyTime,q); for(float x:{g.keyTime,g.seamGap,g.seamJump,g.seamRatio,g.seamAngularJump,g.seamAngularRatio})o.f(x); three(o,g.stride); for(int x:{g.keys,g.seamJumpNode,g.seamRatioNode,g.seamAngularNode,g.legs[0].plants,g.legs[1].plants})o.i(x);
      for(auto& l:g.legs)for(float x:{l.plantedFraction,l.plantedSpeedMean,l.plantedSpeedMax,l.plantedDrift,l.skateDistance,l.skateHeel,l.skateToe,l.penetration,l.penetrationHeel,l.penetrationToe,l.swingClearance,l.skateSpeedMax})o.f(x);
      BvhWalkStanceLock lock; for(int i=0;i<40;++i){const float t=float(i)/30.f;Pose ps;bindPose(r.model,ps);const std::array<float,2> sure{bvhWalkStanceAt(k,0,t),bvhWalkStanceAt(k,1,t-3.f)};o.f(sure[0]);o.f(sure[1]);o.f(lock.apply(r.model,ps,mat4::translate({t*F[11],0,t}),legs,sure));for(int j:{0,1,2,4,6}){const quat v=ps[size_t(N[size_t(10+j)])].r;o.f(v.x);o.f(v.y);o.f(v.z);o.f(v.w);}}
      ++hits[10]; } }catch(const std::invalid_argument& e){o.s.push_back(e.what());++hits[11];}
    if(N.empty())N={b.root,b.hips}; N.resize(std::max<size_t>(N.size(),18)); F.resize(12);
  }
  std::vector<int32_t> up; std::vector<float> rows; for(auto& n:r.model.nodes){up.push_back(n.parent);rows.insert(rows.end(),{n.t.x,n.t.y,n.t.z,n.r.x,n.r.y,n.r.z,n.r.w,n.s.x,n.s.y,n.s.z});}
  gi_trial_walk(kind,T(text),{up.data(),int64_t(up.size())},{rows.data(),int64_t(rows.size())},T(bs),T(ln),{N.data(),int64_t(N.size())},{F.data(),int64_t(F.size())},{sf,&p},{si,&p},{ss,&p}); hits[14]+=long(o.v.size());
  return diff(o,p,"walk",seed);
}
int main(int c,char** v){ int bad=0; for(int i=atoi(v[2]);i<atoi(v[3])&&bad<4;++i)bad+=v[1][0]=='c'?cameras(i):walk(i); printf("bad %d;",bad); for(long h:hits)printf(" %ld",h); puts(""); return bad; }
