#include "engine/ui/TouchControls.h"
#include "engine/ui/RaceHud.h"
#include "engine/fledge/generated/nemi_fdg.h"
#include <random>
#include <cstdio>
#include <cstring>
#include <chrono>
using namespace nemi;using platform::EventType;
std::mt19937 r;int k(int a,int b){return a+int(r()%unsigned(b-a+1));}bool one(int n){return k(1,n)==1;}float f(float a,float b){return a+(b-a)*float(r()%10001)/10000.f;}
template<class T>T arr(void*p,size_t n){T a;std::memset(&a,0,sizeof a);a.ptr=(decltype(a.ptr))p;a.len=int64_t(n);return a;}
int main(int c,char**v){int from=atoi(v[1]),to=atoi(v[2]);long n=0,acts=0,texts=0;i18n::Localization lang;
 const char*tab="{\"race\":{\"place\":\"Place {place}/{racers}\",\"lap\":\"Lap {lap} of {laps}\",\"row\":\"{place}. car {slot}\",\"go\":\"GO!\",\"wrongWay\":\"Wrong way\",\"won\":\"You won\",\"result\":\"{place} of {racers}\"}}";
 lang.t={{"race.place","Place {place}/{racers}"},{"race.lap","Lap {lap} of {laps}"},{"race.row","{place}. car {slot}"},{"race.go","GO!"},{"race.wrongWay","Wrong way"},{"race.won","You won"},{"race.result","{place} of {racers}"}};
 for(int seed=from;seed<to;++seed){r.seed(unsigned(seed));auto*mem=nemi_fdg_memory_new(0);auto*was=nemi_fdg_memory_use(mem);auto play=nemi_fdg_tc_play();ui::TouchControls t;platform::InputFlowAdapter in;lib::gameplay::inputflow::InputFlow flow;render::FlatDraw d;AX[0]=AX[1]=0;
  std::vector<float>x(300),out(4000);std::string text;auto go=[&](int op,long a,bool tail){int got=play.fn(play.ctx,op,a,arr<fl_arr_f32>(x.data(),x.size()),{text.data(),int64_t(text.size())},arr<fl_arr_f32>(out.data(),out.size()));
    if(tail)for(float q:{t.scale(),t.stickTop(),t.topRowLeft(),float(t.active()),AX[0],AX[1]})L.push_back(q);n+=long(L.size());bool bad=got!=int(L.size())||nemi_fdg_error();for(size_t i=0;!bad&&i<L.size();++i)if(L[i]!=out[i]&&!(std::isnan(L[i])&&std::isnan(out[i])))bad=true;
    if(bad){printf("seed %d op %d: %d %zu %s\n",seed,op,got,L.size(),nemi_fdg_error());for(size_t i=0;i<L.size()&&int(i)<got;++i)if(L[i]!=out[i])printf("  %zu: %.9g %.9g\n",i,L[i],out[i]);exit(1);}L.clear();};
  auto screen=[&]{x[0]=f(200,2000);x[1]=f(200,1500);for(int i=2;i<6;++i)x[i]=one(2)?0:f(0,60);x[6]=one(4)?0:1;for(int i=0;i<7;++i)platform::S[i]=x[i];go(0,0,true);};screen();
  auto buttons=[&]{std::vector<ui::TouchControlButton>b;int m=k(0,9);x[0]=one(3);x[1]=float(m);static const std::string w="abcdefghijklmnopqrstuvwxyz";text=w;for(int i=0;i<m;++i){float*q=&x[size_t(2+i*9)];q[0]=float(k(1,20));q[1]=float(k(0,2))/2;q[2]=float(k(0,2))/2;q[3]=f(-300,300);q[4]=f(-300,300);q[5]=f(10,60);int g=k(0,7);q[6]=float(g);q[7]=one(4)?(one(2)?1.f:-1.f):0.f;b.push_back({.action=w.substr(0,size_t(q[0])),.label=w.substr(0,size_t(q[0])),.anchorX=q[1],.anchorY=q[2],.x=q[3],.y=q[4],.radius=q[5],.toggle=bool(g&1),.look=bool(g&2),.throttle=q[7],.plain=bool(g&4)});}t.setButtons(b,x[0]!=0,in);go(3,0,true);};
  buttons();
  for(int step=0;step<200;++step)switch(k(0,20)){case 0:if(one(5))screen();break;case 1:if(one(4))buttons();break;case 2:{const char*s[]={"{\"show\":\"always\",\"scale\":1.4}","{\"show\":\"never\"}","{}","{\"scale\":9,\"lookSpeed\":0.01}","{\"show\":\"auto\",\"scale\":0.6,\"lookSpeed\":7.5}","{\"scale\":\"x\",\"show\":3}"};if(!one(3))break;text=s[k(0,5)];t.configure(Json::parse(text));go(4,0,true);break;}
   case 3:if(one(5)){t.cancel(in);go(6,0,true);}break;case 4:case 5:t.draw(d);go(5,0,true);break;
   case 6:case 7:case 8:case 9:case 10:{x[0]=f(0,.1f);t.apply(flow,in,x[0]);acts+=long(L.size());go(2,0,true);break;}
   default:{platform::Event e;int kinds[]={0,1,2,2,7,7,7,8,8,8,8,9,9,10,4,3,13};int q=kinds[k(0,16)];e.type=EventType(q);e.x=f(0,platform::S[0]);e.y=f(0,platform::S[1]);e.button=one(4)?1:0;e.touchId=k(0,4);x[0]=float(q);x[1]=e.x;x[2]=e.y;x[3]=float(e.button);L.push_back(t.event(e));go(1,e.touchId,true);}}
  text=tab;go(7,0,false);for(int i=0;i<60;++i){lib::mechanics::RaceView u;u.enabled=true;d.w=x[0]=f(300,2000);d.h=x[1]=f(200,1200);int m=k(0,12);x[2]=float(m);u.phase=uint8_t(x[3]=float(k(0,2)));u.racer=int64_t(x[4]=float(k(0,6)));u.winner=int64_t(x[5]=float(k(0,6)));u.place=uint16_t(x[6]=float(k(0,8)));u.racers=uint16_t(x[7]=float(k(1,12)));u.lap=uint16_t(x[8]=float(k(0,3)));u.laps=uint16_t(x[9]=float(k(1,5)));u.checkpoint=uint16_t(x[10]=float(k(0,1)));u.countdownTicks=uint32_t(x[11]=float(one(2)?0:k(0,200)));u.wrongWay=x[12]=float(one(3));u.finished=x[13]=float(one(3));int rate=k(0,60);x[14]=float(rate);platform::Insets s;s.left=x[15]=one(2)?0:f(0,50);s.top=x[16]=one(2)?0:f(0,50);s.right=x[17]=one(2)?0:f(0,50);float low=x[18]=one(2)?0:f(0,900);for(int j=0;j<m;++j){int id=k(0,9);x[size_t(20+j)]=float(id);u.order.push_back(id);}unsigned tick=r()%100000;
    ui::drawRaceHud(d,lang,u,tick,uint32_t(rate),s,low);texts+=long(L.size());go(8,tick,false);}
  nemi_fdg_memory_use(was);nemi_fdg_memory_free(mem);}
 printf("ok %ld numbers, %ld of what they do, %ld of races\n",n,acts,texts);}
