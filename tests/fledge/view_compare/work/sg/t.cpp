#include "engine/render/graph/ShaderGraph.h"
#include "old/ShaderGraph.h"
#include <random>
#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <filesystem>
using namespace nemi;
std::mt19937 rng;
int R(int n){return int(rng()%unsigned(n));}
bool P(double p){return rng()<p*4294967296.0;}
std::string pick(std::initializer_list<const char*> l){return *(l.begin()+R(int(l.size())));}
std::string num(){switch(R(14)){case 0:return "1e5";case 1:return "1000001";case 2:return "-1000000";case 3:return "1e999";case 4:return "0.00000001";case 5:return "-0";case 6:return "-0.000000001";case 7:return "0.000000005";case 8:return "2.5e-9";default:{char b[64];snprintf(b,64,"%.*f",R(10),(double(rng())-2147483648.0)/std::pow(10,R(10)));double x=strtod(b,0);if(std::abs(x)>1e6)return "3";return b;}}}
std::string sumx(int d){
    if(d<=0||P(.2)){switch(R(12)){case 0:return "a";case 1:return "b";case 2:return "c";case 3:return "d";case 4:return "pi";case 5:return "time";case 6:return pick({"x","sg_uv","1.2.3","1e","1e9",".5","2.","1.5e-2","1E+1","007",".","$","a.q","abc","0x10","1e2.3"});case 7:return "a."+pick({"x","y","z","w","r","g","b","a","xyzw","wzyx","rgba","bgra","xy","xyxr","aaaa","www"});default:return std::to_string(R(100))+"."+std::to_string(R(1000));}}
    switch(R(9)){case 0:case 1:return sumx(d-1)+pick({"+","-","*","/"," + "," * "})+sumx(d-1);case 2:return "("+sumx(d-1)+")";case 3:return pick({"-","+","--","-+"})+sumx(d-1);
    case 4:return "("+sumx(d-1)+")."+pick({"x","xyzw","r","rgb","wwww"});
    case 5:return pick({"sin","cos","tan","abs","sign","floor","ceil","fract","sqrt","exp","exp2","log","log2","normalize","saturate","length","vec4","min","nope"})+"("+sumx(d-1)+")";
    case 6:return pick({"dot","min","max","step","pow","mod","atan2","mix"})+"("+sumx(d-1)+","+sumx(d-1)+")";
    case 7:return pick({"mix","clamp","smoothstep","dot"})+"("+sumx(d-1)+","+sumx(d-1)+","+sumx(d-1)+")";
    default:return P(.5)?"vec4("+sumx(d-1)+","+sumx(d-1)+","+sumx(d-1)+","+sumx(d-1)+")":pick({"(","a)","a b","a+","sin()","sin(a,"})+"";}
}
Json value(){return P(.5)?Json::numberText(num()):[]{Json l=Json::array();int n=P(.95)?4:R(6);for(int i=0;i<n;++i)l.push(P(.98)?Json::numberText(num()):Json::string("x"));return l;}();}
Json graph(double bad){
    const auto& ops=render::oldgraph::catalog();
    Json g=Json::object();const char* doms[]={"material","postfx","particle"};
    std::string dom=doms[R(3)];
    if(!P(bad))g.set("version",P(bad)?Json::numberText(num()):Json::numberText(P(.9)?"1":"1.25"));
    g.set("domain",P(bad)?Json::string("other"):Json::string(dom));
    if(P(.1))g.set("minQuality",P(.8)?Json::string(pick({"low","medium","high","ultra"})):Json::numberText("1"));
    if(P(.3)){Json p=Json::object();for(int i=R(4);i-->0;)p.set("p"+std::to_string(R(4)),value());if(P(bad))p.set("",value());g.set("parameters",P(bad)?Json::array():p);}
    if(P(.1))g.set("nodeBudget",P(.9)?Json::numberText(std::to_string(R(200))):Json::numberText(num()));
    if(P(.3))g.set("sampleBudget",P(.95)?Json::numberText(std::to_string(R(18))):Json::numberText(num()));
    int n=1+R(P(.03)?200:14);Json ns=Json::array();
    auto id=[&](int i){return "n"+std::to_string(i);};
    for(int i=0;i<n;++i){Json q=Json::object();if(!P(bad))q.set("id",Json::string(P(bad)?std::string(70,'x'):id(i)));
        const render::oldgraph::Op* o;do o=&ops[size_t(R(int(ops.size())))];while(!P(bad)&&!render::oldgraph::supports(*o,dom));
        std::string on=o->id;if(P(.12))on="expression";
        q.set("op",Json::string(P(bad)?"zzz":on));
        Json in=Json::array();int c=on=="expression"?R(P(bad)?7:5):P(bad)?R(6):o->inputs;
        for(int k=0;k<c;++k)in.push(Json::string(id(P(bad)?R(n+2):i?R(i):n+7)));
        if(i==0&&c){on="input";q.set("op",Json::string(on));in=Json::array();}
        if(c||P(.3))q.set("inputs",P(bad)?Json::object():in);
        if(on=="expression"&&!P(.05))q.set("expr",P(bad)?value():Json::string(sumx(P(bad)?6:2)));
        if(on=="constant"||on=="parameter"||P(.1))q.set("value",value());
        if(on=="parameter"&&P(.8))q.set("name",Json::string(P(bad)?"":"p"+std::to_string(R(4))));
        if(P(.2)||on.starts_with("sample"))q.set("texture",Json::string(P(.03)?pick({"","/a.png","../b.png","a\\b","c:d"}):on.starts_with("sampleRadiance")?pick({"@radiance","l.exr","l.hdr","l.dds","l.ktx2",P(.1)?"a.png":"l.exr"}):pick({"a.png","b.png","c.png",P(.1)?"@radiance":"d.png",P(.1)?"e.png":"a.png"})));
        if(P(.15))q.set("srgb",Json::fromBool(P(.5)));
        if(on=="swizzle"&&P(.9))q.set("mask",Json::string(P(.9)?pick({"rgba","bgra","rrrr","agrb"}):pick({"rgb","xyzw","rgbax",""})));
        if(P(.2))q.set("position",P(.9)?Json::parse("[1,2.5]"):Json::parse("[1]"));
        ns.push(q);}
    g.set("nodes",ns);
    Json out=Json::object();if(!P(bad))out.set("color",Json::string(id(P(.6)?n-1:R(n+(P(bad)?1:0)))));
    if(dom=="material"||P(bad))for(auto k:{"roughness","metallic","occlusion","emission","vertexOffset","vertexNormal","normal","subsurfaceColor","thickness","transmission","odd"})if(P(std::string(k)=="odd"?bad:.12))out.set(k,P(bad)?Json::numberText("1"):Json::string(id(R(n))));
    g.set("outputs",out);return g;
}
template<class C,class T> std::string all(C f,const Json& g,const std::string& e,T t,std::string* wrong=nullptr){
    try{auto p=f(g,e,t);std::ostringstream s;s<<p.domain<<'|'<<p.glsl<<'|'<<p.msl<<'|'<<p.vertexGlsl<<'|'<<p.vertexMsl<<'|';for(auto&x:p.textures)s<<x<<',';s<<p.linearRadianceSlots<<' '<<p.nodes<<' '<<p.samples<<' '<<p.usesVirtualTexture<<' '<<p.minQuality<<'|';for(auto&[k,v]:p.outputs)s<<k<<'='<<v<<',';return s.str();}
    catch(const std::exception& x){if(wrong)*wrong=x.what();return std::string("!")+x.what();}
}
namespace N=render::graph;namespace O=render::oldgraph;
size_t good=0,wrong=0,chars=0;
bool same(const Json& g,const std::string& e,bool both){
    auto a=all([](auto&g,auto&e,auto t){return O::compile(g,e,t);},g,e,both?O::SourceTarget::Both:O::SourceTarget::GlslOnly);
    auto b=all([](auto&g,auto&e,auto t){return N::compile(g,e,t);},g,e,both?N::SourceTarget::Both:N::SourceTarget::GlslOnly);
    (a[0]=='!'?wrong:good)++;chars+=a.size();
    if(a==b||("!shader graph: "+a.substr(1)==b&&a.find("plain decimal")!=std::string::npos))return true;
    if(a.starts_with("!shader graph: constant ")&&b.starts_with("!shader graph: constant ")&&a.find("must be")!=std::string::npos&&b.find("must be")!=std::string::npos)return true;
    std::cout<<"DIFF\n"<<g.dump(-1)<<"\n"<<a<<"\n"<<b<<"\n";return false;}
