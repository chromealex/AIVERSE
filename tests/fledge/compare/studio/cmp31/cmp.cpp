#include "apps/studio-native/StudioPreviewPackageScopes.h"
#include "apps/studio-native/StudioPreviewDelivery.h"
#include "apps/studio-native/StudioPreviewReadback.h"
#include "apps/studio-native/StudioBackgroundPointer.h"
#include "apps/studio-native/StudioSceneCaptureGeneration.h"
#include "apps/studio-native/StudioPluginOpCalls.h"
#include "apps/studio-native/StudioSpectraErrorReport.h"
#include "apps/studio-native/StudioDeviceMask.h"
#include "apps/studio-native/StudioNetworkPlay.h"
#include "apps/studio-native/StudioViewportLayout.h"
#include "apps/studio-native/StudioMapAreaBounds.h"
#include "apps/studio-native/StudioProjectAssetPath.h"
#include "apps/studio-native/StudioProjectDirectory.h"
#include "apps/studio-native/StudioSpectraPackageImport.h"
#include "apps/studio-native/StudioFramePolicy.h"
#include "engine/fledge/Call.h"
#include <iostream>
#include <random>
extern "C"{int32_t try31_rooms(fl_str s,fl_str*out);int32_t try31_host(fl_str s,fl_str r,fl_str*out);const char*try31_error(void);}
using namespace nemi;using namespace nemi::studio;using S=std::string;using U=std::uint64_t;
static std::mt19937_64 rng(5);static int n(int k){return int(rng()%uint64_t(k));}
static long differ=0,steps=0;static std::map<S,long> kinds;
static Json num(double v){char b[40];snprintf(b,40,"%.17g",v);return Json::parse(S(b));}static Json str(const S&s){return Json::string(s);}static Json flag(bool b){return Json::fromBool(b);}
static S t(bool b){return b?"true":"false";}static S u(U v){return std::to_string(v);}
static S one(std::initializer_list<const char*> l){return *(l.begin()+n(int(l.size())));}
static S nice(double v){fl_str z{};(void)z;char b[40];for(int p=1;p<18;++p){snprintf(b,40,"%.*f",p,v);if(strtod(b,nullptr)==v)break;}S s=b;if(s.find_first_of(".en")==S::npos)s+=".0";return s;}
static void check(const S&what,const Json&script,const std::vector<S>&o,int e,fl_str out){if(e){std::cout<<"!! "<<what<<" "<<try31_error()<<"\n";++differ;return;}S b(out.ptr,size_t(out.len));std::vector<S> q;size_t at=0;while(at<=b.size()){auto z=b.find('\n',at);if(z==S::npos)z=b.size();q.push_back(b.substr(at,z-at));at=z+1;}
 for(size_t i=0;i<o.size();++i)if(i>=q.size()||q[i]!=o[i]){if(++differ<8)std::cout<<"differ "<<what<<" step "<<i<<" "<<script[i].dump(-1).substr(0,600)<<"\n A "<<o[i].substr(0,400)<<"\n B "<<(i<q.size()?q[i].substr(0,400):"-")<<"\n";return;}}
