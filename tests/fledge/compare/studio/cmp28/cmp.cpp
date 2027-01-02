#include "apps/client/MarkupDrawingInput.h"
#include "apps/client/MarkupShortcutInput.h"
#include "engine/fledge/Call.h"
#include <bit>
#include <iostream>
#include <random>
extern "C"{fl_arr_f64 try28_flow(fl_arr_f64 n, fl_arr_str t);fl_arr_f64 try28_keys(fl_arr_f64 n);fl_arr_f64 try28_draw(fl_arr_f64 n);const char*try28_error(void);}
using namespace nemi; using namespace nemi::lib::gameplay; using S=std::string; namespace pf=nemi::platform; namespace en=nemi::lib::gameplay::enhanced;
static std::mt19937_64 rng(5); static int n(int k){return int(rng()%uint64_t(k));}
static long differ=0,steps=0; static std::map<S,long> kinds; using V=std::vector<double>;
static void ps(V&o,const S&s){o.push_back(double(s.size()));for(unsigned char c:s)o.push_back(c);}
static void check(const S&what,const V&a,fl_arr_f64 b,const V&in){if(auto*e=try28_error())std::cout<<"!! "<<e<<"\n";size_t i=0;while(i<a.size()&&i<size_t(b.len)&&(a[i]==b.ptr[i]||(a[i]!=a[i]&&b.ptr[i]!=b.ptr[i])))++i;
 kinds["numbers"]+=long(a.size());if(i==a.size()&&i==size_t(b.len))return;if(++differ<6){std::cout<<"differ "<<what<<" at "<<i<<" of "<<a.size()<<"/"<<b.len<<" in "<<in.size()<<"\n A";for(size_t k=i>12?i-12:0;k<i+12&&k<a.size();++k)std::cout<<" "<<a[k];std::cout<<"\n B";for(size_t k=i>12?i-12:0;k<i+12&&k<size_t(b.len);++k)std::cout<<" "<<b.ptr[k];std::cout<<"\n";}}
static fl_arr_f64 N(V&v){return {v.data(),int64_t(v.size())};}
static float fl(){static const float w[]{0,1,-1,.5f,.3f,1e-6f,NAN,INFINITY,2};return n(12)?w[n(6)]:n(2)?w[n(9)]:float(n(2001)-1000)/500;}
static void told(V&w,const pf::Event&e){for(double v:{double(int(e.type)),double(e.x),double(e.y),double(e.wheelX),double(e.wheelY),double(e.deltaX),double(e.deltaY),double(e.button),double(int(e.key)),double(e.touchId),double(e.repeat)})w.push_back(v);}
static S act(){return n(60)?"a"+std::to_string(n(8)):n(2)?"":"zz";} static S ctx(){return n(60)?"c"+std::to_string(n(5)):n(2)?"":"none";}
static en::Control con(){int d=n(10);en::Control c;c.device=en::Device(n(3)?(n(2)?0:n(2)?1:4):d);c.code=n(4);if(c.device==en::Device::Keyboard)c.code+=1;c.deviceIndex=n(6)?0:n(3);return c;}
struct Script{V w;std::vector<S> t;
 void c(en::Control x){w.push_back(int(x.device));w.push_back(x.code);w.push_back(x.deviceIndex);}
 std::vector<en::Modifier> mods(){std::vector<en::Modifier> o;int k=n(3)?0:1+n(2);w.push_back(k);while(k--){en::Modifier m;m.kind=en::ModifierKind(n(5));m.scalar={fl(),fl(),fl()};m.threshold=.1f*float(n(6));if(n(2))m.swizzle={n(4)-1,n(3),n(3)};for(double v:{double(int(m.kind)),double(m.scalar.x),double(m.scalar.y),double(m.scalar.z),double(m.threshold),double(m.swizzle[0]),double(m.swizzle[1]),double(m.swizzle[2])})w.push_back(v);o.push_back(m);}return o;}
 std::vector<en::Trigger> trigs(){std::vector<en::Trigger> o;int k=n(2)?0:1+n(5)/4;w.push_back(k);while(k--){en::Trigger x;x.kind=en::TriggerKind(n(10));x.seconds=.1f*float(n(5));if(x.kind==en::TriggerKind::Chord||x.kind==en::TriggerKind::NotChord)x.chordAction=act();w.push_back(int(x.kind));w.push_back(x.seconds);t.push_back(x.chordAction);o.push_back(x);}return o;}};
