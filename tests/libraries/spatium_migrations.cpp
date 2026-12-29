// Parity of subsystems migrated onto SPATIUM against their former private
// implementations (kept here verbatim as references).
#include "engine/world/TerraWeaveFallenNavigation.h"
#include "tests/libraries/spatium_migrations_legacy.h"
#include "engine/spatial/CenterCellClusters.h"
#include "engine/spatial/DenseCellLists.h"
#include "engine/spatial/SortedCellEntries.h"
#include <cstdlib>
#include <iostream>
#include <random>
#include <tuple>

static void check(bool ok,const char* what){if(!ok){std::cerr<<"SPATIUM migration failure: "<<what<<"\n";std::exit(1);}}
namespace tw=nemi::terraweave;

// Former TerraWeaveFallenNavigation bins (pre stage 42).
struct LegacyFallenBins {
    std::map<tw::AnchoredPlantId,tw::RectCm> bounds;
    std::map<std::pair<int64_t,int64_t>,std::vector<tw::AnchoredPlantId>> bins;
    explicit LegacyFallenBins(const std::vector<tw::FallenNavigationObstacle>& obstacles){
        for(const auto& o:obstacles){
            bounds.emplace(o.id,o.bounds);
            const auto& r=o.bounds;
            for(int64_t z=tw::detail::floorDiv(r.minZ,6400);z<=tw::detail::floorDiv(r.maxZ-1,6400);++z)
                for(int64_t x=tw::detail::floorDiv(r.minX,6400);x<=tw::detail::floorDiv(r.maxX-1,6400);++x)bins[{x,z}].push_back(o.id);
        }
    }
    bool blocked(int64_t x,int64_t z)const{
        const auto it=bins.find({tw::detail::floorDiv(x,6400),tw::detail::floorDiv(z,6400)});
        if(it==bins.end())return false;
        for(const auto& id:it->second)if(bounds.at(id).contains(x,z))return true;
        return false;
    }
};
static void fallenNavigation(){
    std::mt19937_64 rng(21);
    for(int round=0;round<5;++round){
        std::vector<tw::FallenNavigationObstacle> obs;
        for(uint32_t i=0;i<600;++i){
            tw::RectCm r;r.minX=int64_t(rng()%400000)-200000;r.minZ=int64_t(rng()%400000)-200000;
            r.maxX=r.minX+1+int64_t(rng()%(i%50==0?60000:3000));r.maxZ=r.minZ+1+int64_t(rng()%3000);
            obs.push_back({{1+i%7,1000+i},r});
        }
        tw::FallenNavigationSnapshot snap;snap.build(obs);
        LegacyFallenBins legacy(obs);
        for(int q=0;q<20000;++q){
            int64_t x=int64_t(rng()%400000)-200000,z=int64_t(rng()%400000)-200000;
            if(q%3==0){const auto& r=obs[rng()%obs.size()].bounds;x=(q%2?r.minX:r.maxX-(q%6==0?0:1));z=(q%4?r.minZ:r.maxZ);}
            check(snap.blockedAtCm(x,z)==legacy.blocked(x,z),"fallen navigation blockedAtCm parity");
        }
    }
    // Budget contract: more than 128 footprints in one bucket still throws.
    std::vector<tw::FallenNavigationObstacle> dense;
    for(uint32_t i=0;i<129;++i)dense.push_back({{1,1+i},{10,10,20,20}});
    bool threw=false;
    try{tw::FallenNavigationSnapshot s;s.build(dense);}catch(const std::length_error&){threw=true;}
    check(threw,"local density budget preserved");
    dense.pop_back();
    tw::FallenNavigationSnapshot ok;ok.build(dense);check(ok.size()==128,"128 per bucket allowed");
}
static tw::AnchoredPlant plant(uint64_t key,int64_t x,int64_t z,bool tree,uint32_t radius,int32_t height){
    tw::AnchoredPlant p;
    p.anchor.plantKey=key;p.anchor.speciesId=1+uint32_t(key%3);
    p.anchor.xCm=x;p.anchor.zCm=z;
    p.anchor.roots=tw::defaultRootProfile(tree?tw::PlantHabit::Tree:tw::PlantHabit::Shrub);
    p.anchor.roots.radiusCm=radius;
    p.anchor.plantedHeightCm=height;
    return p;
}
static void forestCanopy(){
    std::mt19937_64 rng(42);
    for(int round=0;round<3;++round){
        std::vector<tw::AnchoredPlant> plants;
        // Sparse forest plus one dense stand that saturates its 32m buckets.
        for(uint64_t i=0;i<6000;++i)
            plants.push_back(plant(i+1,int64_t(rng()%300000)-150000,int64_t(rng()%300000)-150000,
                rng()%3!=0,20+uint32_t(rng()%400),int32_t(rng()%2000)-1000));
        const int dense=round==0?0:3600;
        for(int i=0;i<dense;++i)
            plants.push_back(plant(100000+uint64_t(i),3100+int64_t(rng()%900),-50+int64_t(rng()%900),
                true,30+uint32_t(rng()%200),0));
        for(auto& p:plants)if(rng()%40==0)p.fallen=true;
        std::map<uint32_t,tw::ForestEcologySpecies> traits;
        for(uint32_t s=1;s<=2;++s){tw::ForestEcologySpecies t;t.speciesId=s;t.crownRadiusFactorPermille=1500+s*1500;traits.emplace(s,t);}
        std::map<tw::AnchoredPlantId,tw::ForestEcologyPlantState> states;
        std::vector<bool> dead(plants.size());
        for(size_t i=0;i<plants.size();i+=17){tw::ForestEcologyPlantState st;st.dead=true;dead[i]=true;states.emplace(tw::AnchoredPlantId{plants[i].anchor.speciesId,plants[i].anchor.plantKey},st);}
        const tw::legacy_spatium::LegacyCanopyIndex old(plants,traits,states);
        std::vector<tw::ForestEcologySpecies> species;
        for(const auto& t:traits)species.push_back(t.second);
        std::vector<uint32_t> sun;
        for(size_t i=0;i<plants.size();++i)sun.push_back(uint32_t(rng()%1001));
        std::vector<nemi::fledge::CanopyPlace> places;
        for(int q=0;q<40000;++q){
            const int64_t x=q<20000?int64_t(rng()%300000)-150000:2000+int64_t(rng()%4000);
            const int64_t z=q<20000?int64_t(rng()%300000)-150000:-1500+int64_t(rng()%4000);
            places.push_back({x,z,int64_t(rng()%3000)});
        }
        const auto now=nemi::fledge::lookAtCanopy(plants,species,dead,sun,places);
        size_t saturatedHits=0;
        for(size_t i=0;i<plants.size();++i)
            check(now.light[i]==old.lightAt(plants[i],sun[i]),"canopy lightAt parity");
        for(size_t q=0;q<places.size();++q){
            const auto& p=places[q];
            check(now.crowded[q]==old.saturated(p.x,p.z),"canopy saturated parity");
            check(now.taken[q]==old.occupied(p.x,p.z,uint32_t(p.space)),"canopy occupied parity");
            saturatedHits+=now.crowded[q];
        }
        check(dense==0||saturatedHits>0,"dense stand saturates a bucket");
    }
}
static void shoreCover(){
    std::mt19937_64 rng(7);
    for(int round=0;round<4;++round){
        std::vector<tw::GrassPatch> grass;
        tw::ShoreRecoveryResource recovery;
        for(uint64_t k=1;k<=4000;++k){
            tw::GrassPatch g;g.key=k;
            g.bounds.minX=int64_t(rng()%200000)-100000;g.bounds.minZ=int64_t(rng()%200000)-100000;
            g.bounds.maxX=g.bounds.minX+1+int64_t(rng()%6400);g.bounds.maxZ=g.bounds.minZ+1+int64_t(rng()%6400);
            g.coveragePermille=uint32_t(rng()%1001);g.maximumBlades=100;
            grass.push_back(g);
            if(rng()%4){tw::ShoreRecoveryPatchState st;st.key=k;st.soilCoverPermille=uint32_t(rng()%1001);recovery.patches.push_back(st);}
        }
        const tw::legacy_spatium::LegacyShoreCoverIndex old(grass,recovery);
        std::vector<nemi::fledge::GroundPlace> places;
        for(int q=0;q<60000;++q){
            const int64_t x=int64_t(rng()%210000)-105000,z=int64_t(rng()%210000)-105000;
            places.push_back({x,z});
        }
        // Exact patch edges (half-open bounds).
        for(const auto& g:grass)for(int64_t dx:{-1,0,1})for(int64_t dz:{-1,0,1}){
            places.push_back({g.bounds.minX+dx,g.bounds.minZ+dz});
            places.push_back({g.bounds.maxX+dx,g.bounds.maxZ+dz});
        }
        const auto now=tw::shoreSoilShields(grass,recovery,places);
        size_t covered=0;
        for(size_t q=0;q<places.size();++q){
            check(now[q]==old.shieldAt(places[q].x,places[q].z),"shore shieldAt parity");
            covered+=now[q]>0;
        }
        check(covered>1000,"shore scene is covered");
    }
}
// Former SpectraFX functional scheduler world cells (pre stage 42).
static void centerClusters(){
    std::mt19937_64 rng(5);
    std::uniform_real_distribution<float> pos(-3000.f,3000.f),ext(0.f,90.f);
    struct LegacyCell{std::array<float,3> lo,hi;std::vector<size_t> members;};
    std::map<std::array<int,3>,LegacyCell> legacy;
    nemi::spatial::CenterCellClusters<3,float> now(32.);
    for(size_t i=0;i<20000;++i){
        std::array<float,3> lo{},hi{},c{};
        for(int a=0;a<3;++a){lo[a]=i%97==0?float(int(pos(rng))/32*32):pos(rng);hi[a]=lo[a]+(i%5?ext(rng):0.f);c[a]=(lo[a]+hi[a])*.5f;}
        const std::array<int,3> key{int(std::floor(c[0]/32)),int(std::floor(c[1]/32)),int(std::floor(c[2]/32))};
        auto& cell=legacy[key];
        if(cell.members.empty()){cell.lo=lo;cell.hi=hi;}
        else for(int a=0;a<3;++a){cell.lo[a]=std::min(cell.lo[a],lo[a]);cell.hi[a]=std::max(cell.hi[a],hi[a]);}
        cell.members.push_back(i);
        check(now.insert(lo,hi,i),"cluster insert");
    }
    check(now.size()==legacy.size(),"cluster count parity");
    auto it=legacy.begin();
    for(const auto& [key,cluster]:now.clusters()){
        check(key[0]==it->first[0]&&key[1]==it->first[1]&&key[2]==it->first[2],"cluster key order parity");
        check(cluster.lo==it->second.lo&&cluster.hi==it->second.hi&&cluster.members==it->second.members,"cluster bounds parity");
        ++it;
    }
    const float inf=std::numeric_limits<float>::infinity();
    check(!now.insert({0,0,0},{inf,0,0},1)&&!now.insert({1e30f,0,0},{1e30f,0,0},1),"cluster refuses unrepresentable cells");
}
// Former VIVID MetaHumanAdapter garment point grid (pre stage 42).
static void pointNeighborhood(){
    std::mt19937_64 rng(9);
    std::uniform_real_distribution<float> pos(-.9f,.9f);
    const float radius=.035f;
    std::vector<std::array<float,3>> pts(30000);
    std::map<std::tuple<int,int,int>,std::vector<uint32_t>> legacy;
    nemi::spatial::CenterCellClusters<3,float> grid(radius);
    for(uint32_t i=0;i<pts.size();++i){
        for(auto& v:pts[i])v=pos(rng);
        legacy[{int(std::floor(pts[i][0]/radius)),int(std::floor(pts[i][1]/radius)),int(std::floor(pts[i][2]/radius))}].push_back(i);
        check(grid.insert(pts[i],pts[i],i),"point insert");
    }
    for(int q=0;q<20000;++q){
        std::array<float,3> p{pos(rng),pos(rng),pos(rng)};
        std::vector<uint32_t> want,got;
        const int cx=int(std::floor(p[0]/radius)),cy=int(std::floor(p[1]/radius)),cz=int(std::floor(p[2]/radius));
        for(int dx=-1;dx<=1;++dx)for(int dy=-1;dy<=1;++dy)for(int dz=-1;dz<=1;++dz){
            const auto it=legacy.find({cx+dx,cy+dy,cz+dz});
            if(it!=legacy.end())want.insert(want.end(),it->second.begin(),it->second.end());
        }
        grid.visitNeighborhood(p,[&](size_t i){got.push_back(uint32_t(i));return false;});
        std::sort(want.begin(),want.end());std::sort(got.begin(),got.end());
        check(want==got,"point neighbourhood parity");
        // Every point within the radius is in the neighbourhood.
        for(uint32_t i=0;i<pts.size();i+=97){
            float d2=0;for(int a=0;a<3;++a){const float d=pts[i][a]-p[a];d2+=d*d;}
            if(d2<=radius*radius)check(std::binary_search(got.begin(),got.end(),i),"radius coverage");
        }
    }
}
// Former game Avoidance / MechCrowd one-cell linked lists (pre stage 42).
static void denseCellLists(){
    std::mt19937_64 rng(3);
    nemi::spatial::DenseCellLists cells;
    for(int round=0;round<6;++round){
        const int w=1+int(rng()%200),h=1+int(rng()%200);
        std::vector<std::array<int64_t,2>> p(1+rng()%5000);
        for(auto& q:p)q={int64_t(rng()%(w+40))-20,int64_t(rng()%(h+40))-20};
        std::vector<int32_t> head(size_t(w)*size_t(h),-1),next(p.size(),-1);
        for(size_t i=p.size();i-->0;){
            const int cx=std::clamp(int(p[i][0]),0,w-1),cy=std::clamp(int(p[i][1]),0,h-1);
            next[i]=head[size_t(cy)*size_t(w)+size_t(cx)];head[size_t(cy)*size_t(w)+size_t(cx)]=int32_t(i);
        }
        cells.build(w,h,p.size(),[&](size_t i){return nemi::spatial::DenseCellLists::clampedCell(p[i][0],p[i][1],w,h);});
        for(int q=0;q<500;++q){
            const int64_t x=int64_t(rng()%(w+40))-20,y=int64_t(rng()%(h+40))-20,r=int64_t(rng()%6);
            std::vector<size_t> want,got;
            const int x0=std::clamp(int(x-r),0,w-1),x1=std::clamp(int(x+r),0,w-1),y0=std::clamp(int(y-r),0,h-1),y1=std::clamp(int(y+r),0,h-1);
            for(int yy=y0;yy<=y1;++yy)for(int xx=x0;xx<=x1;++xx)
                for(int32_t j=head[size_t(yy)*size_t(w)+size_t(xx)];j>=0;j=next[size_t(j)])want.push_back(size_t(j));
            cells.visit(cells.clampedRect(x-r,y-r,x+r,y+r),[&](size_t j){got.push_back(j);});
            check(want==got,"dense cell list order parity");
        }
    }
}
// Former VIVID groom sorted (cell, id) entry vectors (pre stage 42).
static void sortedCellEntries(){
    std::mt19937_64 rng(11);
    struct Legacy{std::array<int,3> cell;size_t id;bool operator<(const Legacy& b)const{if(cell<b.cell)return true;if(b.cell<cell)return false;return id<b.id;}};
    nemi::spatial::SortedCellEntries<3,size_t> now;
    for(int round=0;round<4;++round){
        std::vector<Legacy> legacy;now.clear();
        for(size_t i=0;i<20000;++i){
            std::array<int,3> c{int(rng()%30)-15,int(rng()%30)-15,int(rng()%30)-15};
            if(!nemi::spatial::floatCellCoord(float(c[0])*.01f+.001f,.01f,1e6f,c[0]))check(false,"float cell coord");
            legacy.push_back({c,i});now.push(c,i);
        }
        std::sort(legacy.begin(),legacy.end());now.sort();
        check(now.size()==legacy.size(),"entry count");
        for(size_t i=0;i<legacy.size();++i)check(now[i].cell==legacy[i].cell&&now[i].id==legacy[i].id,"entry order parity");
        for(int q=0;q<3000;++q){
            const std::array<int,3> t{int(rng()%34)-17,int(rng()%34)-17,int(rng()%34)-17};
            std::vector<size_t> want,got;
            for(auto it=std::lower_bound(legacy.begin(),legacy.end(),Legacy{t,0});it!=legacy.end()&&it->cell==t;++it)want.push_back(it->id);
            now.visitCell(t,[&](size_t id){got.push_back(id);return true;});
            check(want==got,"visitCell parity");
        }
        size_t runs=0,covered=0;
        now.visitRuns([&](size_t b,size_t e){++runs;covered+=e-b;for(size_t k=b+1;k<e;++k)check(now[k].cell==now[b].cell,"run cell");if(e<now.size())check(now[e].cell!=now[b].cell,"run end");return true;});
        check(covered==now.size()&&runs>0,"runs cover entries");
    }
    int c=0;
    check(!nemi::spatial::floatCellCoord(std::numeric_limits<float>::quiet_NaN(),1.f,1e6f,c)&&!nemi::spatial::floatCellCoord(5e6f,1.f,1e6f,c),"float cell refusal");
}
int main(){
    sortedCellEntries();
    denseCellLists();
    pointNeighborhood();
    centerClusters();
    fallenNavigation();
    forestCanopy();
    shoreCover();
    std::cout<<"SPATIUM migrations parity PASS\n";
}
