// TerraWeave Arbor: natural limb curvature, growth/senescence stages and limb colliders.
#include "engine/world/TerraWeaveBotanicalAppearance.h"
#include "engine/world/TerraWeaveTreeLimbColliders.h"
#ifdef AIVERSE_TERRAWEAVE_TEST_WITH_PHYSICS
#include "engine/world/TerraWeaveTreeCollidersBox3D.h"
#include "engine/physics/Character.h"
#endif
#include "AlwaysCheck.h"
#include <cmath>
#include <cstdio>

using namespace aiverse::terraweave;
using arbor_detail::V3;

namespace {
float length(V3 v){return std::sqrt(v.x*v.x+v.y*v.y+v.z*v.z);}
float dot(V3 a,V3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}

// Longest run (cm) of consecutive centreline segments that continue in the same
// direction (turn < 1.5 degrees) over every scaffold limb longer than 1.5 m.
struct Straightness { float longestRun=0; float meanTurnDegrees=0; size_t limbs=0; };
Straightness straightness(const TreeSkeleton& tree,const ArborMeshSettings& mesh) {
    const auto curves=arbor_detail::branchCurves(tree,mesh);
    Straightness out;double turns=0;size_t joints=0;
    for(size_t i=1;i<tree.branches.size();++i) {
        const auto& b=tree.branches[i];const auto& c=curves[i];
        if(length(c.delta)<150.f||std::max(b.startRadiusCm,b.endRadiusCm)<4)continue;
        ++out.limbs;
        std::vector<V3> p;
        for(uint32_t r=0;r<=c.rings;++r)p.push_back(arbor_detail::curveSample(c,arbor_detail::curveRingT(c,float(r)/float(c.rings))));
        float run=length(p[1]-p[0]);
        for(size_t k=1;k+1<p.size();++k) {
            const V3 a=p[k]-p[k-1],d=p[k+1]-p[k];
            const float cosine=std::clamp(dot(a,d)/std::max(1e-6f,length(a)*length(d)),-1.f,1.f);
            const float turn=std::acos(cosine)*57.2957795f;
            turns+=turn;++joints;
            run=turn<1.5f?run+length(d):length(d);
            out.longestRun=std::max(out.longestRun,run);
        }
        out.longestRun=std::max(out.longestRun,run);
    }
    out.meanTurnDegrees=joints?float(turns/double(joints)):0;
    return out;
}

void botanicalArchitecture() {
    constexpr uint64_t seed=2718;
    for (const auto& preset:botanicalTreePresets()) {
        int32_t previousHeight=0;
        size_t previousBranches=0;
        for (const uint32_t age:{15u,55u,100u}) {
            PlantEnvironment e;e.ageTicks=age;e.matureTicks=100;
            const auto profile=treeProfileAtGrowth(preset,e,seed);
            const auto tree=generateTree(profile,seed);
            AIVERSE_TEST_CHECK(tree.branches==generateTree(profile,seed).branches);
            AIVERSE_TEST_CHECK(tree.heightCm>previousHeight && tree.branches.size()>previousBranches);
            previousHeight=tree.heightCm;previousBranches=tree.branches.size();
            int first=tree.heightCm;
            std::vector<unsigned> order(tree.branches.size());
            unsigned counts[4]{},up[4]{},down[4]{};
            double lowerWidth=0,middleWidth=0;
            for (size_t i=1;i<tree.branches.size();++i) {
                const auto& b=tree.branches[i];
                AIVERSE_TEST_CHECK(b.parent>=0 && size_t(b.parent)<i);
                const auto depth=order[i]=order[size_t(b.parent)]+1;
                AIVERSE_TEST_CHECK(depth<4);
                ++counts[depth];up[depth]+=b.y1>b.y0;down[depth]+=b.y1<b.y0;
                if (depth!=1) continue;
                first=std::min(first,b.y0);
                const double t=double(b.y0*1000/tree.heightCm-profile.crownStartPermille)/
                               (1000-profile.crownStartPermille);
                const double width=std::hypot(b.x1,b.z1);
                if (t<.3) lowerWidth=std::max(lowerWidth,width);
                if (t>.35 && t<.65) middleWidth=std::max(middleWidth,width);
            }
            if (preset.name=="pine") {
                if (age==15) AIVERSE_TEST_CHECK(first<tree.heightCm/3 && lowerWidth>middleWidth);
                if (age==55) AIVERSE_TEST_CHECK(first<tree.heightCm/3);
                if (age==100) AIVERSE_TEST_CHECK(first>tree.heightCm*.46 && middleWidth>lowerWidth);
            }
            if (age==100 && (preset.name=="willow" || preset.name=="birch")) {
                AIVERSE_TEST_CHECK(up[1]*10>=counts[1]*9 && down[3]*4>=counts[3]*3);
            }
            if (preset.name=="larch" && age==100) AIVERSE_TEST_CHECK(down[1]*4>=counts[1]*3);
        }
    }
}

void naturalLimbs() {
    for(const char* name:{"oak","maple","birch","willow"}) {
        const auto& preset=*findBotanicalPreset(name);
        const auto tree=generateTree(preset.profile,2718);
        auto natural=botanicalArborMeshSettings(preset);
        AIVERSE_TEST_CHECK(natural.limbCurvaturePermille>0&&natural.curveSegments>=6);
        auto legacy=natural;legacy.limbCurvaturePermille=0;
        const auto curved=straightness(tree,natural),straight=straightness(tree,legacy);
        std::printf("%s: %zu limbs, longest straight run %.0f cm (legacy %.0f), mean node turn %.1f deg (legacy %.1f)\n",
            name,curved.limbs,curved.longestRun,straight.longestRun,curved.meanTurnDegrees,straight.meanTurnDegrees);
        AIVERSE_TEST_CHECK(curved.limbs>10);
        // Legacy limbs are straight chords past the shoulder; natural ones kink at every node.
        // (a run = consecutive centreline segments turning less than 1.5 degrees)
        AIVERSE_TEST_CHECK(straight.longestRun>250.f);
        AIVERSE_TEST_CHECK(curved.longestRun<300.f&&curved.longestRun<straight.longestRun*.65f);
        AIVERSE_TEST_CHECK(curved.meanTurnDegrees>4.f&&curved.meanTurnDegrees<40.f);
        // Children still start on their parent's actual (kinked) centreline.
        const auto curves=arbor_detail::branchCurves(tree,natural);
        for(size_t i=1;i<tree.branches.size();++i) {
            const auto& b=tree.branches[i];const auto& parent=tree.branches[size_t(b.parent)];
            const V3 from{float(b.x0-parent.x0),float(b.y0-parent.y0),float(b.z0-parent.z0)};
            const V3 d{float(parent.x1-parent.x0),float(parent.y1-parent.y0),float(parent.z1-parent.z0)};
            const float ll=dot(d,d);
            const float at=ll>0?std::clamp(dot(from,d)/ll,0.f,1.f):0;
            AIVERSE_TEST_CHECK(length(curves[i].start-arbor_detail::curveSample(curves[size_t(b.parent)],at))<2.f); // integer chord rounding only
        }
        // Deterministic and a valid mesh.
        const auto a=buildArborMesh(tree,natural),b=buildArborMesh(tree,natural);
        AIVERSE_TEST_CHECK(a.vertices.size()==b.vertices.size()&&a.indices==b.indices);
        for(size_t i=0;i<a.vertices.size();++i)AIVERSE_TEST_CHECK(a.vertices[i].x==b.vertices[i].x&&a.vertices[i].y==b.vertices[i].y);
        for(const auto& v:a.vertices)AIVERSE_TEST_CHECK(std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z)&&std::isfinite(v.nx));
        for(auto index:a.indices)AIVERSE_TEST_CHECK(index<a.vertices.size());
    }
    // A horizontal limb bows below its chord and its tip turns back up (gravitropism + light).
    TreeSkeleton fixture;fixture.heightCm=1000;fixture.seed=99;
    fixture.branches={{0,0,0,0,1000,0,30,10,-1},{0,500,0,600,560,0,14,4,0}};
    ArborMeshSettings mesh;mesh.naturalBroadleaf=true;mesh.organicBranches=true;mesh.curveSegments=6;mesh.limbCurvaturePermille=1000;
    const auto curves=arbor_detail::branchCurves(fixture,mesh);
    auto flat=mesh;flat.limbCurvaturePermille=0;
    const auto legacyCurves=arbor_detail::branchCurves(fixture,flat);
    const auto mid=arbor_detail::curveSample(curves[1],.5f),legacyMid=arbor_detail::curveSample(legacyCurves[1],.5f);
    AIVERSE_TEST_CHECK(mid.y<legacyMid.y-20.f);
    // ...and the last segment climbs more steeply than the bowed middle.
    AIVERSE_TEST_CHECK(arbor_detail::curveTangent(curves[1],.97f).y>arbor_detail::curveTangent(curves[1],.45f).y);
    bool invalid=false;mesh.organicBranches=false;
    try{(void)buildArborMesh(fixture,mesh);}catch(const std::invalid_argument&){invalid=true;}
    AIVERSE_TEST_CHECK(invalid);
    std::puts("terraweave_tree_lifecycle: natural limbs ok");
}