static U base=0;
static void rooms(){using P=StudioPreviewSessions;Json sc=Json::array();std::vector<S> o;P r;StudioPreviewWebOwners w;StudioPreviewPackageScopes s;struct Out{P::Frame frame;int n;};StudioPreviewDelivery<Out> shelf;std::vector<P::Frame> frames{P::Frame{}};auto rb=std::make_unique<StudioPreviewReadback>(2,2);std::vector<U> ids,tickets;std::vector<std::pair<U,U>> mine;int owners=0;std::map<U,U> last;constexpr U O=U{1}<<63;
 for(int i=0;i<200;++i){++steps;Json x=Json::object();auto T=[&](const char*k,const S&v){x.set(k,str(v));return v;};auto N=[&](const char*k,double v){x.set(k,num(v));return U(v);};
  U owner=U(n(30)?1+n(3):0),id=0;if(!mine.empty()&&n(8)){auto&m=mine[size_t(n(int(mine.size())))];owner=m.first;id=m.second;}else if(!ids.empty())id=ids[size_t(n(int(ids.size())))];
  static const char*ops[]{"open","open","update","update","invalidate","choose","choose","begin","begin","begin","begin","finish","finish","close","closeOwner","closeProject","ask","ask","ask","publish","publish","publish","take","take","readback","complete","complete","pixels","newOwner","newOwner","bind","bind","unbind","ownerOf","roomsOf","reserve","authorize","authorize","check","check","checkOpen","checkOpen","checkOpen","revoke","revokeAll","forget","granted","restricted"};S op=ops[n(sizeof ops/sizeof*ops)];if((op=="revokeAll"||op=="closeProject"||op=="closeOwner"||op=="revoke"||op=="forget")&&n(3))op="ask";x.set("op",str(op));
  U view=n(30)?U(1+n(op=="reserve"&&!n(3)?20:3)):0;int fi=frames.size()>1&&n(20)?int(frames.size())-1-n(std::min(4,int(frames.size())-1)):0;U ticket=tickets.empty()?0:tickets[tickets.size()-1-size_t(n(std::min(4,int(tickets.size()))))];
  if((op=="choose"||op=="publish")&&n(6)){id=frames[size_t(fi)].session;id=id?id-base:0;for(auto&m:mine)if(m.second==id)owner=m.first;}
  if(op=="unbind"||op=="ownerOf")if(!ids.empty()&&n(8))view=last.count(id)?last[id]:view;
  N("frame",fi);x.set("ticket",num(double(ticket)));x.set("view",num(double(view)));
  auto D=[&]{StudioSceneDocument d{one({"p","p","q"}),one({"m","m","n"}),"h",1,U(1+n(2))};if(!n(40))d.path="";T("project",d.project);T("path",d.path);x.set("revision",num(double(d.revision)));return d;};
  auto C=[&]{P::Camera c;double v[6]{double(n(2)),0,0,double(n(40)?1+n(2):0),0,n(40)?35.:90.};if(!n(60))v[n(6)]=1e7;c.x=v[0];c.y=v[1];c.z=v[2];c.distance=v[3];c.yaw=v[4];c.pitch=v[5];c.ortho=n(2);Json a=Json::array();for(double z:v)a.push(num(z));a.push(num(c.ortho));x.set("cam",a);return c;};
  S a="";U real=id?id+base:0;auto&f=frames[size_t(fi)];
  try{
   if(op=="open"){auto d=D();auto c=C();x.set("owner",num(double(owner)));U y=r.open(owner,d,c)-base;ids.push_back(y);mine.push_back({owner,y});a=u(y);}
   else if(op=="update"){auto d=D();auto c=C();r.update(owner,real,d,c);}
   else if(op=="invalidate")r.invalidate(owner,real);
   else if(op=="choose"){auto z=T("thing",n(40)?one({"","a","b"}):S(4090+n(12),'x'));a=t(r.select(owner,f,z));}
   else if(op=="begin"){int W=n(30)?1+n(2048):n(4000)-10,h=n(30)?1+n(1024):n(4000);N("w",W);N("h",h);auto y=r.begin(owner,real,W,h);if(!y)a="none";else{frames.push_back(*y);tickets.push_back(y->ticket-base);a=u(y->ticket-base)+" "+u(y->session-base)+" "+u(y->generation-base)+" "+std::to_string(y->width)+" "+std::to_string(y->height)+" "+y->selection+" "+y->document.path+" "+nice(y->camera.x);}}
   else if(op=="finish"){bool y=r.finish(ticket?ticket+base:0);kinds["finished "+t(y)]++;a=t(y);}
   else if(op=="close"){r.close(owner,real);std::erase_if(mine,[&](auto&m){return m.second==id;});}
   else if(op=="closeOwner")r.closeOwner(owner);else if(op=="closeProject")r.closeProject(T("project",one({"p","q"})));
   else if(op=="ask")a=t(r.hasSession(real))+" "+t(r.owns(owner,real))+" "+t(r.isCurrent(f))+" "+t(r.isCurrent(ticket?ticket+base:0))+" "+std::to_string(r.sessionCount())+" "+std::to_string(r.inFlightCount())+" "+t(shelf.pending(real));
   else if(op=="publish"){int k=n(100);N("n",k);bool y=shelf.publish(r,{f,k});kinds["published"]+=y;a=t(y);}
   else if(op=="take"){if(!n(3))id=real=0;for(auto&z:shelf.take(r,owner,real)){a+=(a.empty()?"":" ")+std::to_string(z.n);++kinds["taken"];}a+=" "+std::to_string(shelf.size());}
   else if(op=="readback"){int W=n(9)?2+n(3):1,h=n(9)?2:3000;N("w",W);N("h",h);rb=std::make_unique<StudioPreviewReadback>(W,h);kinds["w"]=W;}
   else if(op=="complete"){int W=n(4)?int(kinds["w"]):2+n(3),h=n(9)?2:3000,k=n(9)?W*h*4:7;N("w",W);N("h",h);N("n",k);rb->complete(W,h,std::vector<uint8_t>(size_t(k),1));}
   else if(op=="pixels"){a=t(rb->ready());auto y=rb->take();a+=y?" "+std::to_string(y->width)+" "+std::to_string(y->height)+" "+std::to_string(y->rgba.size()):" none";if(y&&y->width)++kinds["pixels"];}
   else if(op=="newOwner"){a=u(w.allocate(view)-O);++owners;}
   else if(op=="bind"){int k=n(20)?std::max(0,owners-1-n(2)):owners+1-n(2)*(owners+2);x.set("owner",num(k));w.bind(view,id,k<0?5:O+U(k));last[id]=view;++kinds["bound"];}
   else if(op=="unbind")w.erase(view,id);else if(op=="ownerOf")a=u(w.require(view,id)-O);
   else if(op=="roomsOf")for(U z:w.sessions(view))a+=(a.empty()?"":" ")+u(z);
   else if(op=="reserve")s.reserve(view);
   else if(op=="authorize"){StudioPreviewPackageScopes::Grant g;g.package=T("package",n(20)?one({"a","a","b-1.x"}):n(2)?"A":S(129,'a'));g.project=T("project",n(20)?"p":"");g.picking=n(2);x.set("on",flag(g.picking));Json l=Json::array();int k=n(30)?1+n(3):n(2)?0:33;for(int j=0;j<k;++j){S m=k==33?"maps/"+std::to_string(j)+".json":n(20)?one({"maps/a.json","maps/b.json","maps/c/d.json"}):one({"maps//a.json","maps/","maps","/maps/a.json","maps/../a.json","maps/a.txt","maps/.json","other/a.json","maps/a:b.json","maps\\a.json",".json","maps/a.json/","maps/x..json","./maps/a.json"});g.maps.insert(m);l.push(str(m));}x.set("maps",l);s.authorize(view,g);++kinds["authorized"];}
   else if(op=="check"){auto z=T("action",one({"open","update","input","reload","submit","poll","close","pick","pick","x"}));s.check(view,T("project",n(20)?"p":"q"),z);++kinds["allowed"];}
   else if(op=="checkOpen"){auto m=T("map",one({"maps/a.json","maps/b.json","maps/c/d.json"}));bool on=!n(12);x.set("on",flag(on));auto p=T("project","p");s.checkOpen(view,p,m,on,w);++kinds["may open"];}
   else if(op=="revoke")s.revoke(view);else if(op=="revokeAll")s.revokeAll();else if(op=="forget")s.forgetDestroyed(view);
   else if(op=="granted"){auto&g=s.require(view,T("project",n(20)?"p":"q"));a=g.package;bool c=false;for(auto&m:g.maps){a+=(c?",":"")+m;c=true;}a+=t(g.picking);}
   else a=t(s.restricted(view));
   if(a.empty()&&(op=="update"||op=="invalidate"||op=="close"||op=="closeOwner"||op=="closeProject"||op=="readback"||op=="complete"||op=="bind"||op=="unbind"||op=="reserve"||op=="authorize"||op=="check"||op=="checkOpen"||op=="revoke"||op=="revokeAll"||op=="forget"))a="*";
  }catch(std::exception&e){a=S("!")+e.what();++kinds[a];}
  if(!x.has("owner"))x.set("owner",num(double(owner)));x.set("id",num(double(id)));sc.push(x);o.push_back(a=="*"?"?":a);}
 S j=sc.dump();fl_str out{};int e=try31_rooms({j.data(),int64_t(j.size())},&out);
 // An operation without an answer gives the last line of the script side; it only must not fail.
 if(!e){S b(out.ptr,size_t(out.len));std::vector<S> q;size_t at=0;while(at<=b.size()){auto z=b.find('\n',at);if(z==S::npos)z=b.size();q.push_back(b.substr(at,z-at));at=z+1;}for(size_t i=0;i<o.size()&&i<q.size();++i)if(o[i]=="?"&&q[i].substr(0,1)!="!")o[i]=q[i];}
 check("rooms",sc,o,e,out);
 P x;base=x.open(1,{"p","m","h",1,1},{})+1;}
