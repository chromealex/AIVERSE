#ifdef OLD
#include "nemilib/strategy/Cards.h"
#include "nemilib/strategy/Turns.h"
#include "nemilib/strategy/Production.h"
#include "nemilib/strategy/Rhythm.h"
#include "nemilib/strategy/RunGraph.h"
#else
#include "engine/fledge/RuleKits.h"
extern "C" void nemi_fdg_on_error(void(*)(const char*));
#endif
#include "engine/core/Random.h"
#include <chrono>
#include <cstdio>
#include <string>
using namespace nemi; using namespace nemi::lib; using namespace nemi::lib::strategy;
struct H{uint64_t v=1469598103934665603ull;template<class T>requires std::is_arithmetic_v<T>||std::is_enum_v<T> void a(T x){v=(v^uint64_t(x))*1099511628211ull;v^=v>>29;}
 template<class T>void a(const std::vector<T>&x){a(x.size());for(auto&e:x)a(e);}
 template<class K,class V>void a(const std::map<K,V>&x){a(x.size());for(auto&[k,e]:x){a(k);a(e);}}
 void a(const TurnActor&s){a(s.id);a(s.owner);a(s.initiative);a(s.maxAp);a(s.ap);a(s.alive);}
 void a(const TurnAction&s){a(s.sequence);a(s.actor);a(s.target);a(s.kind);a(s.cost);a(s.reaction);}
 void a(const TurnState&s){a(s.actors);a(s.order);a(s.pending);a(s.round);a(s.lastSequence);a(s.cursor);}
 void a(const CardInstance&s){a(s.id);a(s.definition);a(s.owner);} void a(const CardFrame&s){a(s.card);a(s.caster);a(s.target);}
 void a(const CardSeat&s){a(s.health);a(s.guard);a(s.energy);for(auto&z:s.zones)a(z);}
 void a(const CardState&s){a(s.seats);a(s.cards);a(s.stack);a(s.active);a(s.priority);a(s.passes);a(s.turn);a(s.lastCommand);}
 void a(const CardSeatView&s){a(s.health);a(s.guard);a(s.energy);a(s.deckCount);a(s.handCount);a(s.hand);a(s.board);a(s.discard);a(s.exile);}
 void a(const CardView&s){a(s.seats);a(s.stack);a(s.active);a(s.priority);}
 void a(const FactoryNode&s){a(s.id);a(s.stock);a(s.capacity);} void a(const FactoryState&s){a(s.tick);a(s.nodes);}
 void a(const RhythmState&s){a(s.time);a(s.calibration);a(s.lastCommand);a(s.score);a(s.combo);a(s.maxCombo);a(s.held);a(s.results);a(s.heads);}
 void a(const RunRoom&s){a(s.layer);a(s.cost);a(s.encounter);a(s.offers);} void a(const RunState&s){a(s.rooms);a(s.edges);a(s.path);a(s.claims);a(s.phase);a(s.lastCommand);}
 template<class T>void a(const std::optional<T>&x){a(bool(x));if(x)a(*x);}
};
#include <map>
struct T{double ns=0;long n=0;}; std::map<std::string,T> times;
template<class F>auto timed(const char*k,F f){auto t=std::chrono::steady_clock::now();auto r=f();times[k].ns+=std::chrono::duration<double,std::nano>(std::chrono::steady_clock::now()-t).count();times[k].n++;return r;}
int R(Random&r,int a,int b){return a+int(r.below(uint32_t(b-a+1)));}
template<class V> void spoil(Random&r,V&v){ // one number of the vector
  if(v.empty())return; auto&x=v[r.below(uint32_t(v.size()))]; int k=R(r,0,4); using E=std::remove_reference_t<decltype(x)>; x=E(k==0?0:k==1?-1:k==2?int64_t(x)+1:k==3?1000001:int64_t(x)-1);}
