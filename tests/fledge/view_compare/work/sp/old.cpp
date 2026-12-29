#include "api.h"
#include "engine/spine/SpineSkeleton.h"
#include <chrono>
using namespace nemi::spine;
static void dump(Out& o, Skeleton& sk){
  auto add=[&](const char*n,Bits&b){o.steps.push_back({n,b.v});};
  Bits b; for(auto&x:sk.bones){for(float f:{x.x,x.y,x.rotation,x.scaleX,x.scaleY,x.shearX,x.shearY,x.ax,x.ay,x.arotation,x.ascaleX,x.ascaleY,x.ashearX,x.ashearY,x.a,x.b,x.c,x.d,x.worldX,x.worldY})b.f(f);b.i(x.active);} add("bones",b);
  Bits s; for(auto&x:sk.slots){s.f(x.color.r);s.f(x.color.g);s.f(x.color.b);s.f(x.color.a);s.i(x.attachment?1:0);} for(int i:sk.drawOrder)s.i(i); add("slots",s);
  Bits c; for(size_t i=0;i<sk.slots.size();i++){std::vector<float> v; if(!sk.worldVertices(int(i),v))v.clear(); c.i(v.size()); for(float f:v)c.f(f);} add("corners",c);
  float q[4]; sk.bounds(q[0],q[1],q[2],q[3]); const auto&d=sk.data(); if(q[2]<=q[0]&&d.width>0){q[0]=d.x;q[1]=d.y;q[2]=d.x+d.width;q[3]=d.y+d.height;} Bits e; for(float f:q)e.f(f); add("bounds",e);
  DrawList l; sk.buildDrawList(l); Bits r; for(size_t i=0;i<l.batches.size();i++){auto&x=l.batches[i];r.i(x.page);r.i(int(x.blend));r.i(x.firstIndex);r.i(x.indexCount);r.i(l.baseVertex[i]);} add("batches",r);
  Bits g; for(auto&x:l.vertices){g.f(x.x);g.f(x.y);g.f(x.u);g.f(x.v);g.i(x.color);} for(auto i:l.indices)g.i(i); add("list",g);
}
Out runOld(const std::string&j,const std::string&a,float scale,const std::vector<Op>&ops){
  Out o; try{ auto at=std::make_shared<Atlas>(parseAtlas(a)); auto d=parseSkeleton(j,at,scale); for(auto&w:d->warnings)o.text.push_back("w "+w); for(auto&x:d->animations)o.text.push_back(x.name);
   Skeleton sk(d); AnimationState st(d); Bits* ev=nullptr; auto rec=[&](const TrackEvent&e){ if(!ev)return; ev->i(e.type);ev->i(e.track);for(char c:e.animation)ev->i(c); if(e.key){for(char c:e.data->name+"/"+e.key->string)ev->i(c);ev->i(e.key->intValue);ev->f(e.key->floatValue);} };
   st.listener=rec; sk.updateWorldTransform(); dump(o,sk);
   for(auto&op:ops){ Bits b; ev=&b; bool r=false;
    if(op.what=="set")r=st.setAnimation(op.track,op.name,op.loop); else if(op.what=="add"){ev=nullptr;r=st.addAnimation(op.track,op.name,op.loop,op.x);} else if(op.what=="empty")st.setEmptyAnimation(op.track,op.x); else if(op.what=="clear")st.clearTrack(op.track); else if(op.what=="skin")r=sk.setSkin(op.name); else if(op.what=="mix")st.setMix(op.name,op.name=="a0"?"a1":"a0",op.x); else if(op.what=="root"){sk.scaleX=op.x;sk.scaleY=op.loop?-1.f:1.f;sk.x=op.track;sk.color.a=.7f;} else { st.update(op.x); st.apply(sk); sk.updateWorldTransform(); }
    b.i(r); for(int t=0;t<3;t++){b.f(st.trackTime(t));b.i(st.finished(t));for(char c:st.current(t))b.i(c);} o.steps.push_back({"op "+op.what,b.v}); if(op.what=="step")dump(o,sk); }
  }catch(const std::exception&e){o.error=e.what();} return o; }
double speedOld(const std::string&j,const std::string&a,int n){ auto at=std::make_shared<Atlas>(parseAtlas(a)); auto d=parseSkeleton(j,at,1); SkeletonPose p=makePose(d); AnimationTracks t=makeTracks(d); DrawList l; playAnimation(t,0,d->animations[0].name,true); auto t0=std::chrono::steady_clock::now(); for(int i=0;i<n;i++)stepSkeleton(p,t,l,1/60.f); return std::chrono::duration<double,std::nano>(std::chrono::steady_clock::now()-t0).count()/n; }