static S root,A;
static void hosts(){Json sc=Json::array();std::vector<S> o;StudioBackgroundPointer b;StudioSceneCaptureGeneration h;StudioPluginOpCalls c;StudioSpectraErrorReport rep;std::vector<S> tickets{""};double clock=0;std::vector<StudioPluginOpCalls::Call> keep;U gen=0,seq=0;bool files=!n(20);
 if(files){std::filesystem::remove_all(root+"/packages");}
 for(int i=0;i<150;++i){++steps;Json x=Json::object();auto T=[&](const char*k,const S&v){x.set(k,str(v));return v;};auto N=[&](const char*k,double v){x.set(k,num(v));return v;};auto G=[&](const char*k,bool v){x.set(k,flag(v));return v;};
  clock+=n(6)?double(n(4))/4:n(9)*4.;double now=clock;U view=U(n(20)?1+n(2):0);N("view",double(view));S a,op;int k=n(files?24:22);
  try{
   if(k==0){op="frame";a=t(studioChildFrameUrlAllowed(T("a",one({"about:srcdoc","about:blank","about:srcdoc#","http://a",""}))));}
   else if(k==1){op="asset";S z;int m=1+n(4);while(m--){z+=one({"content","deep","a.png","link","out","gone","..",".","content","a.png"});if(m||!n(9))z+=n(9)?"/":"//";}if(!n(12))z=one({"","/content/a.png","c:a","content\\a.png","content//a.png","content/.../b"});T("a",z);auto p=studioProjectAssetPath(root,z);S g=p.empty()?S():p.string();while(g.find("//")!=S::npos)g.erase(g.find("//"),1);kinds["asset files"]+=!g.empty();a=t(studioProjectAssetNameOk(z))+g;}
   else if(k==2){op="folder";S z=one({"","content","content/deep","content//deep","content/","/content","content/link","content/a.png","..","./content","gone"});if(files&&z.empty())z="content";T("a",z);auto y=studioProjectDirectory(root,z);std::map<S,S> l;for(auto&e:y["entries"].items())l[e["name"].str()]=t(e["directory"].boolean());a=y["absolute"].str();while(a.size()>1&&a.back()=='/')a.pop_back();while(a.find("//")!=S::npos)a.erase(a.find("//"),1);bool q=false;for(auto&[p,d]:l){a+=(q?",":"")+p+d;q=true;}++kinds["folders"];}
   else if(k<6){op="server";S z=n(3)?one({"","ws://","wss://","udp://","http://","://"}):"";int m=1+n(5);while(m--)z+=one({"a.b",":","[","]","::1","80","65535","65536","0","/","?","#"," ","[::1]","+1","1x",":80"});T("a",z);validateStudioServerAddress(z);++kinds["servers"];a="ok";}
   else if(k==6){op="place";double f[8];for(double&v:f)v=n(9)?double(n(400))/4:-double(n(100));f[4]=n(12)?1+n(3)/2.:n(20)-5.;f[7]=n(12)?1+n(5)/4.:n(20)-5.;if(n(4)){f[0]/=4;f[1]/=4;}Json l=Json::array();for(double v:f)l.push(num(v));x.set("f",l);auto p=viewportPlacement({f[0],f[1],f[2],f[3],f[4],G("on",n(12))},f[5],f[6],f[7]);kinds["placed"]+=p.visible;a=nice(p.x)+" "+nice(p.y)+" "+nice(p.width)+" "+nice(p.height)+" "+std::to_string(p.pixelsW)+" "+std::to_string(p.pixelsH)+" "+t(p.visible);}
   else if(k==7){op="area";int f[4];Json l=Json::array();for(int&v:f){v=n(60)-30;l.push(num(v));}x.set("f",l);auto y=studioAreaBetween({f[0],f[1]},{f[2],f[3]});for(int j=0;j<4;++j)a+=(j?" ":"")+std::to_string(y[size_t(j)]);}
   else if(k==8){op="phone";int W=n(40)?1+n(70):0,H=n(40)?1+n(60):-1;N("w",W);N("h",H);double f[12]{n(30)?double(20+n(400)):0,double(20+n(400)),double(n(60)),double(n(200)),double(n(40)),double(n(120)),double(n(40)),double(n(30)),double(n(3)*n(40)),double(n(3)*n(40)),double(n(3)*n(40)),double(n(3)*n(40))};Json l=Json::array();for(double v:f)l.push(num(v));x.set("f",l);now=.5+n(5)*.5;Json d=Json::object();d.set("width",num(f[0]));d.set("height",num(f[1]));Json ch=Json::object(),cu=Json::object(),in=Json::object();ch.set("corner",num(f[2]));cu.set("x",num(f[3]));cu.set("y",num(f[4]));cu.set("width",num(f[5]));cu.set("height",num(f[6]));cu.set("radius",num(f[7]));in.set("left",num(f[8]));in.set("right",num(f[9]));in.set("top",num(f[10]));in.set("bottom",num(f[11]));ch.set("cutout",cu);ch.set("insets",in);d.set("chrome",ch);d.set("safeArea",flag(G("on",n(3))));std::vector<uint32_t> px(size_t(std::max(W*H,0)),9);if(W>0&&H>0)drawDeviceMask(px.data(),W,H,now,d);U sum=7;for(auto z:px)sum=(sum*31+z)&1099511627775ull;a=u(sum);++kinds["phones"];}
   else if(k==9){op="press";b.press(view,G("on",!n(4)),now);}else if(k==10){op="release";b.release(view,now);}else if(k==11){op=n(3)?"owns":"cancel";if(op=="owns"){bool y=b.owns(view,now);kinds["owns"]+=y;a=t(y);}else b.cancel(view);}
   else if(k==12){op="acquire";now=std::floor(clock*1000);U p=n(3)?h.owner()==view?gen:0:U(n(4));N("previous",double(p));U y=h.acquire(view,p,U(now));if(y){gen=y;seq=0;}a=u(y);}
   else if(k<15){op="accept";now=std::floor(clock*1000);U g=n(12)?gen:U(n(4)),q=n(12)?seq+1:U(n(3));if(n(4)){view=h.owner();N("view",double(view));}N("previous",double(g));N("sequence",double(q));bool y=h.accept(view,g,q,U(now));if(y)seq=q;kinds["accepted"]+=y;a=t(y);}
   else if(k==15){op=n(2)?"expire":n(3)?"hold":n(2)?"retire":"unavailable";now=std::floor(clock*1000);if(op=="expire"){bool y=h.expire(U(now));kinds["expired"]+=y;a=t(y);}else if(op=="retire")h.retire();else if(op=="unavailable")h.reject(StudioSceneCaptureGeneration::Reject::Unavailable);else{auto&q=h.counters();a=u(h.owner())+" "+u(h.generation())+" "+t(h.mayRecover(view))+" "+u(q.acquired)+" "+u(q.retired)+" "+u(q.accepted)+" "+u(q.rejected)+" "+u(q.ownerConflicts)+" "+u(q.stale)+" "+u(q.reordered)+" "+u(q.unavailable)+" "+u(q.malformed)+" "+u(q.watchdogExpirations);}}
   else if(k==16){op="call";int cl=n(3);N("client",cl);auto p=T("a",std::to_string(i));tickets.push_back(c.begin(cl,Json(),p,"n",now));a=t(c.full());}
   else if(k==17){op=n(2)?"claim":"finish";int j=int(tickets.size())-1-n(std::min(3,int(tickets.size())));N("ticket",j);if(op=="claim")a=t(c.claim(tickets[size_t(j)]));else{auto y=c.finish(tickets[size_t(j)]);kinds["answered"]+=bool(y);a=y?std::to_string(y->client)+" "+y->plugin:"none";}}
   else if(k==18){op=n(5)?"late":"drop";if(op=="late"){std::vector<S> l;for(auto&z:c.expire(now))l.push_back(std::to_string(z.client)+" "+z.plugin);std::sort(l.begin(),l.end());for(auto&z:l)a+=(a.empty()?"":",")+z;kinds["late"]+=long(l.size());a+=std::to_string(c.size());}else{int cl=n(3);N("client",cl);c.dropClient(cl);}}
   else if(k<22){op="effects";int m=n(20)?n(4):70;Json l=Json::array(),q=Json::array(),st=Json::object(),ef=Json::object();std::set<S> have;while(m--){S w=n(20)?one({"fire","smoke","rain"}):n(2)?S(size_t(510+n(5)),'e'):"e"+std::to_string(m);if(have.count(w))continue;have.insert(w);}/* the old object is ordered by name */for(auto&w:have){S y=n(12)?one({"bad","worse"}):n(2)?"":S(size_t(1198+n(5)),'r');l.push(str(w));q.push(str(y));ef.set(w,str(y));}auto g=T("a",one({"","bad","general"}));st.set("effects",ef);st.set("error",str(g));x.set("names",l);x.set("reasons",q);std::vector<StudioSpectraErrorReport::Line> lines;rep.update(st,lines);for(auto&z:lines)a+=(&z==&lines[0]?"":"|")+z.text+t(z.error);a+="/"+rep.effectError("fire")+"/"+rep.general();++kinds["effect lines"];}
   else{op="package";S z=one({"My Fire!.AIVFX","fx.aivfx","a.zip",".aivfx","short.aivfx","text.aivfx","link.aivfx","gone.aivfx","dir.aivfx","ОгоньОгоньОгоньОгоньОгонь.aivfx","a.b.aivfx"});T("a",z);bool on=!n(12);G("on",on);auto y=stageSpectraPackage(on?root+"/none":root,root+"/"+z);a=y["name"].str();std::filesystem::remove(root+"/"+y["path"].str());++kinds["packages"];if(n(2)){std::ofstream(root+"/"+y["path"].str())<<"PKxx";}}
  }catch(std::exception&e){a=S("!")+e.what();++kinds[a.substr(0,60)];}
  if(op=="package"){sc=sc;}
  T("op",op);N("now",now);if(op=="package"){/* file by file, both see the same folder */Json two=Json::array();two.push(x);S j=two.dump();if(a[0]!='!'){std::filesystem::path q=root+"/packages/"+a+".aivfx";std::filesystem::remove(q);}fl_str out{};int e=try31_host({j.data(),int64_t(j.size())},{root.data(),int64_t(root.size())},&out);check("package",two,{a},e,out);if(a[0]!='!'&&n(2))std::filesystem::remove(root+"/packages/"+a+".aivfx");continue;}
  sc.push(x);o.push_back(a);}
 S j=sc.dump();fl_str out{};int e=try31_host({j.data(),int64_t(j.size())},{root.data(),int64_t(root.size())},&out);check("host",sc,o,e,out);}