void turns(int c){Random r(c,1);H h;std::vector<TurnActor> a;int n=c%7==0?R(r,0,2):R(r,2,c%5==0?200:12);
 for(int i=0;i<n;++i)a.push_back({R(r,1,c%4?1000000:n+6),R(r,1,3)-(R(r,0,99)==0),R(r,0,5),R(r,0,6)-(R(r,0,99)==0),0,R(r,0,5)>0});
 auto s=timed("turns begin",[&]{return beginTurns(a);});h.a(s);
 if(s){uint64_t q=0;for(int k=0;k<60;++k){int64_t who=R(r,0,2)?s->order[s->cursor]:s->order[r.below(s->order.size())];TurnAction t{q+R(r,0,4),who,R(r,0,1)?0:s->order[r.below(s->order.size())]+(R(r,0,20)==0),R(r,0,9),R(r,-1,3)*(R(r,0,3)>0),!s->pending.empty()&&R(r,0,5)>0};
   int op=R(r,0,5);int pl=R(r,0,5)?s->actors.at(who).owner:R(r,0,4);
   if(op<2){h.a(timed("turns queue",[&]{return queueAction(*s,pl,t,[&](const auto&,const auto&){return t.kind!=7;});}));q=s->lastSequence;}
   else if(op==2){auto x=resolveAction(*s);h.a(x);}
   else if(op==3)h.a(timed("turns end",[&]{return endTurn(*s,s->actors.at(s->order[s->cursor]).owner+(R(r,0,9)==0));}));
   else if(op==4&&R(r,0,3)==0)s->actors.at(who).alive=!s->actors.at(who).alive;
   else {auto b=*s;int w=R(r,0,8);if(w==0)spoil(r,b.order);if(w==1)b.cursor=R(r,0,300);if(w==2)b.round=0;if(w==3&&!b.pending.empty())b.pending[0].sequence=R(r,0,3);if(w==4)b.actors.at(who).ap=R(r,-1,9);if(w==5)b.actors.at(who).id++;if(w==6)b.actors.erase(who);if(w==7)b.lastSequence=0;
     h.a(timed("turns valid",[&]{return valid(b);}));h.a(activeActor(b));h.a(endTurn(b,pl));h.a(b);}
   h.a(*s);}}
 printf("turns%d %llx\n",c,(unsigned long long)h.v);}
void cards(int c){Random r(c,2);H h;CardRules rules;int m=R(r,1,12);for(int i=0;i<m;++i){int id=c%3?i+1:R(r,1,50);CardRule k{id,R(r,0,3),R(r,0,1)==0,R(r,0,2)==0,{}};for(int e=R(r,0,3);e>0;--e)k.effects.push_back({CardEffectKind(R(r,0,4)),R(r,0,20)==0?999999:R(r,0,4),R(r,0,1)==0});rules[id]=k;}
 if(R(r,0,30)==0)rules.begin()->second.cost=-1; if(R(r,0,30)==0)rules.begin()->second.id=99;
 h.a(valid(rules));std::vector<std::vector<int32_t>> decks(R(r,c%9?2:0,c%9?4:9));for(auto&d:decks)for(int k=R(r,0,30);k>0;--k){auto it=rules.begin();std::advance(it,r.below(rules.size()));d.push_back(it->first+(R(r,0,999)==0));}
 int hand=R(r,0,6)-(R(r,0,40)==0);auto s=timed("cards deal",[&]{return makeCards(rules,decks,hand);});h.a(s);
 if(s){for(int p=0;p<int(decks.size());++p)h.a(timed("cards shuffle",[&]{return shuffleDeck(*s,p,[&](uint32_t n){return int64_t(r.below(n))+(r.below(400)==0?1:0);});}));
  uint64_t q=0;for(int k=0;k<150;++k){int op=R(r,0,9);int pl=R(r,0,9)?s->priority:R(r,-1,9);++q;uint64_t cmd=R(r,0,20)?q:q-1;
   if(op<4){auto&hd=s->seats[s->priority].zones[1];uint64_t card=hd.empty()||R(r,0,20)==0?R(r,0,50):hd[r.below(hd.size())];int to=R(r,0,9)?(pl+1)%int(s->seats.size()):R(r,-1,9);h.a(timed("cards play",[&]{return playCard(rules,*s,pl,card,to,cmd);}));}
   else if(op<8)h.a(timed("cards pass",[&]{return passCards(rules,*s,pl,cmd);}));
   else if(op==8)h.a(timed("cards turn",[&]{return nextCardTurn(*s,s->active,cmd,R(r,0,8));}));
   else {h.a(timed("cards view",[&]{return cardView(*s,R(r,-2,int(s->seats.size())));}));auto b=*s;auto&seat=b.seats[r.below(b.seats.size())];int w=R(r,0,11);
     if(w==0)spoil(r,seat.zones[r.below(5)]);if(w==1&&!seat.zones[0].empty())seat.zones[0].pop_back();if(w==2&&!seat.zones[1].empty())seat.zones[4].push_back(seat.zones[1][0]);if(w==3)seat.guard=1000001;if(w==4)b.active=R(r,-1,9);if(w==5)b.passes=R(r,-1,9);if(w==6)b.turn=0;if(w==7&&!b.cards.empty())b.cards.begin()->second.owner=R(r,-1,3);if(w==8&&!b.cards.empty())b.cards.begin()->second.definition=R(r,-1,60);if(w==9&&!b.stack.empty())b.stack[0].target=R(r,-1,9);if(w==10&&!b.cards.empty())b.cards.erase(b.cards.begin());if(w==11)seat.health=1000000;
     h.a(timed("cards valid",[&]{return valid(b);}));h.a(compatible(rules,b));h.a(passCards(rules,b,b.priority,q+1));h.a(b);h.a(nextCardTurn(b,b.active,q+2));h.a(b);h.a(cardView(b,0));}
   h.a(*s);}}
 printf("cards%d %llx\n",c,(unsigned long long)h.v);}
