#include "tests/fledge/fbx_files.h"
#include <fstream>
using namespace fbxfiles;
static void out(const std::string& n, const std::string& s){ std::ofstream(n, std::ios::binary)<<s; std::printf("%s %.1f MB\n", n.c_str(), s.size()/1e6); }
static Element grid(int n){
  Element e{"Geometry",{L(2),S(named("g","Geometry")),S("Mesh")}}; e.block=true;
  std::vector<double> p,c,nn,uv; 
  for(int y=0;y<=n;++y)for(int x=0;x<=n;++x){p.push_back(x*0.5+real(0.1));p.push_back(real(1));p.push_back(y*0.5);}
  for(int y=0;y<n;++y)for(int x=0;x<n;++x){int a=y*(n+1)+x;for(int q:{a,a+1,a+n+2,-(a+n+1)-1}){c.push_back(q);} for(int k=0;k<4;++k){for(double v:{real(1),1.0,real(1)})nn.push_back(v);for(double v:{real(1),real(1)})uv.push_back(v);}}
  e.add("Vertices",{list('d',p)});e.add("PolygonVertexIndex",{list('i',c)});
  auto lay=[&](const char*t,const char*d,std::vector<double>&v){Element&l=e.open(t,{L(0)});l.add("MappingInformationType",{S("ByPolygonVertex")});l.add("ReferenceInformationType",{S("Direct")});l.add(d,{list('d',v)});};
  lay("LayerElementNormal","Normals",nn);lay("LayerElementUV","UV",uv);return e;}
int main(){
  for(int text=0;text<2;++text){ Element r{"r"}; Element&o=r.open("Objects"); o.open("Model",{L(1),S(named("m","Model")),S("Mesh")}); o.kids.push_back(grid(300));
    Element&c=r.open("Connections"); c.add("C",{S("OO"),L(1),L(0)}); c.add("C",{S("OO"),L(2),L(1)}); out(text?"grid_text.fbx":"grid.fbx",file(r,7400,text)); }
  { Element r{"r"}; Element&o=r.open("Objects"); Element c{"Connections"}; c.block=true; int64_t id=10;
    o.open("AnimationStack",{L(1),S(named("s","AnimStack")),S("")}); o.open("AnimationLayer",{L(2),S(named("l","AnimLayer")),S("")}); c.add("C",{S("OO"),L(2),L(1)});
    { Element&g=o.kids[0]; const Props p=props(g); p.time("LocalStart",0); p.time("LocalStop",kSecond*10);}
    int64_t last=0; for(int b=0;b<100;++b){ int64_t n=id++; Element&e=o.open("Model",{L(n),S(named("b"+std::to_string(b),"Model")),S("LimbNode")}); {const Props p=props(e); p.vector("Lcl Translation",{1,0,0}); p.vector("PreRotation",{10,20,30});} c.add("C",{S("OO"),L(n),L(b%9?last:0)}); last=n;
      for(const char*w:{"Lcl Translation","Lcl Rotation"}){ int64_t v=id++; o.open("AnimationCurveNode",{L(v),S(named("T","AnimCurveNode")),S("")}); c.add("C",{S("OO"),L(v),L(2)}); c.add("C",{S("OP"),L(v),L(n),S(w)});
        for(const char*ax:{"d|X","d|Y","d|Z"}){ int64_t k=id++; std::vector<double> t,x; for(int i=0;i<300;++i){t.push_back(double(i*(kSecond/30)));x.push_back(real(w[4]=='R'?90:2));}
          Element&q=o.open("AnimationCurve",{L(k),S(named("","AnimCurve")),S("")}); q.add("KeyTime",{list('l',t)}); q.add("KeyValueFloat",{list('f',x)}); q.add("KeyAttrFlags",{list('i',{0x108})}); q.add("KeyAttrDataFloat",{list('f',{0,0,0,0})}); q.add("KeyAttrRefCount",{list('i',{300})}); c.add("C",{S("OP"),L(k),L(v),S(ax)}); } } }
    r.kids.push_back(c); out("moves.fbx",file(r,7400,false)); }
}
