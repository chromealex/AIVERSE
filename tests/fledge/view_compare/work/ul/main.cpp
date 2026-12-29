#include "iface.h"
#include <random>
#include <cstdio>
#include <cstdlib>
#include <sstream>
std::mt19937 g;int R(int n){return int(g()%unsigned(n));}
using S=std::string;
S num(){static const char*k[]={"0","1","-1","0.5","2.5","12","0.35","1e2","-0.25","3e-3","90","45","0.123456789","1000000","-7.5"};if(R(3)==0){char b[40];std::snprintf(b,40,"%.6f",(R(200000)-100000)/3e4);return b;}return k[R(15)];}
S odd(){static const char*k[]={"null","true","false","\"\"","\"x\"","[]","{}","[1,2]","3","{\"a\":1,\"b\":2,\"c\":3}","[\"a\",null,{}]"};return k[R(11)];}
S N(){return R(12)?num():odd();}
S W(std::initializer_list<const char*>l){if(R(15)==0)return odd();return "\""+S(l.begin()[R(int(l.size()))])+"\"";}
S V(){if(R(12)==0)return odd();S s="[";int n=R(8)?3:R(6);for(int i=0;i<n;++i)s+=(i?",":"")+N();return s+"]";}
S B(){return R(8)?(R(2)?"true":"false"):odd();}
struct O{S s="{";bool f=true;void a(const char*n,S v,int p=2){if(R(p))return;s+=(f?"\"":",\"")+S(n)+"\":"+v;f=false;}S e(){return s+"}";}};
S L(auto f,int m){if(R(15)==0)return odd();S s="[";int n=R(m+1);for(int i=0;i<n;++i)s+=(i?",":"")+(R(20)?f():odd());return s+"]";}
S state(){return W({"idle","move","moving","attack","attacking","gather","gathering","build","building","carry","carrying","construct","constructing","produce","producing","work","dead","die","air","flying","","swim","spin"});}
S when(){return R(3)?state():L(state,3);}
S clip(){return W({"Idle","Walk","Run","Attack - 1","Attack - 2","Death","hit_01","Nope","Spell","","Work"});}
S node(){return W({"Spine","Hand_R","Turret","Barrel","Foot","None","","Knee","Hip"});}
S one(){O o;o.a("clip",R(3)?clip():L(clip,3));o.a("speed",N());o.a("speedRef",N());o.a("fade",N());o.a("loop",B());o.a("mask",node(),3);o.a("layer",R(2)?N():W({"base","hit","overlay"}),3);
 if(R(2)){O e;int n=R(4);static const char*t[]={"0.35","0.1"," 1.5x","abc","-2e1","+.5","1e","1.2.3","","5.","-","1e+3z",".","0.1000000001"};for(int i=0;i<n;++i)e.a(t[R(14)],W({"hit","step","shoot"}),1);o.a("events",e.e(),1);}
 o.a("blend",L([]{O b;b.a("clip",clip(),1);b.a("speed",N(),1);return b.e();},R(10)?4:24),3);return o.e();}
S anim(){O o;for(auto k:{"idle","move","attack","gather","build","carry","die","spawn","hit","work","construct","cast"})o.a(k,R(3)==0?clip():R(3)==0?L(clip,3):R(12)?one():odd(),2);return o.e();}
S move(){O o;o.a("type",W({"bob","hover","sway","spin","wheel","steer","suspension","pulse","recoil","lunge","shake","flap","pop","squash","lean","aim","aimPitch","look","align","fall","sink","custom","","jump"}),1);o.a("node",node());o.a("channel",W({"rotate","scale","translate","x"}),4);o.a("axis",V(),4);o.a("amp",N(),3);o.a("radius",N(),5);o.a("spin",N(),5);o.a("wave",W({"sine","abs","saw","triangle","square","const","","zig"}),4);
 o.a("freq",N(),4);o.a("by",W({"distance","time"}),5);o.a("phase",N(),5);o.a("randomPhase",B(),5);o.a("on",W({"attack","hit","spawn","death","die","move",""}),5);o.a("attack",N(),5);o.a("decay",N(),5);o.a("duration",N(),6);o.a("when",when(),4);o.a("fade",N(),6);o.a("limit",N(),5);o.a("turnSpeed",N(),5);o.a("scaleBySpeed",B(),6);o.a("speedRef",N(),6);o.a("wheel",R(9)?std::to_string(R(6)-1):odd(),2);return o.e();}
void extras(O&o){o.a("attach",L([]{O a;a.a("model",W({"shield.glb","flag.glb","lost.glb"}),1);a.a("node",node());a.a("weapon",W({"gun","rocket"}));a.a("rotate",V());a.a("scale",N());a.a("offset",V());a.a("when",when());a.a("carry",W({"any","gold","wood","stone",""}),3);return a.e();},4));
 if(R(3)==0){O p;p.a("mask",node());for(auto n:{"gun","rocket","my gun"}){O q;q.a("hold",clip());q.a("aim",clip());q.a("attack",clip());p.a(n,R(9)?q.e():odd());}o.a("weaponAnimations",R(9)?p.e():odd(),1);}
 o.a("weaponClipSets",L([]{return W({"_rifle","_pistol"});},3),4);{O m;m.a("node",node());m.a("offset",V());o.a("muzzle",R(2)?node():m.e(),3);}
 o.a("fx",L([]{O f;f.a("effect",W({"smoke","fire",""}),1);f.a("node",node());f.a("offset",V());f.a("when",when());f.a("hpBelow",N());f.a("intensity",N());return f.e();},3));
 o.a("additive",L([]{O f;f.a("clip",clip(),1);f.a("when",when());f.a("weight",N());return f.e();},3));o.a("footIK",L([]{O f;f.a("hip",node(),1);f.a("knee",node(),1);f.a("foot",node(),1);return f.e();},3));}