void growthAndDeath() {
    const auto& oak=*findBotanicalPreset("oak");
    PlantEnvironment e;e.matureTicks=100;e.lifespanTicks=400;
    // Mature: exactly the exported profile.
    e.ageTicks=100;
    const auto mature=treeProfileAtGrowth(oak,e);
    const auto aged=treeProfileAtAge(oak,e);
    AIVERSE_TEST_CHECK(mature.primaryBranches==aged.primaryBranches&&mature.secondaryBranches==aged.secondaryBranches&&
           mature.tertiaryBranches==aged.tertiaryBranches&&mature.maxHeightCm==aged.maxHeightCm&&mature.trunkRadiusCm==aged.trunkRadiusCm);
    e.ageTicks=10;const auto sapling=treeProfileAtGrowth(oak,e);
    AIVERSE_TEST_CHECK(sapling.primaryBranches<mature.primaryBranches&&sapling.primaryBranches>=3);
    AIVERSE_TEST_CHECK(sapling.secondaryBranches==0&&sapling.tertiaryBranches==0&&sapling.maxHeightCm<mature.maxHeightCm);
    for(uint64_t seed:std::initializer_list<uint64_t>{2718ull,detail::mix64(2718ull^4ull),77ull}) {
        int32_t lastHeight=0;
        for(uint64_t age=2;age<=100;age+=7) {
            e.ageTicks=age;const auto tree=generateTree(treeProfileAtGrowth(oak,e,seed),seed);
            AIVERSE_TEST_CHECK(tree.heightCm>=lastHeight);lastHeight=tree.heightCm;
            // A growing tree keeps its leaves; only aging/season remove them.
            AIVERSE_TEST_CHECK(treeCanopyAtGrowth(oak,e,CanopyPhenology{})==1000);
        }
        e.ageTicks=100;
        AIVERSE_TEST_CHECK(lastHeight==generateTree(oak.profile,seed).heightCm);
    }
    e.ageTicks=390;AIVERSE_TEST_CHECK(treeCanopyAtGrowth(oak,e,CanopyPhenology{})<200);
    e.ageTicks=330;AIVERSE_TEST_CHECK(treeDeadwoodAtAge(e)==0);
    e.ageTicks=341;AIVERSE_TEST_CHECK(treeDeadwoodAtAge(e)>0);
    e.ageTicks=500;AIVERSE_TEST_CHECK(treeDeadwoodAtAge(e)==1000);
    e.lifespanTicks=0;AIVERSE_TEST_CHECK(treeDeadwoodAtAge(e)==0);

    const auto living=generateTree(oak.profile,2718);
    AIVERSE_TEST_CHECK(senescentTree(living,0).branches==living.branches);
    size_t lastWood=living.branches.size()+1,lastLeaves=living.leaves.size()+1;
    for(uint32_t dead:{0u,150u,300u,500u,700u,900u,1000u}) {
        const auto tree=senescentTree(living,dead);
        AIVERSE_TEST_CHECK(tree.branches.size()==living.branches.size()); // stable indices for wind/LOD/colliders
        size_t wood=0;
        for(size_t i=0;i<tree.branches.size();++i) {
            const auto& b=tree.branches[i];
            const bool gone=b.x0==b.x1&&b.y0==b.y1&&b.z0==b.z1;
            wood+=gone?0:1;
            if(b.parent>=0) {
                const auto& p=tree.branches[size_t(b.parent)];
                if(p.x0==p.x1&&p.y0==p.y1&&p.z0==p.z1)AIVERSE_TEST_CHECK(gone); // nothing floats in the air
            }
        }
        AIVERSE_TEST_CHECK(wood<=lastWood&&tree.leaves.size()<=lastLeaves);
        for(const auto& leaf:tree.leaves){const auto& b=tree.branches[size_t(leaf.parentBranch)];AIVERSE_TEST_CHECK(!(b.x0==b.x1&&b.y0==b.y1&&b.z0==b.z1));}
        lastWood=wood;lastLeaves=tree.leaves.size();
        std::printf("deadwood %4u: %zu of %zu branches, %zu leaf clusters, trunk top %d cm\n",dead,wood,tree.branches.size(),tree.leaves.size(),tree.branches[0].y1);
    }
    const auto snag=senescentTree(living,1000);
    AIVERSE_TEST_CHECK(snag.branches[0].y1<living.branches[0].y1*85/100);
    AIVERSE_TEST_CHECK(lastWood<living.branches.size()/4);
    // Meshing accepts the dead tree at every LOD with natural limbs.
    auto mesh=botanicalArborMeshSettings(oak);mesh.deadwoodPermille=1000;mesh.leafCoveragePermille=0;
    const auto deadMesh=buildArborMesh(living,mesh);
    AIVERSE_TEST_CHECK(!deadMesh.vertices.empty());
    for(const auto& v:deadMesh.vertices)AIVERSE_TEST_CHECK(v.material==0&&std::isfinite(v.x));
    std::puts("terraweave_tree_lifecycle: growth and senescence ok");
}

