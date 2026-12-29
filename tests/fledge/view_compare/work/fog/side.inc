#include "iface.h"
using namespace nemi;using namespace nemi::view;
static std::vector<float> flat(const VisibilityLook&L){auto&V=L.volume;return{float(L.show),L.color[0],L.color[1],L.color[2],L.unexplored,L.explored,float(L.style),float(L.softness),L.fade,L.noise,L.height,L.gridColor[0],L.gridColor[1],L.gridColor[2],L.gridAlpha,float(L.gridEverywhere),float(L.pattern),L.patternScale,L.cover2[0],L.cover2[1],L.cover2[2],L.patternContrast,L.exploredColor[0],L.exploredColor[1],L.exploredColor[2],float(L.exploredColorSet),L.edgeColor[0],L.edgeColor[1],L.edgeColor[2],L.edge,L.edgeWidth,L.desaturate,L.darken,L.gradeTint[0],L.gradeTint[1],L.gradeTint[2],L.scanlines,L.memoryTint[0],L.memoryTint[1],L.memoryTint[2],L.memoryOpacity,L.memoryDesaturate,float(V.enabled),float(V.style),V.edge,V.height,V.density,V.explored,V.color[0],V.color[1],V.color[2],V.scale,V.coverage,V.softness,V.wind[0],V.wind[1],V.selfShadow,V.ambient};}
TSide SIDE{
[](const std::string&a,const std::string&b,double t,bool low,std::string&name){auto L=parseVisibilityLook(Json::parse(a),Json::parse(b));name=L.preset;auto f=flat(L);auto g=packFogStyle(L,t,low);auto*p=reinterpret_cast<const float*>(&g);f.insert(f.end(),p,p+28);return f;},
[](const std::string&n){VisibilityLook L;L.noise=3;bool k=applyFogPreset(L,n);auto f=flat(L);f.push_back(k);f.push_back(float(L.preset.size()));return f;},
[](const B&vision,B&target,B&cur,B&field,float dt,float fade,int w,int h,int soft,int state){
#ifdef OLD
 static std::vector<uint16_t> tmp;bool changed=state&1,fading=state&2;for(size_t i=0;i<vision.size();++i){const uint8_t t=vision[i]>=2?255:vision[i]==1?128:0;if(target[i]!=t){target[i]=t;changed=true;fading=true;}}
 if(fading||(state&1)){const int stepPx=fade<=0?255:std::max(1,int(dt*255.0f/fade));bool any=false;for(size_t i=0;i<cur.size();++i){int c=cur[i],t=target[i];if(c==t)continue;c=c<t?std::min(t,c+stepPx):std::max(t,c-stepPx);cur[i]=uint8_t(c);any=any||c!=t;changed=true;}fading=any;}
 if(changed){field=cur;boxBlur(field,tmp,w,h,soft);}
 return (changed?1:0)|(fading?2:0);
#else
 const SmallMemory memory;int s=nemi_fdg_fog_step(cells(vision),cells(target),cells(cur),dt,fade,state);if(s&1){field=cur;nemi_fdg_fog_blur(cells(field),w,h,soft);}return s;
#endif
},
[](int w,int h,const std::function<float(float,float)>&f,float lift,std::vector<float>&v,std::vector<uint32_t>&i){sheetMesh(w,h,f,lift,v,i);},
[](const B&vision,const B&target){
#ifdef OLD
 for(size_t i=0;i<vision.size();++i){const uint8_t t=vision[i]>=2?255:vision[i]==1?128:0;if(target[i]!=t)return false;}return true;
#else
 const SmallMemory memory;return nemi_fdg_fog_same(cells(vision),cells(target));
#endif
}};
