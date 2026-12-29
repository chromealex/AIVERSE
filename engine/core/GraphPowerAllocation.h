// Exact component-local finite-budget routing over directed graphs.
// Derived cache only: inputs are compared, not inferred from tick/revision.
// In Fledge: engine/fledge/support_graph.fdg (link nemi_fledge).
#pragma once
#include "GraphSupportCache.h"
#include "Graphs.h"

namespace nemi::lib {
struct PowerVertex {
    int64_t supply=0,demand=0;
    bool enabled=true;
    bool operator==(const PowerVertex&)const=default;
};
struct PowerAllocationActivity {
    size_t components=0,recomputedComponents=0,recomputedVertices=0;
    size_t topologyVertices=0,generatorTraversals=0;
};
// The net of a look, as support_graph.fdg has it.
struct PowerNet {
    std::vector<int64_t> gives,takes;
    std::vector<uint8_t> works;
    std::vector<int32_t> first,to;
    std::vector<uint8_t> powered;
    // Room for `n` vertices and `ways` ways out of them.
    void prepare(size_t n,size_t ways){
        gives.resize(n);takes.resize(n);works.resize(n);powered.resize(n);first.resize(n+1);to.resize(ways);
    }
};
struct PowerRows {
    SupportGraphRows parts;
    PowerNet last;
    std::vector<int32_t> labels; // of `last`
    int32_t known[1]{};          // 1 if `last` may be used
    void prepare(size_t n){
        if(labels.size()==n&&last.gives.size()==n)return;
        parts={};last={};last.prepare(n,0);labels.assign(n,0);known[0]=0;
    }
};
class GraphPowerAllocation {
    PowerRows rows_;
public:
    void reset(){rows_={};}
    // Caller must reset when vertex identity/order changes. Adjacency input
    // order has no semantic significance; normalize to ascending vertex ID.
    std::optional<std::vector<bool>> update(const std::vector<PowerVertex>& vertices,
            Graph directed,PowerAllocationActivity* activity=nullptr);
};
} // namespace nemi::lib