void limbColliders() {
    const auto& oak=*findBotanicalPreset("oak");
    const auto tree=generateTree(oak.profile,2718);
    const auto mesh=botanicalArborMeshSettings(oak);
    TreeLimbColliderSettings settings;settings.minRadiusCm=6;
    const auto capsules=treeLimbCapsules(tree,mesh,settings);
    size_t trunk=0,limbs=0;
    const auto curves=arbor_detail::branchCurves(tree,mesh);
    for(const auto& c:capsules) {
        AIVERSE_TEST_CHECK(c.radiusCm>=6.f&&c.branch>=0);
        if(c.branch==0)++trunk;else ++limbs;
        // Both ends lie on the visible centreline.
        const auto& curve=curves[size_t(c.branch)];
        float best=1e9f;
        for(int k=0;k<=400;++k)best=std::min(best,length(arbor_detail::curveSample(curve,float(k)/400.f)-V3{c.ax,c.ay,c.az}));
        AIVERSE_TEST_CHECK(best<3.f);
    }
    AIVERSE_TEST_CHECK(trunk>=3&&limbs>=10);
    settings.maxLowestPointCm=300;
    const auto low=treeLimbCapsules(tree,mesh,settings);
    AIVERSE_TEST_CHECK(low.size()<capsules.size());
    for(const auto& c:low)AIVERSE_TEST_CHECK(std::min(c.ay,c.by)<=300.f);
    auto deadMesh=mesh;deadMesh.deadwoodPermille=1000;
    const auto dead=treeLimbCapsules(tree,deadMesh,TreeLimbColliderSettings{});
    float liveTop=0,deadTop=0;
    for(const auto& c:capsules)if(c.branch==0)liveTop=std::max(liveTop,c.by);
    for(const auto& c:dead)if(c.branch==0)deadTop=std::max(deadTop,c.by);
    AIVERSE_TEST_CHECK(dead.size()<capsules.size()&&deadTop<liveTop);
    std::printf("terraweave_tree_lifecycle: %zu capsules (%zu trunk), %zu below 3 m, %zu dead\n",capsules.size(),trunk,low.size(),dead.size());
#ifdef AIVERSE_TERRAWEAVE_TEST_WITH_PHYSICS
    // Bodies sit where the capsules are: a ray through each limb segment's middle,
    // across its axis, hits it (validates the capsule rotation), scaled like the museum.
    const float scale=.58f*.01f;const b3Vec3 origin{0,.3f,0};
    aiverse::physics::Scene scene;
    for(const auto& c:capsules)AIVERSE_TEST_CHECK(scene.create(makeTreeLimbBox3DBody(c,scale,origin))!=aiverse::physics::kNoBody);
    scene.step();
    size_t hits=0,tested=0;
    for(const auto& c:capsules) {
        const V3 a{c.ax,c.ay,c.az},b{c.bx,c.by,c.bz};const V3 axis=b-a;
        const V3 mid=(a+b)*.5f;
        const V3 side=arbor_detail::normalize(arbor_detail::cross(axis,std::abs(axis.y)<.9f*length(axis)?V3{0,1,0}:V3{1,0,0}));
        const V3 from=mid+side*(c.radiusCm+60.f);
        const b3Vec3 o{origin.x+from.x*scale,origin.y+from.y*scale,origin.z+from.z*scale};
        const b3Vec3 t{-side.x*120.f*scale,-side.y*120.f*scale,-side.z*120.f*scale};
        const auto hit=scene.raycast(o,t);
        ++tested;if(hit.body!=aiverse::physics::kNoBody)++hits;
        // Off to the side by twice the radius past the far surface: nothing of THIS capsule.
    }
    AIVERSE_TEST_CHECK(hits==tested);
    // A walker-height ray at the trunk is blocked.
    const auto trunkHit=scene.raycast({-3,1.2f,0},{6,0,0});
    AIVERSE_TEST_CHECK(trunkHit.body!=aiverse::physics::kNoBody&&trunkHit.point.x<0);
    // The walk host's kinematic character (physics::stepCharacter) walking at the
    // trunk stops at its bark instead of passing through (museum scale and offset).
    const auto walkInto=[&](bool withTree){
        aiverse::physics::Scene world;
        aiverse::physics::BodyDesc floor;floor.motion=aiverse::physics::Motion::Static;
        floor.shape=aiverse::physics::ShapeKind::Box;floor.size={40,1,40};floor.position={0,-.5f,0};
        AIVERSE_TEST_CHECK(world.create(floor)!=aiverse::physics::kNoBody);
        if(withTree)for(const auto& c:capsules)AIVERSE_TEST_CHECK(world.create(makeTreeLimbBox3DBody(c,scale,origin))!=aiverse::physics::kNoBody);
        aiverse::physics::CharacterParams params;params.radius=.3f;params.height=1.8f;
        aiverse::physics::CharacterState state;state.position={0.05f,0,5};
        const auto self=world.createCharacter(params,state.position);
        float closest=1e9f;
        for(int i=0;i<300;++i){   // 5 s toward -Z at walking speed, 5 cm off the trunk axis
            aiverse::physics::CharacterInput input;input.moveZ=1;input.yaw=0;
            aiverse::physics::stepCharacter(world.world(),params,state,input,1.f/60.f,nullptr,self);
            world.moveCharacter(self,state);
            closest=std::min(closest,std::hypot(state.position.x,state.position.z));
        }
        return closest;
    };
    // Trunk bark radius at the base: 48 cm * 0.58 = 0.28 m; walker radius 0.3 m.
    const float blocked=walkInto(true),free=walkInto(false);
    std::printf("terraweave_tree_lifecycle: walker's closest approach to the trunk axis %.2f m (without tree colliders %.2f m)\n",blocked,free);
    AIVERSE_TEST_CHECK(free<.1f);
    AIVERSE_TEST_CHECK(blocked>.5f);
    std::puts("terraweave_tree_lifecycle: Box3D limb capsules ok");
#endif
}
}

int main() {
    std::setvbuf(stdout,nullptr,_IONBF,0);
    naturalLimbs();
    botanicalArchitecture();
    growthAndDeath();
    limbColliders();
    std::puts("terraweave_tree_lifecycle: ok");
    return 0;
}
