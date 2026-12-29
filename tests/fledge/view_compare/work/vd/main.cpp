#include "iface.h"
#include <cstdio>
#include <random>
#include <functional>
using S=std::string;
std::mt19937 rng; int R(int n){return int(rng()%unsigned(n));}
S num(){switch(R(9)){case 0:return "0";case 1:return "1";case 2:return std::to_string(R(300));case 3:return "-"+std::to_string(R(20));case 4:return "0."+std::to_string(R(100000));case 5:return std::to_string(R(20))+"."+std::to_string(R(1000));case 6:return "-0.5";case 7:return std::to_string(R(4));default:return std::to_string(1+R(12))+".25";}}
S word(){static const char*w[]={"grass","sand","layer1","layer0","rock","none","stone","railing","t.png","","auto","dirt","spring","сад","a\\\"b","on","off","smooth","physis","amount","nereid","legacy","sheet","bodies"};return S("\"")+w[R(24)]+"\"";}
S col(){switch(R(6)){case 0:return "\"#"+S(1,"0123456789abcdefF"[R(17)])+"8ff0"+S(1,"0123456789abcdefg"[R(17)])+"\"";case 1:return "["+num()+","+num()+"]";case 2:return word();default:return "["+num()+","+num()+","+num()+(R(4)?"":","+num())+"]";}}
S boo(){return R(2)?"true":"false";}
S any(){switch(R(7)){case 0:return "null";case 1:return boo();case 2:return word();case 3:return "{}";case 4:return "[]";case 5:return col();default:return num();}}
struct Key{const char*k;char t;std::function<S()> f;};
S val(char t,const std::function<S()>&f){if(R(14)==0)return any();switch(t){case 'n':return num();case 'b':return boo();case 'c':return col();case 'w':return word();case '2':return "["+num()+","+num()+"]";default:return f();}}
S obj(std::vector<Key> ks,int skip=3){S o="{";bool first=true;for(auto&k:ks){if(R(10)<skip)continue;if(!first)o+=",";first=false;o+="\""+S(k.k)+"\":"+val(k.t,k.f);}return o+"}";}
S list(int n,const std::function<S()>&f){S o="[";for(int i=0;i<n;++i)o+=(i?",":"")+f();return o+"]";}
S pick(std::vector<const char*> v){return S("\"")+v[size_t(R(int(v.size())))]+"\"";}
S cell(){return R(2)?word():obj({{"layer",0,[]{return R(2)?word():num();}},{"color",'c'}});}
S terrain(){return obj({{"render",'b'},{"groundCover",0,[]{return obj({{"a",'n'}});}},{"pbr",0,[]{return obj({{"enabled",'b'},{"packedMaps",'b'},{"roughness",'n'}});}},
 {"layers",0,[]{return list(R(6),[]{return R(9)?obj({{"id",0,[]{return pick({"grass","sand","rock"});}},{"texture",'w'},{"normal",'w'},{"scale",'n'},{"tint",'c'},{"stochastic",'b'}}):any();});}},
 {"cells",0,[]{return obj({{"grass",0,cell},{"sand",0,cell},{"ramp",0,cell},{"dug",0,cell},{"what",0,cell},{"lakebed",0,cell},{"shallows",0,cell}});}},
 {"cliff",0,[]{return obj({{"texture",'w'},{"normal",'w'},{"scale",'n'},{"tint",'c'},{"slope",'2'}});}},{"splatStrength",'n'},
 {"water",0,[]{return R(4)?obj({{"mode",0,[]{return pick({"sheet","bodies","auto","x"});}},{"color",'c'},{"offset",'n'},{"floodMax",'n'},{"renderer",0,[]{return pick({"nereid","legacy"});}},{"nereid",0,[]{return obj({{"q",'n'}});}}}):pick({"sheet","bodies","auto"});}},
 {"cover",0,[]{return obj({{"field",'w'},{"color",'c'},{"lift",'n'},{"slope",'n'},{"specular",'n'},{"level",0,[]{return pick({"physis","amount"});}},{"range",'n'},{"band",'2'},{"models",'n'},
   {"ice",0,[]{return obj({{"level",0,[]{return pick({"physis","amount"});}},{"range",'n'},{"band",'2'},{"field",'w'},{"color",'c'},{"specular",'n'},{"top",'n'}});}}});}},
 {"lod",0,[]{return R(2)?boo():pick({"on","off","auto"});}},{"lodRange",'n'},{"style",0,[]{return pick({"smooth","classic"});}},
 {"detailLook",0,[]{return obj({{"scale",'n'},{"bevel",'n'},{"wobble",'n'},{"roughness",'n'},{"blendSharpness",'n'},{"macro",'n'},{"lodRange",'n'},{"rockColor",'c'}});}}});}
