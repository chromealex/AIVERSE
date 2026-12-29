// The C++ side of engine/fledge/support_graph.fdg.
#include "engine/core/GraphPowerAllocation.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <limits>

namespace nemi::lib {
using namespace fledge::detail;
namespace {
constexpr size_t kVertices=size_t(std::numeric_limits<int32_t>::max());
template<class T> Items all(std::vector<T>& v){return items(std::span(v));}
int64_t edge(size_t a,size_t b){return int64_t(uint64_t(std::min(a,b))<<32|uint64_t(std::max(a,b)));}
void follow(SupportGraphRows& rows,size_t n,std::vector<int64_t>& now,int32_t(&work)[3]){
    rows.prepare(n,now.size());
    const ThreadMemory memory;
    nemi_fdg_support_follow(all(rows.edges),all(rows.labels),items(std::span(rows.count)),all(now),items(std::span(work)));
}
} // namespace

std::optional<std::vector<bool>> SupportGraphCache::update(size_t n,const std::vector<bool>& roots,const std::vector<Edge>& edges,
        SupportGraphActivity* activity){
    if(roots.size()!=n||n>kVertices)return {};
    std::vector<int64_t> now;
    now.reserve(edges.size());
    for(const auto& [a,b]:edges){
        if(a>=n||b>=n)return {};
        now.push_back(edge(a,b));
    }
    int32_t work[3]{};
    follow(rows_,n,now,work);
    std::vector<uint8_t> has(roots.begin(),roots.end()),held(n);
    {
        const ThreadMemory memory;
        nemi_fdg_support_held(all(rows_.labels),all(has),all(held));
    }
    if(activity)*activity={size_t(work[0]),size_t(work[1]),size_t(work[2])};
    return std::vector<bool>(held.begin(),held.end());
}

std::optional<std::vector<bool>> GraphPowerAllocation::update(const std::vector<PowerVertex>& vertices,Graph directed,PowerAllocationActivity* activity){
    const size_t n=vertices.size();
    if(directed.size()!=n||!validGraph(directed))return {};
    for(const auto& v:vertices)if(v.supply<0||v.demand<0)return {};
    PowerNet net;
    net.prepare(n,0);
    std::vector<int64_t> edges;
    for(size_t u=0;u<n;++u){
        auto& row=directed[u];
        net.gives[u]=vertices[u].supply;
        net.takes[u]=vertices[u].demand;
        net.works[u]=vertices[u].enabled;
        std::sort(row.begin(),row.end());
        row.erase(std::unique(row.begin(),row.end()),row.end());
        for(const size_t v:row){
            if(u==v||!vertices[u].enabled||!vertices[v].enabled)continue;
            net.to.push_back(int32_t(v));
            edges.push_back(edge(u,v));
        }
        net.first[u+1]=int32_t(net.to.size());
    }
    rows_.prepare(n);
    int32_t topology[3]{},work[4]{};
    follow(rows_.parts,n,edges,topology);
    {
        const ThreadMemory memory;
        auto& last=rows_.last;
        auto& labels=rows_.parts.labels;
        std::vector<int32_t> none;
        nemi_fdg_support_power(all(net.gives),all(net.takes),all(net.works),all(net.first),all(net.to),all(net.powered),
            all(last.gives),all(last.takes),all(last.works),all(last.first),all(last.to),all(last.powered),
            all(labels),all(rows_.known[0]?rows_.labels:none),items(std::span(work)));
        rows_.labels=labels;
        rows_.known[0]=1;
    }
    if(activity)*activity={size_t(topology[2]),size_t(work[1]),size_t(work[2]),size_t(topology[0]),size_t(work[3])};
    rows_.last=std::move(net);
    return std::vector<bool>(rows_.last.powered.begin(),rows_.last.powered.end());
}
} // namespace nemi::lib