void walk(const Json& j,int& bad){if(j.isObject()){if(j.has("nodes")&&j.has("outputs"))bad+=!same(j,"",true);for(auto&[k,v]:j.members())walk(v,bad);}else for(auto&v:j.items())walk(v,bad);}
int main(int c,char**v){
    int from=atoi(v[1]),to=atoi(v[2]),bad=0;
    auto&A=O::catalog();auto&B=N::catalog();if(A.size()!=B.size())return puts("catalog"),1;
    for(size_t i=0;i<A.size();++i)if(std::string(A[i].id)!=B[i].id||A[i].inputs!=B[i].inputs||A[i].domains!=B[i].domains||A[i].vertex!=B[i].vertex)return puts(A[i].id),1;
    if(c>3){for(int k=3;k<c;++k){std::ifstream f(v[k]);std::stringstream s;s<<f.rdbuf();try{walk(Json::parse(s.str()),bad);}catch(...){}}std::cout<<"files good "<<good<<" wrong "<<wrong<<" bad "<<bad<<"\n";return bad;}
    for(int s=from;s<to&&bad<3;++s){rng.seed(unsigned(s));Json g=graph(s%3==0?.02:s%3==1?.002:0);bad+=!same(g,P(.2)?"material":"",P(.8));
        if(s%7==0){std::vector<std::array<float,4>> rg;for(int i=R(4);i-->0;)rg.push_back({float(rng())/4294967296.f,float(R(100))/37,float(R(9)),-1.5f*R(3)});
            try{auto p=O::compile(g,"");auto q=N::compile(g,"");for(bool m:{false,true}){const char* sh=P(.9)?"x /*graph*/ y {\n/*graph*/}":P(.5)?"":"none";std::string x,y;try{x=O::fill(sh,p,m,rg);}catch(std::exception&e){x=e.what();}try{y=N::fill(sh,q,m,rg);}catch(std::exception&e){y=e.what();}if(x!=y){++bad;std::cout<<x<<"\n--\n"<<y<<"\n";}}}catch(...){}}
    }
    std::cout<<from<<".."<<to<<" good "<<good<<" wrong "<<wrong<<" chars "<<chars<<" bad "<<bad<<"\n";
    if(from==0){std::vector<Json> gs;for(int i=0;i<3000;++i){rng.seed(unsigned(i));gs.push_back(graph(0));}
        for(int r=0;r<3;++r){auto t0=std::chrono::steady_clock::now();for(auto&g:gs)try{O::compile(g,"");}catch(...){}auto t1=std::chrono::steady_clock::now();for(auto&g:gs)try{N::compile(g,"");}catch(...){}auto t2=std::chrono::steady_clock::now();
        std::cout<<"us old "<<std::chrono::duration<double>(t1-t0).count()/3e-3*1<<" new "<<std::chrono::duration<double>(t2-t1).count()/3e-3<<"\n";}}
    return bad;}
