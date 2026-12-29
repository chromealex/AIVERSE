// the adapter that Studio uses: prints what each random call does; run with old and new sources
#include "apps/editor/DocumentEntityIdentity.h"
#include "apps/editor/EditorSceneNodes.h"
#include <cstdio>
#include <random>
using namespace nemi; using namespace nemi::editor;
std::string documentObject_(const MapDoc& m,DocumentEntityRef r){auto*e=documentMapEntity(m,r);return e?e->extra.dump(-1):"";}
int main(int n,char** v){ std::mt19937 R(std::atoi(v[1])); auto r=[&](int k){return int(R()%unsigned(k));}; bool world=r(2);
 auto num=[&]()->double{ switch(r(8)){case 0:return 0;case 1:return 1;case 2:return -2.5;case 3:return 1e5;case 4:return 1.0/3;case 5:return -1500;default:return (r(40000)-20000)/997.0;} };
 auto J=[&](double x){char b[40];snprintf(b,40,"%.9g",x);return std::string(b);};
 auto v3=[&]{ std::string s="["; int k=r(20)?3:r(5); for(int i=0;i<k;++i)s+=(i?",":"")+(r(25)?J(num()):std::string(r(2)?"\"a\"":"null")); return s+"]";};
 MapDoc m; m.data.worldSpace=world; 
 for(int i=0;i<8;++i){ DocEntity e; e.type=r(2)?"a":"b"; e.owner=r(3); e.x=float(num()); e.z=float(num()); if(r(3)==0)e.id="e"+std::to_string(i); if(r(3)==0)e.at=Json::parse("{\"face\":2,\"x\":1,\"y\":2}");
  std::string x="{"; if(r(2))x+="\"facing\":"+(r(5)?J(num()):"\"q\"")+","; if(r(3)==0)x+="\"displayName\":\"n\",";
  if(r(2)){ x+="\"components\":{\"Transform\":{\"y\":"+(r(9)?J(r(100)/7.0):"\"z\""); if(r(3)==0)x+=",\"yaw\":"+J(r(400)); if(r(3)==0)x+=",\"rotation\":[0,"+J(r(90))+",0]"; else if(r(4)==0)x+=",\"rotation\":[3,"+J(r(90))+",1.5]"; if(r(3)==0)x+=",\"scale\":"+(r(2)?std::string("2.5"):"[1,2,"+J(r(4))+"]"); x+="}"; if(r(3)==0)x+=",\"StaticModel\":{\"asset\":\"m.glb\"}"; if(r(4)==0)x+=",\"NereidWater\":{}"; x+="},"; }
  x+="\"k\":1}"; e.extra=Json::parse(x); m.data.entities.push_back(e);}
 auto light=[&]{ return "{\"x\":"+J(num())+",\"z\":"+J(num())+(r(3)?"":",\"height\":"+J(num()))+(r(3)?"":",\"pos\":["+J(num())+",2]")+(r(2)?",\"name\":\"L\"":"")+(r(2)?",\"entityId\":\"i"+std::to_string(r(99))+"\"":"")+",\"radius\":3,\"type\":\"point\"}";};
 auto box=[&]()->std::string{ if(r(2))return "{\"center\":"+v3()+",\"half\":[1,"+J(r(9)/2.0)+",2],\"yaw\":"+J(num())+"}"; return "{\"min\":[-5,-6,-7],\"max\":[1,2,"+J(num())+"]"+(r(2)?",\"ledge\":true}":"}");};
 std::string ex="{\"lights\":["+light()+","+light()+",5,"+light()+"],\"colliders\":["+box()+","+box()+","+box()+"],\"spawns\":["+v3()+","+v3()+"]}"; m.data.extra=Json::parse(ex);
 using S=DocumentEntityRef::Source; using K=DocumentComponentKind; const S src[]={S::MapEntity,S::ActorCollider,S::ActorSpawn,S::MapLight,S::MapLight,S::MapEntity}; const K kinds[]={K::Transform,K::Renderable,K::Collider,K::Spawn,K::Gameplay,K::Light,K::Transform,K::Transform};
 auto show=[&](const char* w,bool ok){ printf("%s %d ",w,ok); std::string s=m.data.extra.dump(-1); for(auto&e:m.data.entities){char b[90];snprintf(b,90,"|%.9g %.9g ",e.x,e.z);s+=b+e.at.dump(-1)+e.extra.dump(-1);} if(n>2)printf("%s ",s.c_str()); printf("%zu %zx\n",s.size(),std::hash<std::string>{}(s)); };
 for(int i=0;i<200;++i){ MapDoc keep; keep.data=m.data; DocumentEntityRef ref{src[r(6)],size_t(r(9))}; K k=kinds[r(8)]; if(r(3)){k=r(2)?K::Transform:ref.isLight()?K::Light:ref.source==S::ActorCollider?K::Collider:ref.source==S::ActorSpawn?K::Spawn:K::Transform;}
  DocumentTransform t{-1,-1,-1}; bool ok=readDocumentTransform(m,ref,t); if(!ok)t={}; printf("%d: at %d %.17g %.17g %.17g\n",i,ok,t.x,t.y,t.z);
  for(auto&d:documentComponents(m,ref)){Json j;bool g=readDocumentComponent(m,ref,d.kind,j);printf("  %d %s %s %d %d %s\n",int(d.kind),std::string(d.id).c_str(),std::string(d.title).c_str(),d.editable,g,g?j.dump(-1).c_str():"");}
  {Json j;bool g=readDocumentComponent(m,ref,k,j);printf("  read %d %d %s\n",int(k),g,g?j.dump(-1).c_str():"");}
  printf("  id %s\n",documentEntityId(m,ref).c_str());
  if(ref.source==S::MapEntity&&ref.index<8){auto&e=m.data.entities[ref.index];auto a=authoredRotationDegrees(e),b=authoredScale3(e);printf("  rot %.17g %.17g %.17g size %.17g %.17g %.17g %s\n",a[0],a[1],a[2],b[0],b[1],b[2],authoredModelAsset(e).c_str());
   const char* keys[]={"y","yaw","scale","rotationX","rotationY","rotationZ","scaleX","scaleY","scaleZ","zz"}; const char* key=keys[r(10)]; printf("  key %d ",authoredTransformKey(key)); try{auto q=editAuthoredPlacement(e,key,r(12)?Json::number(num(),4):Json::string("x"));printf("%s %s\n",key,q.extra.dump(-1).c_str());if(r(3)==0)e=q;}catch(const std::exception&x){printf("%s ! %s\n",key,x.what());}}
  switch(r(5)){
   case 0: show("move",translateDocumentEntity(m,ref,{num(),r(2)?0:num(),num()},r(2))); break;
   case 1: {double a=num(),b=r(2)?0:num(),c=num();printf("to %.17g %.17g %.17g ",a,b,c);show("set",setDocumentPosition(m,ref,{a,b,c}));}; break;
   case 2: {std::vector<DocumentEntityRef> a; for(int q=r(4);q>=0;--q)a.push_back({src[r(6)],size_t(r(4))}); show("all",translateDocumentEntities(m,a,{num()/100,r(2)?0:num(),num()/100})); break;}
   default: {std::string p; int w=r(9); if(k==K::Transform){p=w<3?"{\"position\":"+v3()+"}":w<4?"{\"rotationY\":"+J(num())+"}":w<5?"{\"scale\":[1,2,"+J(r(5000)/2.0)+"]}":w<6?"{\"position\":["+J(num())+",0,"+J(num())+"],\"rotationY\":"+J(num())+"}":w<7?"{\"uniformScale\":"+J(r(9))+",\"rotationY\":7}":"{\"position\":"+v3()+",\"rotationY\":30,\"scale\":"+v3()+"}";}
     else if(k==K::Light)p=w<4?"{\"radius\":"+J(num())+"}":w<6?"{\"type\":\"spot\",\"intensity\":3}":w<8?"{\"color\":[1,0,"+J(r(3)/2.0)+"],\"bake\":\"mixed\",\"nightOnly\":true}":"{\"zz\":1}"; else if(k==K::Collider)p="{\"min\":[-9,-9,"+J(num())+"],\"max\":"+v3()+"}"; else p="{\"position\":"+v3()+"}";
     if(r(30)==0)p="[1]"; printf("write %d %s to %s\n",int(k),p.c_str(),documentObject_(m,ref).c_str());show("write",writeDocumentComponent(m,ref,k,Json::parse(p)));} }
  if(r(4)==0)m.data=keep.data;
 }
 for(auto&n:enumerateDocumentSceneNodes(m))printf("%s %s %d %.9g %.9g %.9g\n",n.group.c_str(),n.label.c_str(),n.hasPosition,n.position.x,n.position.y,n.position.z);
}
