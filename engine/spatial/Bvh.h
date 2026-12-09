#pragma once
#include "Spatial.h"
#include <span>
#include <limits>
namespace aiverse::lib::algorithms {
template<std::size_t N,class Id>
struct BvhEntry {Id id;typename SpatialGrid<N,Id>::Bounds bounds;};

template<std::size_t N,class Id=uint64_t,std::size_t Width=2> class Bvh {
    static_assert(N>0&&(Width==2||Width==4||Width==8));
public:
    using Grid=SpatialGrid<N,Id>;
    using Bounds=typename Grid::Bounds;
    using Point=typename Grid::Point;
    using Entry=BvhEntry<N,Id>;
    using Distance=typename Grid::Distance;
private:
    struct Node {
        Bounds bounds;
        size_t begin,end,parent=0;
        std::array<size_t,Width> children{};
        size_t childCount=0;
    };
    std::vector<Entry> entries_;
    std::vector<Node> nodes_;
    size_t leafSize_=8;
    std::vector<std::pair<Id,size_t>> positions_;
    std::vector<size_t> leaves_;
    static Bounds merge(Bounds a,const Bounds& b){
        for(size_t i=0;i<N;++i){a.min[i]=std::min(a.min[i],b.min[i]);a.max[i]=std::max(a.max[i],b.max[i]);}return a;
    }
    static bool overlap(const Bounds&a,const Bounds&b){
        for(size_t i=0;i<N;++i)if(a.max[i]<b.min[i]||b.max[i]<a.min[i])return false;
        return true;
    }
    static void validate(const Bounds& b){for(size_t i=0;i<N;++i)if(b.min[i]>b.max[i])throw std::invalid_argument("invalid BVH bounds");}
    size_t buildNode(size_t begin,size_t end,size_t parent=0){
        Bounds b=entries_[begin].bounds;
        for(size_t i=begin+1;i<end;++i)b=merge(b,entries_[i].bounds);
        size_t index=nodes_.size();nodes_.push_back({b,begin,end,parent,{ },0});
        if(end-begin<=leafSize_){
            for(size_t j=begin;j<end;++j)leaves_[j]=index;
            return index;
        }
        size_t axis=0;
        for(size_t i=1;i<N;++i)if(uint64_t(b.max[i])-uint64_t(b.min[i])>uint64_t(b.max[axis])-uint64_t(b.min[axis]))axis=i;
        const size_t count=end-begin;
        const size_t groups=std::min<size_t>(Width,1+(count-1)/leafSize_);
        const auto less=[axis](const Entry& a,const Entry& b){
            if(a.bounds.min[axis]!=b.bounds.min[axis])return a.bounds.min[axis]<b.bounds.min[axis];
            if(a.bounds.max[axis]!=b.bounds.max[axis])return a.bounds.max[axis]<b.bounds.max[axis];
            return a.id<b.id;
        };
        // Balanced contiguous partitions; use the existing binary median path
        // for Width=2. Wide nodes make at most Width-1 partial partitions.
        size_t first=begin;
        for(size_t g=0;g<groups;++g){
            const size_t n=count/groups+(g>=groups-count%groups?1:0);
            const size_t last=first+n;
            if(last<end)std::nth_element(entries_.begin()+first,entries_.begin()+last,entries_.begin()+end,less);
            const size_t child=buildNode(first,last,index);
            nodes_[index].children[g]=child;
            first=last;
        }
        nodes_[index].childCount=groups;
        return index;
    }
    template<class Visitor>
    void visitNode(size_t i,const Bounds& b,Visitor& visitor)const{
        const auto& n=nodes_[i];if(!overlap(n.bounds,b))return;
        if(!n.childCount){
            for(size_t j=n.begin;j<n.end;++j)
                if(overlap(entries_[j].bounds,b))visitor(entries_[j].id);
        }else for(size_t c=0;c<n.childCount;++c)visitNode(n.children[c],b,visitor);
    }
    void nearestNode(size_t i,const Point& p,size_t k,std::vector<std::pair<Distance,Id>>& top)const{
        const auto& n=nodes_[i];
        if(!n.childCount){
            for(size_t j=n.begin;j<n.end;++j){
                const std::pair<Distance,Id> item{Grid::distanceSquared(p,entries_[j].bounds),entries_[j].id};
                if(top.size()==k&&!(item<top.back()))continue;
                top.insert(std::upper_bound(top.begin(),top.end(),item),item);
                if(top.size()>k)top.pop_back();
            }
            return;
        }
        std::array<std::pair<Distance,size_t>,Width> order{};
        for(size_t c=0;c<n.childCount;++c)order[c]={Grid::distanceSquared(p,nodes_[n.children[c]].bounds),n.children[c]};
        std::sort(order.begin(),order.begin()+std::ptrdiff_t(n.childCount));
        for(size_t c=0;c<n.childCount;++c){
            // Equal distance is not pruned: it may still hold a smaller ID.
            if(top.size()==k&&top.back().first<order[c].first)break;
            nearestNode(order[c].second,p,k,top);
        }
    }
    template<class Visitor>
    void pairNodes(size_t a,const Bvh& other,size_t b,Visitor& visitor)const{
        const auto& na=nodes_[a];const auto& nb=other.nodes_[b];
        if(!overlap(na.bounds,nb.bounds))return;
        if(!na.childCount&&!nb.childCount){
            for(size_t i=na.begin;i<na.end;++i)
                for(size_t j=nb.begin;j<nb.end;++j)
                    if(overlap(entries_[i].bounds,other.entries_[j].bounds))visitor(entries_[i].id,other.entries_[j].id);
            return;
        }
        if(!nb.childCount||(na.childCount&&na.end-na.begin>=nb.end-nb.begin)){
            for(size_t c=0;c<na.childCount;++c)pairNodes(na.children[c],other,b,visitor);
        }else{
            for(size_t c=0;c<nb.childCount;++c)pairNodes(a,other,nb.children[c],visitor);
        }
    }
    template<class Visitor>
    void selfNode(size_t a,Visitor& visitor)const{
        const auto& n=nodes_[a];
        if(!n.childCount){
            for(size_t i=n.begin;i<n.end;++i)
                for(size_t j=i+1;j<n.end;++j)
                    if(overlap(entries_[i].bounds,entries_[j].bounds))visitor(entries_[i].id,entries_[j].id);
            return;
        }
        for(size_t c=0;c<n.childCount;++c)selfNode(n.children[c],visitor);
        for(size_t c=0;c<n.childCount;++c)
            for(size_t d=c+1;d<n.childCount;++d)pairNodes(n.children[c],*this,n.children[d],visitor);
    }
    void refreshNode(size_t i){
        auto& n=nodes_[i];
        if(!n.childCount){n.bounds=entries_[n.begin].bounds;for(size_t j=n.begin+1;j<n.end;++j)n.bounds=merge(n.bounds,entries_[j].bounds);}
        else {
            n.bounds=nodes_[n.children[0]].bounds;
            for(size_t c=1;c<n.childCount;++c)n.bounds=merge(n.bounds,nodes_[n.children[c]].bounds);
        }
    }
public:
    struct RefitStats {size_t changedEntries=0,visitedNodes=0;};
    void build(std::span<const Entry> entries,size_t leafSize=8){
        if(!leafSize)throw std::invalid_argument("invalid leaf size");
        Bvh next;next.leafSize_=leafSize;next.entries_.assign(entries.begin(),entries.end());
        for(const auto& e:next.entries_)validate(e.bounds);
        std::sort(next.entries_.begin(),next.entries_.end(),[](const Entry&a,const Entry&b){return a.id<b.id;});
        for(size_t i=1;i<next.entries_.size();++i)if(next.entries_[i-1].id==next.entries_[i].id)throw std::invalid_argument("duplicate BVH id");
        next.leaves_.resize(next.entries_.size());
        if(!next.entries_.empty())next.buildNode(0,next.entries_.size());
        next.positions_.reserve(next.entries_.size());
        for(size_t i=0;i<next.entries_.size();++i)next.positions_.emplace_back(next.entries_[i].id,i);
        std::sort(next.positions_.begin(),next.positions_.end(),[](const auto& a,const auto& b){return a.first<b.first;});
        *this=std::move(next);
    }
    // Allocation-free traversal: visitation order is tree-dependent, not
    // stable-ID order. Only use for order-independent reductions or when the
    // caller does its own ordering. No mutation during the visitor.
    template<class Visitor>
    void visitOverlapping(const Bounds& b,Visitor&& visitor)const{
        validate(b);
        if(!nodes_.empty())visitNode(0,b,visitor);
    }
    template<class Visitor>
    void visitPoint(const Point& p,Visitor&& visitor)const{
        visitOverlapping({p,p},visitor);
    }
    void query(const Bounds& b,std::vector<Id>& out)const{
        validate(b);out.clear();
        if(!nodes_.empty()){
            auto collect=[&](Id id){out.push_back(id);};
            visitNode(0,b,collect);
        }
        std::sort(out.begin(),out.end());
    }
    void queryPoint(const Point& p,std::vector<Id>& out)const{query({p,p},out);}
    // Refit existing topology; input must contain exactly the original IDs.
    void refit(std::span<const Entry> entries){
        if(entries.size()!=entries_.size())throw std::invalid_argument("BVH refit size");
        std::map<Id,Bounds> byId;
        for(const auto& e:entries){validate(e.bounds);if(!byId.emplace(e.id,e.bounds).second)throw std::invalid_argument("duplicate BVH id");}
        for(const auto& e:entries_)if(!byId.contains(e.id))throw std::invalid_argument("unknown BVH id");
        for(auto& e:entries_)e.bounds=byId.at(e.id);
        for(size_t i=nodes_.size();i>0;--i)refreshNode(i-1);
    }
    // Sparse refit: validate the entire batch before touching the tree.
    // Existing topology and IDs remain unchanged; refresh only dirty ancestors.
    RefitStats refitChanged(std::span<const Entry> changes){
        std::vector<std::pair<size_t,Bounds>> updates;
        updates.reserve(changes.size());
        for(const auto& e:changes){
            validate(e.bounds);
            auto it=std::lower_bound(positions_.begin(),positions_.end(),e.id,
                [](const auto& p,const Id& id){return p.first<id;});
            if(it==positions_.end()||!(it->first==e.id))throw std::invalid_argument("unknown BVH id");
            updates.emplace_back(it->second,e.bounds);
        }
        std::sort(updates.begin(),updates.end(),[](const auto& a,const auto& b){return a.first<b.first;});
        for(size_t i=1;i<updates.size();++i)if(updates[i-1].first==updates[i].first)throw std::invalid_argument("duplicate BVH id");
        std::vector<size_t> dirty;
        RefitStats stats;
        for(const auto& [pos,b]:updates){
            const auto& old=entries_[pos].bounds;
            if(old.min==b.min&&old.max==b.max)continue;
            ++stats.changedEntries;
            for(size_t node=leaves_[pos];;node=nodes_[node].parent){
                dirty.push_back(node);
                if(node==0)break;
            }
        }
        std::sort(dirty.begin(),dirty.end());
        dirty.erase(std::unique(dirty.begin(),dirty.end()),dirty.end());
        for(const auto& [pos,b]:updates)entries_[pos].bounds=b;
        for(auto it=dirty.rbegin();it!=dirty.rend();++it)refreshNode(*it);
        stats.visitedNodes=dirty.size();
        return stats;
    }
    // Exact k nearest by (squared distance, ID): branch-and-bound over node
    // bounds with exact integer lower bounds. Same result as an exhaustive
    // ranking; ties broken by ID.
    void nearest(const Point& p,size_t k,std::vector<Id>& out)const{
        out.clear();if(!k||nodes_.empty())return;
        std::vector<std::pair<Distance,Id>> top;
        nearestNode(0,p,k,top);
        for(const auto& t:top)out.push_back(t.second);
    }
    // Every overlapping (this entry, other entry) pair, by simultaneous
    // traversal. Visitor order is tree-dependent; pairs() sorts.
    template<class Visitor>
    void visitOverlappingPairs(const Bvh& other,Visitor&& visitor)const{
        if(!nodes_.empty()&&!other.nodes_.empty())pairNodes(0,other,0,visitor);
    }
    void overlappingPairs(const Bvh& other,std::vector<std::pair<Id,Id>>& out)const{
        out.clear();
        visitOverlappingPairs(other,[&](Id a,Id b){out.emplace_back(a,b);});
        std::sort(out.begin(),out.end());
    }
    // Every overlapping unordered pair within this tree, reported once as
    // (smaller ID, larger ID).
    template<class Visitor>
    void visitSelfPairs(Visitor&& visitor)const{
        if(nodes_.empty())return;
        auto ordered=[&](Id a,Id b){if(b<a)std::swap(a,b);visitor(a,b);};
        selfNode(0,ordered);
    }
    void selfPairs(std::vector<std::pair<Id,Id>>& out)const{
        out.clear();
        visitSelfPairs([&](Id a,Id b){out.emplace_back(a,b);});
        std::sort(out.begin(),out.end());
    }
    size_t size()const{return entries_.size();}
    size_t nodeCount()const{return nodes_.size();}
    static constexpr size_t fanout() noexcept{return Width;}
};
template<class Id=uint64_t> using Bvh2D=Bvh<2,Id>;
template<class Id=uint64_t> using Bvh3D=Bvh<3,Id>;
template<std::size_t N,class Id=uint64_t> using Bvh4=Bvh<N,Id,4>;
template<std::size_t N,class Id=uint64_t> using Bvh8=Bvh<N,Id,8>;
}
