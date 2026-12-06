#pragma once
#include "Spatial.h"
#include <span>
#include <limits>
namespace aiverse::lib::algorithms {
template<std::size_t N,class Id=uint64_t> class Bvh {
public:
    using Grid=SpatialGrid<N,Id>;
    using Bounds=typename Grid::Bounds;
    using Point=typename Grid::Point;
    struct Entry {Id id;Bounds bounds;};
private:
    struct Node {Bounds bounds;size_t begin,end,left=0,right=0,parent=0;bool leaf=true;};
    std::vector<Entry> entries_;
    std::vector<Node> nodes_;
    size_t leafSize_=8;
    std::vector<std::pair<Id,size_t>> positions_;
    std::vector<size_t> leaves_;
    static Bounds merge(Bounds a,const Bounds& b){
        for(size_t i=0;i<N;++i){a.min[i]=std::min(a.min[i],b.min[i]);a.max[i]=std::max(a.max[i],b.max[i]);}return a;
    }
    static bool overlap(const Bounds&a,const Bounds&b){
        for(size_t i=0;i<N;++i)if(a.max[i]<b.min[i]||b.max[i]<a.min[i])return false;return true;
    }
    static void validate(const Bounds& b){for(size_t i=0;i<N;++i)if(b.min[i]>b.max[i])throw std::invalid_argument("invalid BVH bounds");}
    size_t buildNode(size_t begin,size_t end,size_t parent=0){
        Bounds b=entries_[begin].bounds;
        for(size_t i=begin+1;i<end;++i)b=merge(b,entries_[i].bounds);
        size_t index=nodes_.size();nodes_.push_back({b,begin,end,0,0,parent,true});
        if(end-begin<=leafSize_){
            for(size_t j=begin;j<end;++j)leaves_[j]=index;
            return index;
        }
        size_t axis=0;
        for(size_t i=1;i<N;++i)if(uint64_t(b.max[i])-uint64_t(b.min[i])>uint64_t(b.max[axis])-uint64_t(b.min[axis]))axis=i;
        size_t mid=begin+(end-begin)/2;
        std::nth_element(entries_.begin()+begin,entries_.begin()+mid,entries_.begin()+end,[axis](const Entry&a,const Entry&b){
            if(a.bounds.min[axis]!=b.bounds.min[axis])return a.bounds.min[axis]<b.bounds.min[axis];
            if(a.bounds.max[axis]!=b.bounds.max[axis])return a.bounds.max[axis]<b.bounds.max[axis];return a.id<b.id;
        });
        const size_t left=buildNode(begin,mid,index),right=buildNode(mid,end,index);
        nodes_[index].leaf=false;nodes_[index].left=left;nodes_[index].right=right;return index;
    }
    void queryNode(size_t i,const Bounds& b,std::vector<Id>& out)const{
        const auto& n=nodes_[i];if(!overlap(n.bounds,b))return;
        if(n.leaf){for(size_t j=n.begin;j<n.end;++j)if(overlap(entries_[j].bounds,b))out.push_back(entries_[j].id);}
        else{queryNode(n.left,b,out);queryNode(n.right,b,out);}
    }
    void refreshNode(size_t i){
        auto& n=nodes_[i];
        if(n.leaf){n.bounds=entries_[n.begin].bounds;for(size_t j=n.begin+1;j<n.end;++j)n.bounds=merge(n.bounds,entries_[j].bounds);}
        else n.bounds=merge(nodes_[n.left].bounds,nodes_[n.right].bounds);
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
    void query(const Bounds& b,std::vector<Id>& out)const{
        validate(b);out.clear();if(!nodes_.empty())queryNode(0,b,out);std::sort(out.begin(),out.end());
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
    size_t size()const{return entries_.size();}
    size_t nodeCount()const{return nodes_.size();}
};
template<class Id=uint64_t> using Bvh2D=Bvh<2,Id>;
template<class Id=uint64_t> using Bvh3D=Bvh<3,Id>;
}