static std::array<pf::GamepadState,4> now; static void poll(pf::GamepadState(&p)[pf::kMaxGamepads]){for(int i=0;i<4;++i)p[i]=now[size_t(i)];}
static void flows(){Script s;V&w=s.w;V o;en::InputFlow f;pf::InputFlowAdapter h(f);auto evs=[&](auto e){o.push_back(double(e.size()));for(auto&x:e){ps(o,x.action);for(double v:{double(int(x.phase)),double(x.value.x),double(x.value.y),double(x.value.z)})o.push_back(v);if(x.phase==en::Phase::Canceled)++kinds["canceled"];if(x.phase==en::Phase::Triggered)++kinds["triggered"];}};
 int count=250;for(int i=0;i<count;++i){int k=i<8?0:i<14?1:i<17?2:n(100);if(i>=17)k=k<2?0:k<5?1:k<9?2:k<11?3:k<12?4:k<15?5:k<17?6:k<32?7:k<36?8:k<38?9:k<40?10:k<62?11:k<65?12:k<78?13:k<83?14:k<85?15:k<88?16:k<90?17:18;w.push_back(k);++steps;
  if(k==0){en::Action a;a.name=i<8?"a"+std::to_string(i):act();a.type=en::ValueType(n(4));s.t.push_back(a.name);w.push_back(int(a.type));a.modifiers=s.mods();a.triggers=s.trigs();o.push_back(f.defineAction(a));kinds[o.back()?"defined":"not defined"]++;}
  if(k==1){en::MappingContext c;c.name=i<14&&i>8?"c"+std::to_string(i-9):ctx();s.t.push_back(c.name);int m=1+n(6);w.push_back(m);while(m--){en::Mapping x;x.id=n(4)?0:uint64_t(n(12));x.action=n(20)?"a"+std::to_string(n(8)):act();x.control=con();x.consume=n(3);w.push_back(double(x.id));s.t.push_back(x.action);s.c(x.control);x.modifiers=s.mods();x.triggers=s.trigs();w.push_back(x.consume);c.mappings.push_back(x);}o.push_back(f.registerContext(c));kinds[o.back()?"registered":"not registered"]++;}
  if(k==2){S c=ctx();int p=n(3);s.t.push_back(c);w.push_back(p);o.push_back(f.activateContext(c,p));}
  if(k==3){S c=ctx();s.t.push_back(c);f.deactivateContext(c);}
  if(k==4)f.clearContexts();
  if(k==5){S c=ctx();int id=n(10),p=n(3);auto x=con();s.t.push_back(c);w.push_back(id);s.c(x);w.push_back(p);o.push_back(f.rebind(c,uint64_t(id),x,en::RebindPolicy(p)));kinds[o.back()?"rebound":"not rebound"]++;}
  if(k==6){bool a=n(2);int lim=n(3)?1000:n(4);w.push_back(a);w.push_back(lim);uint64_t total=0;auto all=f.conflicts(a,size_t(lim),&total);o.push_back(double(total));for(auto&x:all){for(auto&q:{x.higherContext,x.lowerContext,x.higherAction,x.lowerAction})ps(o,q);for(double v:{double(int(x.control.device)),double(x.control.code),double(x.control.deviceIndex),double(x.higherMappingId),double(x.lowerMappingId),double(x.shadowed)})o.push_back(v);++kinds["conflicts"];}}
  if(k==7||k==8){auto x=con();float v=n(3)?float(n(2)):fl();s.c(x);w.push_back(v);if(k==7)f.setControl(x,v);else f.addDelta(x,v);}
  if(k==9){int a=n(7),b=n(7),x=n(3)-1;w.push_back(a);w.push_back(b);w.push_back(x);f.cancelDevices({en::Device(a),en::Device(b)},x);}
  if(k==10)f.cancelAll();
  if(k==11){float d=n(20)?.05f*float(n(5)):fl();w.push_back(d);evs(f.update(d));}
  if(k==12)evs(f.events());
  if(k==13){pf::Event e;e.type=pf::EventType(n(17));if(n(30)&&e.type==pf::EventType::FocusLost)e.type=pf::EventType::TouchBegin;e.x=float(n(200))/2;e.y=float(n(200))/2;e.wheelX=float(n(3)-1);e.wheelY=float(n(3)-1);e.deltaX=float(n(5)-2)/4;e.deltaY=float(n(5)-2)/4;e.button=n(4);e.key=pf::Key(n(6));e.touchId=n(4);told(w,e);h.onEvent(e);}
  if(k==14){S a=act();bool d=n(2);s.t.push_back(a);w.push_back(d);o.push_back(h.pressAction(a,d));kinds[o.back()?"screen button":"no screen button"]++;}
  if(k==15){int a=n(6);float v=fl();w.push_back(a);w.push_back(v);h.setVirtualAxis(pf::PadAxis(a),v);}
  if(k==16){for(auto&p:now){p.connected=n(2);w.push_back(p.connected);for(auto&b:p.buttons){b=!n(4);w.push_back(b);}for(auto&a:p.axes){a=float(n(201)-100)/100;w.push_back(a);}}h.pollGamepads();}
  if(k==17){int q=n(4);w.push_back(q);if(q==0)h.cancelKeyboard();if(q==1)h.cancelPointer();if(q==2)h.cancelTouch();if(q==3)h.focusLost();}
  if(k==18){for(S a:{"a0","a1","a2","a3","a4","a5","a6","a7","zz"}){if(auto*x=f.state(a))for(double v:{double(x->value.x),double(x->value.y),double(x->value.z),double(x->active),double(x->triggered)})o.push_back(v);else o.push_back(-1);}auto j=[](auto v){S r;for(auto&x:v)r+=(r.empty()?"":",")+x;return r;};ps(o,j(f.registeredContexts()));ps(o,j(f.activeContexts()));}
  o.push_back(-7);}
 std::vector<fl_str> t;for(auto&x:s.t)t.push_back({x.data(),int64_t(x.size())});check("flow",o,try28_flow(N(w),{t.data(),int64_t(t.size())}),w);}
