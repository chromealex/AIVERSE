#include "engine/view/game/GameAudio.cpp"
#define NS oldn
#define NAME old_run
namespace oldn::game{
struct Said{int sound=-1;bool at=false,world=false;};
static Said oldAnswer(GameAudio& g,int type,int64_t value,int ka,int kb,int last_,bool mine,int viewer_,int player){
 struct{uint16_t type,flags;int64_t value;int a,b,player;int pos;}ev{uint16_t(type),0,value,0,1,player,0};Said said;auto& types_=g.types_;
 auto typeOf=[&](int e){return e?kb:ka;};auto playAt=[&](int s,int,bool at,float=0){said={s,at,false};return true;};float y=0;auto cueFor=[&](int t,Cue c){return g.cueFor(t,c);};
 auto world=[&](SoundId s){said={s,true,true};};auto own=[&](Cue c,int t,bool p){if(mine)playAt(cueFor(t,c),0,p,y);};auto either=[&](Cue first,Cue fallback){SoundId s=cueFor(-1,first);return s!=kNoSound?s:cueFor(-1,fallback);};
 auto missing=[&](int64_t r){const SoundId sp=r>=0&&size_t(r)<g.notEnoughRes_.size()?g.notEnoughRes_[size_t(r)]:kNoSound;SoundId s=sp==kNoSound?cueFor(-1,Cue::NotEnough):sp;playAt(s==kNoSound?cueFor(-1,Cue::Error):s,0,false);};
#include "switch.inc"
 return said;}}
template<class O,class G>void table(O& o,G& g){for(int s:g.global_)o.i(s);for(auto& t:g.types_){for(int s:t.cue)o.i(s);o.i(t.repeatSound);o.i(t.constructionLoop);o.i(t.repeatSound==-1?0:t.repeatCount);o.d(t.repeatSound==-1?0:t.repeatWindow);o.i(t.repeatSequential);o.i(t.repeatCycle);for(auto& w:t.weapons){o.i(w.attack);o.i(w.hit);o.i(w.end);}for(int s:t.abilities)o.i(s);}for(int s:g.notEnoughRes_)o.i(s);{bool l=false;for(auto& t:g.types_)l|=t.constructionLoop!=-1;o.i(l);}}
#include "common.inc"