S dk(){return obj({{"rock",'c'},{"vein",'c'},{"style",0,[]{return pick({"plain","vein","gem","?"});}},{"glow",'n'}});}
S marks(){return obj({{"territory",0,[]{return obj({{"enabled",'b'},{"fill",'n'},{"border",'n'},{"glow",'n'},{"pulse",'b'},{"smooth",'b'},{"transition",'n'},{"lift",'n'},{"roomFill",'n'},{"colors",0,[]{return list(R(5),[]{return R(5)?col():any();});}},
   {"rooms",0,[]{return obj({{"den",'c'},{"bad",'w'},{"hall",'c'}});}},{"texture",'w'},{"textureScale",'n'},{"textureStrength",'n'}});}},
 {"dig",0,[]{return obj({{"enabled",'b'},{"height",'n'},{"progress",'b'},{"mark",'c'},{"kinds",0,[]{return obj({{"o",0,dk},{"g",0,dk},{"z",0,dk},{"x",0,dk},{"og",0,dk}});}}});}},
 {"lanes",0,[]{return obj({{"enabled",'b'},{"color",'c'},{"edge",'c'},{"alpha",'n'},{"width",'n'},{"sideLanes",'b'},{"all",'b'},{"texture",'w'},{"textureScale",'n'},{"textureStrength",'n'}});}},
 {"roads",0,[]{return obj({{"enabled",'b'},{"color",'c'},{"edge",'c'},{"width",'n'},{"alpha",'n'},{"cobbles",'b'},{"texture",'w'},{"textureScale",'n'},{"textureStrength",'n'}});}},
 {"concrete",0,[]{return obj({{"enabled",'b'},{"color",'c'},{"seam",'c'},{"alpha",'n'},{"texture",'w'},{"textureScale",'n'},{"textureStrength",'n'}});}}});}
S kindOf(){return R(12)?pick({"embankment","cliff","beach","natural"}):word();}
S two(){return R(3)?"["+num()+","+num()+"]":num();}
S shore(){return obj({{"kind",0,kindOf},{"extends",0,[]{return R(9)?pick({"embankment","cliff","beach","bank","mine"}):word();}},{"name",'w'},{"wall",0,[]{return obj({{"height",'n'},{"surface",'w'}});}},
  {"edge",0,[]{return obj({{"parapet",0,[]{return R(12)?pick({"none","railing","stone"}):word();}},{"height",'n'},{"post",'n'}});}},{"promenade",0,[]{return obj({{"width",'n'},{"surface",'w'}});}},{"stairs",'n'},{"height",0,two},{"slope",0,two},{"topWidth",'n'},
  {"surface",'w'},{"top",'w'},{"rubble",'b'},{"foam",'b'},{"width",0,two},{"surf",'b'},{"props",0,[]{return list(R(4),[]{return obj({{"shape",0,[]{return pick({"lamp","bench"});}},{"model",0,[]{return pick({"m.glb"});}},{"spacing",'n'},{"phase",'n'},{"offset",'n'},{"scale",'n'}},1);});}},
  {"textures",0,[]{return obj({{"stone",'w'},{"rock",'w'},{"paving",'w'}});}}},4);}
S types(){if(!R(5))return "null";S o=obj({{"builtin",'b'},{"cellMeters",'n'},{"mine",0,shore},{"cliff",0,shore},{"two",0,shore},{"mine",0,shore}},5);return o;}
S network(){auto body=[]{bool sea=R(3)==0;auto pts=[]{return list(R(9)?2+R(5):R(3),[]{return "["+num()+","+num()+(R(3)?","+std::to_string(1+R(40)):"")+"]";});};
  S o="{\"id\":"+std::to_string(R(200))+",\"kind\":"+(sea?S("\"sea\""):pick({"river","strait","river","strait","river","lake"}));if(R(8))o+=",\""+S(sea&&R(4)?"shore":"points")+"\":"+pts();
  if(sea&&R(2))o+=",\"side\":"+pick({"north","south","east","west","north","up"});if(R(2))o+=",\"depth\":"+num();
  if(R(3))o+=",\"shores\":"+(R(3)?list(R(4),[]{int a=R(50);return "{\"side\":"+S(R(2)?"1":"-1")+",\"from\":"+std::to_string(a)+".5,\"to\":"+std::to_string(a+(R(12)?1+R(30):0))+",\"type\":"+pick({"cliff","beach","bank","cliff","embankment","beach","mine"})+(R(2)?",\"auto\":true":"")+"}";}):pick({"auto","auto","x"}));
  return o+"}";};
 if(!R(30))return any(); S o="{";if(R(20))o+="\"bodies\":"+list(R(5),body)+",";if(R(2))o+="\"tiles\":{\"water\":\"w\",\"cliff\":\"cc\",\"b\":\"x\",\"a\":4,\"aa\":\"y\"},";if(R(2))o+="\"baked\":{\"x\":[1,2.50]},";return o+"\"q\":1}";}
