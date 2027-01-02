#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/markup/MarkupClip.h"
#include "engine/markup/MarkupEdits.h"
#include "engine/markup/MarkupOpaqueCapture.h"
#include "engine/markup/MarkupPerf.h"
#include "engine/markup/MarkupPixelReadback.h"
#include "engine/markup/MarkupPostExecution.h"
#include "engine/markup/MarkupReactiveReadback.h"
#include "engine/markup/MarkupRedact.h"
#include "engine/markup/MarkupSession.h"
#include "engine/markup/MarkupUiAlphaReadback.h"
#include "tests/fledge/trace_device.h"
#include "try26.h"
#include <bit>
#include <iostream>
#include <map>
#include <random>
using namespace nemi; using namespace nemi::markup; using S=std::string;
static std::mt19937_64 rng(5); static int n(int k){return int(rng()%uint64_t(k));}
static long steps=0,differ=0; static std::map<S,long> kinds;
static S N(uint64_t v){return std::to_string(v);} static S B(bool v){return v?"1":"0";}
static S F(float v){return N(std::bit_cast<uint32_t>(v));} static S D(double v){return N(std::bit_cast<uint64_t>(v));}
template<class T> static S J(const T&v,auto f,const char*sep=","){S o;bool first=true;for(auto&x:v){if(!first)o+=sep;first=false;o+=f(x);}return o;}
static S H(const std::vector<uint8_t>&b){int64_t h=7;for(auto v:b)h=(h*1000003^int64_t(v))&0xffffffffffLL;return N(b.size())+":"+N(uint64_t(h));}
static fl_str g(const S&s){return {s.data(),int64_t(s.size())};}
static fl_arr_int I(std::vector<int>&v){return {v.data(),int64_t(v.size())};} static fl_arr_f32 I(std::vector<float>&v){return {v.data(),int64_t(v.size())};}
static fl_arr_f64 I(std::vector<double>&v){return {v.data(),int64_t(v.size())};} static fl_arr_u8 I(std::vector<uint8_t>&v){return {v.data(),int64_t(v.size())};}
static fl_arr_u64 I(std::vector<uint64_t>&v){return {v.data(),int64_t(v.size())};} static fl_arr_u32 I(std::vector<uint32_t>&v){return {v.data(),int64_t(v.size())};}
struct W{std::vector<fl_str> v;explicit W(const std::vector<S>&s){for(auto&x:s)v.push_back(g(x));}operator fl_arr_str(){return {v.data(),int64_t(v.size())};}};
static void check(const S&what,const S&a,fl_str o){S b(o.ptr?o.ptr:"",o.ptr?size_t(o.len):0);if(auto*e=try26_error())b+=S("!!")+e;++steps;if(a==b)return;size_t i=0;while(i<a.size()&&i<b.size()&&a[i]==b[i])++i;i=i>80?i-80:0;if(++differ<8)std::cout<<"differ "<<what<<"\n A "<<a.substr(i,300)<<"\n B "<<b.substr(i,300)<<"\n";}
static FrameKey fr(int i){return i==0?FrameKey{1,2,40,20}:i==1?FrameKey{1,3,40,20}:FrameKey{1,0,40,20};}
static S marks(const std::vector<Stroke>&s){std::vector<S> o;for(auto&x:s)o.push_back(N(int(x.tool)));for(auto&x:s)o.push_back(N(x.points.size()));for(auto&x:s)for(auto p:x.points){o.push_back(F(p.x));o.push_back(F(p.y));}for(auto&x:s)o.push_back(x.note);return J(o,[](const S&v){return v;});}
static float place(){int k=n(30);return k==0?-.1f:k==1?1.2f:k==2?NAN:k<12?float(n(5))/4:float(n(1000))/999;}
static S word(){static const S w[]{"","move it"," ","two\nlines","bigger","a, b ,,c","  ","\tx"};int k=n(60);if(k==0)return S(513,'n');if(k==1)return S(8193,'n');if(k==2)return S(512,'n');if(k==3)return S("a\0b",3);if(k==4)return S(8192,'q');return w[n(8)];}
static void boards(){
 Session b;Redactions h;S a;std::vector<int> ops;std::vector<float> at;std::vector<S> words;int c=60+n(200);bool manyPoints=n(12)==0;
 for(int i=0;i<c;++i){int o=n(100);if(manyPoints&&i>3&&n(200))o=20;
  o=i==0?0:o<4?0:o<18?1:o<50?2:o<66?3:o<67?4:o<70?5:o<74?6:o<82?7:o<86?8:o<87?9:o<92?10:o<94?11:o<96?12:o<97?13:14;
  ops.insert(ops.end(),{o,n(25)?0:n(3),o==1?(n(20)?n(4):n(7)-1):n(6)-1});at.push_back(place());at.push_back(place());words.push_back(word());}
 if(manyPoints)for(int i=0;i<1100;++i){ops.insert(ops.end(),{2,0,0});at.push_back(float(n(100000))/1e5f);at.push_back(.5f);words.push_back("");}
 c=int(words.size());
 for(int i=0;i<c;++i){auto f=fr(ops[3*i+1]);int k=ops[3*i+2];Point p{at[2*i],at[2*i+1]};auto&w=words[i];S s;int j=(i+1)%c;
  switch(ops[3*i]){case 0:s=B(b.beginFrame(f));break;case 1:s=B(b.beginStroke(f,Tool(k),p));break;case 2:s=B(b.appendPoint(f,p));break;case 3:s=B(b.finishStroke(f));break;case 4:s=B(b.cancelStroke(f));break;
   case 5:s=B(b.undo(f));break;case 6:s=B(b.removeStroke(f,size_t(k)));break;case 7:s=B(b.setNote(f,size_t(k),w));break;case 8:s=B(b.setComment(f,w));break;case 9:b.invalidate();break;
   case 10:s=B(h.addRect({p,{at[2*j],at[2*j+1]}}));break;case 11:h.undoRect();break;case 12:s=B(h.setTerms(w));break;case 13:h.clearRects();break;default:s=B(b.matches(f));}
  kinds["board "+N(ops[3*i])+" "+s]++;auto snap=b.snapshot(f);S boxes=J(h.rects(),[](auto&r){return F(r.a.x)+","+F(r.a.y)+","+F(r.b.x)+","+F(r.b.y);});
  auto&act=b.activeStroke();
  a+=(i?"\n":"")+N(ops[3*i])+" "+s+" "+marks(b.strokes())+" "+(act?N(int(act->tool))+J(act->points,[](auto&q){return F(q.x)+","+F(q.y);}):S("-"))+" "+b.comment()+" "+(snap?marks(snap->strokes):S("no"))+" "+boxes+" "+J(h.terms(),[](auto&t){return t;});}
 W ws(words);check("board",a,try_board(I(ops),I(at),ws));steps+=c;
}
static void editing(){
 EditSchema sc;sc.fields={{"Health","hp","",FieldKind::Integer},{"Health","rate","",FieldKind::Number},{"Move","at","",FieldKind::Vec3}};int flags=n(4);sc.spawn=flags&1;sc.remove=flags&2;
 ObjectEditBuilder c(sc,"entity:1:2");EditHistory h;S a;std::vector<int> ops;std::vector<double> v;std::vector<S> words;int cnt=40+n(300);
 static const S parts[]{"Health","Move","x"},names[]{"hp","rate","at","y"},langs[]{"lua","cpp","json",""};
 for(int i=0;i<cnt;++i){int o=n(40)==0?0:1+n(9),x=n(2),k=0;S id="p"+N(i/40*5+n(5)),one,two,three;
  if(o==0)x=n(2);
  if(o==1){one=parts[n(20)?n(2):2];two=names[n(4)];x=n(8)?(two=="at"?3:1):n(4);}
  if(o==3){one=n(10)?"tank":"no name";k=n(12)?n(8):256+n(3);}
  if(o==4){one=n(20)?"rules":S(513,'t');two=n(20)?"words":S(520,'w');three=langs[n(4)];x=n(3)?3:n(5);k=n(2)+2*(n(10)?(x==3?n(4):0):n(7));if(n(40)==0)id=S(65,'i');if(n(60)==0)id="";}
  if(o==5)k=n(7);if(o==6)x=1+n(2);if(o==7){x=n(5);k=n(4);}if(o==8){k=n(20)?n(3):33;one=n(12)?"d":S(513,'d');}if(o==6&&n(2))x=2;if(o==5&&n(2))k=1+n(2);if(o==9){x=n(4);two=n(4)?"77":n(2)?"":S(65,'b');}
  ops.insert(ops.end(),{o,x,k});for(int j=0;j<3;++j){int q=n(12);v.push_back(q==0?NAN:q==1?1e10:q==2?-1e9:q<7?double(n(100)):double(n(100000))/1700);}words.insert(words.end(),{id,one,two,three});}
 std::optional<ObjectEditBuilder> made;made.emplace(sc,"entity:1:2");
 for(int i=0;i<cnt;++i){int x=ops[3*i+1],k=ops[3*i+2];auto&id=words[4*i];auto&one=words[4*i+1];auto&two=words[4*i+2];auto&three=words[4*i+3];const double*q=&v[3*i];S s;
  switch(ops[3*i]){case 0:made.emplace(sc,x==0?"world":"entity:1:2");break;case 1:s=B(made->set(one,two,{q,size_t(x)}));break;case 2:s=B(made->remove());break;case 3:s=B(made->spawn(one,uint32_t(k),std::span<const double,3>(q,3)));break;
   case 4:{HistoryEntry e;e.id=id;e.author=EditAuthor(k&1);e.domain=EditDomain(x);e.target=one;e.summary=two;e.language=three;e.options=uint8_t(k>>1);e.tick=uint64_t(i);s=B(h.add(e));break;}
   case 5:s=B(h.outcome(id,EditOutcome(k)));break;case 6:s=B(h.choose(id,LogicOption(x)));break;case 7:s=B(h.logic(id,LogicApply(x),uint32_t(k)));break;case 8:s=B(h.parity(id,std::vector<S>(size_t(k),one)));break;default:s=B(h.carry(id,CarryOver(x),two));}
  kinds["edit "+N(ops[3*i])+" "+s]++;
  a+=(i?"\n":"")+N(ops[3*i])+" "+s+" "+made->payload().value_or("")+" "+J(h.entries(),[](auto&e){return historyLine(e)+"|"+B(e.persist)+"|"+J(e.differences,[](auto&t){return t;});},";");}
 W ws(words);check("edits",a,try_edits(I(ops),I(v),ws,flags));steps+=cnt;
}
static void clips(){
 static std::vector<uint8_t> px;if(px.empty())for(int i=0;i<64*64*4;++i)px.push_back(uint8_t(n(256)));
 std::vector<double> lim{n(3)?double(1+n(4)):.2,double(n(20)?1+n(9):0),double(n(3)?20000:2500),n(2)?.1:0.};
 ClipSubmissions s;ClipRing c({lim[0],size_t(lim[1]),size_t(lim[2]),lim[3]});ClipPerfCounters cost;std::vector<int> ops;std::vector<double> t;S a;double now=0;int serial=1;
 for(int i=0,cnt=80+n(80);i<cnt;++i){int o=n(9);o=o==0?0:o==1?1:o<6?2:o==6?3:o==7?4:5;if(n(3)==0)now+=double(n(60))/100;if(n(4))++serial;double at=n(40)?now:n(2)?-1.:NAN;int A=n(30)?serial-(o==1?n(6):0):0;A=std::max(A,0);
  int w=n(30)?1+n(64):n(3)-1,h=n(30)?1+n(64):n(3)-1,m=n(30)?16+n(64):n(3)*700;if(o==5&&n(3))A=1;
  ops.insert(ops.end(),{o,A,w,h,m});t.push_back(at);S r;
  if(o==0)s.remember(uint64_t(A),w%3==0?std::nullopt:std::optional<uint64_t>(uint64_t(int64_t(w<0?1:w))),at);
  if(o==0&&w<0)ops[ops.size()-3]=1;
  if(o==1){auto q=s.find(uint64_t(A));r=q?N(q->serial)+" "+(q->tick?N(*q->tick):S("-"))+" "+D(q->seconds):S("none");}
  if(o==2){size_t bytes=std::min(px.size(),size_t(std::max(w*h*4,0)));auto p=clipDownscale({px.data(),bytes},w,h,m);if(!p)r="none";else{p->serial=uint64_t(A);p->seconds=at;int pw=p->width,ph=p->height;S hs=H(p->rgba);bool ok=c.push(*p);r=B(ok)+" "+N(pw)+"x"+N(ph)+" "+hs;cost.complete(size_t(w*h*4),at,at*.5-1.,c.bytes(),ok);}}
  if(o==3)r=B(c.wants(at));if(o==4){if(w<0)ops[ops.size()-3]=w=1;auto f=c.key(size_t(A%8),uint64_t(w%4));r=f?N(f->epoch)+" "+N(f->serial)+" "+N(f->width)+" "+N(f->height):S("none");}
  if(o==5&&A%7==0)c.clear();
  kinds["clip "+N(o)+" "+(r=="none"?r:r.substr(0,1))]++;
  S list;for(size_t k=0;k<c.size();++k)list+=(k?",":"")+N(c.at(k)->serial);
  a+=(i?"\n":"")+N(o)+" "+r+" "+N(c.size())+" "+N(c.bytes())+" "+list+" "+N(cost.accepted)+" "+N(cost.rejected)+" "+N(cost.peakReadbackBytes)+" "+N(cost.peakRingBytes)+" "+D(cost.lastReadbackMs)+" "+D(cost.lastDownscaleMs)+" "+D(cost.peakDownscaleMs);}
 check("clip",a,try_clip(I(ops),I(t),I(px),I(lim)));steps+=long(t.size());
}
static void known(){
 auto f=fr(0);int flags=n(16);if(n(8))flags&=~1;if(n(8))flags|=2;auto now=fr(flags&1);UiCoverage ui;ui.frame=f;ui.recorded=flags&2;
 std::vector<double> dr;std::vector<int> turned,tools,counts,did,is;std::vector<float> pts;std::vector<S> notes,names;std::vector<uint64_t> m;std::vector<double> ms;
 int boxes=n(30)?n(8):530;for(int k=0;k<boxes;++k){double x=n(60)-10,y=n(40)-10;double b[4]{x,y,x+n(20)-(n(20)?0:20),y+n(20)};if(n(60)==0&&boxes<100)b[n(4)]=NAN;turned.push_back(boxes<100&&n(25)==0);dr.insert(dr.end(),b,b+4);ui.add(b[0],b[1],b[2],b[3],turned.back());}
 Annotation an;an.frame=now;for(int k=n(6);k--;){Stroke s;s.tool=Tool(n(4));int c=s.tool==Tool::Pen?2+n(5):n(20)?2:3;for(int j=0;j<c;++j)s.points.push_back({n(40)?float(n(100))/99:2.f,float(n(100))/99});tools.push_back(int(s.tool));counts.push_back(c);for(auto p:s.points){pts.push_back(p.x);pts.push_back(p.y);}notes.push_back(s.note);an.strokes.push_back(s);}
 std::vector<uint8_t> mask;int alpha=flags>>2&3;if(alpha==3){flags&=~4;alpha=2;}if(alpha)ui.alphaEvidence=std::make_shared<UiAlphaEvidence>();if(alpha==1)ui.alphaEvidence->frame=now;if(alpha==2){for(int k=0;k<800;++k)mask.push_back(uint8_t(n(3)?n(256):n(2)*255));ui.alphaEvidence->frame=now;ui.alphaEvidence->done=true;ui.alphaEvidence->alpha=mask;}
 S a=N(ui.draws)+" "+B(ui.fullFrame)+" "+J(ui.regions,[](auto&b){return F(b.left)+","+F(b.top)+","+F(b.right)+","+F(b.bottom);});
 for(auto&s:an.strokes){auto o=ui.possibleOverlap(now,s);a+=o?(*o?"\n1":"\n0"):"\n-1";}
 a+="\n"+uiCoverageReport(an,ui).value_or("");
 PostExecution p;p.frame=f;for(int k=n(30)?n(6):70;k--;){static const S e[]{"bloom","fog","no name!","","grain_2"};names.push_back(e[n(12)?(n(2)?0:n(2)?1:4):n(5)]);did.push_back(n(32));int d=did.back();p.add({names.back(),bool(d&1),bool(d&2),bool(d&4),bool(d&8),bool(d&16)});}
 for(int k=0;k<6;++k)m.push_back(uint64_t(n(10)?1+n(k==4?3:k==5?60:100):n(2)*20000));if(n(3)==0){m[2]=m[0];m[4]=now.serial;m[5]=40;}for(int k=0;k<8;++k)is.push_back(n(2));float ev=n(12)?float(n(100))/7-4:n(2)?NAN:INFINITY;
 p.viewId=m[0];p.sequence=m[1];p.sourceWidth=uint32_t(m[2]);p.sourceHeight=uint32_t(m[3]);p.quality=unsigned(m[4]);p.compositorPasses=unsigned(m[5]);
 p.sceneReady=is[0];p.hdr=is[1];p.compositeEncoded=is[2];p.toneMapping=is[3];p.manualExposure=is[4];p.graphFallback=is[5];p.reactiveAccepted=is[6];p.velocityAccepted=is[7];p.manualEV=ev;
 auto told=postExecutionReport(now,p);a+="\n"+told.value_or("");kinds[told?"effects told":"effects not"]++;
 a+="\n"+B(postExecutionMatches(now,m[0],m[1],m[2],m[3],m[4],int(m[5]),20));
 std::vector<PerfEntry> in;for(size_t k=0;k<names.size();++k){ms.push_back(n(20)?double(n(1000))/13:n(2)?-1.:NAN);in.push_back({names[k],ms[k]});}
 PerfFrame pf;pf.serial=m[1];pf.backend="dev";pf.cpu=perfAggregate(in);pf.drawCalls=3;pf.gpuEncoders=4;pf.gpuDropped=uint32_t(flags&1);pf.gpuAvailable=ev>=0;pf.gpuFrameMs=double(ev);
 if(!(ev==ev)){pf.gpuAvailable=true;}
 a+="\n"+perfReport(pf);W no(notes),na(names);
 check("facts",a,try_facts(I(dr),I(turned),I(tools),I(counts),I(pts),no,na,I(did),I(m),I(is),ev,flags,I(mask),I(ms)));
}
// Answers at once, or never; the same for both.
struct Dev:TraceDevice{uint64_t seed=0;bool texture=true,color=true,depth=true;int late=0,bad=0;std::vector<uint8_t> main;std::vector<std::shared_ptr<void>> held;
 std::vector<uint8_t> bytes(gfx::TextureInfo t){std::mt19937 r(uint32_t(seed)^uint32_t(t.format));size_t c=size_t(t.width)*size_t(t.height);std::vector<uint8_t> o;
  std::vector<float> z(c);std::mt19937 q{uint32_t(seed)};for(auto&v:z){int k=int(q()%12);v=k==0?1.f:k==1?NAN:k==2?-.5f:float(q()%1000)/1000;}
  auto put=[&](const void*p,size_t s){auto*b=static_cast<const uint8_t*>(p);o.insert(o.end(),b,b+s);};
  if(t.format==gfx::PixelFormat::Depth)put(z.data(),c*4);
  else if(t.format==gfx::PixelFormat::RGBA32F)for(size_t i=0;i<c;++i){float v[4]{r()%9?z[i]:.25f,r()%20?float(r()%5):r()%2?.5f:70000.f,r()%30?0.f:float(r()%3),r()%15?1.f:0.f};put(v,16);}
  else for(size_t i=0;i<c;++i){uint8_t v[4]{uint8_t(r()%6),0,0,0};if(r()%40==0)v[0]=v[1]=v[2]=v[3]=255;if(t.format!=gfx::PixelFormat::RGBA8||bad==9)for(auto&x:v)x=uint8_t(r());put(v,4);}
  if(bad==1&&!o.empty())o.pop_back();if(bad==2)o.resize(o.size()+4);return o;}
 bool readTextureAsync(gfx::TextureHandle t,gfx::TextureReadbackDesc d,TextureReadFn to)override{note("read",{double(t.id),double(d.mipLevel)});if(!texture)return false;auto i=textures.at(t.id);if(late&1)return held.push_back(std::make_shared<TextureReadFn>(to)),true;gfx::TextureReadbackResult r;r.width=i.width+(bad==3);r.height=i.height-(bad==4);r.format=bad==5?gfx::PixelFormat::R8:i.format;r.pixels=bytes(i);to(std::move(r));return true;}
 bool readColorTextureAsync(gfx::TextureHandle t,std::function<void(int,int,std::vector<uint8_t>)> to)override{note("color",{double(t.id)});if(!color)return false;auto i=textures.at(t.id);if(late&1)return true;to(i.width+(bad==3),i.height,bytes(i));return true;}
 bool readDepthTextureAsync(gfx::TextureHandle t,std::function<void(int,int,std::vector<uint8_t>)> to)override{note("depth",{double(t.id)});if(!depth)return false;auto i=textures.at(t.id);if(late&2)return true;auto b=bytes(i);if(bad==6)b.resize(b.size()-4);to(i.width+(bad==7),i.height,b);return true;}
};
static S own(const std::optional<PixelOwnership>&o){if(!o)return "none";return N(int(o->coverage))+" "+N(o->owners.size()*2)+" "+H(o->rgba)+" "+J(o->depth,[](float v){return v==v?F(v):S("nan");})+" "+J(o->draws,[](uint32_t v){return N(v);});}
static void reads(){
 Dev A;uint64_t seed=rng();int w=1+n(12),h=1+n(9);int kind=n(4);gfx::PixelFormat want=kind==0?gfx::PixelFormat::RGBA8:kind==1?gfx::PixelFormat::RGBA32F:kind==2?gfx::PixelFormat::RGBA8_sRGB:gfx::PixelFormat::RGBA8;
 auto tex=[&](gfx::PixelFormat p){gfx::TextureInfo t;t.width=w+(n(40)==0);t.height=h+(n(40)==0);t.format=n(40)?p:gfx::PixelFormat::R8;t.sampleCount=n(40)?1:4;t.depthReplay=n(30)!=0;return t;};
 A.textures[1]=tex(want);A.textures[2]=tex(gfx::PixelFormat::Depth);A.fence=uint64_t(n(30)?7:8);A.seed=seed;A.texture=n(8);A.color=n(3);A.depth=n(15);A.late=n(12)?0:n(4);A.bad=n(3)?0:n(10);A.healthy=n(20);A.about.backend=n(8)?gfx::Backend::Metal:gfx::Backend::Vulkan;
 Dev C=A;FrameKey f{n(40)?3u:0u,7,uint32_t(w),uint32_t(h)},now=n(12)?f:FrameKey{3,9,uint32_t(w),uint32_t(h)};std::vector<PixelOwner> who;for(int k=n(15)?1+n(5):0;k--;)who.push_back({n(50)?uint64_t(kind==1&&n(3)?3:1):0,n(60)?uint64_t(1+n(9)):0xffffffffull});std::vector<uint32_t> draws;for(int k=n(4)?int(who.size()):n(5);k--;)draws.push_back(uint32_t(n(50)));if(kind==3){draws={1,2,3,4,5};}
 int cover=n(30)?n(3):n(2)?-1:3,t=n(40)?1:n(2)*9,d=n(30)&&(kind==1||n(4))?2:0,dom=kind==1&&n(3)==0,wanted=n(20)?dom:!dom;if(kind!=1)wanted=0;bool cancel=n(20)==0;if(kind)cancel=false;
 S a;std::vector<PixelOwner> keep=who;
 if(kind==0){PixelReadback r;if(!r.begin(A,f,PixelCoverage(cover),who,{uint32_t(t)},{uint32_t(d)}))a="refused";else{a="read "+B(r.pending())+" ";if(cancel)r.cancel();if(r.pending())a+="none none";else{a+=own(r.take(now));a+=" "+own(r.take(now));}}}
 else if(kind==1){auto r=OpaqueMetadataReadback::schedule(A,f,who,{uint32_t(t)},{uint32_t(d)},draws,PixelOwnerDomain(dom));if(!r)a="refused";else{a="read "+B(!r->ready())+" ";a+=own(r->take(now,PixelOwnerDomain(wanted)));a+=" "+own(r->take(now,PixelOwnerDomain(wanted)));}}
 else if(kind==2){auto r=scheduleUiAlphaReadback(A,f,{uint32_t(t)});a=r?"read "+B(!r->done)+" "+H(r->alpha)+" "+H({}):S("refused");}
 else{auto r=scheduleReactiveReadback(A,f,{uint32_t(t)},{});a=r?"read "+B(!r->done)+" "+H(r->weights)+" "+H({}):S("refused");}
 kinds["read "+N(kind)+" "+(a=="refused"?a:a.find("none")!=S::npos&&a.find("none none")!=S::npos?S("nothing"):S("some"))]++;
 std::vector<uint64_t> F1{f.epoch,f.serial,f.width,f.height},F2{now.epoch,now.serial,now.width,now.height},O;for(auto&o:keep){O.push_back(o.world);O.push_back(o.entity);}std::vector<int> x{kind,cover,t,d,dom,wanted};
 gfx::DeviceDoor door(C);check("reads "+N(kind),a,try_reads(door.door(),I(F1),I(F2),I(O),I(draws),I(x),cancel));if(A.hash!=C.hash||A.calls!=C.calls){if(++differ<8)std::cout<<"differ device "<<kind<<" "<<A.calls<<" "<<C.calls<<"\n";}
}
int main(int c,char**v){int many=c>1?atoi(v[1]):100;rng.seed(c>2?uint64_t(atoi(v[2])):5);for(int i=0;i<many;++i){boards();editing();clips();for(int k=0;k<5;++k)known();for(int k=0;k<30;++k)reads();}
 if(c>3)for(auto&[k,x]:kinds)std::cout<<k<<": "<<x<<"\n";std::cout<<"steps "<<steps<<" differ "<<differ<<"\n";return differ!=0;}
