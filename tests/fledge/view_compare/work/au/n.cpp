#include "engine/view/game/GameAudio.cpp"
#include "engine/view/fledge/GameSounds.cpp"
#define NS nemi
#define NAME new_run
namespace nemi::game{
struct Said{int sound=-1;bool at=false,world=false;};
static Said oldAnswer(GameAudio& g,int type,int64_t value,int ka,int kb,int last,bool mine,int viewer,int player){auto a=g.sounds_->answer({.value=value,.event=weaponCueEventType(uint16_t(type),0),.kind=ka,.source=kb,.last=last,.mine=mine,.viewer=viewer,.player=player});using H=fledge::SoundAnswer;if(a.how==H::Nowhere)return {};return {a.sound,a.how!=H::InEar,a.how==H::InWorld};}}
template<class O,class G>void table(O& o,G& g){auto& T=*g.sounds_;for(int i=0;i<41;++i)o.i(T.cues_[size_t(i)]);size_t k=0;for(auto& t:T.voices){++k;for(size_t i=0;i<41;++i)o.i(T.cues_[k*41+i]);o.i(t.again);o.i(t.loop);o.i(t.again==-1?0:t.count);o.d(t.again==-1?0:t.window);o.i(t.inTurn);o.i(t.cycle);for(int i=0;i<t.weapons;++i){auto& w=T.weapons_[size_t(t.weaponsFrom+i)];o.i(w.attack);o.i(w.hit);o.i(w.end);}for(int i=0;i<t.abilities;++i)o.i(T.abilities_[size_t(t.abilitiesFrom+i)]);}for(int s:T.lacking_)o.i(s);o.i(T.loops);}
#include "common.inc"