void plant(int c){Random r(c,3);H h;FactoryState s;int n=R(r,1,c%4?10:120),kinds=R(r,1,6);std::vector<int64_t> ids;for(int i=0;i<n;++i){int64_t id=R(r,1,1000);FactoryNode f{id,{},{}};for(int k=0;k<kinds;++k){f.capacity.push_back(R(r,0,30));f.stock.push_back(R(r,0,int(f.capacity.back())));}if(!s.nodes.contains(id))ids.push_back(id);s.nodes[id]=f;}
 std::sort(ids.begin(),ids.end());FactoryRules ru;for(auto id:ids)if(R(r,0,3)){FactoryRecipe x{id,{},{}};for(int k=R(r,0,3);k>0;--k)x.inputs.push_back({r.below(kinds),R(r,1,5)});for(int k=R(r,1,2);k>0;--k)x.outputs.push_back({r.below(kinds),R(r,1,4)});ru.recipes.push_back(x);}
 int64_t id=0;if(n>1)for(int k=R(r,0,n*2);k>0;--k){auto a=ids[r.below(ids.size())],b=ids[r.below(ids.size())];if(a!=b)ru.links.push_back({id+=R(r,1,4),a,b,r.below(kinds),R(r,1,9)});}
 for(int t=1;t<=40;++t)h.a(timed("factory step",[&]{return stepFactory(ru,s,t-(R(r,0,30)==0));})),s.tick=t,h.a(s);
 for(int k=0;k<20;++k){auto x=ru;auto b=s;auto&nd=b.nodes.at(ids[r.below(ids.size())]);int w=R(r,0,12);if(w==0)spoil(r,nd.stock);if(w==1)nd.capacity.push_back(3);if(w==2)nd.id++;if(w==3)nd.stock.clear();if(w==4&&!x.links.empty())x.links[r.below(x.links.size())].from=R(r,0,1000);if(w==5&&!x.links.empty())x.links[r.below(x.links.size())].id=R(r,0,50);if(w==6&&!x.links.empty())x.links[0].resource=size_t(R(r,-1,6));if(w==7&&!x.recipes.empty())x.recipes[0].outputs.clear();if(w==8&&!x.recipes.empty())x.recipes.back().inputs.assign(R(r,60,66),{0,1});if(w==9&&!x.recipes.empty())x.recipes[0].outputs[0].amount=R(r,0,1)?INT64_MAX:0;if(w==10)b.nodes.clear();if(w==11&&!x.recipes.empty())x.recipes[r.below(x.recipes.size())].node=R(r,0,1000);
   h.a(valid(b));h.a(compatible(x,b));h.a(stepFactory(x,b,b.tick+1));h.a(b);}
 std::vector<int64_t> stock{R(r,-2,9),R(r,0,9),5};std::vector<Ingredient> in;for(int k=R(r,0,4);k>0;--k)in.push_back({size_t(R(r,0,20)?R(r,0,2):R(r,-1,3)),R(r,-1+(R(r,0,9)>0),4)});h.a(consume(stock,in));h.a(stock);
 printf("factory%d %llx\n",c,(unsigned long long)h.v);}
