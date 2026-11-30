// TerraWeave Arbor continuous life: one topology for the whole life, continuous
// growth/death, natural snag, age-dependent tints and colliders that follow the pose.
#include "engine/render/TerraWeaveArborLifeModel.h"
#include "engine/world/TerraWeaveBotanicalAppearance.h"
#include "engine/world/TerraWeaveTreeLimbColliders.h"
#include <cassert>
#include <cmath>
#include <cstdio>

using namespace aiverse::terraweave;
using arbor_detail::V3;

namespace {
const TreePreset& oak(){return *findBotanicalPreset("oak");}
PlantEnvironment environment(){PlantEnvironment e;e.matureTicks=100;e.lifespanTicks=400;return e;}
ArborLifeState stateAt(uint64_t age){auto e=environment();e.ageTicks=age;return arborLifeStateAt(oak(),e);}
float len(V3 v){return std::sqrt(v.x*v.x+v.y*v.y+v.z*v.z);}

void matureViewIsTheMatureTree() {
    const auto plan=planArborLife(oak().profile,2718);
    const auto again=planArborLife(oak().profile,2718);
    assert(plan.reference.branches==again.reference.branches&&plan.reference.leaves==again.reference.leaves);
    ArborLifeState mature; // maturity 1000, no aging/deadwood
    const auto view=arborGrowthView(plan,mature);
    for(size_t i=0;i<view.visible.size();++i) {
        assert(view.visible[i]==1.f);
        assert(view.startRadius[i]==float(plan.reference.branches[i].startRadiusCm));
        assert(view.endRadius[i]==float(plan.reference.branches[i].endRadiusCm));
    }
    for(float s:view.leafScale)assert(s==1.f);
    // The fixed-layout growth mesh of the mature view is the ordinary mature mesh.
    auto settings=botanicalArborMeshSettings(oak());
    const auto grown=buildArborGrowthMesh(view,settings);
    const auto plain=buildArborMesh(plan.reference,settings);
    assert(grown.vertices.size()==plain.vertices.size()&&grown.indices==plain.indices);
    float worst=0;
    for(size_t i=0;i<plain.vertices.size();++i) {
        const auto& a=grown.vertices[i];const auto& b=plain.vertices[i];
        worst=std::max({worst,std::abs(a.x-b.x),std::abs(a.y-b.y),std::abs(a.z-b.z)});
    }
    std::printf("mature growth view vs mature mesh: %zu vertices, max difference %.4f cm\n",plain.vertices.size(),worst);
    assert(worst<.01f);
}

struct Life { ArborLifePlan plan; ArborMeshSettings mesh; ArborLifeKeys keys; };
Life buildLife(uint64_t seed,uint32_t count=44) {
    Life life;
    life.plan=planArborLife(oak().profile,seed);
    life.mesh=botanicalArborMeshSettings(oak());
    std::vector<float> ages;std::vector<ArborLifeState> states;
    for(float a:arborLifeKeyAges(environment(),500,count)) {
        const float tick=std::max(1.f,std::round(a));
        if(!ages.empty()&&tick<=ages.back())continue;
        ages.push_back(tick);states.push_back(stateAt(uint64_t(tick)));
    }
    life.keys=makeArborLifeKeys(life.plan,life.mesh,ages,states); // throws if any key's topology differs
    return life;
}

void continuousLife() {
    const auto life=buildLife(2718);
    const auto& keys=life.keys;
    std::printf("life keys: %zu keys x %zu vertices, %zu indices (one topology), %.1f MB of keys\n",
        keys.keys.size(),keys.vertexCount(),keys.model->indices.size(),double(keys.keyBytes())/1048576.0);
    assert(keys.keys.size()>=30);
    // Same seed, same keys (deterministic).
    const auto twin=buildLife(2718);
    for(size_t k=0;k<keys.keys.size();++k)
        for(size_t i=0;i<keys.vertexCount();++i) {
            const auto& a=keys.keys[k][i];const auto& b=twin.keys.keys[k][i];
            assert(a.px==b.px&&a.py==b.py&&a.pz==b.pz&&a.color==b.color);
        }
    // Continuity: playback in 0.25-tick sub-steps (40 ticks/s at 160 fps) never
    // moves any vertex far: no popping between ages anywhere in the life.
    std::vector<aiverse::render::ModelVertex> previous,current;
    float worstStep=0,worstAt=0,worstKey=0;
    blendArborLifeKeys(keys,keys.ages.front(),previous);
    for(float age=keys.ages.front()+.25f;age<=keys.ages.back()+1e-3f;age+=.25f) {
        blendArborLifeKeys(keys,age,current);
        for(size_t i=0;i<current.size();++i) {
            const float d=std::sqrt((current[i].pos.x-previous[i].pos.x)*(current[i].pos.x-previous[i].pos.x)+
                (current[i].pos.y-previous[i].pos.y)*(current[i].pos.y-previous[i].pos.y)+
                (current[i].pos.z-previous[i].pos.z)*(current[i].pos.z-previous[i].pos.z));
            if(d>worstStep){worstStep=d;worstAt=age;}
        }
        std::swap(previous,current);
    }
    for(size_t k=1;k<keys.keys.size();++k)
        for(size_t i=0;i<keys.vertexCount();++i) {
            const auto& a=keys.keys[k-1][i];const auto& b=keys.keys[k][i];
            worstKey=std::max(worstKey,std::sqrt((a.px-b.px)*(a.px-b.px)+(a.py-b.py)*(a.py-b.py)+(a.pz-b.pz)*(a.pz-b.pz)));
        }
    std::printf("continuity: max vertex move per 0.25-tick sub-step %.3f m (age %.2f), max between adjacent keys %.3f m\n",
        worstStep,worstAt,worstKey);
    assert(worstStep<.12f);
    // The pose itself (no keys) also changes continuously: one tick apart.
    float exact=0;
    {
        const auto& ref=life.plan.reference;const auto curves=arbor_detail::branchCurves(ref,life.mesh);
        auto last=arborGrowthView(life.plan,stateAt(1));
        for(uint64_t age=2;age<=500;++age) {
            const auto view=arborGrowthView(life.plan,stateAt(age));
            const float size0=float(stateAt(age-1).sizePermille)*.001f,size1=float(stateAt(age).sizePermille)*.001f;
            for(size_t i=0;i<ref.branches.size();++i) {
                const auto a=arbor_detail::curveSample(curves[i],last.visible[i])*size0;
                const auto b=arbor_detail::curveSample(curves[i],view.visible[i])*size1;
                exact=std::max(exact,len(a-b)*.01f);
            }
            last=view;
        }
    }
    std::printf("continuity: max branch-tip move per tick of the exact pose %.3f m\n",exact);
    assert(exact<.6f);
}

void growthAndDeath() {
    const auto plan=planArborLife(oak().profile,2718);
    const auto& ref=plan.reference;
    const auto curves=arbor_detail::branchCurves(ref,botanicalArborMeshSettings(oak()));
    // Growth: total visible wood and the tree's height only increase until maturity.
    float lastWood=-1,lastHeight=-1;size_t lastBorn=0;
    for(uint64_t age=1;age<=100;++age) {
        const auto s=stateAt(age);const auto view=arborGrowthView(plan,s);
        float wood=0,height=0;size_t born=0;
        for(size_t i=0;i<ref.branches.size();++i) {
            const auto& b=ref.branches[i];
            const float full=len(V3{float(b.x1-b.x0),float(b.y1-b.y0),float(b.z1-b.z0)});
            wood+=full*view.visible[i];born+=view.visible[i]>0;
            height=std::max(height,arbor_detail::curveSample(curves[i],view.visible[i]).y*float(s.sizePermille)*.001f);
        }
        assert(wood>=lastWood-1e-3f&&height>=lastHeight-1e-2f&&born>=lastBorn);
        lastWood=wood;lastHeight=height;lastBorn=born;
        if(age==6||age==25||age==55||age==100)
            std::printf("growth age %3llu: %zu/%zu branches started, height %.0f cm (scaled by size)\n",
                (unsigned long long)age,born,ref.branches.size(),height);
    }
    // Death: wood is shed monotonically from the tips inward and never floats.
    float last=1e30f;
    for(uint32_t dead=0;dead<=1000;dead+=25) {
        ArborLifeState s;s.agingPermille=1000;s.leafCoveragePermille=0;s.deadwoodPermille=dead;
        const auto view=arborGrowthView(plan,s);
        float wood=0;
        for(size_t i=0;i<ref.branches.size();++i) {
            const auto& b=ref.branches[i];
            wood+=len(V3{float(b.x1-b.x0),float(b.y1-b.y0),float(b.z1-b.z0)})*view.visible[i];
            if(b.parent>=0&&view.visible[i]>0)
                assert(plan.branches[i].attach<=view.visible[size_t(b.parent)]+1e-4f); // attached to existing wood
        }
        assert(wood<=last+1e-3f);last=wood;
    }
    // The snag reads as a dead oak, not an L: broken trunk top, many scaffold
    // stubs/limbs all around the trunk, no fine twigs, no leaves.
    ArborLifeState snag;snag.agingPermille=1000;snag.leafCoveragePermille=0;snag.deadwoodPermille=1000;
    const auto view=arborGrowthView(plan,snag);
    assert(view.visible[0]>=.69f&&view.visible[0]<=.85f);
    size_t limbs=0,long_=0;uint32_t octants=0;
    for(size_t i=1;i<ref.branches.size();++i) {
        const auto& b=ref.branches[i];
        if(plan.branches[i].depth>=3)assert(view.visible[i]==0);
        if(plan.branches[i].depth!=1||view.visible[i]<=0)continue;
        const float full=len(V3{float(b.x1-b.x0),float(b.y1-b.y0),float(b.z1-b.z0)});
        ++limbs;
        if(full*view.visible[i]>=150){
            ++long_;
            const auto tip=arbor_detail::curveSample(curves[i],view.visible[i]);
            const float a=std::atan2(tip.z,tip.x);
            octants|=1u<<(uint32_t((a+3.14159265f)/(6.2831853f/8.f))&7u);
        }
    }
    const auto bits=[](uint32_t v){uint32_t c=0;while(v){c+=v&1u;v>>=1;}return c;};
    std::printf("snag: trunk %.0f%% of height, %zu scaffold limbs remain (%zu longer than 1.5 m in %u of 8 directions)\n",
        view.visible[0]*100,limbs,long_,bits(octants));
    assert(limbs>=10&&long_>=7&&bits(octants)>=5);
    for(float s:view.leafScale)assert(s==0);
}

void tintsFollowAge() {
    const auto plan=planArborLife(oak().profile,2718);
    const auto red=[](uint32_t c){return float(c&255u)/255.f*kArborLeafTintHeadroom[0];};
    const auto blue=[](uint32_t c){return float((c>>16)&255u)/255.f*kArborBarkTintHeadroom[2];};
    const auto summer=arborGrowthView(plan,stateAt(150));
    for(auto c:summer.leafColor)assert(std::abs(red(c)-1)<.02f);
    const auto autumn=arborGrowthView(plan,stateAt(350));
    size_t yellow=0,green=0;
    for(auto c:autumn.leafColor){yellow+=red(c)>1.6f;green+=red(c)<1.1f;}
    std::printf("leaf tints at age 350: %zu yellow/brown, %zu still green of %zu\n",yellow,green,autumn.leafColor.size());
    assert(yellow>0&&green>0); // leaves turn one by one, not all at once
    const float young=blue(arborGrowthView(plan,stateAt(5)).branchColor[0]);
    const float mature=blue(summer.branchColor[0]);
    const float dead=blue(arborGrowthView(plan,stateAt(500)).branchColor[0]);
    std::printf("trunk bark blue multiplier: young %.2f, mature %.2f, dead %.2f\n",young,mature,dead);
    assert(young<mature&&dead>mature+.4f);
    const auto y=arborBarkSurface(stateAt(5)),m=arborBarkSurface(stateAt(100)),d=arborBarkSurface(stateAt(500));
    assert(y.normalScale<m.normalScale&&m.normalScale<d.normalScale);
}

void collidersFollowPose() {
    const auto plan=planArborLife(oak().profile,2718);
    const auto mesh=botanicalArborMeshSettings(oak());
    const auto curves=arbor_detail::branchCurves(plan.reference,mesh);
    TreeLimbColliderSettings settings;settings.minRadiusCm=5;
    for(uint64_t age:{3ull,30ull,100ull,380ull,450ull,500ull}) {
        const auto view=arborGrowthView(plan,stateAt(age));
        const auto capsules=treeLimbCapsules(view,mesh,settings);
        size_t trunk=0;
        for(const auto& c:capsules) {
            const size_t i=size_t(c.branch);
            assert(view.visible[i]>0&&c.radiusCm>=5);
            trunk+=i==0;
            // Each capsule lies on the visible part of its curve.
            const auto tip=arbor_detail::curveSample(curves[i],view.visible[i]);
            const auto foot=arbor_detail::curveSample(curves[i],0);
            const float reach=len(tip-foot)+1;
            assert(len(V3{c.bx,c.by,c.bz}-foot)<=reach+5);
        }
        assert(trunk>0);
        std::printf("colliders age %3llu: %zu capsules\n",(unsigned long long)age,capsules.size());
    }
}
} // namespace

int main() {
    std::setvbuf(stdout,nullptr,_IONBF,0);
    matureViewIsTheMatureTree();
    continuousLife();
    growthAndDeath();
    tintsFollowAge();
    collidersFollowPose();
    std::printf("terraweave tree life: OK\n");
    return 0;
}
