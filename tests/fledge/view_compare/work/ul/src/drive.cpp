#include <RmlUi/Core.h>
#include <random>
#include <array>
#include <fstream>
#include <sstream>
#include <sys/wait.h>
#include <unistd.h>
#include "engine/ui/UiInternal.h"
#include "engine/ui/UiLayer.h"
#include "engine/ui/UiScreenReader.h"
using namespace nemi;using platform::EventType;
std::string LOG;extern long g_ticks;extern float g_scale;extern bool g_typing;
std::mt19937 r;int k(int a,int b){return a+int(r()%unsigned(b-a+1));}bool one(int n){return k(1,n)==1;}
std::string item(int deep);
std::string more(int n,int deep){std::string s;while(n-->0)s+=item(deep);return s;}
int ids=0;
std::string sized(){std::string s="width:"+std::to_string(k(6,30)*10)+"px;height:"+std::to_string(k(4,26)*10)+"px;";return s;}
std::string item(int deep){std::string id=" id='e"+std::to_string(ids++)+"'";int c=k(0,deep>3?9:15);switch(c){case 0:return "<input type='text' value='abc'"+id+"/>";case 1:{const char*q[]={"password","search","email","number","checkbox","radio","range","submit"};return std::string("<input type='")+q[k(0,7)]+"' value='5'"+id+"/>";}case 2:return "<textarea"+id+">one two three four</textarea>";case 3:return "<select"+id+"><option value='a'>aa</option><option value='b'>bb</option></select>";case 4:case 5:case 6:return "<button"+id+">press me</button>";case 7:return "<p"+id+">text that is not so short at all</p>";case 8:return "<div style='drag:drag;width:60px;height:40px;'"+id+">pull</div>";case 9:return "<div style='width:"+std::to_string(k(10,90)*10)+"px;height:"+std::to_string(k(3,60)*10)+"px;'"+id+"></div>";
 case 10:case 11:return "<div class='y' style='"+sized()+"'"+id+">"+more(k(3,10),deep+1)+"</div>";case 12:return "<div class='x' style='"+sized()+"'"+id+">"+more(k(1,4),deep+1)+"</div>";case 13:return "<div class='xy' style='"+sized()+"'"+id+">"+more(k(2,8),deep+1)+"</div>";case 14:return "<div class='h' style='"+sized()+"'"+id+">"+more(k(2,5),deep+1)+"</div>";default:return "<div"+id+">"+more(k(1,4),deep+1)+"</div>";}}
