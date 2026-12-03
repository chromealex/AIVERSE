// Bake an inspectable native Terra Arbor preset for the offline scene generator.
// TAR3 stores metres, little-endian words, immutable shoot/leaf IDs and their owners.
#include "engine/world/TerraWeaveArborShoots.h"
#include "engine/world/TerraWeaveBotanicalAppearance.h"
#include <bit>
#include <cstdint>
#include "engine/world/TerraWeaveArborCones.h"
#include <cstdio>
#include <vector>

namespace {
void word(uint32_t x) {
    const unsigned char bytes[]={static_cast<unsigned char>(x),static_cast<unsigned char>(x>>8),
        static_cast<unsigned char>(x>>16),static_cast<unsigned char>(x>>24)};
    std::fwrite(bytes,1,4,stdout);
}
void scalar(float f) { word(std::bit_cast<uint32_t>(f)); }
void id64(uint64_t id) { word(uint32_t(id));word(uint32_t(id>>32)); }
template<class Point> void xyz(const Point& point,float scale) {
    scalar(point.x*scale);scalar(point.y*scale);scalar(point.z*scale);
}
}

int main(int argc,char** argv) {
    using namespace aiverse::terraweave;
    const bool cones=argc==3 && std::string_view(argv[1])=="--cones";
    if(argc>2 && !cones)return 2;
    if(argc==2 && std::string_view(argv[1])=="--seasons"){
        std::printf("{\n");bool firstTree=true;
        for(const auto& tree:botanicalTreePresets()){
            std::printf("%s  \"%s\": {",firstTree?"":",\n",tree.name.data());
            firstTree=false;
            const char* names[]={"spring","summer","autumn","winter"};
            for(unsigned i=0;i<4;++i){
                const auto p=seasonalCanopy(tree,static_cast<CanopySeason>(i));
                std::printf("%s\"%s\": [%u,%u,%u,%u]",i?", ":"", names[i],
                    p.tintRPermille,p.tintGPermille,p.tintBPermille,
                    canopyCoverPermille(p,treeIsEvergreen(tree.profile)));
            }
            std::printf("}");
        }
        std::printf("\n}\n");return 0;
    }
    const auto* preset=findBotanicalPreset(cones?argv[2]:argc==2?argv[1]:"apple");
    if(!preset)return 2;
    PlantEnvironment environment;
    environment.ageTicks=55;environment.matureTicks=100;
    const auto skeleton=generateTree(treeProfileAtAge(*preset,environment),2718,TreeLOD::High);
    const auto settings=botanicalArborMeshSettings(*preset);
    const auto mesh=buildArborMesh(skeleton,settings);
    const auto layout=buildArborShootLayout(skeleton,*preset,settings);
    if(cones){
        std::puts("[");bool first=true;
        for(const auto& q:buildArborSeedCones(layout,*preset,environment)){
            std::printf("%s[%u,%.9g,[%.9g,%.9g,%.9g],[%.9g,%.9g,%.9g],%.9g,%.9g,%u]",first?"":",\n",
                q.ownerShoot,q.station,q.rootCm.x*.01,q.rootCm.y*.01,q.rootCm.z*.01,
                q.axis.x,q.axis.y,q.axis.z,q.lengthCm*.01,q.radiusCm*.01,q.scaleCount);
            first=false;
        }
        std::puts("\n]");return std::ferror(stdout)?1:0;
    }
    std::vector<uint32_t> remap(mesh.vertices.size(),UINT32_MAX),indices;
    uint32_t woodCount=0;
    for(size_t i=0;i<mesh.vertices.size();++i)
        if(mesh.vertices[i].material==0)remap[i]=woodCount++;
    for(size_t i=0;i<mesh.indices.size();i+=3){
        if(remap[mesh.indices[i]]==UINT32_MAX)continue;
        for(unsigned j=0;j<3;++j)indices.push_back(remap[mesh.indices[i+j]]);
    }

    std::fwrite("TAR3",1,4,stdout);word(skeleton.speciesId);
    word(woodCount);word(uint32_t(indices.size()));word(uint32_t(skeleton.branches.size()));
    word(uint32_t(layout.shoots.size()));word(uint32_t(layout.leaves.size()));
    for(size_t i=0;i<mesh.vertices.size();++i){
        if(remap[i]==UINT32_MAX)continue;
        const auto& v=mesh.vertices[i];
        for(float x:{v.x*.01f,v.y*.01f,v.z*.01f,v.nx,v.ny,v.nz,v.u,v.v})scalar(x);
        word(uint32_t(v.owner));
    }
    for(auto i:indices)word(i);
    for(const auto& branch:skeleton.branches)word(uint32_t(branch.parent));
    for(const auto& s:layout.shoots){
        id64(s.id);word(uint32_t(s.ownerBranch));word(uint32_t(s.parentShoot));
        scalar(s.branchT);scalar(s.parentStation);
        xyz(s.baseCm,.01f);xyz(s.midCm,.01f);xyz(s.tipCm,.01f);
        scalar(s.baseRadiusCm*.01f);scalar(s.tipRadiusCm*.01f);
    }
    for(const auto& l:layout.leaves){
        id64(l.id);word(l.shootIndex);scalar(l.station);
        xyz(l.baseCm,.01f);xyz(l.direction,1.f);xyz(l.side,1.f);
        scalar(l.lengthCm*.01f);scalar(l.widthCm*.01f);scalar(l.petioleCm*.01f);
    }
    // Native spray geometry already carries the matching 2x2 atlas UVs.
    std::vector<uint32_t> sprays;
    uint32_t sprayCount=0;
    for(size_t i=0;i<mesh.vertices.size();++i)
        if(mesh.vertices[i].material==1)remap[i]=sprayCount++;
    for(size_t i=0;i<mesh.indices.size();i+=3){
        if(mesh.vertices[mesh.indices[i]].material!=1)continue;
        for(unsigned j=0;j<3;++j)sprays.push_back(remap[mesh.indices[i+j]]);
    }
    word(sprayCount);word(uint32_t(sprays.size()));
    for(const auto& v:mesh.vertices){
        if(v.material!=1)continue;
        for(float x:{v.x*.01f,v.y*.01f,v.z*.01f,v.nx,v.ny,v.nz,v.u,v.v})scalar(x);
        word(uint32_t(v.owner));
    }
    for(auto i:sprays)word(i);
    const auto sprigs=buildArborConiferSprigs(layout,*preset);
    if(!sprigs.empty()){
        std::fwrite("SPR1",1,4,stdout);word(uint32_t(sprigs.size()));
        for(const auto& q:sprigs){
            word(q.parentShoot);word(q.sourceShoot);scalar(q.station);
            xyz(q.rootCm,.01f);xyz(q.heading,1.f);xyz(q.side,1.f);
        }
    }
    return std::ferror(stdout)?1:0;
}
