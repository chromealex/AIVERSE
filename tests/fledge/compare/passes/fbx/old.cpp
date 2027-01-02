#include "engine/render/Model.h"
#include <cstdio>
#include <fstream>
#include <iterator>
#include <sstream>
#include <iostream>
using namespace nemi::render;
namespace nemi::render {
bool decodeImage(const std::string& b, Image& i){ return !b.empty()&&b[0]=='P'; }
void generateTangents(std::vector<ModelVertex>& v,const std::vector<uint32_t>& idx,uint32_t first,uint32_t count){ for(uint32_t i=first;i<first+count;++i) v[idx[i]].tangent={0,0,0,5}; }
}
static bool readf(const std::string& p,std::string& out){ if(p.find("none")!=std::string::npos||p.find('.')==std::string::npos) return false; out=p.find("bad")!=std::string::npos?"x":"P"; return true; }
static void f(double v){ if(v!=v) printf(" nan"); else printf(" %.9g",v); }
int main(int c,char**a){
  for(int k=1;k<c;++k){
    std::ifstream in(a[k],std::ios::binary); std::string b((std::istreambuf_iterator<char>(in)),{});
    printf("FILE %s\n",a[k]);
    std::vector<std::string> w;
    try{
      auto m=loadFbx("g/a.fbx",b,readf,&w);
      for(size_t i=0;i<m->nodes.size();++i){auto&n=m->nodes[i];printf("node|%s|%d %d %d",n.name.c_str(),n.parent,n.mesh,n.skin);for(float v:{n.t.x,n.t.y,n.t.z,n.s.x,n.s.y,n.s.z})f(v);printf("\n");
        printf("q");for(float v:{n.r.x,n.r.y,n.r.z,n.r.w})f(v);printf("\nw");
        {int L=64;while(L&&n.weights[L-1]==0)--L;for(int j=0;j<L;++j)f(n.weights[j]);}printf("\n");}
      for(auto&n:m->images)printf("image|%s|%d\n",n.name.c_str(),int(n.repeat));
      for(auto&t:m->materials){printf("material|%s|%d %d %d %d %d %d %d",t.name.c_str(),t.baseTex,t.normalTex,t.emissiveTex,t.occlusionTex,int(t.alpha),int(t.doubleSided),int(t.shading==ShadingModel::Unlit));
        for(float v:{t.baseColor.x,t.baseColor.y,t.baseColor.z,t.baseColor.w,t.metallic,t.roughness,t.emissive.x,t.emissive.y,t.emissive.z,t.uvScale.x,t.uvScale.y,t.uvOffset.x,t.uvOffset.y})f(v);printf("\n");}
      for(auto&s:m->skins){printf("skin|%s|\n",s.name.c_str());for(size_t i=0;i<s.joints.size();++i){printf("joint|%d|",s.joints[i]);for(int q=0;q<16;++q)f(s.inverseBind[i].m[q]);printf("\n");}}
      for(auto&d:m->meshes){printf("mesh|%s|",d.name.c_str());for(float v:d.weights)f(v);printf("\n");for(auto&n:d.morphTargetNames)printf("bend|%s\n",n.c_str());
        for(auto&p:d.primitives){printf("part|%u %u %u %u %d %d %d|",p.firstIndex,p.indexCount,p.firstVertex,p.vertexCount,p.material,int(p.lightmapUv),p.morphTargets);for(auto j:p.jointPalette)printf(" %d",int(j));printf("\n");
          for(uint32_t i=0;i<p.morphDeltas.size();i+=6){printf("d");for(int q=0;q<6;++q)f(p.morphDeltas[i+q]);printf("\n");}}}
      for(auto&v:m->vertices){uint32_t j,ww;memcpy(&j,v.joints,4);memcpy(&ww,v.weights,4);printf("v|%d %d|",int(v.color),int(j));for(float x:{v.pos.x,v.pos.y,v.pos.z,v.nrm.x,v.nrm.y,v.nrm.z,v.uv.x,v.uv.y,v.tangent.x,v.tangent.y,v.tangent.z,v.tangent.w})f(x);for(int q=0;q<4;++q)printf(" %d",int(v.weights[q]));printf("\n");}
      for(size_t i=0;i+2<m->indices.size();i+=3)printf("t|%u %u %u\n",m->indices[i],m->indices[i+1],m->indices[i+2]);
      for(auto&l:m->clips){printf("clip|%s|",l.name.c_str());for(float v:{l.duration,l.sourceStart,l.sourceFps})f(v);printf("\n");
        for(auto&h:l.channels){printf("channel|%d %d %zu %zu\n",h.node,int(h.path),h.times.size(),h.values.size());size_t n=h.values.size()/h.times.size();
          for(size_t i=0;i<h.times.size();++i){printf("k");f(h.times[i]);for(size_t q=0;q<n;++q)f(h.values[i*n+q]);printf("\n");}}}
    }catch(const std::exception&e){printf("error|%s\n",e.what());}
    for(auto&s:w)printf("warn|%s\n",s.c_str());
  }
}
namespace nemi::render{void Model::finalize(){}}
