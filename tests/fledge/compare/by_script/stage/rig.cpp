#define main old_main
#include "tests/fledge/rig.cpp"
#undef main
#include "log.h"
static void rep(const AnimationContactReport&a){r(a.supports);r(a.collisions);r(a.penetration);r(a.balanceError);r(a.supportError);r(a.supported);r(a.stable);}
int main(int c,char**v){open("rig");int N=atoi(v[1]);state=88172645463325252ull;for(int i=0;i<N;i++){rare=i%2;fprintf(S,"new rig\n");fprintf(R,"new %d\n",i);
 const int legs=below(3)?0:3+below(6);Model m=legs?walker(legs):random(1+below(24),1,0,false);name(m);m.finalize();model(m);
 AnimationParameters p;for(int k=0;k<4;++k)p.values["w"+std::to_string(k)]=below(4)?std::fabs(unit()):1;for(int k=0;k<6;++k)p.vectors["v"+std::to_string(k)]={unit(),unit(),unit()};params(p);
 const std::string t=list(1+below(4),[&](int){return unitOf(m,legs);});json("J",t);std::shared_ptr<const AnimationRig>rig;
 try{rig=AnimationRig::compile(m,nemi::Json::parse(t),p);}catch(const std::exception&e){out("refused",std::string(e.what()));continue;}
 fprintf(R,"made");for(auto&u:rig->units()){r(int(u.kind));r(u.weight);r(u.weightParameter);r(u.translation);r(u.rotation);r(u.scale);r(u.target);r(u.pole);}fprintf(R,"\n");
 Ground g;auto e=std::make_shared<AnimationEnvironment>();g.hand(*e);bool on=below(4);if(on)p.environment=e;op("E",int(on),int(bool(e->raycast)),int(bool(e->sphereContact)),int(bool(e->surfaceTransform)));
 AnimationRigState st;Pose pose;std::vector<mat4>world;
 for(int f=0;f<8;f++){g.floor=mat4::translate({float(f)*.02f,float(f)*.005f,0})*mat4::rotateY(float(f)*.01f);g.ball=mat4::translate({unit(),.3f,unit()});g.there=below(12);e->modelToWorld=below(2)?mat4{}:mat4::translate({unit()*.1f,0,unit()*.1f});op("g",int(g.there),e->modelToWorld,g.floor,g.ball);
  if(below(2)){const float3 to{unit()*2,unit(),unit()*2};std::string n="v"+std::to_string(below(6));p.vectors[n]=to;op("v",n,to);}
  if(!below(3)){const float to=below(20)?unit()*1.5f:INFINITY;std::string n="w"+std::to_string(below(4));p.values[n]=to;op("p",n,to);}
  if(!below(30)){p.vectors["v0"].x=NAN;op("v",std::string("v0"),p.vectors["v0"]);}
  bindPose(m,pose);op("b");for(int k=0;k<3;++k){const quat to=turn();int at=below(int(pose.size()));pose[at].r=to;op("t",at,to);}
  st.pendingTime=float(below(4))*.03f;op("x",st.pendingTime);if(!below(9)){op("twin");auto q=st;st=q;}rig->execute(m,p,pose,world,&st);out("pose",pose);
  worldMatrices(m,pose,world);for(size_t k=0;k<rig->units().size();k++){auto&u=rig->units()[k];auto&b=st.contacts[k];fprintf(R,"unit");r(b.active);if(b.active)rep(b.report);for(auto&f2:b.feet){r(f2.anchor);r(f2.normal);r(f2.planted);r(int(f2.surface&0xffff));}
   if(u.fullBody&&u.fullBody->contacts())rep(u.fullBody->contacts()->report(m,p,pose,world,b));auto&w=st.locomotion[k];auto&q=w.report;r(q.position);r(q.normal);r(q.supports);r(q.stepping);r(q.footError);r(q.penetration);r(q.active);r(q.attached);
   for(auto&l:w.legs){r(l.anchor);r(l.normal);r(l.target);r(l.elapsed);r(l.planted);r(l.swing);r(int(l.surface&0xffff));}fprintf(R,"\n");}}}}