S rows(int n,int m){return list(n,[&]{if(!R(20))return any();S s="\"";for(int i=0;i<m;++i)s+=".~#,=/R+ox9"[R(11)];return s+"\"";});}
S planet(int N){return obj({{"id",0,[]{return pick({"a","b","c","d","e"});}},{"kind",0,[]{return pick({"planet","moon","star","plane","planet"});}},{"radius",'n'},{"faceSize",0,[=]{return std::to_string(N);}},{"seaLevel",'n'},{"orbitAltitude",'n'},{"pos",'c'},
 {"orbit",0,[]{return obj({{"around",0,[]{return pick({"a","b","c","z",""});}},{"radius",'n'},{"period",'n'},{"phase",'n'}});}},
 {"visual",0,[]{return obj({{"color",'c'},{"atmosphere",0,[]{return R(2)?boo():obj({{"color",'c'},{"height",'n'}});}},{"flora",0,[]{return R(2)?boo():obj({{"density",'n'},{"scale",'n'}});}}});}},
 {"terrain",0,[=]{return obj({{"style",0,[]{return pick({"smooth","classic","q"});}},{"corners",0,[=]{return list(R(3)?6*(N+1)*(N+1):R(9),[]{return R(30)?std::to_string(R(90000)-40000):num();});}},
   {"detailLook",0,[]{return obj({{"scale",'n'},{"roughness",'n'},{"craters",'n'}});}},{"detail",0,[]{return obj({{"scale",0,[]{return std::to_string(R(4));}},{"blob",'w'}});}},
   {"faces",0,[=]{return list(R(8),[=]{return obj({{"rows",0,[=]{return rows(N+R(2),N+R(2)-(N>0));}}},1);});}}},2);}}},2);}
S world(int N,int n){return "{\"world\":{\"terraweaveForest\":"+any()+",\"start\":"+(R(3)?pick({"a","b","c",""}):any())+",\"bodies\":"+list(n,[=]{return R(15)?planet(N?N:R(5)):any();})+"}}";}
int main(int c,char**v){int from=atoi(v[1]),to=atoi(v[2]);int bad=0;size_t err=0,bytes=0;
 for(int i=from;i<to;++i)for(int k=0;k<5;++k){rng.seed(unsigned(i*7+k));std::vector<S> d;S a,b;
  if(k==0)d={terrain(),terrain()};if(k==1)d={marks(),marks()};if(k==2)d={types(),network()};if(k==3){d={world(0,1+R(5))};if(R(2)){S blob;int m=(1+R(4))*(1+R(3))+1;for(int j=0;j<6*m*m*2;++j)blob+=char(R(256));d.push_back(blob);}}
  if(k==4){S m=rows(R(9),R(12));for(auto&ch:m)if(ch>'~')ch='1';int w=R(12),h=R(12);a=oldSM(m,w,h);b=newSM(m,w,h);d={m};}
  else{a=oldS(k,d);b=newS(k,d);} bytes+=a.size();err+=a[0]=='E';
  if(a!=b){if(++bad<6){size_t p=0;while(p<a.size()&&a[p]==b[p])++p;size_t q=p>60?p-60:0;printf("differ %d kind %d at %zu\n old %s\n new %s\n doc %s\n",i,k,p,a.substr(q,140).c_str(),b.substr(q,140).c_str(),d[0].substr(0,c>9?4000:300).c_str());}}}
 printf("%d..%d: %d differ, %zu errors, %zu bytes\n",from,to,bad,err,bytes);
 if(c>=4){rng.seed(5);int only=c>4?atoi(v[4]):0;S t=terrain(),m=marks(),ty=types(),nw;do nw=network();while(oldS(2,{"null",nw}).find("E2")!=S::npos||nw.size()<600);S big=world(64,3),blob(size_t(6*257*257*2),'x'),mat=rows(256,256);
  const char*n[]={"terrain look","marks look","shore types","network read","network write","planets 64","heights read","heights write","materials 256","cell kind"};
  for(int k=4;k<14;++k){if(only&&k!=only)continue;std::vector<S> d=k==4?std::vector<S>{t,t}:k==5?std::vector<S>{m,m}:k<9?std::vector<S>{"{\"mine\":{\"extends\":\"cliff\",\"height\":[2,3]}}",nw}:k==9?std::vector<S>{big}:k<12?std::vector<S>{blob}:std::vector<S>{mat};if(only){for(int r=0;r<9;++r)newST(k,d);continue;}double a=1e9,b=1e9;for(int r=0;r<3;++r){a=std::min(a,oldST(k,d));b=std::min(b,newST(k,d));}printf("%-14s %9.3f %9.3f  %.2f\n",n[k-4],a,b,b/a);}
 if(!only)printf("rows: terrain %.3f network %.3f planets %.3f materials %.3f\n",newST(20,{t,t}),newST(20,{nw}),newST(23,{big}),newST(23,{mat}));}
}