int main(int c,char**v){int rounds=atoi(v[1]);rng.seed(uint64_t(atoi(v[2])));S what=c>3?v[3]:"rh";namespace fs=std::filesystem;root=(fs::temp_directory_path()/("cmp31_"+S(v[2]))).string();fs::create_directories(root+"/content/deep");auto put=[&](S p,S s){std::ofstream(root+"/"+p)<<s;};put("content/a.png","x");put("content/deep/a.png","x");std::error_code ec;fs::create_directory_symlink(root+"/content/deep",root+"/content/link",ec);fs::create_symlink(root+"/content/a.png",root+"/content/deep/link",ec);S z="PK\x03\x04zz";for(S p:{"My Fire!.AIVFX","fx.aivfx","a.zip",".aivfx","ОгоньОгоньОгоньОгоньОгонь.aivfx","a.b.aivfx"})put(p,z);put("short.aivfx","PK");put("text.aivfx","hello");fs::create_symlink(root+"/fx.aivfx",root+"/link.aivfx",ec);fs::create_directories(root+"/dir.aivfx");
 for(int i=0;i<rounds;++i){if(what.find('r')!=S::npos)rooms();if(what.find('h')!=S::npos)hosts();}
 for(auto&[a,b]:kinds)std::cout<<b<<"  "<<a<<"\n";std::cout<<rounds<<" rounds, "<<steps<<" steps, "<<differ<<" differ\n";fs::remove_all(root);}