void rhythm(int c){Random r(c,4);H h;TempoMap m{R(r,1,960),{}};int64_t p=0;for(int k=R(r,0,6);k>0;--k){m.points.push_back({p,R(r,1,2000000)});p+=R(r,0,2000)+(R(r,0,9)>0);}
 for(int k=0;k<20;++k)h.a(timed("rhythm tempo",[&]{return pulseTime(m,R(r,-1,k<18?12000:1000000000));}));
 RhythmChart ch;ch.lanes=R(r,1,6);std::vector<int64_t> e(ch.lanes,-1);int64_t t=0;int n=c%5?R(r,0,60):2000;for(int k=0;k<n;++k){t+=R(r,0,150000);uint32_t l=r.below(ch.lanes);if(t<=e[l])continue;int64_t end=t+(R(r,0,2)?0:R(r,1,900000));ch.notes.push_back({l,t,end});e[l]=end;}
 h.a(valid(ch));auto s=timed("rhythm begin",[&]{return beginRhythm(ch,R(r,-60000,60000));});h.a(s);if(!s)return;int64_t now=0;uint64_t q=0;
 for(int k=0;k<200;++k){now+=R(r,0,120000);uint32_t l=r.below(ch.lanes+(R(r,0,30)==0));int64_t at=now+(R(r,0,40)==0?-200000:0);
  if(R(r,0,3))h.a(timed("rhythm press",[&]{return rhythmInput(ch,*s,l,l<ch.lanes?!s->held[l]^(R(r,0,30)==0):true,at,q+=(R(r,0,30)>0));}));else h.a(timed("rhythm advance",[&]{return advanceRhythm(ch,*s,at-R(r,0,100000));}));
  if(R(r,0,9)==0){auto b=*s;auto x=ch;int w=R(r,0,12);if(w==0)spoil(r,b.held);if(w==1&&!b.results.empty())b.results[r.below(b.results.size())]=Judgement(R(r,0,5));if(w==2)b.score+=500;if(w==3)b.combo=R(r,0,99);if(w==4)b.maxCombo=uint32_t(-1);if(w==5&&!b.heads.empty())b.heads[r.below(b.heads.size())]=Judgement(R(r,0,5));if(w==6)b.heads.push_back(Judgement::Miss);if(w==7)b.time=R(r,-1000005,-999995);if(w==8&&!x.notes.empty())x.notes[r.below(x.notes.size())].start+=R(r,-300000,300000);if(w==9)x.lanes=R(r,0,40);if(w==10&&!x.notes.empty())x.notes[0].lane=uint32_t(-2);if(w==11&&!b.results.empty()){int i=r.below(b.results.size());b.results[i]=Judgement::Holding;b.heads[i]=Judgement::Good;b.held[x.notes[i].lane]=1;b.score=0;for(auto j:b.results)b.score+=j==Judgement::Perfect?1000:j==Judgement::Good?500:0;}
    h.a(timed("rhythm valid",[&]{return valid(b);}));h.a(valid(x));h.a(compatible(x,b));h.a(rhythmInput(x,b,l,R(r,0,1),now+5,q+1));h.a(b);h.a(advanceRhythm(x,b,now+300000));h.a(b);}
  h.a(*s);}
 printf("rhythm%d %llx\n",c,(unsigned long long)h.v);}
