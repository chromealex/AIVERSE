#include "common.inc"
void Stage::put(G::ModelChoice&c,Spec*s){for(int k=0;k<12;++k){auto&t=c.clips[k];auto&x=s[k];t.clips=x.clips;t.speed=x.speed;t.speedRef=x.ref;t.fade=x.fade;t.layer=x.layer;t.mask=x.mask;t.loop=x.loop;t.events=x.events;for(auto&b:x.blend)t.blend.push_back({b.first,b.second});c.hasClip[k]=!x.clips.empty();}}
namespace nemi::game{namespace{
#include "old.inc"
}}
std::string oldS(unsigned seed,int n){Rnd g{seed*77777ull+1};Stage s(g);Old a;a.looks_.push_back(s.look);Old::Control c;c.parameters.values=s.params;if(s.control)a.control=&c;Old::EntityAnim st;st.anim.setModel(&s.model);Walk w;Out o;for(int i=0;i<n;++i){float dt=w.step(g,i,st,s.look);uint32_t b=0;bool mv=false;a.animate(st,w.o,dt,b,mv);state(o,st,b,mv);for(auto&e:a.events_)o.s+=e.name+" ";a.events_.clear();o.s+="\n";}return o.s;}
double oldT(int k){Plain p(k);Old a;a.looks_.push_back(p.look);Old::EntityAnim st;st.anim.setModel(&p.model);SceneObject ob;ob.moving=k;st.lastPos=ob.pos;uint32_t b;bool m;return best([&]{ob.pos.x+=k?.05f:0;a.events_.clear();a.animate(st,ob,.016f,b,m);});}