std::string doc(){return "<rml><head><style>body{width:640px;height:480px;font-size:16px;font-family:x;} div,p,button{display:block;} button,input,select,textarea{tab-index:auto;focus:auto;} input,select,textarea{width:120px;height:24px;} button{height:44px;} .y{overflow-y:auto;overflow-x:hidden;} .x{overflow-x:scroll;overflow-y:hidden;} .xy{overflow:auto;} .h{overflow:hidden;} scrollbarvertical{width:10px;} scrollbarhorizontal{height:10px;} sliderbar{min-height:10px;min-width:10px;}</style></head><body style='"+std::string(one(2)?"":"height:300px;")+"'>"+more(k(2,7),0)+"</body></rml>";}
std::string name(Rml::Element*e){if(!e)return "-";std::string s;for(int i=0;e&&i<3;++i,e=e->GetParentNode())s+=e->GetTagName()+"#"+e->GetId()+"."+e->GetClassNames()+"<";return s;}
struct Ear:Rml::EventListener{long taps=0;void ProcessEvent(Rml::Event&e)override{++taps;LOG+=e.GetType()+" "+name(e.GetTargetElement())+(e.GetType()=="textinput"?e.GetParameter<Rml::String>("text",""):e.GetType()=="keydown"?std::to_string(e.GetParameter<int>("key_identifier",0))+"/"+std::to_string(e.GetParameter<int>("shift_key",0))+std::to_string(e.GetParameter<int>("ctrl_key",0))+std::to_string(e.GetParameter<int>("alt_key",0))+std::to_string(e.GetParameter<int>("meta_key",0)):"")+"\n";}}ear;
void offsets(Rml::Element*e){if(e->GetScrollLeft()||e->GetScrollTop()){char z[80];snprintf(z,80,"@%s %.3f %.3f\n",e->GetId().c_str(),e->GetScrollLeft(),e->GetScrollTop());LOG+=z;}for(int i=0;i<e->GetNumChildren();++i)offsets(e->GetChild(i));}
struct Dev{alignas(64)char x[4096];}dev;
int main(int c,char**v){int from=atoi(v[1]),to=atoi(v[2]);bool mem=c>3;long panned=0,kbs=0,fields=0,taps=0;int crashes=0;
 for(int seed=from;seed<to;++seed){if(!mem){fflush(stdout);if(int p=fork()){int q=0;waitpid(p,&q,0);if(q)printf("\nend %d of %d\n",q,seed),++crashes;continue;}}r.seed(unsigned(seed));ids=0;LOG="== "+std::to_string(seed)+"\n";g_scale=one(2)?1.f:one(2)?2.f:1.5f;g_typing=false;
  ui::UiLayer u;bool spoiled=one(8),none=one(12);u.init(reinterpret_cast<gfx::Device&>(dev),"no",[&](const std::string&p,std::string&o){std::string q=p;if(q.rfind("engine/ui/",0)==0)q=q.substr(10);else return false;std::ifstream f("@REPO@/engine/assets/ui/"+q);if(!f)return false;std::stringstream s;s<<f.rdbuf();o=s.str();if(q=="keyboard.json"){if(none)return false;if(spoiled)o.resize(size_t(k(0,int(o.size()))));}return true;});
  auto*x=u.context();for(auto t:{"click","mousedown","mouseup","mousescroll","keydown","keyup","textinput","change","focus","blur","dragstart"})x->AddEventListener(t,&ear);
  if(one(4))u.setOnScreenKeyboard(one(2)?ui::UiLayer::OnScreenKeyboard::Never:ui::UiLayer::OnScreenKeyboard::Always);std::vector<Rml::ElementDocument*>ds;
  auto add=[&]{if(auto*d=x->LoadDocumentFromMemory(doc(),"d"+std::to_string(ds.size()))){ds.push_back(d);d->Show(Rml::ModalFlag::None,Rml::FocusFlag::None);}};add();u.update();
  auto send=[&](EventType t,float X,float Y,int64_t w,uint32_t mods=0){platform::Event e;e.type=t;e.x=X;e.y=Y;e.mods=decltype(e.mods)(mods);if(t<=EventType::MouseUp)e.button=int(w);else if(t==EventType::KeyDown||t==EventType::KeyUp)e.key=platform::Key(w);else if(t==EventType::Char)e.codepoint=uint32_t(w);else e.touchId=w;if(t==EventType::MouseWheel){e.wheelX=X;e.wheelY=Y;}bool b=u.handleEvent(e);LOG+="E"+std::to_string(int(t))+(b?" taken\n":" free\n");};
  float fx=0,fy=0;bool down=false;auto spot=[&]{ // of an element, often a field
    auto*e=static_cast<Rml::Element*>(ds.empty()?nullptr:ds[size_t(k(0,int(ds.size())-1))]);if(e&&one(3)){Rml::ElementList l;e->GetElementsByTagName(l,std::array{"input","textarea","button"}[size_t(k(0,2))]);if(!l.empty())e=l[size_t(k(0,int(l.size())-1))];}else e=nullptr;
    if(x->GetNumDocuments()>0&&u.keyboardVisible()&&one(2)){for(int i=0;i<x->GetNumDocuments();++i)if(auto*q=x->GetDocument(i)->GetElementById("kb")){Rml::ElementList l;q->QuerySelectorAll(l,".key");if(!l.empty())e=l[size_t(k(0,int(l.size())-1))];}}
    if(e){auto p=e->GetAbsoluteOffset();fx=(p.x+e->GetClientWidth()/2)/g_scale;fy=(p.y+e->GetClientHeight()/2)/g_scale;}else{fx=float(k(0,639));fy=float(k(0,479));}};
  for(int step=0;step<(mem?200000:150);++step){if(mem){LOG.clear();if(step%50000==0){long a=0,b=0;FILE*f=fopen("/proc/self/statm","r");fscanf(f,"%ld %ld",&a,&b);fclose(f);printf("%d: %ld KB\n",step,b*4);}}
   switch(k(0,mem?17:23)){case 0:case 1:spot();send(EventType::TouchBegin,fx,fy,1);if(one(2)){send(EventType::TouchEnd,fx,fy,1);}else down=true;break;
    case 2:case 3:case 4:case 5:{if(!down){spot();send(EventType::TouchBegin,fx,fy,1);down=true;}float dx=one(3)?float(k(-30,30)):0,dy=float(k(-40,40));for(int i=k(1,9);i>0;--i){fx+=dx;fy+=dy;send(EventType::TouchMove,fx,fy,1);if(!one(5))g_ticks+=k(1,2);if(one(2))u.update();}if(!one(3)){send(one(9)?EventType::TouchCancel:EventType::TouchEnd,fx,fy,1);down=false;}break;}
    case 6:send(one(2)?EventType::TouchBegin:EventType::TouchEnd,float(k(0,639)),float(k(0,479)),k(0,3));break;
    case 7:case 8:spot();send(EventType::MouseDown,fx,fy,k(0,2),uint32_t(k(0,15)));if(!one(4))send(EventType::MouseUp,fx,fy,k(0,2));break;
    case 9:send(EventType::MouseMove,float(k(0,639)),float(k(0,479)),0,uint32_t(k(0,15)));break;case 10:send(EventType::MouseWheel,float(k(-2,2)),float(k(-3,3)),0,uint32_t(one(5)));break;
    case 11:case 12:{int q=k(0,83);uint32_t m=one(2)?0u:uint32_t(k(0,15));send(EventType::KeyDown,0,0,q,m);if(!one(4))send(EventType::KeyUp,0,0,q,m);break;}
    case 13:send(EventType::Char,0,0,std::array{65,97,0x436,31,127,32,0x4e2d,0x1f600}[size_t(k(0,7))]);break;case 14:send(one(3)?EventType::FocusLost:EventType::TextInputEnded,0,0,0);if(one(2))g_typing=false;break;
    case 15:u.setKeyboardLanguage(std::array{"ru","en-US","de","xx","zh_CN","","sym","ar"}[size_t(k(0,7))]);break;case 16:u.setTextDirection(one(2));break;case 17:u.setOnScreenKeyboard(one(4)?ui::UiLayer::OnScreenKeyboard::Never:ui::UiLayer::OnScreenKeyboard::Always);break;
    case 18:if(ds.size()<3)add();break;case 19:if(ds.size()>1&&one(3)){size_t i=size_t(k(0,int(ds.size())-1));ds[i]->Close();ds.erase(ds.begin()+long(i));}break;
    case 20:if(!ds.empty())if(auto*e=ds[0]->GetElementById("e"+std::to_string(k(0,ids))))if(e->GetTagName()=="div"){e->SetInnerRML(more(3,3));}break;
    case 21:if(one(3))u.setViewport(one(2)?0:k(200,900),k(200,900),k(1,4)/2.f);break;case 22:if(!ds.empty())if(auto*e=ds[0]->GetElementById("e"+std::to_string(k(0,ids))))e->SetProperty("display",one(2)?"none":"block");break;
    case 23:send(EventType(k(0,20)),float(k(0,640)),float(k(0,480)),k(0,100));break;}
   if(!one(3)){g_ticks+=k(0,3);u.update();}
   LOG+="h "+name(x->GetHoverElement())+" f "+name(x->GetFocusElement())+(u.touchScrolling()?" S":"")+(u.keyboardVisible()?" K":"")+"\n";panned+=u.touchScrolling();kbs+=u.keyboardVisible();
   if(!mem){offsets(x->GetRootElement());if(auto*f=dynamic_cast<Rml::ElementFormControl*>(x->GetFocusElement())){++fields;LOG+="v "+f->GetValue()+"\n";}for(auto*d:ds)LOG+=d->GetClassNames();
   if(one(6))for(int i=0;i<x->GetNumDocuments();++i)if(auto*q=x->GetDocument(i)->GetElementById("kb"))LOG+=std::to_string(i)+(q->IsVisible()?"V":"H")+q->GetInnerRML()+"\n";}
  }
  taps+=ear.taps;ear.taps=0;if(!mem)fputs(LOG.c_str(),stdout);u.shutdown();if(!mem){fflush(stdout);fprintf(stderr,"n %ld %ld %ld %ld\n",panned,kbs,fields,taps);_exit(0);}}
 if(!mem){fprintf(stderr,"n %d ended early\n",crashes);return 0;}fprintf(stderr,"panned %ld keyboard %ld fields %ld events %ld\n",panned,kbs,fields,taps);}