void runs(int c){Random r(c,5);H h;RunConfig g;int L=R(r,2,c%3?6:20);int F=R(r,1,6);uint32_t least=99;for(int i=0;i<F;++i){g.encounters.push_back({R(r,1,c%4?1000000:9),R(r,1,9),uint32_t(R(r,1,6))});least=std::min(least,g.encounters.back().cost);}for(int i=R(r,1,7);i>0;--i)g.rewards.push_back({R(r,1,c%4?1000000:20),R(r,1,9)});g.offerCount=R(r,1,3);
 for(int i=0;i<L;++i){g.widths.push_back(i==0||i==L-1?1:R(r,1,6));g.budgets.push_back(g.widths.back()*least+R(r,0,12)-(R(r,0,60)==0));}
 h.a(valid(g));int bad=c%6==0?R(r,0,30):-1,k=0;auto s=timed("run generate",[&]{return generateRun(g,[&](int64_t n){return k++==bad?int64_t(0):int64_t(r.below(uint32_t(n)))+1;});});h.a(s);if(s){uint64_t q=0;
  for(int i=0;i<150&&s->phase<RunPhase::Completed;++i){int op=R(r,0,3);++q;auto at=s->path.back();
   if(op==0)h.a(timed("run finish",[&]{return finishRunRoom(*s,R(r,0,30)>0,q);}));if(op==1){auto&o=s->rooms[at].offers;auto w=R(r,0,5)?o[r.below(o.size())]:R(r,0,9);h.a(timed("run claim",[&]{return claimRunReward(*s,w,q,[&](int64_t){return R(r,0,5)>0;});}));}
   if(op==2&&!s->edges[at].empty()){auto&o=s->edges[at];auto w=R(r,0,5)?o[r.below(o.size())]:R(r,-1,50);h.a(timed("run travel",[&]{return travelRun(*s,w,q);}));}
   if(op==3){auto b=*s;int w=R(r,0,14);auto&rm=b.rooms[r.below(b.rooms.size())];auto&ed=b.edges[r.below(b.edges.size())];if(w==0)spoil(r,rm.offers);if(w==1)spoil(r,ed);if(w==2)rm.layer=R(r,-1,64);if(w==3)rm.cost=R(r,0,1);if(w==4)rm.encounter=R(r,-1,1);if(w==5)spoil(r,b.path);if(w==6)b.phase=RunPhase(R(r,0,5));if(w==7)b.claims[at]=R(r,0,5);if(w==8&&!b.claims.empty())b.claims.erase(b.claims.begin());if(w==9)b.claims[R(r,0,60)]=1;if(w==10)ed.clear();if(w==11)rm.offers.push_back(rm.offers[0]);if(w==12)b.edges.pop_back();if(w==13)b.path.push_back(R(r,0,50));if(w==14)rm.offers.clear();
     h.a(timed("run valid",[&]{return valid(b);}));h.a(finishRunRoom(b,true,q));h.a(b);h.a(travelRun(b,at+1,q+1));h.a(b);}
   h.a(*s);}}
 for(int i=0;i<10;++i){auto x=g;int w=R(r,0,8);if(w==0)spoil(r,x.widths);if(w==1)spoil(r,x.budgets);if(w==2)x.offerCount=R(r,-1,17);if(w==3)x.encounters.push_back(x.encounters[0]);if(w==4)x.rewards.push_back(x.rewards[0]);if(w==5)x.encounters[0].weight=1000001;if(w==6)x.rewards[0].id=0;if(w==7)x.encounters[0].cost=uint32_t(-1);if(w==8)x.rewards.clear();h.a(valid(x));}
 printf("runs%d %llx\n",c,(unsigned long long)h.v);}
int main(int n,char**v){
#ifndef OLD
 nemi_fdg_on_error([](const char*m){fprintf(stderr,"FLEDGE %s\n",m);});
#endif
 int N=atoi(v[1]);for(int c=0;c<N;++c){turns(c);cards(c);plant(c);rhythm(c);runs(c);}
 for(auto&[k,t]:times)fprintf(stderr,"%s %.4f us\n",k.c_str(),t.ns/t.n/1000);}
