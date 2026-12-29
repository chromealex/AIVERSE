#include "engine/physics/Scene.h"
#include "engine/physics/Character.h"
#include <random>
#include <cstring>
#include <cstdio>
#include <cstdarg>
using namespace nemi;using namespace nemi::physics;
static FILE*S,*O;static std::mt19937 R;
static int pick(int n){return int(R()%unsigned(n));}
static float fl(float a,float b){return a+(b-a)*float(pick(100001))/100000.f;}
static uint32_t bits(float f){uint32_t u;memcpy(&u,&f,4);return u;}
static void sf(float f){fprintf(S," %u",bits(f));}
static void sv(b3Vec3 v){sf(v.x);sf(v.y);sf(v.z);}
static void sq(b3Quat q){sv(q.v);sf(q.s);}
static void of(float f){if(f!=f)fprintf(O," nan");else fprintf(O," %u",bits(f));}
static void ov(b3Vec3 v){of(v.x);of(v.y);of(v.z);}
static void oq(b3Quat q){ov(q.v);of(q.s);}
static void oi(long long v){fprintf(O," %lld",v);}
static b3Vec3 vec(float r){float x=fl(-r,r),y=fl(-r,r),z=fl(-r,r);return{x,y,z};}
static b3Quat quat(){if(!pick(3))return b3Quat_identity;b3Vec3 a=vec(1);a.y+=.01f;return b3MakeQuatFromAxisAngle(b3Normalize(a),fl(-3,3));}
static bool fine=true;
struct M{std::vector<b3Vec3>v;std::vector<int32_t>i;};
static M ball(float r,int n,int m,float rough){M o;o.v.push_back({0,r,0});
 for(int a=1;a<m;++a)for(int b=0;b<n;++b){float t=3.14159265f*a/m,p=6.2831853f*b/n;float k=r*(1+fl(-rough,rough));o.v.push_back({k*std::sin(t)*std::cos(p),k*std::cos(t),k*std::sin(t)*std::sin(p)});}
 o.v.push_back({0,-r,0});int e=int(o.v.size())-1;
 auto at=[&](int a,int b){return 1+(a-1)*n+(b%n);};
 auto t=[&](int a,int b,int c){o.i.insert(o.i.end(),{a,b,c});};
 for(int b=0;b<n;++b){t(0,at(1,b+1),at(1,b));t(e,at(m-1,b),at(m-1,b+1));for(int a=1;a<m-1;++a){t(at(a,b),at(a,b+1),at(a+1,b));t(at(a,b+1),at(a+1,b+1),at(a+1,b));}}
 return o;}
static M land(float r,int n,float h){M o;for(int z=0;z<=n;++z)for(int x=0;x<=n;++x)o.v.push_back({-r+2*r*x/n,fl(0,h),-r+2*r*z/n});
 for(int z=0;z<n;++z)for(int x=0;x<n;++x){int a=z*(n+1)+x;o.i.insert(o.i.end(),{a,a+n+1,a+1,a+1,a+n+1,a+n+2});}return o;}
