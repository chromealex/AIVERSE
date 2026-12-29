#include "iface.h"
#include <cstdio>
#include <random>
#include <functional>
#include <cmath>
using S=std::string;
std::mt19937 rng; int R(int n){return int(rng()%unsigned(n));}
S num(){switch(R(9)){case 0:return "0";case 1:return "1";case 2:return std::to_string(R(300));case 3:return "-"+std::to_string(R(20));case 4:return "0."+std::to_string(R(100000));case 5:return std::to_string(R(20))+"."+std::to_string(R(1000));case 6:return "-0.5";case 7:return std::to_string(R(4));default:return std::to_string(1+R(12))+".25";}}
S word(){static const char*w[]={"grass","sand","layer1","layer0","rock","none","stone","railing","t.png","","auto","dirt","spring","сад","a\\\"b","on","off","smooth","physis","amount","nereid","legacy","sheet","bodies"};return S("\"")+w[R(24)]+"\"";}
S col(){switch(R(6)){case 0:return "\"#"+S(1,"0123456789abcdefF"[R(17)])+"8ff0"+S(1,"0123456789abcdefg"[R(17)])+"\"";case 1:return "["+num()+","+num()+"]";case 2:return word();default:return "["+num()+","+num()+","+num()+(R(4)?"":","+num())+"]";}}
S boo(){return R(2)?"true":"false";}
S any(){switch(R(6)){case 0:return "null";case 1:return boo();case 2:return word();case 3:return "{}";case 4:return "[]";case 5:return col();default:return num();}}
struct Key{const char*k;char t;std::function<S()> f;};
S val(char t,const std::function<S()>&f){if(R(14)==0)return any();switch(t){case 'n':return num();case 'b':return boo();case 'c':return col();case 'w':return word();case '2':return "["+num()+","+num()+"]";default:return f();}}
S obj(std::vector<Key> ks,int skip=3){S o="{";bool first=true;for(auto&k:ks){if(R(10)<skip)continue;if(!first)o+=",";first=false;o+="\""+S(k.k)+"\":"+val(k.t,k.f);}return o+"}";}
S list(int n,const std::function<S()>&f){S o="[";for(int i=0;i<n;++i)o+=(i?",":"")+f();return o+"]";}
S pick(std::vector<const char*> v){return S("\"")+v[size_t(R(int(v.size())))]+"\"";}
S cell(){return R(2)?word():obj({{"layer",0,[]{return R(2)?word():num();}},{"color",'c'}});}

S fl(){return R(6)?obj({{"enabled",'b'},{"color",'c'},{"radius",'n'},{"intensity",'n'},{"time",'n'},{"halo",0,[]{return R(3)?num():boo();}}}):any();}
S gl(){return obj({{"type",0,[]{return pick({"spot","point"});}},{"enabled",0,[]{return S(R(8)?"true":"false");}},{"color",'c'},{"radius",'n'},{"intensity",'n'},{"height",'n'},{"flicker",'n'},{"halo",0,[]{return R(3)?num():boo();}},{"whileBuilding",'b'},{"angle",'n'},{"softness",'n'},{"pitch",'n'},{"yaw",'n'},{"sweep",'n'},{"sweepSpeed",'n'},{"beam",'n'},
 {"offset",'2'},{"pattern",0,[]{return pick({"steady","pulse","strobe","beacon","q"});}},{"rate",'n'},{"electric",'b'},{"nightOnly",'b'},{"x",'n'},{"z",'n'},{"pos",'2'},{"bake",0,[]{return pick({"mixed","baked","no"});}}},6);}
S view(){return obj({{"scale",0,[]{return std::to_string(1+R(3));}},{"model",'w'},{"light",0,[]{return R(3)?gl():list(R(4),[]{return R(8)?gl():any();});}},{"contactShadow",0,[]{return R(2)?num():boo();}},{"contactShape",0,[]{return pick({"box","round"});}},{"attackLight",0,fl},{"projectileLight",0,fl},{"hitLight",0,fl},{"deathLight",0,fl},
 {"abilityLights",0,[]{return obj({{"a",0,fl},{"b",0,fl},{"c",0,fl}});}}});}
