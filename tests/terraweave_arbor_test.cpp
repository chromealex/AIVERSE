#include "engine/world/TerraWeaveArborShoots.h"
#include "engine/world/TerraWeaveArborCones.h"
#include <set>
#include "engine/world/TerraWeaveArborMesh.h"
#include "engine/world/TerraWeaveBranchLod.h"
#include "engine/world/TerraWeaveTreePresets.h"
#include <algorithm>
#include "AlwaysCheck.h"
#include <cmath>
#include <cstdlib>
#include <future>
#include <stdexcept>
#include <vector>

using namespace aiverse::terraweave;

namespace {
void sameTree(const TreeSkeleton& a, const TreeSkeleton& b) {
    AIVERSE_TEST_CHECK(a.speciesId == b.speciesId);
    AIVERSE_TEST_CHECK(a.seed == b.seed);
    AIVERSE_TEST_CHECK(a.heightCm == b.heightCm);
    AIVERSE_TEST_CHECK(a.crownRadiusCm == b.crownRadiusCm);
    AIVERSE_TEST_CHECK(a.branches == b.branches);
    AIVERSE_TEST_CHECK(a.leaves == b.leaves);
}
void validateGraph(const TreeSkeleton& tree, bool weeping=false) {
    AIVERSE_TEST_CHECK(!tree.branches.empty());
    AIVERSE_TEST_CHECK(tree.branches.front().parent == -1);
    AIVERSE_TEST_CHECK(tree.branches.front().y0 == 0);
    AIVERSE_TEST_CHECK(tree.branches.front().y1 == tree.heightCm);
    for (size_t i = 1; i < tree.branches.size(); ++i) {
        const TreeBranch& b = tree.branches[i];
        AIVERSE_TEST_CHECK(b.parent >= 0 && static_cast<size_t>(b.parent) < i);
        AIVERSE_TEST_CHECK(b.startRadiusCm > 0 && b.endRadiusCm > 0);
        AIVERSE_TEST_CHECK(b.y0 >= 0 && b.y0 <= tree.heightCm);
        AIVERSE_TEST_CHECK(b.y1 >= 0);
        if(!weeping)AIVERSE_TEST_CHECK(b.y1 >= b.y0);
        AIVERSE_TEST_CHECK(std::abs(static_cast<int64_t>(b.x1)) <= tree.crownRadiusCm);
        AIVERSE_TEST_CHECK(std::abs(static_cast<int64_t>(b.z1)) <= tree.crownRadiusCm);
    }
}
void testTreeShapesAndLods() {
    for (CrownShape shape : {CrownShape::Broadleaf, CrownShape::Conifer,
                             CrownShape::Columnar}) {
        TreeProfile profile;
        profile.speciesId = 42;
        profile.shape = shape;
        profile.primaryBranches = 25;
        const uint64_t seed = 0xab83f13922334455ULL;
        auto high = generateTree(profile, seed, TreeLOD::High);
        auto med = generateTree(profile, seed, TreeLOD::Medium);
        auto low = generateTree(profile, seed, TreeLOD::Low);
        auto impostor = generateTree(profile, seed, TreeLOD::Impostor);
        validateGraph(high);
        validateGraph(med);
        validateGraph(low);
        AIVERSE_TEST_CHECK(high.heightCm == med.heightCm && med.heightCm == low.heightCm);
        AIVERSE_TEST_CHECK(low.heightCm == impostor.heightCm);
        AIVERSE_TEST_CHECK(high.crownRadiusCm == impostor.crownRadiusCm);
        AIVERSE_TEST_CHECK(high.branches.size() == 26);
        AIVERSE_TEST_CHECK(med.branches.size() == 14);
        AIVERSE_TEST_CHECK(low.branches.size() == 8);
        AIVERSE_TEST_CHECK(high.leaves.size() == 50);
        AIVERSE_TEST_CHECK(med.leaves.size() == 13);
        AIVERSE_TEST_CHECK(low.leaves.size() == 7);
        AIVERSE_TEST_CHECK(impostor.branches.empty() && impostor.leaves.empty());
        sameTree(high, generateTree(profile, seed, TreeLOD::High));
        auto changed = generateTree(profile, seed + 1, TreeLOD::High);
        AIVERSE_TEST_CHECK(high.branches != changed.branches || high.heightCm != changed.heightCm);
    }
}
void testInstancesAndIndependentWorkers() {
    TreeProfile profile;
    profile.speciesId = 11;
    FoliageInstance instance;
    instance.speciesId = profile.speciesId;
    instance.key = 0x12345678abcdefULL;
    auto original = generateTree(profile, instance, TreeLOD::High);
    std::vector<std::future<TreeSkeleton>> jobs;
    for (int i = 0; i < 8; ++i)
        jobs.push_back(std::async(std::launch::async, [=] {
            return generateTree(profile, instance, TreeLOD::High);
        }));
    for (auto& job : jobs) sameTree(original, job.get());
    // World position is intentionally NOT baked into local-space tree skeleton.
    instance.xCm = -123456;
    instance.zCm = 99999;
    instance.yawMilliDegrees = 180000;
    sameTree(original, generateTree(profile, instance, TreeLOD::High));
}
void testGeneratedGeometry() {
    TreeProfile profile;
    profile.primaryBranches = 12;
    for (TreeLOD tier : {TreeLOD::High, TreeLOD::Medium, TreeLOD::Low, TreeLOD::Impostor}) {
        const TreeSkeleton tree = generateTree(profile, 777, tier);
        const ArborMesh mesh = buildArborMesh(tree);
        if (tier == TreeLOD::Impostor) {
            AIVERSE_TEST_CHECK(mesh.vertices.empty() && mesh.indices.empty());
            continue;
        }
        AIVERSE_TEST_CHECK(!mesh.vertices.empty() && !mesh.indices.empty());
        AIVERSE_TEST_CHECK(mesh.indices.size() % 3 == 0);
        bool bark = false, leaf = false;
        for (const auto& v : mesh.vertices) {
            bark |= v.material == 0;
            leaf |= v.material == 1;
            AIVERSE_TEST_CHECK(std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z));
            AIVERSE_TEST_CHECK(std::isfinite(v.nx) && std::isfinite(v.ny) && std::isfinite(v.nz));
            AIVERSE_TEST_CHECK(v.material <= 1);
        }
        AIVERSE_TEST_CHECK(bark && leaf);
        for (uint32_t idx : mesh.indices) AIVERSE_TEST_CHECK(idx < mesh.vertices.size());
    }
    bool threw = false;
    try { (void)buildArborMesh(generateTree(profile, 42), {2, true}); }
    catch (const std::invalid_argument&) { threw = true; }
    AIVERSE_TEST_CHECK(threw);
}
void testInvalidProfiles() {
    TreeProfile profile;
    bool threw = false;
    profile.minHeightCm = 0;
    try { (void)generateTree(profile, 3); }
    catch (const std::invalid_argument&) { threw = true; }
    AIVERSE_TEST_CHECK(threw);
    profile.minHeightCm = 800;
    profile.primaryBranches = 300;
    threw = false;
    try { (void)generateTree(profile, 3); }
    catch (const std::invalid_argument&) { threw = true; }
    AIVERSE_TEST_CHECK(threw);
    profile.primaryBranches = 20;
    FoliageInstance wrongSpecies;
    wrongSpecies.speciesId = 999;
    threw = false;
    try { (void)generateTree(profile, wrongSpecies, TreeLOD::Medium); }
    catch (const std::invalid_argument&) { threw = true; }
    AIVERSE_TEST_CHECK(threw);
}
}
static void testAttachedBotanicalShoots(){
    using namespace arbor_detail;
    const auto distance=[](V3 a,V3 b){const auto d=a-b;return std::sqrt(d.x*d.x+d.y*d.y+d.z*d.z);};
    for(const auto& preset:botanicalTreePresets()){
        const auto tree=generateTree(preset.profile,2718,TreeLOD::High);
        auto settings=botanicalArborMeshSettings(preset);
        const auto layout=buildArborShootLayout(tree,preset,settings);
        const auto repeat=buildArborShootLayout(tree,preset,settings);
        const auto alternate=buildArborShootLayout(generateTree(preset.profile,77,TreeLOD::High),preset,settings);
        const auto curves=branchCurves(tree,settings);
        AIVERSE_TEST_CHECK(!layout.shoots.empty()&&!layout.leaves.empty());
        AIVERSE_TEST_CHECK(layout.shoots.size()==repeat.shoots.size()&&layout.leaves.size()==repeat.leaves.size());
        AIVERSE_TEST_CHECK(layout.shoots.front().id!=alternate.shoots.front().id);
        std::set<uint64_t> ids;
        for(size_t i=0;i<layout.shoots.size();++i){
            const auto& s=layout.shoots[i];
            AIVERSE_TEST_CHECK(ids.insert(s.id).second && s.ownerBranch>=0 && size_t(s.ownerBranch)<curves.size());
            AIVERSE_TEST_CHECK(s.id==repeat.shoots[i].id&&distance(s.midCm,repeat.shoots[i].midCm)==0);
            AIVERSE_TEST_CHECK(s.tipRadiusCm>0 && s.tipRadiusCm<s.baseRadiusCm);
            AIVERSE_TEST_CHECK(distance(s.baseCm,s.midCm)>.1f && distance(s.midCm,s.tipCm)>.1f);
            if(s.parentShoot<0)AIVERSE_TEST_CHECK(distance(s.baseCm,curveSample(curves[s.ownerBranch],s.branchT))==0);
            else{
                AIVERSE_TEST_CHECK(size_t(s.parentShoot)<i);
                AIVERSE_TEST_CHECK(distance(s.baseCm,arborShootPoint(layout.shoots[s.parentShoot],s.parentStation))==0);
            }
        }
        const auto cones=buildArborSeedCones(layout,preset);
        PlantEnvironment seedling;seedling.ageTicks=1;seedling.matureTicks=100;
        AIVERSE_TEST_CHECK(buildArborSeedCones(layout,preset,seedling).empty());
        const auto repeatedCones=buildArborSeedCones(repeat,preset);
        const bool fertile=preset.name=="fir"||preset.name=="pine"||preset.name=="larch"||preset.name=="spruce";
        AIVERSE_TEST_CHECK(cones.empty()!=fertile && cones.size()<=24 && cones.size()==repeatedCones.size());
        for(size_t j=0;j<cones.size();++j){
            const auto& c=cones[j];
            AIVERSE_TEST_CHECK(c.id==repeatedCones[j].id&&c.ownerShoot<layout.shoots.size());
            AIVERSE_TEST_CHECK(distance(c.rootCm,arborShootPoint(layout.shoots[c.ownerShoot],c.station))==0);
            AIVERSE_TEST_CHECK(std::abs(distance(c.axis,{})-1)<1e-5f && c.radiusCm>.8f && c.radiusCm<2.6f);
            AIVERSE_TEST_CHECK(c.lengthCm>=2.5f && c.lengthCm<=15.f && c.scaleCount>=25);
            AIVERSE_TEST_CHECK((preset.name=="fir"||preset.name=="larch")?c.axis.y>.9f:c.axis.y<-.65f);
            if(preset.name=="larch")AIVERSE_TEST_CHECK(c.scaleCount<=35 && c.lengthCm<=4.5f);
        }
        size_t distalLeaves=0;
        for(size_t i=0;i<layout.leaves.size();++i){
            const auto& leaf=layout.leaves[i];
            AIVERSE_TEST_CHECK(ids.insert(leaf.id).second && leaf.id==repeat.leaves[i].id);
            AIVERSE_TEST_CHECK(distance(leaf.direction,repeat.leaves[i].direction)==0);
            const auto& stem=layout.shoots[leaf.shootIndex];
            AIVERSE_TEST_CHECK(stem.parentShoot>=0 && distance(leaf.baseCm,arborShootPoint(stem,leaf.station))==0);
            AIVERSE_TEST_CHECK(std::abs(distance(leaf.direction,{})-1)<1e-5f&&std::abs(distance(leaf.side,{})-1)<1e-5f);
            AIVERSE_TEST_CHECK(std::abs(leaf.direction.x*leaf.side.x+leaf.direction.y*leaf.side.y+leaf.direction.z*leaf.side.z)<1e-5f);
            AIVERSE_TEST_CHECK(leaf.lengthCm>leaf.widthCm*.8f && leaf.petioleCm>0);
            distalLeaves+=leaf.station>=.75f;

            if((preset.name=="maple"||preset.name=="pine")&&i%2){
                const auto& left=layout.leaves[i-1];
                AIVERSE_TEST_CHECK(left.station==leaf.station && left.shootIndex==leaf.shootIndex);
                const float spread=distance(left.direction,leaf.direction);
                AIVERSE_TEST_CHECK(preset.name=="maple"?spread>1.5f:spread<.6f);
            }
            if(preset.name=="willow")AIVERSE_TEST_CHECK(leaf.lengthCm>leaf.widthCm*4);
        }
        if(preset.name=="spruce"||preset.name=="pine"||preset.name=="fir"){
            const auto sprigs=buildArborConiferSprigs(layout,preset);
            const auto again=buildArborConiferSprigs(repeat,preset);
            AIVERSE_TEST_CHECK(sprigs.size()==again.size()&&sprigs.size()>100);
            std::set<unsigned> sources,parents;
            size_t downward=0;
            for(size_t j=0;j<sprigs.size();++j){
                const auto& q=sprigs[j];
                AIVERSE_TEST_CHECK(q.parentShoot<layout.shoots.size() && q.sourceShoot<layout.shoots.size());
                AIVERSE_TEST_CHECK(q.station>=0 && q.station<=1 && q.sourceShoot==again[j].sourceShoot);
                AIVERSE_TEST_CHECK(distance(q.rootCm,arborShootPoint(layout.shoots[q.parentShoot],q.station))==0);
                AIVERSE_TEST_CHECK(distance(q.heading,again[j].heading)==0 && distance(q.rootCm,again[j].rootCm)==0);
                AIVERSE_TEST_CHECK(std::abs(shootDot(q.heading,q.side))<1.e-5f && std::abs(shootDot(q.side,q.side)-1.f)<1.e-5f);
                sources.insert(q.sourceShoot);parents.insert(q.parentShoot);downward+=q.heading.y<0;
            }
            AIVERSE_TEST_CHECK(sources.size()==3 && parents.size()>20);
            if(preset.name=="spruce")AIVERSE_TEST_CHECK(downward>sprigs.size()/2);
        }
        if(preset.name=="larch"){
            std::vector<std::vector<float>> stations(layout.shoots.size());
            for(const auto& leaf:layout.leaves)stations[leaf.shootIndex].push_back(leaf.station);
            unsigned tufts=0,extensions=0;
            for(size_t i=0;i<stations.size();++i){
                const auto& group=stations[i];
                if(group.empty())continue;
                AIVERSE_TEST_CHECK(std::adjacent_find(group.begin(),group.end())==group.end());
                const auto& shoot=layout.shoots[i];
                const float length=distance(shoot.baseCm,shoot.midCm)+distance(shoot.midCm,shoot.tipCm);
                if(group.front()>.75f){
                    AIVERSE_TEST_CHECK(group.size()>=30 && group.size()<=40 && length<1.5f);
                    ++tufts;
                }else{
                    AIVERSE_TEST_CHECK(group.size()>=9 && group.size()<=13 && group.front()<.3f && group.back()>.8f && length>5.f);
                    ++extensions;
                }
            }
            AIVERSE_TEST_CHECK(tufts>0 && extensions>0);
        }
        if(preset.name=="maple"){
            std::vector<std::vector<const ArborShoot*>> children(layout.shoots.size());
            for(const auto& s:layout.shoots)if(s.parentShoot>=0)children[s.parentShoot].push_back(&s);
            unsigned crossed=0;
            for(size_t i=0;i<children.size();++i){
                const auto& buds=children[i];
                AIVERSE_TEST_CHECK(buds.size()%2==0);
                V3 previous{};
                for(size_t k=0;k<buds.size();k+=2){
                    const auto& a=*buds[k];const auto& b=*buds[k+1];
                    AIVERSE_TEST_CHECK(a.parentStation==b.parentStation && distance(a.baseCm,b.baseCm)==0);
                    const auto& stem=layout.shoots[i];
                    const V3 axis=normalize(a.parentStation<.5f?stem.midCm-stem.baseCm:stem.tipCm-stem.midCm);
                    const auto radial=[&](const ArborShoot& s){
                        const auto d=s.midCm-s.baseCm;return normalize(d-axis*shootDot(d,axis));
                    };
                    const auto side=radial(a);
                    AIVERSE_TEST_CHECK(shootDot(side,radial(b))<-.75f);
                    if(k){AIVERSE_TEST_CHECK(std::abs(shootDot(previous,side))<.55f);++crossed;}
                    previous=side;
                }
            }
            AIVERSE_TEST_CHECK(crossed>0);
        }
        if(preset.name=="apple")AIVERSE_TEST_CHECK(distalLeaves>layout.leaves.size()/2 && distalLeaves<layout.leaves.size());
        if(preset.profile.shape!=CrownShape::Conifer){
            auto buds=tree;
            for(auto& cluster:buds.leaves)cluster.radiusCm=1;
            const auto compact=buildArborShootLayout(buds,preset,settings);
            AIVERSE_TEST_CHECK(layout.leaves.size()>compact.leaves.size());
            AIVERSE_TEST_CHECK(layout.shoots.size()>compact.shoots.size());
            // The same attached first leaf retains its metric size when
            // the foliage envelope grows additional woody supports.
            AIVERSE_TEST_CHECK(layout.leaves.front().id==compact.leaves.front().id);
            AIVERSE_TEST_CHECK(layout.leaves.front().lengthCm==compact.leaves.front().lengthCm);
        }
        const auto sparse=buildArborShootLayout(tree,preset,settings,1);
        for(const auto& s:sparse.shoots)AIVERSE_TEST_CHECK(ids.count(s.id));
        settings.leafCoveragePermille=0;
        const auto bare=buildArborShootLayout(tree,preset,settings);
        AIVERSE_TEST_CHECK(bare.leaves.empty()&&bare.shoots.size()==layout.shoots.size());
        AIVERSE_TEST_CHECK(buildArborShootLayout(tree,preset,settings,0).shoots.empty());
    }
}

