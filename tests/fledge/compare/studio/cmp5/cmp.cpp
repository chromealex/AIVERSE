#include "$NEMI_COMPARE/old/studio-native/StudioWorldProcessesGizmos.h"
#include "$NEMI_COMPARE/old/studio-native/StudioWorldProcessesEditing.h"
#include "apps/studio-native/StudioSceneMarks.h"
#include <cstdio>
#include <map>
#include <algorithm>
#include <iterator>
#include <iostream>
using namespace nemi; using namespace nemi::studio;
namespace oldm=worldprocess_gizmos; namespace olde=worldprocess_edit; namespace wp=lib::worldprocess;
static uint32_t st=7; int below(int n){st=st*1664525u+1013904223u;return int((st>>8)%uint32_t(n));}
const char* const procs[]={"MorphNode","MorphSpring","MorphForce","CrowdAgent","CrowdSlot","CrowdPreference","ImprintCell","ImprintLink","ImprintDeposit","ImprintTracker","CircuitNode","CircuitWire","CircuitGate","CircuitSwitch","CircuitDevice","GranularField","GranularSource","EvolveArea","EvolveRegion","EvolvePressure","SocietyPerson","SocietyContact","SocietyMessage","SocietyNpcTrigger","EchoPortal","EchoEmitter","FractureBond","AetherDuct"};
const char* const names[]={"","a","b","c","d","gone"};
Json defaults(const std::string& id){return wp::linked::supports(id)?wp::linked::defaults(id):wp::extended::supports(id)?wp::extended::defaults(id):wp::extendedLinks::defaults(id);}
long cases=0,bad=0;
bool near(float a,float b){return a==b||std::fabs(a-b)<=2e-5f*std::max(1.f,std::fabs(b));}
static std::map<std::string,int> kinds;
void diff(const char* what,const std::string& s){++bad;if(++kinds[what]<7)std::cout<<what<<": "<<s<<"\n";}
std::string say(const StudioScene::OverlayShape& s){char b[300];std::snprintf(b,300,"k%d a(%g %g %g) b(%g %g %g) r%g t%g c(%d %d %d) '%s'",s.kind,s.a.x,s.a.y,s.a.z,s.b.x,s.b.y,s.b.z,s.radius,s.thickness,s.r,s.g,s.bl,s.text.c_str());return b;}
bool same(const StudioScene::OverlayShape& a,const StudioScene::OverlayShape& b){return a.kind==b.kind&&near(a.a.x,b.a.x)&&near(a.a.y,b.a.y)&&near(a.a.z,b.a.z)&&near(a.b.x,b.b.x)&&near(a.b.y,b.b.y)&&near(a.b.z,b.b.z)&&near(a.radius,b.radius)&&near(a.thickness,b.thickness)&&a.r==b.r&&a.g==b.g&&a.bl==b.bl&&a.text==b.text;}
std::vector<std::string> sorted(const std::vector<StudioScene::OverlayShape>& v){std::vector<std::string> o;for(auto s:v){auto q=[](float& f){f=std::round(f*200)/200+0.f;};q(s.a.x);q(s.a.z);q(s.b.x);q(s.b.z);o.push_back(say(s));}std::sort(o.begin(),o.end());return o;}
int main(){
  const char* layers[]={"combined","fertility","pollution","succession","durability","off"};
  for(int round=0;round<3000;++round){
    editor::MapDoc map;const int n=2+below(5);
    for(int i=0;i<n;++i){editor::DocEntity e;e.id=i<4?names[i+1]:"";e.type="unit";e.x=float(below(4000))/100.f-10;e.z=float(below(4000))/100.f-10;
      Json c=Json::object();
      for(int k=below(5);k>0;--k){std::string id=procs[below(28)];Json d=defaults(id);
        std::vector<std::string> ks;for(auto&[key,v]:d.members())ks.push_back(key);
        for(auto&key:ks){auto v=d[key];if(v.isString()&&v.str().size()!=16)d.set(key,Json::string(names[below(6)]));
          else if(v.isNumber()&&!below(3)){d.set(key,Json::number(int64_t(below(2)?below(2000):below(1000000)*1000)));}
          else if(v.type()==Json::Type::Bool)d.set(key,Json::fromBool(below(2)));}
        if(!below(30))d=Json::number(int64_t(4));c.set(id,d);}
      if(below(3)){Json a=defaults("EvolveArea");a.set("halfWidthCm",Json::number(int64_t(50+below(3000))));a.set("halfDepthCm",Json::number(int64_t(50+below(3000))));a.set("offsetXcm",Json::number(int64_t(below(1000)-500)));a.set("offsetZcm",Json::number(int64_t(below(1000)-500)));a.set("enabled",Json::fromBool(below(5)));c.set("EvolveArea",a);if(below(8))c.set("EvolveRegion",defaults("EvolveRegion"));}
      e.extra=Json::object();e.extra.set("components",c);
      if(below(2)){Json g=Json::object();g.set("cellSizeMetres",Json::number(double(below(400))/100));g.set("radiusMetres",Json::number(double(below(6000))/10));e.extra.set("worldProcessGizmo",g);}
      map.data.entities.push_back(e);}
    // marks (order within an object may differ)
    const char* layer=layers[below(6)];
    std::vector<StudioScene::OverlayShape> now;marks::draw(marks::ofMap(map,layer),now);
    ++cases;{auto a=sorted(oldm::collect(map,{},layer)),b=sorted(now);if(a!=b){std::string t;std::vector<std::string> x,y;std::set_difference(a.begin(),a.end(),b.begin(),b.end(),std::back_inserter(x));std::set_difference(b.begin(),b.end(),a.begin(),a.end(),std::back_inserter(y));for(auto&q:x)t+="\n   -"+q;for(auto&q:y)t+="\n   +"+q;t=t.substr(0,900);diff("map",t+" n"+std::to_string(a.size())+" "+std::to_string(b.size()));}}
    // handles
    const std::string owner="entity:@"+map.data.entities[0].id;
    const auto old=olde::handles(map,owner);
    const Json hs=marks::dragStep("handles",marks::dragFacts(map,owner,{owner},{}));
    ++cases;if(old.size()!=hs.size()&&old.size()<48)diff("handles",std::to_string(old.size())+" "+std::to_string(hs.size()));
    else for(size_t i=0;i<old.size();++i){const auto at=marks::place(hs[i]["at"]);const auto&o=old[i];
      if(int(o.mode)!=hs[i].getInt("mode")||o.owner!=hs[i].getStr("owner")||o.component!=hs[i].getStr("component")||o.key!=hs[i].getStr("key")||o.targetType!=hs[i].getStr("target")||!near(at.x,o.position.x)||!near(at.y,o.position.y)||!near(at.z,o.position.z)||!near(float(hs[i]["base"].toDouble()),o.baseline))diff("handle",std::to_string(int(o.mode))+" "+o.owner+" "+o.component+" "+o.key+" "+o.targetType+" "+std::to_string(o.position.y)+" "+std::to_string(o.baseline)+" | "+o.component+"."+o.key+" "+hs[i].dump(-1)+" old "+std::to_string(o.position.x)+" "+std::to_string(o.position.z));}
    // drags
    std::vector<std::string> sel;for(int i=0;i<std::min(n,4);++i)if(!i||below(2))sel.push_back("entity:@"+map.data.entities[size_t(i)].id);
    render::float3 mid{};const bool has=olde::groupCentroid(map,sel,mid);
    ++cases;{Json g=marks::dragStep("group",marks::dragFacts(map,{},sel,{}));if(has!=!g.isNull())diff("group","");else if(has&&(std::abs(g.getInt("pivotXcm")-std::llround(double(mid.x)*100))>1||std::abs(g.getInt("pivotZcm")-std::llround(double(mid.z)*100))>1))diff("middle",g.dump(-1));}
    for(size_t i=0;i<old.size();++i){if(old[i].mode==olde::Handle::Mode::Reference)continue;
      const auto& e=map.data.entities[0];render::float3 m{old[i].position.x+float(below(600)-300)/100.f,0,old[i].position.z+float(below(600)-300)/100.f};
      const bool snap=below(2),both=below(2);float v=0;bool ok=olde::extent(e,old[i],m,v);bool edge=false;std::string snapped;
      if(ok&&old[i].component=="EvolveArea"&&snap){auto s=olde::snapNeighborEdge(map,e,old[i].mode,v,100.f);if(s.found){v=s.valueCm;edge=true;snapped=s.targetId;}else v=std::round(v/100.f)*100.f;}
      Json d=hs[i];d.set("snap",Json::fromBool(snap));d.set("both",Json::fromBool(both));d.set("label",Json::string("L"));
      auto f=marks::dragFacts(map,owner,sel,{},d);f.set("ground",marks::point(m));Json r=marks::dragStep("move",f);
      ++cases;if(ok!=r.getBool("valid")||(ok&&(!near(float(r["value"].toDouble()),v)||r["edge"].getStr("name")!=snapped))){diff("move",old[i].key+" old "+std::to_string(v)+" "+snapped+" new "+r.dump(-1));continue;}
      if(!ok||old[i].component!="EvolveArea")continue;
      olde::AreaPreview p;const bool may=olde::previewArea(e,old[i].mode,double(v),both,p);
      std::vector<StudioScene::OverlayShape> made;auto g=marks::dragFacts(map,owner,sel,{},r);g.set("before",Json::number(int64_t(0)));marks::draw(marks::dragStep("draw",g),made);
      std::vector<StudioScene::OverlayShape> want;if(may)oldm::rectangle(want,{float(p.centerX),.38f,float(p.centerZ)},float(p.halfWidth*2),float(p.halfDepth*2),100,255,160);
      std::vector<StudioScene::OverlayShape> got;for(auto&s:made)if(s.kind==1&&near(s.a.y,.38f))got.push_back(s);
      ++cases;if(sorted(want)!=sorted(got))diff("area",std::to_string(want.size())+" "+std::to_string(got.size())+(want.size()&&got.size()?say(want[0])+" | "+say(got[0]):""));
      if((olde::alongX(old[i].mode)||olde::alongZ(old[i].mode))&&sel.size()>1){
        std::vector<olde::AreaPreview> rows;render::float3 piv{};want.clear();got.clear();
        if(olde::previewGroupResize(map,sel,e.id,old[i].mode,double(v),both,rows,piv))for(auto&q:rows)oldm::rectangle(want,{float(q.centerX),.47f,float(q.centerZ)},float(q.halfWidth*2),float(q.halfDepth*2),255,195,90);
        for(auto&s:made)if(s.kind==1&&near(s.a.y,.47f))got.push_back(s);
        ++cases;if(sorted(want)!=sorted(got))diff("group area",std::to_string(want.size())+" "+std::to_string(got.size())+(want.size()&&got.size()?say(want[0])+" | "+say(got[0]):""));}
    }
    if(sel.size()>1){Json a=Json::object();const int nx=50+below(200),nz=50+below(200);const bool alone=below(2);a.set("pivot",Json::string(alone?"individual":"shared"));a.set("scaleNumerator",Json::number(int64_t(nx)));a.set("scaleNumeratorZ",Json::number(int64_t(nz)));
      auto f=marks::dragFacts(map,{},sel,{});f.set("asked",a);std::vector<StudioScene::OverlayShape> made,want,got;marks::draw(marks::dragStep("draw",f),made);
      std::vector<olde::AreaPreview> rows;if(has&&olde::previewGroupScale2D(map,sel,nx,100,nz,100,std::llround(double(mid.x)*100),std::llround(double(mid.z)*100),rows,alone))for(auto&q:rows)oldm::rectangle(want,{float(q.centerX),.62f,float(q.centerZ)},float(q.halfWidth*2),float(q.halfDepth*2),90,210,255);
      for(auto&s:made)if(s.kind==1)got.push_back(s);
      ++cases;if(sorted(want)!=sorted(got))diff("asked",std::to_string(want.size())+" "+std::to_string(got.size())+(want.size()&&got.size()?say(want[0])+" | "+say(got[0]):""));}
  }
  std::cout<<cases<<" cases, "<<bad<<" differ\n";
}
