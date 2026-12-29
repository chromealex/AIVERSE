// Derived, exact undirected connectivity cache. No world or persistent state.
// Vertex identities/order must remain identical; caller resets on remapping.
// In Fledge: engine/fledge/support_graph.fdg (link nemi_fledge).
#pragma once
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>
namespace nemi::lib {
struct SupportGraphActivity {
    size_t rebuiltVertices=0,rebuiltEdges=0,components=0;
};
// What support_graph.fdg keeps: `count` is the number of edges and 1 if there was a look.
struct SupportGraphRows {
    std::vector<int64_t> edges;
    std::vector<int32_t> labels; // canonical minimum vertex per component
    int32_t count[2]{};
    // Room for a look at `n` vertices and up to `most` edges.
    void prepare(size_t n,size_t most){
        if(labels.size()!=n){labels.assign(n,0);count[0]=count[1]=0;}
        if(edges.size()<most)edges.resize(most);
    }
};
class SupportGraphCache {
    using Edge=std::pair<size_t,size_t>;
    SupportGraphRows rows_;
public:
    void reset(){rows_={};}
    // Derived canonical weak-component labels, valid until next update/reset.
    const std::vector<int32_t>& labels()const{return rows_.labels;}
    SupportGraphRows& rows(){return rows_;}
    // Exact topology comparison, not a hash/revision guess. Root changes
    // alone never rebuild connectivity. Added/removed edges invalidate
    // the complete old components of their endpoints (including splits).
    std::optional<std::vector<bool>> update(size_t n,const std::vector<bool>& roots,const std::vector<Edge>& edges,
        SupportGraphActivity* activity=nullptr);
};
} // namespace nemi::lib