static void mesh(const M&m){fprintf(S," %zu",m.v.size());for(auto v:m.v)sv(v);fprintf(S," %zu",m.i.size());for(int i:m.i)fprintf(S," %d",i);}
int main(int c,char**a){int cases=atoi(a[1]);unsigned seed=c>3?atoi(a[3]):1;std::string b=a[2];S=fopen((b+".script").c_str(),"w");O=fopen((b+".old").c_str(),"w");
 for(int n=0;n<cases;++n){R.seed(seed*7919u+n);
  SceneConfig cfg;if(!pick(3))cfg.gravity=vec(12);cfg.tickRate=pick(3)?60:20+pick(200);cfg.substeps=1+pick(6);if(!pick(8))cfg.maxBodies=8;
  fprintf(S,"new %d",n);sv(cfg.gravity);fprintf(S," %d %d %u\n",cfg.tickRate,cfg.substeps,cfg.maxBodies);fprintf(O,"new %d\n",n);
  Scene s(cfg);std::vector<BodyHandle>h{0};std::vector<Entity>welds;std::vector<int> meshes;std::vector<BodyHandle> walkers;std::vector<bool> isw{false};
  bool meshy=pick(2);bool spread=pick(2);
  auto who=[&]{return pick(12)?pick(int(h.size())):0;};
  auto body=[&](int kind){BodyDesc d;d.motion=Motion(pick(6)?1:pick(3));d.shape=ShapeKind(pick(3));if(kind==1){d.motion=Motion::Static;d.shape=ShapeKind::Box;}
   d.size={fl(.2f,2),fl(.2f,2),fl(.2f,2)};d.radius=fl(.1f,.8f);d.halfHeight=fl(.1f,.8f);float w=spread?8:3;d.position={fl(-w,w),fl(0,6),fl(-w,w)};d.rotation=quat();
   if(kind==1){d.size={40,1,40};d.position={0,-.5f,0};d.rotation=b3Quat_identity;}
   if(!pick(3))d.linearVelocity=vec(8);if(!pick(3))d.angularVelocity=vec(6);d.density=fl(1,2000);d.friction=fl(0,1);d.restitution=pick(2)?0:fl(0,1);
   d.linearDamping=fl(0,.3f);d.angularDamping=fl(0,.3f);if(!pick(5))d.gravityScale=fl(-1,2);d.sleep=pick(5);d.bullet=!pick(8);d.sensor=!pick(9)&&kind!=1;d.hitEvents=!pick(3);
   if(!pick(12))d.mask=R()&31;if(!pick(20))d.category=1u<<pick(5);d.userData=R();
   M m;if(kind==2||kind==3){d.shape=ShapeKind::Mesh;if(kind==3){d.motion=Motion::Static;m=land(8,3+pick(4),fl(0,.8f));d.position={0,0,0};d.rotation=b3Quat_identity;}
     else{m=ball(fl(.3f,.9f),4+pick(4),3+pick(2),.15f);d.motion=Motion(pick(8)?1:2);d.meshMass=fl(.5f,30);d.meshInertia=d.meshMass*fl(.05f,.4f);if(!pick(3))d.linearVelocity=vec(40);}
     d.sensor=false;d.meshPairs=pick(6);d.meshCCD=d.meshPairs&&pick(5);d.exactMesh=!pick(4);d.meshImpactLimit=1+pick(20);d.meshImpactPolicy=MeshImpactPolicy(1+pick(2));d.vertices=m.v;d.indices=m.i;
     if(!pick(25))d.indices.pop_back();if(!pick(25))d.meshMass=0;}
   if(!pick(40))d.radius=0;if(!pick(40))d.density=-1;if(!pick(60))d.position.x=INFINITY;
   fprintf(S,"body %d %d",int(d.motion),int(d.shape));sv(d.size);sf(d.radius);sf(d.halfHeight);sv(d.position);sq(d.rotation);sv(d.linearVelocity);sv(d.angularVelocity);
   for(float f:{d.density,d.friction,d.restitution,d.linearDamping,d.angularDamping,d.gravityScale})sf(f);
   fprintf(S," %d %d %d %d %lld %lld %u",d.sleep,d.bullet,d.sensor,d.hitEvents,(long long)d.category,(long long)d.mask,d.userData);sf(d.meshMass);sf(d.meshInertia);
   fprintf(S," %d %d %d %d %d",d.meshCCD,d.meshPairs,d.exactMesh,d.meshImpactLimit,int(d.meshImpactPolicy));mesh({d.vertices,d.indices});fprintf(S,"\n");
   auto x=s.create(d);h.push_back(x);isw.push_back(false);if(d.shape==ShapeKind::Mesh&&x)meshes.push_back(int(h.size())-1);fprintf(O,"body %u\n",x);};
  if(pick(6))body(pick(3)&&!meshy?1:3);int start=2+pick(meshy?10:20);for(int i=0;i<start;++i)body(meshy&&pick(2)?2:0);
  int ops=30+pick(60);
  for(int i=0;i<ops;++i){int k=pick(34);
   auto flag=[&](const char*w,bool r){fprintf(O,"%s %d\n",w,int(r));};
   if(k<13||i==ops-1){fprintf(S,"step\n");s.step();fprintf(O,"step");for(auto x:s.contactBegins()){fprintf(O," c");oi(x.a);oi(x.b);ov(x.point);ov(x.normal);}
     for(auto x:s.hits()){fprintf(O," h");oi(x.a);oi(x.b);ov(x.point);ov(x.normal);of(x.speed);}
     for(auto x:s.meshImpacts()){fprintf(O," i");oi(x.a);oi(x.b);ov(x.point);ov(x.normal);ov(x.impulse);of(x.fraction);oi(int(x.exhaustedA));oi(int(x.exhaustedB));}
     for(auto x:s.sensorEvents()){fprintf(O," s");oi(x.sensor);oi(x.visitor);oi(x.begin);}
     for(auto x:s.moved()){fprintf(O," m");oi(x.body);oi(x.fellAsleep);}
     fprintf(O,"\nstate");for(size_t j=1;j<h.size();++j)if(s.valid(h[j])){fprintf(O," b");oi(h[j]);ov(s.position(h[j]));oq(s.rotation(h[j]));ov(s.linearVelocity(h[j]));ov(s.angularVelocity(h[j]));oi(s.awake(h[j]));}
     fprintf(O,"\n");}
   else if(k==13){body(meshy&&pick(2)?2:0);}
   else if(k==14){int w=who();fprintf(S,"destroy %d\n",w);flag("destroy",s.destroy(h[w]));}
   else if(k==15&&!meshes.empty()){int w=pick(5)?meshes[pick(int(meshes.size()))]:who();M m=ball(fl(.3f,.9f),4+pick(4),3+pick(2),.15f);fprintf(S,"reshape %d",w);mesh(m);fprintf(S,"\n");flag("reshape",s.replaceMesh(h[w],m.v,m.i));}
   else if(k==16){int w=who();auto p=vec(5);auto q=quat();if(!pick(15))q.s+=1;fprintf(S,"put %d",w);sv(p);sq(q);fprintf(S,"\n");flag("put",s.setTransform(h[w],p,q));}
   else if(k==17){int w=who();auto p=vec(5);auto q=quat();fprintf(S,"lead %d",w);sv(p);sq(q);fprintf(S,"\n");flag("lead",s.moveKinematic(h[w],p,q));}
   else if(k==18){int w=who();auto p=vec(pick(9)?10:30000);fprintf(S,"speed %d",w);sv(p);fprintf(S,"\n");flag("speed",s.setLinearVelocity(h[w],p));}
   else if(k==19){int w=who();auto p=vec(9);fprintf(S,"spin %d",w);sv(p);fprintf(S,"\n");flag("spin",s.setAngularVelocity(h[w],p));}
   else if(k==20){int w=who();auto p=vec(900);fprintf(S,"hit %d",w);sv(p);fprintf(S,"\n");flag("hit",s.applyImpulse(h[w],p));}
   else if(k==21){int w=who();auto p=vec(900),q=s.position(h[w]);auto e=vec(.4f);q=q+e;fprintf(S,"hitat %d",w);sv(p);sv(q);fprintf(S,"\n");flag("hitat",s.applyImpulseAt(h[w],p,q));}
   else if(k==22){int w=who();auto p=vec(9000);fprintf(S,"pull %d",w);sv(p);fprintf(S,"\n");flag("pull",s.applyForce(h[w],p));}
   else if(k==23){int w=who();auto p=vec(900);fprintf(S,"twist %d",w);sv(p);fprintf(S,"\n");flag("twist",s.applyTorque(h[w],p));}
   else if(k==24){int w=who(),e=pick(2);fprintf(S,"wake %d %d\n",w,e);flag("wake",s.setAwake(h[w],e));}
   else if(k==25){int w=who(),e=pick(70)-2,p=pick(5);fprintf(S,"limit %d %d %d\n",w,e,p);bool x=s.setMeshImpactLimit(h[w],e),y=s.setMeshImpactPolicy(h[w],MeshImpactPolicy(p));fprintf(O,"limit %d %d %d %d\n",x,y,s.meshImpactLimit(h[w]),int(s.meshImpactPolicy(h[w])));}
   else if(k==26){int w=who(),v=who();fprintf(S,"weld %d %d\n",w,v);auto e=s.attachFixed(h[w],h[v]);welds.push_back(e);flag("weld",e.valid());}
   else if(k==27&&!welds.empty()){int w=pick(int(welds.size()));fprintf(S,"unweld %d\n",w);flag("unweld",welds[w].valid()&&s.releaseFixed(welds[w]));}
   else if(k==28){CharacterParams p;p.radius=fl(.2f,.6f);p.height=fl(1,2);if(!pick(15))p.height=.1f;auto f=vec(5);unsigned u=R();fprintf(S,"walker");sf(p.radius);sf(p.height);sv(f);fprintf(S," %u\n",u);auto x=s.createCharacter(p,f,u);h.push_back(x);isw.push_back(true);fprintf(O,"walker %u\n",x);if(x)walkers.push_back(int(h.size())-1);}
   else if(k==29&&!walkers.empty()){int w=walkers[pick(int(walkers.size()))];CharacterState t;t.position=vec(5);auto q=quat();bool at=pick(2);fprintf(S,"walk %d",w);sv(t.position);sq(q);fprintf(S," %d\n",at);flag("walk",s.moveCharacterOriented(h[w],t,q,at));}
   else if(k==30){Push p;int w=who();p.body=h[w];p.point=s.position(h[w])+vec(.5f);p.direction=b3Normalize(b3Vec3{fl(-1,1),0,fl(.1f,1)});p.speed=fl(0,6);p.maxImpulse=fl(0,300);fprintf(S,"push %d",w);sv(p.point);sv(p.direction);sf(p.speed);sf(p.maxImpulse);fprintf(S,"\n");s.applyPushes({p});}
   else if(k==31||k==32){QueryFilter q;if(!pick(3))q.mask=R()&31;if(!pick(3))q.ignore=h[who()];q.sensors=pick(2);auto f=vec(8),d=vec(16);if(!pick(30))d={0,0,0};float r=pick(3)?fl(0,1):0;fprintf(S,"ask %lld %u %d",(long long)q.mask,q.ignore,q.sensors);sv(f);sv(d);sf(r);auto t=quat();sq(t);fprintf(S,"\n");
     auto show=[&](RayHit x){fprintf(O," r");oi(x.body);ov(x.point);ov(x.normal);of(x.fraction);};fprintf(O,"ask");show(s.raycast(f,d,q));show(s.sphereCast(f,d,r,q));for(auto x:s.raycastAll(f,d,q))show(x);
     fprintf(O," o");for(auto x:s.overlapSphere(f,r*4,q))oi(x);fprintf(O," o");b3Vec3 e{r*3+.1f,r+.1f,2};for(auto x:s.overlapBox(f,e,t,q))oi(x);fprintf(O," o");for(auto x:s.overlapCapsule(f,f+d,r,q))oi(x);fprintf(O,"\n");}
   else {int w=who();int l=1+pick(10);fprintf(S,"touch %d %d\n",w,l);std::vector<TouchPoint>t;s.touches(h[w],t,l);fprintf(O,"touch");for(auto x:t){oi(x.other);ov(x.point);ov(x.normal);ov(x.slip);of(x.force);}fprintf(O,"\n");}
  }
 }
 fclose(S);fclose(O);}
