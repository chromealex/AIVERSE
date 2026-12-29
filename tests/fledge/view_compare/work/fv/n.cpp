#include "engine/view/fledge/FieldSheet.cpp"
template<class O,class L> void stops(O& o,const L& l){for(auto& s:l.stops)for(float c:{s.at,s.r,s.g,s.b,s.a})o.f(c);}
static void make(nemi::game::GameFieldView& me,nemi::game::GameFieldView::Tex& t,const nemi::game::FieldSceneLayer& L,const nemi::game::GameFieldView::Look& k,const std::vector<uint8_t>* s,const nemi::game::MapGrid& m,bool low){me.picture(L,k,s,m,low?2:1,t.px);}
static void hot(nemi::game::GameFieldView& me,nemi::game::GameFieldView::Tex& t,const nemi::game::FieldSceneLayer& L,const nemi::game::GameFieldView::Look& look,const std::vector<uint8_t>* s,const nemi::game::MapGrid& grid,const nemi::game::GameView& view){const uint32_t seed=t.fxSeed*1664525u+1013904223u;const auto h=me.sparks(L,look,s,grid,int(seed%977u));if(h.empty())return;t.fxSeed=seed;for(int c:h){const float x=(float(c%L.w)+0.5f)*float(L.res),z=(float(c/L.w)+0.5f)*float(L.res);me.effects_.push_back({look.particle,{x,view.heightAt(grid,x,z),z}});}}
static void mesh(nemi::game::GameFieldView& me,const nemi::game::MapGrid& m,const nemi::game::GameView& v,std::vector<float>& p,std::vector<uint32_t>& c){nemi::game::GameFieldView::sheet(m,v,p,c);}
namespace nemi::game{render::float4 GameView::playerColor(int p){return {p*.1f,.5f,1-p*.1f,1};}}
#define NAME new_run
#include "common.inc"
