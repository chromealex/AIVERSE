#include <random>
#include <chrono>
#include <cstring>
using namespace NS; using namespace NS::game; using RR=std::mt19937;
static int R(RR& g,int n){return int(g()%unsigned(n));}
static float U(RR& g,float a,float b){return a+(b-a)*float(g()%100000)/100000.f;}
static std::vector<std::pair<size_t,std::string>> gMark;static void mark(std::string& o,std::string m){gMark.push_back({o.size(),std::move(m)});}
struct Out{std::string& o;void f(float v){uint32_t u;std::memcpy(&u,&v,4);o.append((char*)&u,4);}void d(double v){o.append((char*)&v,8);}void i(int64_t v){o.append((char*)&v,8);}void s(const std::string& t){o+=t;o+='|';}};
static std::vector<int>* gPlayed;
namespace NS::audio{SoundId AudioEngine::find(std::string_view n)const{return n.size()>2?-1:n.empty()?-1:n[0]=='s'?n[1]-'0':-1;}
VoiceId AudioEngine::play(SoundId s,const PlayParams& p){gPlayed->push_back(s*1000+p.variant);return 1;}
static SoundDef gSound;const SoundDef* AudioEngine::sound(SoundId s)const{gSound.clips.resize(size_t(s%4));return &gSound;}
void AudioEngine::stop(VoiceId,float){}}
namespace NS::game{int Rules::findType(const std::string& id)const{for(size_t i=0;i<types.size();++i)if(types[i].id==id)return int(i);return -1;}
std::unique_ptr<GameAcoustics> GameAcoustics::make(const Json&,const Rules&){return nullptr;}}
static std::string snd(RR& g){int k=R(g,12);return k==0?"5":k==1?"null":k==2?"\"zzz\"":"\"s"+std::to_string(R(g,10))+"\"";}
static const char* cues[]={"attack","hit","miss","died","spawned","trainStarted","ready","buildPlaced","buildDone","gathered","captured","lost","playerDefeated","victory","defeat","notEnough","notEnoughSupply","noRoom","researched","levelUp","ability","readyToPlace","sold","regionClaimed","wave","lowPower","upgraded","message","underAttack","baseUnderAttack","select","move","attackOrder","buildOrder","click","error","menuClick","topClick","cardClick","ping","rally","huh","notEnough.r0","notEnough.r1","notEnough.x"};
static std::string obj(RR& g,int n,auto key,auto val){std::string s="{";bool f=true;for(int i=R(g,n+1);i>0;--i){std::string k=key();s+=std::string(f?"":",")+"\""+k+"\":"+val(k);f=false;}return s+"}";}
static std::string wid(RR& g){return "w"+std::to_string(R(g,6));}static std::string aid(RR& g){return "a"+std::to_string(R(g,5));}
static std::string weapon(RR& g){static const char* k[]={"attack","hit","end","x"};return R(g,15)==0?"3":obj(g,3,[&]{return std::string(k[R(g,4)]);},[&](auto&){return snd(g);});}
static std::string again(RR& g){static const char* k[]={"sound","sound","count","window","order","cycle"};if(R(g,12)==0)return "\"s1\"";std::string s="{\"sound\":"+snd(g);for(const char* q:{"count","window","order","cycle"})if(R(g,2)){std::string v;if(q[1]=='o')v=R(g,9)==0?"2.5":R(g,9)==0?"\"x\"":std::to_string(R(g,7)+(R(g,3)?1:0));else if(q[0]=='w')v=R(g,9)==0?"-1":R(g,9)==0?"\"x\"":std::to_string(R(g,40)*.1);else if(q[0]=='o')v=R(g,9)==0?"\"odd\"":R(g,2)?"\"random\"":"\"sequential\"";else v=R(g,9)==0?"1":R(g,2)?"true":"false";s+=std::string(",\"")+q+"\":"+v;}return s+"}";}
static std::string file(RR& g){std::string s="{";s+="\"events\":"+(R(g,40)==0?"4":obj(g,30,[&]{return std::string(cues[R(g,45)]);},[&](auto&){return snd(g);}));if(R(g,8))s+=",\"weapons\":"+obj(g,6,[&]{return wid(g);},[&](auto&){return weapon(g);});if(R(g,8))s+=",\"abilities\":"+obj(g,5,[&]{return aid(g);},[&](auto&){return snd(g);});
 if(R(g,8))s+=",\"types\":"+obj(g,7,[&]{return "t"+std::to_string(R(g,7));},[&](auto&){return R(g,60)==0?std::string("1"):obj(g,14,[&]{int k=R(g,12);return std::string(k==0?"constructionLoop":k<3?"repeatSelect":k<5?"weapons":k==5?"abilities":cues[R(g,42)]);},[&](const std::string& k){return k=="repeatSelect"?again(g):k=="weapons"?obj(g,3,[&]{return wid(g);},[&](auto&){return weapon(g);}):k=="abilities"?obj(g,3,[&]{return aid(g);},[&](auto&){return snd(g);}):snd(g);});});return s+"}";}
