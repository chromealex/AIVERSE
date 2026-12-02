#include "engine/render/LumaWeaveHybridAoGeometryCooker.h"
#include <iostream>

using namespace aiverse::render::hybrid;
int main(){
 unsigned fails=0,checks=0;
 auto check=[&](bool ok,const char* name){++checks;if(!ok){++fails;std::cerr<<"FAIL "<<name<<'\n';}};
 HybridAoGeometryCooker cooker;
 HybridAoSoftwareCertificate cert{};
 cert.sceneToken=100;cert.geometryRevision=1;
 cert.snapshotCertified=cert.opaqueTwoSided=cert.completeCoverage=cert.numericsCertified=true;
 cert.boundsPadding=cert.distanceError=0.01f;
 constexpr uint64_t budget=1u<<20;
 std::vector<SdfVec3> positions{{0,0,0},{2,0,0},{0,2,0}};
 std::vector<uint32_t> indices{0,1,2};
 std::vector<SdfTriangle> triangles;
 check(!appendHybridAoIndexedTriangles(triangles,positions,indices,0)&&triangles.empty(),"triangle budget");
 check(appendHybridAoIndexedTriangles(triangles,positions,indices,1)&&triangles.size()==1,"indexed world geometry");
 std::vector<uint32_t> bad{0,1,9};
 check(!appendHybridAoIndexedTriangles(triangles,positions,bad,2)&&triangles.size()==1,"invalid index is atomic");
 auto first=cooker.prepare(11,1,triangles,{},cert,budget,budget);
 check(first&&first->packet&&first->packet->originKnown&&first->packet->triangles.size()==1,"initial publication");
 cert.sceneToken=101;
 auto unchanged=cooker.prepare(11,1,triangles,{},cert,budget,budget);
 check(first&&unchanged&&first->packet==unchanged->packet&&unchanged->certificate.sceneToken==101,"reuse with current view token");
 check(!cooker.prepare(12,1,triangles,{},cert,budget,budget),"different source cannot reuse revision");
 check(!cooker.prepare(11,2,triangles,{},cert,budget,budget),"same revision topology conflict");
 check(!cooker.prepare(11,1,triangles,{1,0,0},cert,budget,budget),"same revision origin conflict");
 check(!cooker.prepare(11,1,triangles,{},cert,budget,1),"cached packet budget");
 cert.geometryRevision=2;
 positions[0].z=3;positions[1].z=3;positions[2].z=3;
 triangles.clear();
 check(appendHybridAoIndexedTriangles(triangles,positions,indices,1),"deformed indexed geometry");
 auto moved=cooker.prepare(11,1,triangles,{},cert,budget,budget,false);
 check(first&&moved&&moved->packet!=first->packet&&
  first->packet->triangles[0].a[2]==0&&moved->packet->triangles[0].a[2]==3,"refit and immutable prior packet");
 cert.geometryRevision=1;
 check(!cooker.prepare(11,1,triangles,{},cert,budget,budget),"reject old revision");
 cert.geometryRevision=3;cert.completeCoverage=false;
 check(!cooker.prepare(11,1,triangles,{},cert,budget,budget),"reject incomplete geometry");
 cert.completeCoverage=true;
 check(!cooker.prepare(11,2,triangles,{},cert,budget,budget,false),"reject topology change without rebuild");
 auto rebuilt=cooker.prepare(11,2,triangles,{},cert,budget,budget,true);
 check(bool(rebuilt),"new topology rebuilt");
 check(!cooker.prepare(11,2,triangles,{},cert,budget,1),"rebuilt cache respects budget");
 std::cout<<"Hybrid AO geometry cooker "<<(checks-fails)<<"/"<<checks<<" passed\n";
 return fails?1:0;
}