In make(int seed){g.seed(unsigned(seed));In in;O o;extras(o);o.a("scale",N());o.a("color",V());o.a("corpse",N());o.a("corpseFade",N());o.a("turnSpeed",N());o.a("impactHeight",N());o.a("tracer",B());
 if(R(2)){O p;p.a("default",N());p.a("gun",N());p.a("rocket",N());p.a("laser",N(),4);o.a("projectileScale",R(2)?p.e():N(),1);}o.a("flyHeight",N());o.a("construction",W({"grow","dissolve","stages","","pop"}));
 {O h;h.a("strength",N());h.a("duration",N());h.a("color",V());o.a("hitFlash",R(4)?h.e():odd());}o.a("dissolve",B());o.a("dissolveSpawn",B());o.a("dissolveDeath",B());o.a("transparent",B());
 {O s;s.a("image",W({"a.png","b.png",""}),1);s.a("size",R(6)?V():S("[2,3]"));s.a("offset",V());s.a("lift",N());S c="[";int n=R(6);for(int i=0;i<n;++i)c+=(i?",":"")+(R(5)?"0."+std::to_string(R(100000)):N());s.a("color",c+"]");s.a("flip",L(B,3));o.a("groundShadow",R(12)?s.e():odd());}
 o.a("model",R(5)?L([]{O m;m.a("file",W({"a.glb","b.glb","c.glb"}),1);return R(2)?m.e():W({"a.glb","b.glb","c.glb"});},7):S("\"a.glb\""));o.a("streaming","{\"initialModels\":"+(R(9)?std::to_string(R(5)-1):odd())+"}");
 o.a("animations",R(12)?anim():odd());o.a("procedural",L(move,6));o.a("proceduralDefaults",B());{O a;extras(a);o.a("again",a.e());}
 in.view=o.e();static const char*c[]={"Idle","Walk","Run","Attack - 1","Attack - 2","attack","Death","hit_01","Spell cast","Working","Stand - 2","stand","Repair","CARRY","spawn 3","Spell","x","My construct","Mine"};int n=R(3)?R(12):0;for(int i=0;i<n;++i)in.clips+=S(c[R(19)])+"\n";for(auto x:{"Hip","Knee","Foot","Spine","Hand_R","Turret"})if(R(5))in.nodes+=S(x)+"\n";
 in.speed=R(4)?R(4000)/512.0:0;in.structure=R(3)==0;in.air=R(3)==0;in.stages=R(3)==0;return in;}
int main(int a,char**v){int f=atoi(v[1]),t=atoi(v[2]),bad=0;for(int i=f;i<t;++i){In in=make(i);S x=oldS(in),y=newS(in);if(x!=y&&bad++<3){std::istringstream p(x),q(y);S l,m;int shown=0;while((bool(std::getline(p,l))|bool(std::getline(q,m)))&&shown<2){if(l!=m){printf("%d\n- %.700s\n+ %.700s\n",i,l.c_str(),m.c_str());++shown;}l.clear();m.clear();}if(shown)printf("%.300s\n",in.view.c_str());}}
 if(t>f)printf("%d scenes, %d differ\n",t-f,bad);
 if(a>3){In game;game.clips="Idle\nWalk\nRun\nAttack - 1\nAttack - 2\nDeath\nHit\nGather\n";game.nodes="Root\nSpine\nHand_R\nTurret\nHip\nKnee\nFoot\n";game.speed=3;game.structure=game.air=game.stages=false;
 game.view=R"({"model":["a.glb","b.glb","c.glb"],"scale":1.2,"color":[0.9,0.8,1],"corpse":4,"projectileScale":{"default":0.3,"rocket":1},"hitFlash":{"strength":0.4,"color":[1,0.5,0.2]},"groundShadow":{"image":"s.png","size":[2,3],"color":[0,0,0,0.5]},
 "animations":{"idle":"Idle","move":{"clip":"Walk","speedRef":2,"blend":[{"clip":"Walk","speed":1.5},{"clip":"Run","speed":4}]},"attack":{"clip":["Attack - 1","Attack - 2"],"mask":"Spine","events":{"0.35":"hit"}},"die":"Death","hit":"Hit","gather":"Gather"},
 "procedural":[{"type":"aim","node":"Turret"},{"type":"recoil","node":"Hand_R","amp":0.2},{"type":"bob","when":["move","carry"]}],"proceduralDefaults":true,
 "attach":[{"model":"shield.glb","node":"Hand_R","offset":[0,0.1,0],"rotate":[0,90,0]},{"model":"flag.glb","node":"Spine","carry":"gold"}],"muzzle":{"node":"Hand_R","offset":[0.3,0,0]},"fx":[{"effect":"smoke","hpBelow":0.4,"node":"Spine"}],"footIK":[{"hip":"Hip","knee":"Knee","foot":"Foot"}]})";
 if(a>4){newT(atoi(v[4]),game);return 0;}
 In bare=game;bare.view="{\"model\":\"a.glb\"}";const char*n[]={"look","clips","motions","parts","first models","empty choice"};for(auto*in:{&game,&bare})for(int k=0;k<6;++k){double x=oldT(k,*in),y=newT(k,*in);printf("%-14s %8.3f %8.3f %.2f\n",n[k],x,y,y/x);}}}