static Rules* rules(RR& g){Rules& r=*new Rules;for(int i=0;i<2;++i){r.resources.emplace_back();r.resources.back().id="r"+std::to_string(i);}for(int i=0;i<6;++i){r.types.emplace_back();auto& t=r.types.back();t.id="t"+std::to_string(i);t.structure=R(g,2);t.layer=uint8_t(R(g,4));for(int k=R(g,4);k>0;--k){t.weapons.emplace_back();t.weapons.back().id=wid(g);}for(int k=R(g,3);k>0;--k){t.abilities.emplace_back();t.abilities.back().id=aid(g);}}return &r;}
#define CAT2(a,b) a##b
#define CAT(a,b) CAT2(a,b)
void CAT(NAME,_mark)(size_t at){std::string m;for(auto& q:gMark)if(q.first<=at)m=q.second+" +"+std::to_string(at-q.first);puts(m.c_str());}
double NAME(unsigned seed,std::string& to,int time){gMark.clear();RR g(seed);Out o{to};std::vector<int> played;gPlayed=&played;Rules* r=rules(g);auto& a=*new GameAudio;auto* e=(audio::AudioEngine*)calloc(1,sizeof(audio::AudioEngine)+64);Json j=Json::parse(file(g));std::string err;
 if(time==1){auto b=std::chrono::steady_clock::now();for(int i=0;i<200;++i)a.init(*e,*r,j,&err);return std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-b).count()/200;}
 const bool ok=a.init(*e,*r,j,&err);o.i(ok);o.s(err);for(auto& w:a.warnings())o.s(w);if(!ok)return 0;table(o,a);
 if(time==2){int s=0;auto b=std::chrono::steady_clock::now();for(int i=0;i<100000;++i)s+=oldAnswer(a,1+i%24,i%7,i%6,i%5,i%3,i&1,1,i%3).sound;o.i(s);return std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-b).count()/100000;}
 for(int i=0;i<300;++i){int t=R(g,28);if(t==26)t=103;if(t==27)t=115;const int viewer=R(g,3),player=R(g,3);const int64_t v=R(g,9)==0?255:R(g,9)==0?254:R(g,9)-1;const int ka=R(g,7)-1,kb=R(g,7)-1,la=R(g,6)-1;mark(to,"event "+std::to_string(t)+" value "+std::to_string(v)+" kind "+std::to_string(ka)+" by "+std::to_string(kb)+" last "+std::to_string(la)+" viewer "+std::to_string(viewer)+" player "+std::to_string(player));auto s=oldAnswer(a,t,v,ka,kb,la,viewer&&player==viewer,viewer,player);o.i(s.sound);if(s.sound>=0){o.i(s.at);o.i(s.world);}}
 for(int i=0;i<50;++i){mark(to,"plain");a.play(NS::game::Cue(R(g,41)));a.onMissingResource(R(g,5)-1);float t[3]={U(g,-9,9),U(g,0,3),U(g,-9,9)},y[3]={U(g,-9,9),U(g,0,90),U(g,-9,9)};if(R(g,9)==0)std::copy(t,t+3,y);auto p=GameAudio::cameraListener(t,y,U(g,0,40));for(float x:p.pos)o.f(x);for(float x:p.forward)o.f(x);o.f(p.hearing);}
 for(int i:played)o.i(i);return 0;}