S pal(){return obj({{"sun",'c'},{"sky",'c'},{"ground",'c'},{"fog",'c'},{"sunK",'n'}});}
S three(){return "["+num()+","+num()+","+num()+"]";}
S lighting(){return obj({{"preset",0,[]{return pick({"desert","snow","volcanic","overcast","cave","","no"});}},{"time",0,[]{return "0."+std::to_string(R(1000));}},{"dayLength",'n'},{"nightLevel",'n'},{"clouds",'n'},{"cloudStrength",'n'},{"cloudScale",'n'},{"wind",'2'},{"storm",0,[]{return "0."+std::to_string(R(10));}},{"waterReflections",'b'},{"combatFlashes",'b'},{"sunDir",0,three},{"day",0,pal},{"night",0,pal},
 {"skyDome",0,[]{return R(3)?obj({{"enabled",'b'},{"zenith",'c'},{"glow",'c'},{"height",'n'},{"glowStrength",'n'},{"disc",'b'}}):boo();}},{"snowFog",0,three},{"snowFogAmount",'n'},{"fogDensity",'n'},{"tonemap",'b'},{"modelOutput",0,[]{return pick({"srgb","x"});}},{"shadowSoftness",'n'}},6);}
int main(int c,char**v){int from=atoi(v[1]),to=atoi(v[2]);int bad=0;size_t bytes=0;
 for(int i=from;i<to;++i){rng.seed(unsigned(i));VS d={list(R(5),view),R(9)?lighting():any(),R(9)?lighting():any(),R(9)?list(R(5),[]{return R(9)?gl():any();}):any()};
  S a=oldS(0,d,unsigned(i)),b=newS(0,d,unsigned(i));bytes+=a.size();
  // numbers may differ in the last digit
  size_t p=0,q=0;bool same=true;while(p<a.size()||q<b.size()){size_t e=a.find_first_of(" \n",p),f=b.find_first_of(" \n",q);if(e==S::npos)e=a.size();if(f==S::npos)f=b.size();S x=a.substr(p,e-p),y=b.substr(q,f-q);if(x!=y){char*z;double m=strtod(x.c_str(),&z),n=strtod(y.c_str(),nullptr);if(*z||!(std::abs(m-n)<=1e-5*std::max(1.0,std::abs(m)))){same=false;break;}}p=e+1;q=f+1;}
  if(!same){if(++bad<4){size_t s=p>70?p-70:0,t=q>70?q-70:0;printf("differ %d at %zu\n old %s\n new %s\n docs %s\n%s\n%s\n%s\n",i,p,a.substr(s,170).c_str(),b.substr(t,170).c_str(),d[0].substr(0,c>9?9000:300).c_str(),d[1].c_str(),d[2].c_str(),d[3].substr(0,300).c_str());}}}
 printf("%d..%d: %d differ, %zu bytes\n",from,to,bad,bytes);
 if(c>=4){rng.seed(5);VS d={list(60,view),lighting(),lighting(),list(200,gl)};const char*n[]={"types 60","rules","map lamps 200","sky","lamps of 10","lamps of 2000","lightning"};int ks[]={0,1,2,3,4,4,5},ns[]={0,0,0,0,10,2000,0};
  int only=c>4?atoi(v[4]):-1;for(int k=0;k<7;++k){if(only>=0){if(k==only)newST(ks[k],d,ns[k]);continue;}double a=1e9,b=1e9;for(int r=0;r<3;++r){a=std::min(a,oldST(ks[k],d,ns[k]));b=std::min(b,newST(ks[k],d,ns[k]));}printf("%-14s %9.3f %9.3f  %.2f\n",n[k],a,b,b/a);}}}
