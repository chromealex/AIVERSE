#include "engine/render/MacroSurfaceRayCalls.h"
#include "engine/render/MacroTemporalReceivers.h"
#include <span>
PROTO
using nemi::render::macro::FlatReceivers; using nemi::render::macro::TemporalReceiverSource; using nemi::render::macro::flatScale; using nemi::render::macro::flatPatch;
fl_str text(const std::string& s){ return fl_str{s.data(),int64_t(s.size())}; }
void callDraw(const std::string& t,const std::string& own,int n,int64_t* y){ gi_trial_draw(text(t),text(own),n,{y,8}); }
void callPut(void* door,const std::string& t,int s,int32_t* cards,int64_t* y){ gi_trial_put(door,text(t),s,{cards,4},{y,8}); }
void scaleOf(const nemi::render::macro::SurfaceRayProgram& p,float* o){ auto z=flatScale(p); o[0]=z.finest;o[1]=z.tile_u;o[2]=z.tile_v; }
void callCatalog(int s,void* v,int nv,std::vector<int32_t>& ix,std::vector<int32_t>& parts,std::vector<float>& scales,int64_t* y){ gi_trial_catalog(s,{static_cast<DraftVertex*>(v),nv},{ix.data(),int64_t(ix.size())},{parts.data(),int64_t(parts.size())},{scales.data(),9},{y,8}); }
bool callReceivers(void* door,std::vector<TemporalReceiverSource>& now,std::vector<TemporalReceiverSource>& before,std::vector<float>& vw2,int32_t* asks,int64_t* y){
  FlatReceivers f; f.add(now);f.add(before); for(auto& r:f.all)if(!(r.program==((r.chart||r.patch)?r.graph:0)&&r.program_own==(r.program!=0)))return false; 
  std::vector<ReliefPiece> pc; for(auto* p:f.charts)pc.push_back(nemi::render::macro::same<ReliefPiece>(*p->planarChart)); std::vector<ReliefPatch> pt; std::vector<ReliefFace> fc; std::vector<int64_t> ids; for(auto* p:f.patches){ auto& q=*p->trianglePatch; auto z=flatPatch(q); z.from=fc.size(); pt.push_back(z); for(auto& e:q.faces)fc.push_back(nemi::render::macro::same<ReliefFace>(e)); ids.push_back(int64_t(p->trianglePatch.get())); }
  std::vector<float> sc3(f.graphs.size()*3+3,1.f); for(size_t i=0;i<f.all.size();++i)if(int k=f.all[i].program)scaleOf(*f.programs[k-1]->planarProgram,&sc3[(f.all[i].graph-1)*3]);
  auto arr=[](auto& q){ return q.empty()?nullptr:q.data(); }; gi_trial_receivers(door,{f.all.data(),int64_t(f.all.size())},int32_t(now.size()),{sc3.data(),int64_t(sc3.size())},{arr(pc),int64_t(pc.size())},{arr(pt),int64_t(pt.size())},{arr(fc),int64_t(fc.size())},{arr(ids),int64_t(ids.size())},{vw2.data(),36},{asks,17},{y,8}); return true; }
void callHistory(const std::string& shader,int bytes,int faces,std::vector<int32_t> parts,const std::string& all,int64_t* y){ gi_trial_history(text(shader),bytes,faces,{parts.empty()?nullptr:parts.data(),int64_t(parts.size())},text(all),{y,8}); }