static void keysOf(){nemi::client::MarkupShortcutInput s;using K=pf::Key;V w{double(int(K::F9)),double(int(K::F10)),double(int(K::Escape)),double(int(K::Count))},o;std::array<int,3> k{int(K::F9),int(K::F10),int(K::Escape)};
 for(int i=0;i<300;++i){++steps;int q=n(60);if(q==0){std::array<K,3> x;for(auto&y:x){y=K(n(20)?1+n(6):n(3)?0:int(K::Count));}w.push_back(0);for(auto y:x)w.push_back(int(y));bool ok=s.configure(x);o.push_back(ok);if(ok)for(size_t j=0;j<3;++j)k[j]=int(x[j]);}
  else if(q==1){w.push_back(1);s.reset();if(n(4)){pf::Event e;e.type=pf::EventType::FocusGained;w.push_back(2);told(w,e);w.insert(w.end(),{0,0,0});auto a=s.route(e,false,false,false);o.push_back(int(a.command));o.push_back(a.consumed);}}
  else{pf::Event e;int t=n(20);e.type=t<9?pf::EventType::KeyDown:t<14?pf::EventType::KeyUp:t<19?pf::EventType(7+n(4)):pf::EventType(n(17));e.key=pf::Key(n(5)?k[size_t(n(3))]:1+n(5));e.repeat=!n(6);e.touchId=n(3);e.x=float(n(100));e.y=float(n(100));bool m=n(2),c=n(2),h=n(2);w.push_back(2);told(w,e);w.insert(w.end(),{double(m),double(c),double(h)});auto a=s.route(e,m,c,h);o.push_back(int(a.command));o.push_back(a.consumed);++kinds["command "+std::to_string(int(a.command))];}}
 check("keys",o,try28_keys(N(w)),w);}
