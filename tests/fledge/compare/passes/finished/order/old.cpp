#include "engine/render/DrawOrder.h"
#include "engine/render/AutoCpuBatchPolicy.h"
#include "engine/render/CpuMdiAdaptivePolicy.h"
#include "OldAuto.h"
#include "OldCost.h"
#include <algorithm>
#include <array>
#include <functional>
#include <limits>
#include <vector>
#include <map>
namespace old {
struct Model{}; struct Primitive{}; struct GeometryPoolPage;
#include "OldWorkspace.inc"
}
namespace nemi::render {
using W=old::StaticCrossModelPreflightWorkspace;
static std::map<const DrawOrder*, W> works;
static std::vector<uint32_t> itemsOf;
std::vector<DrawKey>& DrawOrder::begin(size_t){rows_.clear();found_=0;active_=false;return rows_;}
DrawOrder::Found DrawOrder::findGroups(size_t threshold,size_t most){
    auto& w=works[this];w.beginPass(rows_.size());groups_.clear();
    for(uint32_t i=0;i<rows_.size();++i){const auto&k=rows_[i];if(!(k.bits&DrawKey::Shared))continue;
        const uint16_t g=w.findOrCreate({(const old::GeometryPoolPage*)k.page,k.material,k.flags,k.vertices,k.indices});
        if(g==W::kInvalidGroup){found_=groups_.size();return {groups_.size(),0,true};}
        if(g==groups_.size()){DrawGroup n;n.first=int(i);groups_.push_back(n);}
        w.groups()[g].group.observe((const old::Model*)k.model,(const old::Primitive*)k.shape,threshold);w.rememberItem(i,g);}
    size_t ready=0;for(size_t i=0;i<groups_.size();++i){auto&g=w.groups()[i].group;g.ready=g.opportunity(threshold,most);groups_[i].ready=g.ready;groups_[i].items=int(g.items);ready+=g.ready;}
    found_=groups_.size();return {found_,ready,false};
}
size_t DrawOrder::setModes(std::span<const uint32_t> items,size_t count){
    auto& w=works[this];modes_.assign(count,0);size_t n=0;w.activateModes(rows_.size());
    for(size_t i=0;i<groups_.size();++i)w.groups()[i].group.permitted=groups_[i].allowed;
    for(uint32_t i=0;i<rows_.size();++i){const auto g=w.groupForItem(i);if(g==W::kInvalidGroup)continue;const auto&x=w.groups()[g].group;if(!x.ready)continue;
        const uint8_t m=x.permitted?1:2;w.rememberMode(i,m);modes_[items[i]]=m;n+=m==1;}
    w.prepareSortRanks();active_=true;return n;
}
void DrawOrder::arrange(std::span<uint32_t> items,const DrawOrderHow& h){
    auto& w=works[this];std::vector<uint32_t> order_(rows_.size());for(uint32_t i=0;i<order_.size();++i)order_[i]=i;
    const auto splitFlags=h.splitFlags;const bool paletteSort=h.palette,mdiGeometrySort=h.buffers;
    if(h.backToFront)std::sort(order_.begin(),order_.end(),[&](uint32_t a,uint32_t b){return rows_[a].depth>rows_[b].depth;});
    else{
        auto ordinaryBegin=order_.begin();
        if(h.shared){
            ordinaryBegin=std::partition(order_.begin(),order_.end(),[&](uint32_t i){return w.modeOf(i)==1u;});
            const size_t permittedCount=size_t(ordinaryBegin-order_.begin());
            const auto withinGroupLess=[&](uint32_t a,uint32_t b){const auto&x=rows_[a],&y=rows_[b];
                if(x.lightPage!=y.lightPage)return x.lightPage<y.lightPage;if(x.shape!=y.shape)return x.shape<y.shape;return a<b;};
            if(!(permittedCount>=64u&&w.bucketizePermittedPrefix(order_,permittedCount,withinGroupLess)))
                std::sort(order_.begin(),ordinaryBegin,[&](uint32_t a,uint32_t b){const uint16_t ra=w.sortRankForPermittedItem(a),rb=w.sortRankForPermittedItem(b);if(ra!=rb)return ra<rb;return withinGroupLess(a,b);});
        }
        const auto ordinaryLess=[&](uint32_t a,uint32_t b){const auto&x=rows_[a],&y=rows_[b];
            const bool sx=x.bits&1,sy=y.bits&1;if(sx!=sy)return sx<sy;
            const bool kx=x.bits&2,ky=y.bits&2;if(kx!=ky)return kx<ky;
            if(paletteSort&&x.palette!=y.palette)return x.palette<y.palette;
            if(!paletteSort&&x.material!=y.material)return x.material<y.material;
            if(mdiGeometrySort){if(x.vertices!=y.vertices)return x.vertices<y.vertices;if(x.indices!=y.indices)return x.indices<y.indices;
                if(x.flags!=y.flags)return x.flags<y.flags;if(x.light!=y.light)return x.light<y.light;if(x.lightPage!=y.lightPage)return x.lightPage<y.lightPage;}
            if(paletteSort&&x.material!=y.material)return x.material<y.material;
            if(x.shape!=y.shape)return x.shape<y.shape;
            {const bool fx=x.bits&4,fy=y.bits&4;if(fx!=fy)return fx<fy;const bool bx=x.bits&8,by=y.bits&8;if(bx!=by)return bx<by;
             if((x.flags&splitFlags)!=(y.flags&splitFlags))return (x.flags&splitFlags)<(y.flags&splitFlags);}
            if(x.light!=y.light)return x.light<y.light;if(x.lightPage!=y.lightPage)return x.lightPage<y.lightPage;return a<b;};
        const auto end=order_.end();auto split=std::is_sorted_until(ordinaryBegin,end,ordinaryLess);
        if(split!=end){if(ordinaryLess(*(end-1),*ordinaryBegin)&&std::is_sorted(split,end,ordinaryLess))std::rotate(ordinaryBegin,split,end);else std::sort(ordinaryBegin,end,ordinaryLess);}
    }
    const std::vector<uint32_t> before(items.begin(),items.end());for(size_t i=0;i<order_.size();++i)items[i]=before[order_[i]];
}
size_t DrawOrder::retainedBytes()const{return 0;}
#define P(x) reinterpret_cast<before::AutoCpuBatchPolicy&>(x)
size_t AutoCpuBatchPolicy::bucket(size_t i){return before::AutoCpuBatchPolicy::bucket(i);}
bool AutoCpuBatchPolicy::useMdi(size_t p,size_t i){return P(*this).useMdi(p,i);}
void AutoCpuBatchPolicy::recordNoSubmission(size_t p,size_t i){P(*this).recordNoSubmission(p,i);}
void AutoCpuBatchPolicy::observe(size_t p,size_t i,bool m,double ms){P(*this).observe(p,i,m,ms);}
bool autoCpuMdiPermit(AutoCpuBatchPolicy& a,bool m,bool l,size_t p,size_t i,size_t n){return before::autoCpuMdiPermit(P(a),m,l,p,i,n);}
#define F(x) reinterpret_cast<before::CpuMdiAdaptiveFeedback&>(x)
bool CpuMdiAdaptiveFeedback::permit(double b,uint32_t e){return F(*this).permit(b,e);}
void CpuMdiAdaptiveFeedback::observe(double u,uint32_t c,bool s){F(*this).observe(u,c,s);}
}