int main() {
    testAttachedBotanicalShoots();
    {
        // A child starts halfway along a sagging parent. Check real ring
        // centroids and leaf stems, not just the mathematical curve helper.
        TreeSkeleton fixture;fixture.heightCm=1000;fixture.seed=2718;
        fixture.branches={{0,0,0,0,1000,0,30,10,-1},
            {0,600,0,600,650,0,18,4,0},{300,625,0,450,800,100,6,1,1}};
        ArborMeshSettings q;q.naturalConifer=true;q.radialSegments=8;
        q.longitudinalSegments=4;q.leafPlanes=1;q.sprayPairs=4;q.includeLeader=false;q.doubleSidedLeaves=false;
        const auto centre=[](const ArborMesh& mesh,size_t first){
            arbor_detail::V3 sum{};for(size_t j=0;j<8;++j){const auto& v=mesh.vertices[first+j];sum=sum+arbor_detail::V3{v.x,v.y,v.z};}return sum*(1.f/8.f);
        };
        const auto distance=[](arbor_detail::V3 a,arbor_detail::V3 b){const auto d=a-b;return std::sqrt(d.x*d.x+d.y*d.y+d.z*d.z);};
        const auto legacy=buildArborMesh(fixture,q);
        AIVERSE_TEST_CHECK(distance(centre(legacy,45+2*9),centre(legacy,90))>50.f);
        q.organicBranches=true;const auto joined=buildArborMesh(fixture,q);
        AIVERSE_TEST_CHECK(distance(centre(joined,45+2*9),centre(joined,90))<.002f);
        const auto expected=centre(joined,90)*.2f+centre(joined,90+9)*.8f;
        const auto& a=joined.vertices[135+32];const auto& b=joined.vertices[135+33];
        const arbor_detail::V3 stem{(a.x+b.x)*.5f,(a.y+b.y)*.5f,(a.z+b.z)*.5f};
        AIVERSE_TEST_CHECK(distance(expected,stem)<.003f);
        const auto full=buildArborBranchMesh(fixture,2,BranchDetail::Full,q);
        const auto coarse=buildArborBranchMesh(fixture,2,BranchDetail::Minimal,q);
        arbor_detail::V3 coarseRoot{};for(size_t j=0;j<3;++j){const auto& v=coarse.vertices[j];coarseRoot=coarseRoot+arbor_detail::V3{v.x,v.y,v.z};}coarseRoot=coarseRoot*(1.f/3.f);
        AIVERSE_TEST_CHECK(distance(centre(full,0),coarseRoot)<.003f);
        auto broad=q;broad.naturalConifer=false;broad.naturalBroadleaf=true;
        const auto collar=buildArborMesh(fixture,broad);
        // The parent's radius at this height is18cm. Child foot vertices
        // must remain hidden inside it, not form open shelves outside bark.
        for(size_t j=0;j<8;++j){const auto& v=collar.vertices[45+j];AIVERSE_TEST_CHECK(std::hypot(v.x,v.z)<15.f);}
        const auto tip=centre(collar,45+4*9);
        for(size_t j=0;j<8;++j){const auto& v=collar.vertices[45+4*9+j];AIVERSE_TEST_CHECK(distance({v.x,v.y,v.z},tip)<.5f);}
        // An exposed collar shares the trunk's shading normal rather than
        // displaying a hard cylindrical seam. Geometry remains outward below.
        size_t continuous=0;
        for(size_t j=0;j<8;++j) {
            const auto& v=collar.vertices[45+j];
            const float radius=std::hypot(v.x,v.z);
            if((v.nx*v.x/radius+v.ny*.02f+v.nz*v.z/radius)/std::sqrt(1.0004f)>.9f)++continuous;
        }
        AIVERSE_TEST_CHECK(continuous>=6);
        // The branch LOD adapter retains the same parent context; extracting
        // a Full branch must not reintroduce the seam through different normals.
        for(size_t j=0;j<45;++j) {
            const auto& a=joined.vertices[90+j];const auto& b=full.vertices[j];
            AIVERSE_TEST_CHECK(distance({a.nx,a.ny,a.nz},{b.nx,b.ny,b.nz})<.0001f);
        }
        // Source skeleton remains the same integer generation/save contract.
        AIVERSE_TEST_CHECK(fixture.branches[2].y0==625);
        fixture.branches[2].parent=2;bool invalid=false;
        try{(void)buildArborMesh(fixture,q);}catch(const std::invalid_argument&){invalid=true;}
        AIVERSE_TEST_CHECK(invalid);
    }
    for(bool organicBranches:{false,true}) {
        const auto& preset=botanicalTreePresets()[4];
        ArborMeshSettings mesh;mesh.naturalBroadleaf=true;mesh.organicRootFlare=true;mesh.organicBranches=organicBranches;
        const auto tree=generateTree(preset.profile,2718);
        const auto geometry=buildArborMesh(tree,mesh);
        float shortest=1e9f,longest=0;
        size_t feet=0;
        for(const auto& v:geometry.vertices) {
            AIVERSE_TEST_CHECK(std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z));
            AIVERSE_TEST_CHECK(std::isfinite(v.u)&&std::isfinite(v.v));
            const float normal=v.nx*v.nx+v.ny*v.ny+v.nz*v.nz;
            AIVERSE_TEST_CHECK(std::abs(normal-1.f)<.002f);
            if(v.material==0&&v.y< -14.9f) {
                const float radius=std::hypot(v.x,v.z);
                shortest=std::min(shortest,radius);longest=std::max(longest,radius);++feet;
            }
        }
        // A buried continuous ring, with seeded lobes rather than capped spokes.
        AIVERSE_TEST_CHECK(feet>=25&&longest>shortest*1.3f);
        AIVERSE_TEST_CHECK(std::all_of(geometry.indices.begin(),geometry.indices.end(),
            [&](uint32_t i){return i<geometry.vertices.size();}));
        for(size_t i=0;i<geometry.indices.size();i+=3) {
            const auto& a=geometry.vertices[geometry.indices[i]];
            const auto& b=geometry.vertices[geometry.indices[i+1]];
            const auto& c=geometry.vertices[geometry.indices[i+2]];
            if(a.material!=0)continue;
            const float ux=b.x-a.x,uy=b.y-a.y,uz=b.z-a.z;
            const float vx=c.x-a.x,vy=c.y-a.y,vz=c.z-a.z;
            const float nx=uy*vz-uz*vy,ny=uz*vx-ux*vz,nz=ux*vy-uy*vx;
            // Backface culling must retain the exterior, matching shading.
            AIVERSE_TEST_CHECK(nx*(a.nx+b.nx+c.nx)+ny*(a.ny+b.ny+c.ny)+nz*(a.nz+b.nz+c.nz)>0);
        }
        mesh.trunkFlare=false;
        const auto isolated=buildArborMesh(tree,mesh);
        AIVERSE_TEST_CHECK(std::none_of(isolated.vertices.begin(),isolated.vertices.end(),
            [](const auto& v){return v.material==0&&v.y<0;}));
    }
    for(uint32_t species:{1u,2u,3u,4u,10u,16u}) {
        constexpr uint32_t variants=4;
        std::vector<bool> seen(species*variants,false);
        for(int64_t z=-20;z<=20;++z)for(int64_t x=-20;x<=20;++x) {
            const auto index=treePrototypeVariant(x,z,2718,species,variants);
            AIVERSE_TEST_CHECK(index<seen.size());seen[index]=true;
            AIVERSE_TEST_CHECK(index==treePrototypeVariant(x,z,2718,species,variants));
            for(int dz=-1;dz<=1;++dz)for(int dx=-1;dx<=1;++dx) {
                if(!dx&&!dz)continue;
                const auto neighbor=treePrototypeVariant(x+dx,z+dz,2718,species,variants);
                AIVERSE_TEST_CHECK(index!=neighbor);
                if(species>=4)AIVERSE_TEST_CHECK(index/variants!=neighbor/variants);
            }
        }
        AIVERSE_TEST_CHECK(std::all_of(seen.begin(),seen.end(),[](bool value){return value;}));
    }
    {
        bool rejected=false;
        try{(void)treePrototypeVariant(0,0,1,1,3);}catch(const std::invalid_argument&){rejected=true;}
        AIVERSE_TEST_CHECK(rejected);
    }
    {
        // A rounded pine crown widens above its base, then narrows at the
        // leader. The former monotonic envelope was just another cone.
        TreeProfile pine;
        pine.shape=CrownShape::Conifer;pine.minHeightCm=pine.maxHeightCm=1800;
        pine.crownStartPermille=400;pine.primaryBranches=21;
        pine.roundedConiferCrown=true;
        const auto tree=generateTree(pine,42);
        const auto reach=[](const TreeBranch& b) {
            return std::max(std::abs(b.x1-b.x0),std::abs(b.z1-b.z0));
        };
        AIVERSE_TEST_CHECK(reach(tree.branches[11])>reach(tree.branches[1])*3);
        AIVERSE_TEST_CHECK(reach(tree.branches[11])>reach(tree.branches[21])*3);
    }
    for(const auto& preset:botanicalTreePresets()) {
        const auto full=generateTree(preset.profile,42);
        sameTree(full,generateTree(preset.profile,42));validateGraph(full,preset.profile.roundedBroadleafCrown||preset.profile.branchDroopPermille>0);
        PlantEnvironment mature;mature.ageTicks=100;mature.matureTicks=100;
        PlantEnvironment young=mature;young.ageTicks=10;
        AIVERSE_TEST_CHECK(treeProfileAtAge(preset,young).maxHeightCm<treeProfileAtAge(preset,mature).maxHeightCm);
        CanopyPhenology winter;winter.broadleafCoverPermille=0;
        const auto autumn=seasonalCanopy(preset,CanopySeason::Autumn);
        const auto spring=seasonalCanopy(preset,CanopySeason::Spring);
        const auto cold=seasonalCanopy(preset,CanopySeason::Winter);
        AIVERSE_TEST_CHECK(seasonalCanopy(preset,CanopySeason::Summer)==CanopyPhenology{});
        AIVERSE_TEST_CHECK(spring!=autumn && autumn.tintRPermille>autumn.tintGPermille);
        AIVERSE_TEST_CHECK(treeCanopyAtAge(preset,mature,cold)==(treeIsEvergreen(preset.profile)?1000u:0u));
        if(preset.name=="larch") AIVERSE_TEST_CHECK(autumn.tintRPermille>1500 && treeCanopyAtAge(preset,mature,cold)==0);
        AIVERSE_TEST_CHECK(treeCanopyAtAge(preset,mature,winter)==(treeIsEvergreen(preset.profile)?1000u:0u));
        ArborMeshSettings mesh;mesh.doubleSidedLeaves=false;
        mesh.naturalBroadleaf=preset.profile.shape!=CrownShape::Conifer;
        mesh.naturalConifer=!mesh.naturalBroadleaf;
        const auto summer=buildArborMesh(full,mesh);
        mesh.leafCoveragePermille=0;const auto bare=buildArborMesh(full,mesh);
        AIVERSE_TEST_CHECK(bare.indices.size()<summer.indices.size());
        AIVERSE_TEST_CHECK(std::none_of(bare.vertices.begin(),bare.vertices.end(),[](const auto& v){return v.material==1;}));
        AIVERSE_TEST_CHECK(!bare.indices.empty());
        for(size_t i=1;i<full.branches.size();++i) {
            const auto& child=full.branches[i];
            if(child.parent<=0)continue;
            const auto& parent=full.branches[size_t(child.parent)];
            // Integer interpolation stays on the parent's centreline to1cm.
            const double dx=parent.x1-parent.x0,dy=parent.y1-parent.y0,dz=parent.z1-parent.z0;
            const double length2=dx*dx+dy*dy+dz*dz;
            if(length2<1)continue;
            const double t=((child.x0-parent.x0)*dx+(child.y0-parent.y0)*dy+(child.z0-parent.z0)*dz)/length2;
            AIVERSE_TEST_CHECK(t>=-.01&&t<=1.01);
            if(length2>=100)AIVERSE_TEST_CHECK(t>.3&&t<.95);
            AIVERSE_TEST_CHECK(std::hypot(child.x0-parent.x0-t*dx,child.z0-parent.z0-t*dz)<2);
        }
    }
    testTreeShapesAndLods();
    testInstancesAndIndependentWorkers();
    testInvalidProfiles();
    testGeneratedGeometry();
}
