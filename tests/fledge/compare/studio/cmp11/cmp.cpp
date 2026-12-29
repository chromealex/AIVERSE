#include "apps/studio-native/StudioAuthoredLights.h"
#include "apps/studio-native/StudioRuntimeInspect.h"
#include "apps/studio-native/StudioRuntimeEdit.h"
#include <chrono>
#include <iostream>
#include <random>
#include <sstream>
namespace nemi::was { using namespace nemi::studio;
#include "old.inc"
}
using namespace nemi;
static std::mt19937 g(7);
static int r(int n){return int(g()%unsigned(n));}
static std::string num(){
    static const char* odd[]={"0","1","-1","0.5","99999999999","-99999999999","1000000","1000001","0.25","0.75","-0.1","100000","10000","0.0000001","45","180"};
    if(r(3)==0)return odd[r(16)];
    std::ostringstream o;o<<std::fixed;o.precision(r(9));o<<(double(g())/4294967296.0-.3)*std::pow(10.,r(4)-1);return o.str();
}
static std::string val(){switch(r(14)){case 0:return "\"x\"";case 1:return "null";case 2:return "[1,2]";case 3:return "true";default:return num();}}
static std::string pick(std::initializer_list<const char*> l){return "\""+std::string(l.begin()[r(int(l.size()))])+"\"";}
static std::string lamp(){
    if(r(20)==0)return val();
    std::string s="{";auto add=[&](std::string k,std::string v){if(r(2))return;if(s.size()>1)s+=",";s+="\""+k+"\":"+v;};
    for(auto k:{"x","z","height","radius","intensity","halo","sourceRadius","yaw","length","pitch","angle","softness"})add(k,val());
    add("pos","["+val()+","+val()+"]");add("color","["+val()+","+val()+","+val()+"]");if(r(9)==0)add("color",val());
    add("type",pick({"sphere","tube","spot","spot","no"}));add("shadowMode",r(5)?pick({"auto","vsm","rayTraced","hybrid","off","x"}):val());
    add("bake",pick({"baked","mixed","x"}));add("nightOnly",r(4)?"true":val());return s+"}";
}
static bool near(float a,float b){return a==b||(std::isnan(a)&&std::isnan(b))||std::abs(a-b)<=2e-5f*std::max(1.f,std::max(std::abs(a),std::abs(b)));}
static int bad=0;static void say(const std::string& s){if(bad++<12)std::cout<<s<<"\n";}
int main(){
    double worst=0;auto diff=[&](float a,float b){worst=std::max(worst,double(std::abs(a-b))/std::max(1.f,std::abs(a)));return !near(a,b);};
    long n=0,lamps=0;double to=0,tn=0;using C=std::chrono::steady_clock;
    for(int i=0;i<40000;++i){
        editor::MapDoc doc;std::string s="{";
        if(r(8)){s+="\"lighting\":{\"q\":0";for(auto k:{"time","nightLevel","clouds","storm"})if(r(2))s+=std::string(",\"")+k+"\":"+val();
            if(r(2))s+=",\"sunDir\":["+val()+","+val()+","+val()+"]";s+="},";}
        s+="\"lights\":[";int c=r(7);for(int k=0;k<c;++k)s+=(k?",":"")+lamp();s+="]}";
        doc.data.extra=Json::parse(s);doc.data.worldSpace=r(2);
        const size_t limit=r(3)?SIZE_MAX:size_t(r(5));const bool baked=r(2);
        auto a=was::studioAuthoredLights(doc,1.5f,limit,baked);auto b=studio::studioAuthoredLights(doc,1.5f,limit,baked);++n;
        bool wrong=a.size()!=b.size();
        for(size_t k=0;!wrong&&k<a.size();++k){const auto&x=a[k];const auto&y=b[k];++lamps;
            for(auto [p,q]:{std::pair{x.pos.x,y.pos.x},{x.pos.y,y.pos.y},{x.pos.z,y.pos.z},{x.radius,y.radius},{x.intensity,y.intensity},{x.color.x,y.color.x},{x.color.y,y.color.y},{x.color.z,y.color.z},{x.halo,y.halo},{x.sourceRadius,y.sourceRadius},{x.halfLength,y.halfLength},{x.dir.x,y.dir.x},{x.dir.y,y.dir.y},{x.dir.z,y.dir.z},{x.cosOuter,y.cosOuter},{x.cosInner,y.cosInner}})wrong|=diff(p,q);
            wrong|=x.key!=y.key||x.shadowMode!=y.shadowMode;}
        if(wrong)say("lamps "+s+" "+std::to_string(a.size())+" "+std::to_string(b.size()));
        const auto d=was::previewDocumentDay(doc);const auto e=studio::previewDocumentDay(doc);
        if(diff(d.sun,e.sun)|diff(d.ambient,e.ambient)|diff(d.clouds,e.clouds)|diff(d.night,e.night))say("day "+s);
        const auto u=was::studioMapEnvironment(doc,d);const auto v=studio::studioMapEnvironment(doc,e);
        if(diff(u.sunDir.x,v.sunDir.x)|diff(u.sunDir.y,v.sunDir.y)|diff(u.sunDir.z,v.sunDir.z)|diff(u.sunIntensity,v.sunIntensity)|diff(u.skyColor.x,v.skyColor.x))say("sun "+s+" "+std::to_string(u.sunDir.x)+" "+std::to_string(v.sunDir.x));
    }
    std::cout<<n<<" maps "<<lamps<<" lamps, worst "<<worst<<", differ "<<bad<<"\n";bad=0;
    for(int i=0;i<200000;++i){
        std::string s;const char* w[]={"sid:","cell:","ref:"," ","\t","\n","12","a","sid","1,2,3","\"","\\","é",".","tank","\r","\v"};
        for(int k=r(9);k-->0;)s+=w[r(17)];
        was::Filter a(s);studio::StudioRuntimeInspect::Filter b(s);
        if(a.shared!=b.shared||a.stable!=b.stable||a.cell!=b.cell||a.handle!=b.handle)say("query "+Json::string(s).dump(-1));
        std::string t;for(int k=r(19);k-->0;)t+="0123456789..-e"[r(20)?r(10):r(14)];
        std::string x,y;try{x=std::to_string(q16(was::decimal(t)));}catch(const std::exception&e){x=e.what();}
        try{y=std::to_string(q16(studio::StudioRuntimeEdit::decimal(t)));}catch(const std::exception&e){y=e.what();}
        if(x!=y)say("decimal "+t+" "+x+" | "+y);
    }
    std::cout<<"200000 queries and values, differ "<<bad<<"\n";
    editor::MapDoc doc;std::string s="{\"lighting\":{\"time\":0.9,\"sunDir\":[1,2,3]},\"lights\":[";for(int k=0;k<200;++k)s+=std::string(k?",":"")+"{\"x\":1.5,\"z\":2,\"type\":\"spot\",\"yaw\":30,\"color\":[1,0.5,0.2]}";doc.data.extra=Json::parse(s+"]}");
    auto time=[&](const char* name,auto f){double best=1e9;for(int k=0;k<9;++k){auto t=C::now();for(int j=0;j<50;++j)f();best=std::min(best,std::chrono::duration<double,std::micro>(C::now()-t).count()/50);}std::cout<<name<<" "<<best<<" us\n";};
    time("200 lamps old",[&]{was::studioAuthoredLights(doc);});time("200 lamps new",[&]{studio::studioAuthoredLights(doc);});
    const auto d=was::previewDocumentDay(doc);
    time("sky old",[&]{was::studioMapEnvironment(doc,d);});time("sky new",[&]{studio::studioMapEnvironment(doc,d);});
    time("query old",[&]{was::Filter("tank sid:4 red");});time("query new",[&]{studio::StudioRuntimeInspect::Filter("tank sid:4 red");});
}
