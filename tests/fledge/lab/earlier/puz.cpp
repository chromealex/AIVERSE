#ifdef OLD
#include "nemilib/bots/PuzzleBot.h"
#include "nemilib/strategy/PuzzleMachine.h"
#else
#include "engine/fledge/Puzzles.h"
#endif
#include <chrono>
#include <cstdio>
#include <functional>
#include <map>
#include <algorithm>
using namespace nemi; using namespace nemi::lib; using namespace nemi::lib::mechanics; using namespace nemi::lib::bots;
static uint64_t H; static void h(int64_t v){H=(H^uint64_t(v))*1099511628211ull;H^=H>>29;}
template<class T> static void hv(const std::vector<T>& v){h(v.size());for(auto x:v)h(int64_t(x));}
static uint64_t S=88172645463325252ull; static uint32_t rnd(uint32_t n){S^=S<<13;S^=S>>7;S^=S<<17;return uint32_t((S>>20)%n);}
static std::map<std::string,std::pair<double,long>> T;
template<class F> static auto tm(const char* n,F f){auto a=std::chrono::steady_clock::now();auto r=f();auto& t=T[n];t.first+=std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-a).count();++t.second;return r;}
static void rng(const Random& r){h(int64_t(r.state()));}
static void st(const Match3State& s){for(auto&t:s.tiles){h(t.color);h(int(t.special));}hv(s.collected);h(s.score);h(s.moves);h(s.lastMove);h(s.shuffles);h(s.maxChain);h(int(s.status));}
static bool V=false; static int CASE=0;
static void end(const char* n){printf("%s %d %016llx\n",n,CASE,(unsigned long long)H);H=14695981039346656037ull;}
int main(int c,char** v){ int N=c>1?atoi(v[1]):60; H=14695981039346656037ull;
 for(CASE=0;CASE<N;++CASE){
  S=88172645463325252ull+uint64_t(CASE)*7919*104729; for(int i=0;i<5;++i)rnd(9);
  PuzzleBotSkill sk{uint64_t(200+rnd(3000)),int64_t(rnd(4)==0?1000:rnd(500)),rnd(2)?Match3HintMode::Best:Match3HintMode::First};
  { // match3
   Match3Level l; auto& r=l.rules; r.width=3+rnd(8);r.height=3+rnd(8);r.colors=uint8_t(3+rnd(6));
   if(rnd(2)){r.holes.assign(size_t(r.width*r.height),0);for(int k=rnd(6);k>0;--k)r.holes[rnd(r.holes.size())]=1;}
   for(int k=rnd(5);k>0;--k)r.specials.push_back({Match3Shape(1+rnd(3)),Match3Special(1+rnd(4)),rnd(2)==0});
   r.colorBombSwap=rnd(3)!=0;r.tileScore=rnd(50);r.shuffleAttempts=rnd(20);r.autoShuffle=rnd(5)!=0;
   l.goals.moveLimit=10+rnd(30);l.goals.targetScore=rnd(2)?rnd(20000):0;for(int k=1;k<=r.colors;++k)if(rnd(3)==0)l.goals.collect.push_back({uint8_t(k),rnd(40)});
   h(valid(l));Random g(CASE,7);auto s=tm("match3 begin",[&]{return match3Begin(l,g);});h(bool(s));rng(g);
   if(s){st(*s);for(int m=0;m<30;++m){
     auto mv=tm("match3 moves",[&]{return match3Moves(r,s->tiles);});for(auto [a,b]:mv){h(a);h(b);}
     auto q=s->tiles;for(int k=0;k<8;++k)q[rnd(q.size())].color=uint8_t(1+rnd(3));for(size_t i=0;i<q.size();++i)if(!r.holes.empty()&&r.holes[i])q[i]={kMatch3Blocked,Match3Special::None};
     for(auto&gr:tm("match3 groups",[&]{return match3Groups(r,q);})){h(gr.color);hv(gr.cells);h(int(gr.shape));h(gr.horizontal);h(gr.crossing);}
     auto hi=tm("match3 hint",[&]{return match3Hint(l,*s,sk.match3);});h(hi?hi->first*1000+hi->second:-1);
     auto w=tm("match3 bot",[&]{return puzzleBotMatch3(l,*s,sk,g);});rng(g);if(!w)break;h(w->from);h(w->to);
     Match3Swap odd{uint32_t(rnd(3)),int32_t(rnd(90))-5,int32_t(rnd(90))-5};auto o=match3Apply(l,*s,odd,g);h(bool(o));
     auto rep=tm("match3 play",[&]{return match3Apply(l,*s,*w,g);});h(bool(rep));if(rep){h(rep->chains);h(rep->cleared);h(rep->score);h(rep->shuffled);h(int(rep->status));for(auto [a,b]:rep->created){h(a);h(int(b));}}
     st(*s);rng(g);h(match3GoalsMet(l.goals,*s));h(match3Compatible(r,*s));}
    auto t=s->tiles;h(match3Shuffle(r,t,g));for(auto&x:t){h(x.color);h(int(x.special));}rng(g);}
   end("match3");
  }
  { PuzzleFloodLevel l;l.width=1+rnd(7);l.height=1+rnd(7);l.colors=uint8_t(2+rnd(5));for(int i=0;i<l.width*l.height;++i)l.cells.push_back(uint8_t(1+rnd(l.colors)));l.origin=rnd(l.cells.size());l.moveLimit=1+rnd(20);
   auto s=puzzleFloodBegin(l);Random g(CASE,3);hv(puzzleFloodRegion(l,l.cells));
   auto sol=tm("flood solve",[&]{return puzzleFloodSolve(l,s,{sk.budget,0});});h(int(sol.status));hv(sol.colors);h(sol.nodes);
   for(int m=0;m<20;++m){auto p=tm("flood bot",[&]{return puzzleBotFlood(l,s,sk,g);});rng(g);if(!p)break;h(p->color);auto a=tm("flood play",[&]{return puzzleFloodApply(l,s,*p);});h(a?int(*a):-1);hv(s.cells);h(s.moves);h(int(s.status));h(puzzleFloodCompatible(l,s));}
   end("flood");}
  { PuzzlePipeLevel l;l.width=1+rnd(5);l.height=1+rnd(5);l.noLeaks=rnd(2);int n=l.width*l.height;
   // build a consistent net, then turn
   l.masks.assign(n,0);l.flags.assign(n,1);for(int i=0;i<n;++i){if(i%l.width+1<l.width&&rnd(3)){l.masks[i]|=2;l.masks[i+1]|=1;}if(i+l.width<n&&rnd(3)){l.masks[i]|=8;l.masks[i+l.width]|=4;}}
   for(auto&m:l.masks)m=puzzlePipeTurn(m,rnd(4));l.flags[rnd(n)]|=2;l.flags[rnd(n)]|=4;if(rnd(3)==0)l.flags[rnd(n)]&=6;
   Random g(CASE,3);auto s=puzzlePipeBegin(l);h(s.solved);hv(puzzlePipeReach(l,s.rotation));
   auto sol=tm("pipes solve",[&]{return puzzlePipeSolve(l,{sk.budget*4,0});});h(int(sol.status));hv(sol.rotation);h(sol.nodes);
   for(int m=0;m<20;++m){auto p=tm("pipes bot",[&]{return puzzleBotPipes(l,s,sk,g);});rng(g);if(!p)break;h(p->cell);h(p->turns);h(tm("pipes play",[&]{return puzzlePipeApply(l,s,*p);}));hv(s.rotation);h(s.moves);h(s.solved);h(puzzlePipeCompatible(l,s));}
   end("pipes");}
  { int w=2+rnd(3),e=2+rnd(3);Random g(CASE,3);auto t=puzzleTilesShuffle(w,e,g);hv(t);rng(g);auto s=*puzzleTilesBegin(w,e,t);
   if(w*e>9){for(int i=0;i<w*e;++i)s.tiles[i]=uint16_t((i+1)%(w*e));for(int k=0;k<60;++k){int b=int(std::find(s.tiles.begin(),s.tiles.end(),0)-s.tiles.begin());int d=rnd(4);int x=b%w+(d==0?-1:d==1),y=b/w+(d==2?-1:d==3);if(x>=0&&y>=0&&x<w&&y<e)std::swap(s.tiles[b],s.tiles[y*w+x]);}}
   auto sol=tm("tiles solve",[&]{return puzzleTilesSolve(s,{sk.budget*20,0});});h(int(sol.status));hv(sol.cells);h(sol.nodes);
   auto un=t;std::swap(un[0],un[1]);h(puzzleTilesSolvable(w,e,un));
   for(int m=0;m<20;++m){auto p=tm("tiles bot",[&]{return puzzleBotTiles(s,sk,g);});rng(g);if(!p)break;h(p->cell);h(tm("tiles play",[&]{return puzzleTilesApply(s,*p);}));hv(s.tiles);h(s.moves);h(s.solved);}
   end("tiles");}
  { PuzzleBlocksLevel l;l.width=2+rnd(4);l.height=2+rnd(4);l.walls.assign(l.width*l.height,0);if(rnd(2))l.walls[rnd(l.walls.size())]=1;auto o=l.walls;
   for(int k=0;k<12;++k){int bw=1+rnd(2),bh=1+rnd(2),x=rnd(l.width),y=rnd(l.height);bool ok=x+bw<=l.width&&y+bh<=l.height;for(int j=0;ok&&j<bh;++j)for(int i=0;i<bw;++i)if(o[(y+j)*l.width+x+i])ok=false;if(!ok||l.blocks.size()>5)continue;for(int j=0;j<bh;++j)for(int i=0;i<bw;++i)o[(y+j)*l.width+x+i]=1;l.blocks.push_back({bw,bh,rnd(4)!=0});l.start.push_back(y*l.width+x);}
   l.goal=rnd(l.walls.size());if(!l.blocks.empty())l.target=rnd(l.blocks.size());h(valid(l));Random g(CASE,3);auto s=puzzleBlocksBegin(l);
   auto sol=tm("blocks solve",[&]{return puzzleBlocksSolve(l,s.positions,{sk.budget,0});});h(int(sol.status));for(auto [a,b]:sol.moves){h(a);h(b);}h(sol.nodes);
   for(int m=0;m<10;++m){auto p=tm("blocks bot",[&]{return puzzleBotBlocks(l,s,sk,g);});rng(g);if(!p)break;h(p->block);h(p->direction);h(tm("blocks play",[&]{return puzzleBlocksApply(l,s,*p);}));hv(s.positions);h(s.moves);h(s.solved);}
   end("blocks");}
  { PuzzlePackLevel l;l.width=2+rnd(5);l.height=2+rnd(4);l.target.assign(l.width*l.height,1);std::vector<int> own(l.target.size(),0);int id=0;
   for(size_t c=0;c<own.size();++c)if(!own[c]){++id;std::vector<int> cs{int(c)};own[c]=id;for(int k=rnd(5);k>0;--k){int f=cs[rnd(cs.size())];int d=rnd(4);int x=f%l.width+(d==0?-1:d==1),y=f/l.width+(d==2?-1:d==3);if(x<0||y<0||x>=l.width||y>=l.height||own[y*l.width+x])continue;own[y*l.width+x]=id;cs.push_back(y*l.width+x);}
     PuzzlePieceDef p;int mx=99,my=99;for(int q:cs){mx=std::min(mx,q%l.width);my=std::min(my,q/l.width);}for(int q:cs)p.cells.push_back({q%l.width-mx,q/l.width-my});p.rotate=rnd(4);p.flip=rnd(2);l.pieces.push_back(p);}
   if(rnd(4)==0){l.useAll=false;l.pieces.push_back({{{0,0}},true,false});}
   h(valid(l));for(auto&p:l.pieces)for(auto&f:puzzlePieceOrientations(p)){h(f.size());for(auto&q:f){h(q[0]);h(q[1]);}}
   for(uint32_t lim:{1u,2u,50u}){auto sol=tm("pack solve",[&]{return puzzlePackSolve(l,{},lim,{sk.budget,0});});h(int(sol.status));h(sol.count);h(sol.nodes);for(auto&p:sol.placements){h(p.piece);h(p.orientation);h(p.x);h(p.y);}}
   Random g(CASE,3);PuzzlePackState s;for(int m=0;m<20;++m){auto p=tm("pack bot",[&]{return puzzleBotPack(l,s,sk,g);});rng(g);if(!p)break;h(int(p->action));h(p->placement.piece);h(p->placement.orientation);h(p->placement.x);h(p->placement.y);h(tm("pack play",[&]{return puzzlePackApply(l,s,*p);}));h(s.placed.size());h(s.moves);h(s.solved);}
   end("pack");}
  { std::optional<PuzzleCsp> p;int kind=rnd(3);
   if(kind==0){int bw=2+rnd(2),bh=2+rnd(2),n=bw*bh;std::vector<int8_t> gv(n*n,0);std::vector<int> pm(n);for(int i=0;i<n;++i)pm[i]=i+1;for(int i=n;i>1;--i)std::swap(pm[i-1],pm[rnd(i)]);int keep=45+rnd(30);
     for(int y=0;y<n;++y)for(int x=0;x<n;++x)if(int(rnd(100))<keep)gv[y*n+x]=int8_t(pm[((y%bh)*bw+y/bh+x)%n]);if(rnd(8)==0)gv[rnd(gv.size())]=int8_t(1+rnd(n));p=puzzleSudokuCsp(bw,bh,gv);}
   else if(kind==1){int w=2+rnd(9),e=2+rnd(9);std::vector<uint8_t> pic(w*e);for(auto&x:pic)x=rnd(5)<3;auto runs=[&](int a,int n,int st){std::vector<int32_t> o;int k=0;for(int i=0;i<n;++i){if(pic[a+i*st])++k;else if(k){o.push_back(k);k=0;}}if(k)o.push_back(k);return o;};
     std::vector<std::vector<int32_t>> R,C;for(int y=0;y<e;++y)R.push_back(runs(y*w,w,1));for(int x=0;x<w;++x)C.push_back(runs(x,e,w));p=puzzleNonogramCsp(R,C);}
   else {PuzzleCsp q;q.width=2+rnd(4);q.height=2+rnd(3);int n=q.width*q.height;q.domains.assign(n,0);for(auto&d:q.domains)d=(2u<<(2+rnd(4)))-1;for(int k=2+rnd(5);k>0;--k){PuzzleConstraint cc;cc.kind=PuzzleConstraintKind(rnd(4));for(int i=0;i<n;++i)if(rnd(2))cc.cells.push_back(i);cc.value=cc.kind==PuzzleConstraintKind::Sum?rnd(20):rnd(4);cc.count=rnd(4);if(cc.kind==PuzzleConstraintKind::Runs)cc.runs={1,int(1+rnd(2))};q.constraints.push_back(cc);}p=q;}
   h(bool(p));if(p){h(valid(*p));h(p->domains.size());h(p->constraints.size());for(auto&x:p->constraints){h(int(x.kind));hv(x.cells);hv(x.runs);h(x.value);h(x.count);}
   for(uint32_t lim:{1u,2u}){auto sol=tm("rules solve",[&]{return puzzleCspSolve(*p,{},lim,{sk.budget*4,0});});h(int(sol.status));h(sol.count);h(sol.nodes);hv(sol.values);}
   Random g(CASE,3);auto s=puzzleCspBegin(*p);hv(s.values);h(s.solved);if(valid(*p))for(int m=0;m<30;++m){auto a=tm("rules bot",[&]{return puzzleBotCsp(*p,s,sk,g);});rng(g);if(!a)break;h(a->cell);h(a->value);h(tm("rules play",[&]{return puzzleCspApply(*p,s,*a);}));hv(s.values);h(s.solved);hv(puzzleCspViolations(*p,s.values));}}
   end("rules");}
  { PuzzleSokobanLevel l;auto&b=l.board;b.width=5+rnd(4);b.height=5+rnd(3);b.walls.assign(b.width*b.height,0);for(int y=0;y<b.height;++y)for(int x=0;x<b.width;++x)if(!x||!y||x==b.width-1||y==b.height-1||rnd(9)==0)b.walls[y*b.width+x]=1;
   std::vector<int32_t> fr;for(size_t i=0;i<b.walls.size();++i)if(!b.walls[i])fr.push_back(i);int k=1+rnd(3);auto pick=[&]{int i=rnd(fr.size());int c=fr[i];return c;};
   while(int(b.goals.size())<k){int c=pick();if(std::find(b.goals.begin(),b.goals.end(),c)==b.goals.end())b.goals.push_back(c);}while(int(l.start.boxes.size())<k){int c=pick();if(std::find(l.start.boxes.begin(),l.start.boxes.end(),c)==l.start.boxes.end())l.start.boxes.push_back(c);}std::sort(l.start.boxes.begin(),l.start.boxes.end());
   do l.start.player=pick();while(std::binary_search(l.start.boxes.begin(),l.start.boxes.end(),l.start.player));l.undoCapacity=3+rnd(10);h(valid(l));hv(strategy::pushDeadCells(b));h(strategy::pushDeadlocked(b,l.start));
   auto a=tm("boxes solve",[&]{return puzzleSokobanSolve(l,l.start,{sk.budget*4,0});});h(int(a.status));hv(a.directions);h(a.nodes);
   auto w=tm("boxes wide",[&]{return strategy::solvePush(b,l.start,sk.budget*4);});h(int(w.status));hv(w.moves);h(w.expanded);
   Random g(CASE,3);auto s=puzzleSokobanBegin(l);for(int m=0;m<30;++m){auto p=tm("boxes bot",[&]{return puzzleBotSokoban(l,s,sk,g);});rng(g);if(!p)break;h(int(p->action));h(p->direction);if(rnd(6)==0){p->action=PuzzleSokobanAction(rnd(3));}h(tm("boxes play",[&]{return puzzleSokobanApply(l,s,*p);}));hv(s.history.current.boxes);h(s.history.current.player);h(s.pushes);h(s.undos);h(s.moves);h(s.solved);h(s.history.past.size());h(s.history.future.size());}
   end("boxes");}
  { strategy::PuzzleProgram p;int n=4+rnd(20);p.memoryWords=1+rnd(16);for(int i=0;i<n;++i){auto op=strategy::PuzzleOp(rnd(14));if(op==strategy::PuzzleOp::Halt&&rnd(4))op=strategy::PuzzleOp::Add;int im=op==strategy::PuzzleOp::Jump||op==strategy::PuzzleOp::JumpZero?rnd(n):rnd(8)?rnd(12):int(rnd(2000000000));p.code.push_back({op,uint8_t(rnd(8)),uint8_t(rnd(8)),im});}
   auto s=strategy::beginMachine(p);std::vector<int32_t> in;for(int i=0;i<6;++i)in.push_back(rnd(9)-4);for(int i=0;i<12;++i){if(i%3==0)h(strategy::machineInput(s,in));uint32_t bud=1+rnd(400);h(int(tm("machine",[&]{return strategy::runMachine(p,s,bud);})));h(s.pc);h(s.steps);h(s.inputCursor);h(int(s.fault));h(s.halted);hv(s.memory);hv(s.output);for(auto x:s.registers)h(x);}
   end("machine");}
 }
 for(auto&[n,t]:T)fprintf(stderr,"%s %.3f %ld\n",n.c_str(),t.first/t.second,t.second);
}