static void draws(){nemi::client::MarkupDrawingInput d;V w,o;auto g=[&](const auto&x){if(!x){o.push_back(-1);return;}for(double v:{double(int(x->phase)),double(x->frame.epoch),double(x->frame.serial),double(x->frame.width),double(x->frame.height),double(x->point.x),double(x->point.y)})o.push_back(v);++kinds["gesture "+std::to_string(int(x->phase))];};
 markup::ViewRect r{10,10,100,60};int down=0,mode=0;float x=50,y=40;
 for(int i=0;i<300;++i){++steps;int q=i==0?20:n(60);if(q==20||q==21){markup::FrameKey k{uint64_t(n(20)?1:0),uint64_t(1+n(2)),40,20};if(n(2))r={double(n(20)),double(n(20)),double(60+n(100)),double(n(20)?40+n(60):0)};markup::ViewRect c=n(2)?r:markup::ViewRect{r.x+5,r.y+5,r.width-10,r.height-10};bool en=n(10);w.insert(w.end(),{1,double(k.epoch),double(k.serial),40,20,r.x,r.y,r.width,r.height,c.x,c.y,c.width,c.height,double(en)});g(d.surface(k,r,en,c));}
  else if(q==22&&!n(4)){w.push_back(2);g(d.clear());}
  else if(q==23){int c=n(3);w.insert(w.end(),{3,double(c)});std::vector<markup::ViewRect> v;while(c--){markup::ViewRect b{double(n(120)),double(n(80)),double(n(20)),double(n(20))};v.push_back(b);w.insert(w.end(),{b.x,b.y,b.width,b.height});}d.setOccluders(v);}
  else if(q>=24&&q<30){w.push_back(4);if(auto v=d.takeView()){for(float a:{v->zoom,v->focusX,v->focusY,v->panX,v->panY})o.push_back(a);++kinds["view"];}else o.push_back(-1);}
  else{pf::Event e;using E=pf::EventType;if(!n(15))mode=n(3);x+=float(n(41)-20)/2;y+=float(n(41)-20)/2;if(!n(8)){x=float(n(130));y=float(n(90));}e.x=x;e.y=y;int t=n(20);
   if(mode==0){e.type=t<6?E::MouseDown:t<11?E::MouseUp:t<18?E::MouseMove:E::MouseWheel;e.button=n(3)?0:n(4);e.wheelY=float(n(5)-2)*(n(10)?.5f:9);}
   else{e.type=t<5?E::TouchBegin:t<9?E::TouchEnd:t<19?E::TouchMove:E::TouchCancel;e.touchId=mode==1?0:n(3);}
   if(!n(80))e.type=E(11+n(7));w.push_back(0);told(w,e);g(d.route(e));if(e.type==E::FocusLost&&n(3)){e.type=E::FocusGained;o.push_back(d.dragging());w.push_back(0);told(w,e);g(d.route(e));}}
  o.push_back(d.dragging());}
 (void)down;check("draw",o,try28_draw(N(w)),w);}
int main(int c,char**v){pf::detail::setGamepadBackend(poll);int rounds=atoi(v[1]);rng.seed(uint64_t(atoi(v[2])));S what=c>3?v[3]:"fkd";
 for(int i=0;i<rounds;++i){if(what.find('f')!=S::npos)flows();if(what.find('k')!=S::npos)keysOf();if(what.find('d')!=S::npos)draws();}
 for(auto&[a,b]:kinds)std::cout<<b<<"  "<<a<<"\n";std::cout<<rounds<<" rounds, "<<steps<<" steps, "<<differ<<" differ\n";}
