// Tree-local centimetres; botanical presentation derived from TreeSkeleton.
#pragma once
#include "TerraWeaveBotanicalAppearance.h"

namespace aiverse::terraweave {
using ArborShootVector=arbor_detail::V3;
struct ArborShoot {
    uint64_t id;
    int32_t ownerBranch,parentShoot; // -1 attaches directly to structural wood
    float branchT,parentStation;
    ArborShootVector baseCm,midCm,tipCm;
    float baseRadiusCm,tipRadiusCm;
};
struct ArborShootLeaf {
    uint64_t id;
    uint32_t shootIndex;
    float station;
    ArborShootVector baseCm,direction,side;
    float lengthCm,widthCm,petioleCm;
};
struct ArborShootLayout {
    std::vector<ArborShoot> shoots;
    std::vector<ArborShootLeaf> leaves;
};

// The two woody segments share the exact midpoint. Consumers can tessellate
// them independently and still attach any leaf at exactly the same station.
inline ArborShootVector arborShootPoint(const ArborShoot& shoot,float station) {
    station=std::clamp(station,0.f,1.f);
    if(station<=.5f)return shoot.baseCm+(shoot.midCm-shoot.baseCm)*(2.f*station);
    return shoot.midCm+(shoot.tipCm-shoot.midCm)*(2.f*station-1.f);
}

namespace arbor_detail {
enum class ShootHabit { Alternate, Opposite, Spur, TerminalFlush, PairedSpur, Pendulous, RadialNeedle, FlatNeedle, Fascicle, Tuft, LongLarch };
struct ShootForm { ShootHabit habit; float bladeCm,widthCm,petioleCm,woodCm; };
// Relative growth habits and nominal blade dimensions correspond to the same
// ten TreePresets used by the vegetation package and the native forest.
inline ShootForm shootForm(const TreePreset& preset) {
    using H=ShootHabit;
    if(preset.name=="spruce")return {H::RadialNeedle,1.8f,.12f,.06f,7.f};
    if(preset.name=="pine")return {H::Fascicle,6.5f,.15f,.15f,8.f};
    if(preset.name=="fir")return {H::FlatNeedle,2.6f,.2f,.08f,8.f};
    if(preset.name=="larch")return {H::Tuft,2.5f,.1f,.05f,2.5f};
    if(preset.name=="apple")return {H::Spur,7.2f,3.6f,1.2f,3.2f};
    if(preset.name=="maple")return {H::Opposite,8.5f,9.5f,4.5f,12.f};
    if(preset.name=="willow")return {H::Pendulous,8.8f,1.6f,.5f,17.f};
    if(preset.name=="birch")return {H::PairedSpur,5.5f,4.f,1.6f,9.f};
    if(preset.name=="poplar")return {H::Alternate,7.2f,6.2f,3.4f,11.f};
    return {H::TerminalFlush,10.5f,6.2f,.9f,12.f}; // oak or custom broadleaf
}
inline float shootUnit(uint64_t seed,uint32_t channel) {
    return float(detail::mix64(seed+uint64_t(channel)*0x9e3779b97f4a7c15ULL)>>40)*(1.f/16777216.f);
}
inline float shootDot(V3 a,V3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V3 shootRadial(V3 tangent,float azimuth) {
    V3 side=normalize(cross(tangent,std::abs(tangent.y)<.9f?V3{0,1,0}:V3{1,0,0}));
    return side*std::cos(azimuth)+cross(tangent,side)*std::sin(azimuth);
}
inline void attachShootLeaves(ArborShootLayout& layout,uint32_t index,const ShootForm& form) {
    using H=ShootHabit;
    const auto& shoot=layout.shoots[index];
    const uint64_t seed=shoot.id;
    const bool paired=form.habit==H::Opposite||form.habit==H::Fascicle;
    const bool tip=form.habit==H::Tuft||form.habit==H::Spur||form.habit==H::PairedSpur;
    const bool needles=form.widthCm<.5f;
    const int nodes=form.habit==H::PairedSpur?2:form.habit==H::Tuft?30+int(shootUnit(seed,1)*10.999f):tip?5+int(shootUnit(seed,1)*3):
        form.habit==H::RadialNeedle?17+int(shootUnit(seed,1)*6):needles?9+int(shootUnit(seed,1)*5):3+int(shootUnit(seed,1)*3);
    const float phase=6.2831853f*shootUnit(seed,2);
    for(int node=0;node<nodes;++node) {
        const float u=(node+.2f+.5f*shootUnit(seed,20+node))/nodes;
        const float station=tip?.75f+.23f*u:form.habit==H::TerminalFlush?.34f+.63f*(1.f-(1.f-u)*(1.f-u)):.16f+.79f*u;
        const V3 at=arborShootPoint(shoot,station);
        const V3 tangent=normalize(station<.5f?shoot.midCm-shoot.baseCm:shoot.tipCm-shoot.midCm);
        for(int member=0;member<(paired?2:1);++member) {
            const uint64_t id=detail::mix64(seed^uint64_t(2*node+member+1)*0x632be59bd9b4e019ULL);
            float azimuth=phase+node*2.39996323f;
            if(form.habit==H::Opposite)azimuth=phase+node*1.57079633f+member*3.14159265f;
            if(form.habit==H::FlatNeedle)azimuth=phase+(node%2)*3.14159265f+.22f*shootUnit(id,1);
            if(form.habit==H::Fascicle)azimuth+=member*.38f;
            const V3 radial=shootRadial(tangent,azimuth);
            // The pine fascicle bends towards the terminal bud; the soft
            // needles of a larch rosette spread upwards from a short shoot.
            const float advance=form.habit==H::LongLarch?1.6f:form.habit==H::Fascicle?1.45f:needles?.65f:.28f;
            const float lift=form.habit==H::Tuft?.55f:form.habit==H::Pendulous?-.67f:.12f;
            V3 direction=normalize(radial+tangent*advance+V3{0,lift,0});
            const V3 side=normalize(cross(direction,tangent));
            const float scale=.82f+.32f*shootUnit(id,3);
            layout.leaves.push_back({id,index,station,at,direction,side,form.bladeCm*scale,
                form.widthCm*scale,form.petioleCm*scale});
        }
    }
}

// Expand an occupied needle cluster into lateral boughs along its living
// parent. The cluster envelope sets woody reach; the species owns needle size.
inline void attachConiferBoughs(ArborShootLayout& layout,const ShootForm& form,
        const BranchCurve& curve,V3 start,V3 delta,bool organic,int32_t owner,
        float first,float last,float radiusCm,uint64_t seed,bool foliated) {
    const bool pine=form.habit==ShootHabit::Fascicle;
    const bool fir=form.habit==ShootHabit::FlatNeedle;
    const float run=std::sqrt(shootDot(delta,delta))*(last-first);
    const int stations=std::clamp(int(std::ceil(run/(pine?49.f:40.f))),1,6);
    for(int j=0;j<stations;++j){
        const uint64_t branchId=detail::mix64(seed^uint64_t(j+1)*0x94d049bb133111ebULL);
        const float frac=(j+.52f+.22f*shootUnit(branchId,1))/stations;
        const float t=first+(last-first)*frac;
        const V3 axis=organic?curveTangent(curve,t):normalize(delta);
        const V3 lateral=shootRadial(axis,1.57079633f);
        const V3 horizontal=std::abs(axis.y)<.98f?normalize(cross(axis,V3{0,1,0})):lateral;
        // A shelf has shoots on both flanks. Slightly offset stations and
        // variable lengths avoid synchronous, planar repetitions.
        for(int flank=0;flank<2;++flank){
            const uint64_t id=detail::mix64(branchId^uint64_t(flank+1)*0xd6e8feb86659fd93ULL);
            const float u=std::clamp(t+(flank-.5f)*.023f,first,last);
            const V3 root=organic?curveSample(curve,u):start+delta*u;
            const V3 heading=normalize(axis*(pine?.82f:.55f)+horizontal*(flank?1.f:-1.f)+
                V3{0,pine?.24f:fir?.035f:-.15f,0});
            const float envelope=std::max(radiusCm*.60f,std::sqrt(shootDot(delta,delta))*.31f);
            const float reach=std::max(form.woodCm*1.35f,envelope*(.78f+.37f*shootUnit(id,2))*(1.12f-.65f*u));
            const V3 elbow=root+heading*(reach*.53f);
            const V3 terminal=elbow+normalize(heading+axis*.26f+V3{0,pine?.25f:fir?.10f:-.48f,0})*(reach*.47f);
            const float radius=std::clamp(reach*.015f,.12f,1.12f);
            const uint32_t bough=uint32_t(layout.shoots.size());
            layout.shoots.push_back({id,owner,-1,u,0.f,root,elbow,terminal,radius,radius*.32f});
            const bool compactSpray=reach<form.woodCm*4.4f&&shootUnit(id,13)<.10f;
            const int tips=compactSpray?10:2+int(shootUnit(id,11)*1.999f);
            for(int k=0;k<tips;++k){
                const uint64_t bud=detail::mix64(id^uint64_t(k+1)*0x632be59bd9b4e019ULL);
                const float f=.19f+.79f*(k+.30f*shootUnit(bud,1))/(tips-.65f);
                const V3 base=arborShootPoint(layout.shoots[bough],f);
                const V3 stem=normalize(f<.5f?elbow-root:terminal-elbow);
                const V3 spread=std::abs(stem.y)<.98f?normalize(cross(stem,V3{0,1,0})):shootRadial(stem,0.f);
                const V3 dir=normalize(stem*(pine?1.05f:.64f)+spread*(k%2?1.f:-1.f)+
                    V3{0,pine?.30f:fir?.04f:-.20f,0});
                const float len=form.woodCm*(.78f+.45f*shootUnit(bud,2));
                const V3 mid=base+dir*(len*.52f);
                const V3 end=mid+normalize(dir+stem*.23f)*(len*.48f);
                const uint32_t tip=uint32_t(layout.shoots.size());
                layout.shoots.push_back({bud,owner,int32_t(bough),u,f,base,mid,end,.14f,.055f});
                if(foliated)attachShootLeaves(layout,tip,form);
            }
        }
    }
}
} // namespace arbor_detail

inline ArborShootLayout buildArborShootLayout(const TreeSkeleton& livingTree,const TreePreset& preset,
        const ArborMeshSettings& settings,unsigned maxShootsPerBranch=3) {
    using namespace arbor_detail;
    if(livingTree.speciesId!=preset.profile.speciesId||maxShootsPerBranch>12||settings.leafCoveragePermille>1000||settings.deadwoodPermille>1000)
        throw std::invalid_argument("Arbor shoot layout species or budget");
    ArborShootLayout layout;
    if(!maxShootsPerBranch||livingTree.leaves.empty())return layout;
    TreeSkeleton senescent;
    if(settings.deadwoodPermille)senescent=senescentTree(livingTree,settings.deadwoodPermille);
    const auto& tree=settings.deadwoodPermille?senescent:livingTree;
    const auto curves=branchCurves(tree,settings);
    const auto form=shootForm(preset);
    std::vector<unsigned> occupied(tree.branches.size());
    std::vector<float> priorStation(tree.branches.size(),.16f);
    for(const LeafCluster& cluster:tree.leaves) {
        if(cluster.parentBranch<0||size_t(cluster.parentBranch)>=tree.branches.size())continue;
        const auto owner=size_t(cluster.parentBranch);
        if(occupied[owner]>=maxShootsPerBranch)continue;
        const auto& wood=tree.branches[owner];
        const float t=std::clamp(leafBranchStation(cluster,wood),.25f,1.f);
        const uint64_t seed=detail::mix64(tree.seed^uint64_t(owner+1)*0x9e3779b97f4a7c15ULL^cluster.variation);
        const V3 start{float(wood.x0),float(wood.y0),float(wood.z0)};
        const V3 delta{float(wood.x1-wood.x0),float(wood.y1-wood.y0),float(wood.z1-wood.z0)};
        if(form.habit==ShootHabit::RadialNeedle || form.habit==ShootHabit::FlatNeedle ||
           form.habit==ShootHabit::Fascicle){
            ++occupied[owner];
            const float first=std::min(priorStation[owner],t);
            if(t>first+.001f)attachConiferBoughs(layout,form,curves[owner],start,delta,
                settings.organicBranches,cluster.parentBranch,first,t,float(cluster.radiusCm),seed,
                cluster.variation%1000<settings.leafCoveragePermille);
            priorStation[owner]=std::max(priorStation[owner],t);
            continue;
        }
        const auto anchor=settings.organicBranches?curveSample(curves[owner],t):start+delta*t;
        const auto tangent=settings.organicBranches?curveTangent(curves[owner],t):normalize(delta);
        const float phase=6.2831853f*shootUnit(seed,4);
        const auto radial=shootRadial(tangent,phase);
        const float woodRadius=wood.startRadiusCm+(wood.endRadiusCm-wood.startRadiusCm)*t;
        // Spread the support over the authored cluster envelope. Leaf size
        // belongs to the species and stays unchanged as its crown grows.
        const bool broad=form.widthCm>=.5f;
        const float envelope=float(cluster.radiusCm);
        const float length=woodRadius*1.8f+std::max(form.woodCm*(1.4f+.7f*shootUnit(seed,5)),
            broad?envelope*(.75f+.30f*shootUnit(seed,12)):0.f);
        const auto direction=normalize(tangent*.58f+radial*.95f);
        const auto middle=anchor+direction*(length*.50f);
        const auto end=middle+normalize(direction+shootRadial(direction,phase+.9f)*.34f)*(length*.50f);
        const uint32_t axis=uint32_t(layout.shoots.size());
        const float radius=std::clamp(std::max(form.woodCm*.025f,length*.009f),.09f,.82f);
        layout.shoots.push_back({seed,cluster.parentBranch,-1,t,0.f,anchor,middle,end,radius,radius*.42f});
        ++occupied[owner];
        const bool opposite=form.habit==ShootHabit::Opposite;
        const int children=opposite?(shootUnit(seed,6)<.20f?4:2):2+int(shootUnit(seed,6)*2);
        for(int child=0;child<children;++child) {
            const uint64_t id=detail::mix64(seed^uint64_t(child+1)*0x94d049bb133111ebULL);
            const float station=opposite?.51f+.38f*(child/2):.48f+.46f*(child+.35f*shootUnit(id,1))/(children-1+.35f);
            const auto base=arborShootPoint(layout.shoots[axis],station);
            const auto stem=normalize(station<.5f?middle-anchor:end-middle);
            // Opposite buds share a node and succeeding pairs turn by a
            // quarter-turn in the axis frame, including on a curved leader.
            const auto plane=shootRadial(direction,phase+1.57079633f*(child/2));
            const auto across=normalize(plane-stem*shootDot(plane,stem));
            const auto outward=opposite?across*(child%2?-1.f:1.f):shootRadial(stem,phase+2.39996323f*child);
            const auto heading=normalize(stem*.52f+outward+V3{0,form.habit==ShootHabit::Pendulous?-.7f:.19f,0});
            // Apple carries both short spur rosettes and long extension shoots;
            // birch alternates paired short-shoot leaves with single long-shoot leaves.
            auto lateralForm=form;
            if((form.habit==ShootHabit::Spur||form.habit==ShootHabit::PairedSpur)&&shootUnit(id,7)<.31f){
                lateralForm.habit=ShootHabit::Alternate;
                lateralForm.woodCm*=form.habit==ShootHabit::Spur?3.f:1.55f;
            }
            if(form.habit==ShootHabit::Tuft){
                // Long extensions bear solitary needles at separated stations.
                // Short brachyblasts carry one compact whorl of 30–40 leaves.
                if(child==0){
                    lateralForm.habit=ShootHabit::LongLarch;
                    lateralForm.woodCm*=3.4f;
                }else lateralForm.woodCm*=.42f;
            }
            const float growth=std::max(lateralForm.woodCm*(.72f+.55f*shootUnit(id,2)),broad?envelope*.34f:0.f);
            const auto mid=base+heading*(growth*.48f);
            const auto tip=mid+normalize(heading+stem*.23f)*(growth*.52f);
            const uint32_t lateral=uint32_t(layout.shoots.size());
            layout.shoots.push_back({id,cluster.parentBranch,int32_t(axis),t,station,base,mid,tip,radius*.48f,radius*.19f});
            const bool foliated=cluster.variation%1000<settings.leafCoveragePermille;
            if(foliated)attachShootLeaves(layout,lateral,lateralForm);
            // Slender fruiting / extension wood occupies alternating sides
            // of a broadleaf lateral. A small isolated bud has no satellites.
            if(broad&&envelope>1.3f*form.woodCm){
                const int satellites=opposite?(shootUnit(id,17)<.50f?2:0):2;
                for(int k=0;k<satellites;++k){
                    const uint64_t bud=detail::mix64(id^uint64_t(k+1)*0xd6e8feb86659fd93ULL);
                    const float u=opposite?.57f:.34f+.40f*k+.12f*shootUnit(bud,1);
                    const auto root=arborShootPoint(layout.shoots[lateral],u);
                    const auto out=opposite?shootRadial(heading,phase+1.57079633f*(child/2+1))*(k?-1.f:1.f):shootRadial(heading,phase+2.39996323f*(k+child));
                    const auto ray=normalize(heading*.48f+out+V3{0,form.habit==ShootHabit::Pendulous?-.6f:.15f,0});
                    const float extent=lateralForm.woodCm*(.67f+.48f*shootUnit(bud,2));
                    const auto elbow=root+ray*(extent*.52f);
                    const auto terminal=elbow+normalize(ray+heading*.22f)*(extent*.48f);
                    const uint32_t ordinal=uint32_t(layout.shoots.size());
                    layout.shoots.push_back({bud,cluster.parentBranch,int32_t(lateral),t,u,
                        root,elbow,terminal,radius*.23f,radius*.09f});
                    if(foliated)attachShootLeaves(layout,ordinal,lateralForm);
                }
            }
        }
    }
    return layout;
}

struct ArborSprigPlacement {
    uint32_t parentShoot,sourceShoot;
    float station;
    ArborShootVector rootCm,heading,side;
};

// Reuse complete native sprigs (woody axis, all laterals and all needles).
// Rigid placement preserves the physical needle dimensions on every copy.
inline std::vector<ArborSprigPlacement> buildArborConiferSprigs(const ArborShootLayout& crown,const TreePreset& preset){
    using namespace arbor_detail;
    const auto form=shootForm(preset);
    const bool pine=form.habit==ShootHabit::Fascicle;
    const bool fir=form.habit==ShootHabit::FlatNeedle;
    if((!pine&&!fir&&form.habit!=ShootHabit::RadialNeedle)||crown.leaves.empty())return {};
    std::vector<bool> alive(crown.shoots.size());
    for(const auto& leaf:crown.leaves){
        const int parent=crown.shoots[leaf.shootIndex].parentShoot;
        if(parent>=0)alive[size_t(parent)]=true;
    }
    std::vector<unsigned> sources,children(crown.shoots.size());
    for(const auto& shoot:crown.shoots)if(shoot.parentShoot>=0)++children[size_t(shoot.parentShoot)];
    std::vector<float> spans(crown.shoots.size());
    for(unsigned i=0;i<crown.shoots.size();++i)if(alive[i]){
        const auto d=crown.shoots[i].tipCm-crown.shoots[i].baseCm;
        spans[i]=std::sqrt(shootDot(d,d));
        sources.push_back(i);
    }
    if(sources.empty())return {};
    const float wanted=form.woodCm*2.9f;
    std::stable_sort(sources.begin(),sources.end(),[&](unsigned a,unsigned b){
        if((children[a]>=8)!=(children[b]>=8))return children[a]>=8;
        return std::abs(spans[a]-wanted)<std::abs(spans[b]-wanted);
    });
    sources.resize(std::min<size_t>(3,sources.size()));
    std::vector<ArborSprigPlacement> out;
    for(unsigned i=0;i<crown.shoots.size();++i)if(alive[i]){
        const auto& stem=crown.shoots[i];
        const unsigned n=std::clamp(unsigned(std::ceil(spans[i]/(pine?12.f:8.f))),2u,18u);
        for(unsigned j=0;j<n;++j){
            const uint64_t id=detail::mix64(stem.id^uint64_t(j+1)*0x632be59bd9b4e019ULL);
            const float u=.10f+.85f*(j+.21f*shootUnit(id,1))/(n-.77f);
            const V3 axis=normalize(u<.5f?stem.midCm-stem.baseCm:stem.tipCm-stem.midCm);
            const V3 side=std::abs(axis.y)<.98f?normalize(cross(axis,V3{0,1,0})):shootRadial(axis,0);
            const V3 heading=normalize(axis*.70f+side*(j%2?1.f:-1.f)+V3{0,pine?.24f:fir?.035f:-.52f,0});
            const V3 localX=std::abs(heading.y)<.98f?normalize(cross(V3{0,1,0},heading)):shootRadial(heading,0);
            out.push_back({i,sources[size_t(id%sources.size())],u,arborShootPoint(stem,u),heading,localX});
        }
    }
    return out;
}
} // namespace aiverse::terraweave
