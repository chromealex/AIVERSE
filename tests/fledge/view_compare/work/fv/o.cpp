#include "engine/view/game/GameFieldView.cpp"
template<class O,class L> void stops(O& o,const L& l){for(int i=0;i<4;++i){o.f(l.stops[i]);for(float c:l.color[i])o.f(c);}}
static void make(oldn::game::GameFieldView& me,oldn::game::GameFieldView::Tex& t,const oldn::game::FieldSceneLayer& L,const oldn::game::GameFieldView::Look& k,const std::vector<uint8_t>* s,const oldn::game::MapGrid& m,bool low){me.upload(t,L,k,s,m,low,1);}
static void hot(oldn::game::GameFieldView& me,oldn::game::GameFieldView::Tex& t,const oldn::game::FieldSceneLayer& L,const oldn::game::GameFieldView::Look& k,const std::vector<uint8_t>* s,const oldn::game::MapGrid& m,const oldn::game::GameView& v){oldn::game::oldHot(me,t,L,k,s,m,v);}
static void mesh(oldn::game::GameFieldView& me,const oldn::game::MapGrid& m,const oldn::game::GameView& v,std::vector<float>& p,std::vector<uint32_t>& c){me.buildMesh(m,v);p.swap(oldn::game::gV);c.swap(oldn::game::gI);}
namespace oldn::game{render::float4 GameView::playerColor(int p){return {p*.1f,.5f,1-p*.1f,1};}}
#define NAME old_run
#include "common.inc"
