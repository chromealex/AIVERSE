#include "api.h"
#include "engine/spine/SpineSkeleton.h"
#include <chrono>
using namespace nemi::spine;
static void dump(Out& o, Skeleton& sk){
  auto add=[&](const char*n,Bits&b){o.steps.push_back({n,b.v});};
  Bits b; for(auto&x:sk.bones){for(float f:{x.x,x.y,x.rotation,x.scaleX,x.scaleY,x.shearX,x.shearY,x.ax,x.ay,x.arotation,x.ascaleX,x.ascaleY,x.ashearX,x.ashearY,x.a,x.b,x.c,x.d,x.worldX,x.worldY})b.f(f);b.i(x.active);} add("bones",b);
  Bits s; for(auto&x:sk.slots){s.f(x.r);s.f(x.g);s.f(x.b);s.f(x.a);s.i(x.part>=0);} for(int i:sk.drawOrder)s.i(i); add("slots",s);
  Bits c; for(size_t i=0;i<sk.slots.size();i++){auto v=sk.worldVertices(int(i)); c.i(v.size()); for(float f:v)c.f(f);} add("corners",c);
  auto q=sk.bounds(); Bits e; for(float f:q)e.f(f); add("bounds",e);
  DrawList l; sk.buildDrawList(l); Bits r; for(size_t i=0;i<l.batches.size();i++){auto&x=l.batches[i];r.i(x.page);r.i(int(x.blend));r.i(x.firstIndex);r.i(x.indexCount);r.i(x.baseVertex);} add("batches",r);
  Bits g; for(auto&x:l.vertices){g.f(x.x);g.f(x.y);g.f(x.u);g.f(x.v);g.i(x.color);} for(auto i:l.indices)g.i(i); add("list",g);
}
Out runNew(const std::string&j,const std::string&a,float scale,const std::vector<Op>&ops){
  Out o; try{ auto d=readSkeleton(j,a,scale); for(auto&w:d->warnings)o.text.push_back("w "+w); for(auto&x:d->animations)o.text.push_back(x);
   Skeleton sk(d); AnimationState st(d); Bits* ev=nullptr; auto rec=[&](const TrackEvent&e){ if(!ev)return; ev->i(e.type);ev->i(e.track);for(char c:e.animation)ev->i(c); if(e.mark){for(char c:e.mark->name+"/"+e.mark->string)ev->i(c);ev->i(e.mark->intValue);ev->f(e.mark->floatValue);} };
    sk.updateWorldTransform(); dump(o,sk);
   for(auto&op:ops){ Bits b; ev=&b; bool r=false;
    if(op.what=="set")r=st.setAnimation(op.track,op.name,op.loop,rec); else if(op.what=="add"){ev=nullptr;r=st.addAnimation(op.track,op.name,op.loop,op.x);} else if(op.what=="empty")st.setEmptyAnimation(op.track,op.x,rec); else if(op.what=="clear")st.clearTrack(op.track); else if(op.what=="skin")r=sk.setSkin(op.name); else if(op.what=="mix")st.setMix(op.name,op.name=="a0"?"a1":"a0",op.x); else if(op.what=="root"){sk.root.scaleX=op.x;sk.root.scaleY=op.loop?-1.f:1.f;sk.root.x=op.track;sk.root.a=.7f;} else { st.update(op.x,rec); st.apply(sk); sk.updateWorldTransform(); }
    b.i(r); for(int t=0;t<3;t++){b.f(st.trackTime(t));b.i(st.finished(t));for(char c:st.current(t))b.i(c);} o.steps.push_back({"op "+op.what,b.v}); if(op.what=="step")dump(o,sk); }
  }catch(const std::exception&e){o.error=e.what();} return o; }
double speedNew(const std::string&j,const std::string&a,int n){ auto d=readSkeleton(j,a); Skeleton p(d); AnimationState t(d); DrawList l; t.setAnimation(0,d->animations[0],true); auto t0=std::chrono::steady_clock::now(); for(int i=0;i<n;i++)t.play(p,l,1/60.f); return std::chrono::duration<double,std::nano>(std::chrono::steady_clock::now()-t0).count()/n; }
