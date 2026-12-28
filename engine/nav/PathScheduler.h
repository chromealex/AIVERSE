// Path request scheduling (NAV stage 2e): a queue of grid path requests with priorities, a search budget per tick
// and a path cache. Many agents ask for paths at once; the scheduler spreads the work over ticks so no tick pays
// for all of them, serves repeated requests from the cache, and answers urgent requests first.
//
// Order: requests are served by effective priority (priority + waited ticks / agingTicks, so old requests are not
// starved), then submit tick, then id. Each tick spends up to budgetPerTick A* expansions across at most maxActive
// searches in that order; a search that runs out of budget keeps its state and continues next tick (GridAStarQuery,
// the same pops and path as gridAStar). Everything is integer and ordered, so the same request stream gives the same
// completions on every machine.
// Cache (GridPathCache): (start, goal) -> path, least recently used entries evicted first. Exact mode drops every
// entry on any grid or link change, so a hit equals a fresh search bit for bit. Cost mode keeps entries a change
// cannot make suboptimal (cells closed or made costlier off the path, links disabled that the path does not use):
// a hit then has the optimal cost but may be a different equal-cost path than a fresh search, and hits depend on the
// request history.
// Grid edits: call gridChanged / linkChanged; active searches restart on the new grid. A full active set finishes its
// searches before new requests start: raise maxActive so urgent requests can overtake started ones.
// GPU: takeBatch hands the next requests in the same order to a batch backend (GpuGridPathQueries kernel AStar, one
// thread per query, max expansions per query) and finishBatch records the results; tests/render/nav_gpu_scheduler
// checks the GPU completions equal the CPU scheduler's bit for bit.
#pragma once
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <queue>
#include <tuple>
#include <vector>
#include "GridLinks.h"
#include "GridPathfinding.h"

namespace nemi::nav {

inline uint32_t gridOctile(const NavGrid& g,uint32_t a,uint32_t b){
    const uint32_t dx=uint32_t(std::abs(int(a%g.width)-int(b%g.width))),dy=uint32_t(std::abs(int(a/g.width)-int(b/g.width)));
    return 10*std::max(dx,dy)+4*std::min(dx,dy);
}

// Resumable grid A* (NAV stage 2): the path of gridAStar by a search that runs `budget` expansions per
// call, so a scheduler can spread queries over frames (PathScheduler.h). With
// off-mesh links it adds the enabled link edges after the 8 steps and uses
// the LinkHeuristic bound (octile without links). An expansion is one live
// pop (the goal's included). The GPU twin is the AStar kernel of
// GpuGridPathQueries.h.
class GridAStarQuery {
    using QE=std::tuple<uint32_t,uint32_t,uint32_t>;   // f, ~g, cell
    const NavGrid* g_=nullptr;
    const GridLinks* links_=nullptr;
    std::function<bool(uint32_t)> allowed_;
    uint32_t start_=0,goal_=0,expanded_=0;
    bool done_=true;
    std::vector<uint32_t> gs_,parent_,plink_;
    std::priority_queue<QE,std::vector<QE>,std::greater<QE>> q_;
    LinkHeuristic h_;
    GridPath result_;
    uint32_t h(uint32_t v)const{return h_(v,[&](uint32_t a,uint32_t b){return gridOctile(*g_,a,b);});}
    void finish(){
        done_=true;
        if(gs_.empty()||gs_[goal_]==kGridInfinity)return;
        result_.cost=gs_[goal_];
        for(uint32_t c=goal_;c!=kGridInfinity;c=parent_[c]){
            result_.cells.push_back(c);
            if(links_)result_.viaLink.push_back(plink_[c]?links_->edge(plink_[c]-1).link+1:0);
        }
        std::reverse(result_.cells.begin(),result_.cells.end());
        std::reverse(result_.viaLink.begin(),result_.viaLink.end());
    }
public:
    void begin(const NavGrid& g,uint32_t start,uint32_t goal,const GridLinks* links=nullptr,std::function<bool(uint32_t)> allowed={}){
        g_=&g;links_=links&&!links->empty()?links:nullptr;allowed_=std::move(allowed);start_=start;goal_=goal;
        expanded_=0;done_=false;result_=GridPath{};q_=decltype(q_){};gs_.clear();parent_.clear();plink_.clear();
        if(start>=g.cells()||goal>=g.cells()||!g.cost[start]||!g.cost[goal]||(allowed_&&(!allowed_(start)||!allowed_(goal)))){done_=true;return;}
        h_.target(links_,goal,[&](uint32_t a,uint32_t b){return gridOctile(g,a,b);});
        gs_.assign(g.cells(),kGridInfinity);parent_.assign(g.cells(),kGridInfinity);
        if(links_)plink_.assign(g.cells(),0);
        gs_[start]=0;q_.push({h(start),~0u,start});
    }
    // Runs up to `budget` expansions (decremented); true once finished.
    bool step(uint32_t& budget){
        while(!done_&&budget){
            if(q_.empty()){finish();break;}
            const auto [f,ng,u]=q_.top();q_.pop();
            if(~ng!=gs_[u])continue;
            --budget;++expanded_;
            if(u==goal_){finish();break;}
            for(int k=0;k<8;++k){
                uint32_t c=0;const int32_t v=g_->step(u,k,c);
                if(v<0||(allowed_&&!allowed_(uint32_t(v))))continue;
                const uint32_t nd=gs_[u]+c;
                if(nd<gs_[size_t(v)]){gs_[size_t(v)]=nd;parent_[size_t(v)]=u;if(links_)plink_[size_t(v)]=0;q_.push({nd+h(uint32_t(v)),~nd,uint32_t(v)});}
            }
            if(links_)links_->forOut(u,[&](uint32_t e){
                const auto& l=links_->edge(e);
                if(!links_->enabled(e)||!g_->cost[l.to]||(allowed_&&!allowed_(l.to)))return;
                const uint32_t nd=linkSatAdd(gs_[u],l.cost);
                if(nd<gs_[l.to]){gs_[l.to]=nd;parent_[l.to]=u;plink_[l.to]=e+1;q_.push({linkSatAdd(nd,h(l.to)),~nd,l.to});}
            });
        }
        if(!done_&&q_.empty())finish();
        return done_;
    }
    GridPath run(){uint32_t budget=~0u;step(budget);return result_;}
    bool done()const{return done_;}
    uint32_t expanded()const{return expanded_;}
    const GridPath& result()const{return result_;}
};

enum class PathCacheMode : uint8_t { Off, Exact, Cost };

class GridPathCache {
    struct Entry { GridPath path; uint64_t lastUse = 0; };
    std::map<std::pair<uint32_t, uint32_t>, Entry> entries_;
    size_t capacity_ = 256;
    PathCacheMode mode_ = PathCacheMode::Exact;
    uint64_t clock_ = 0;
public:
    uint64_t hits = 0, misses = 0, evictions = 0, invalidated = 0;
    explicit GridPathCache(size_t capacity = 256, PathCacheMode mode = PathCacheMode::Exact) : capacity_(capacity), mode_(mode) {}
    PathCacheMode mode() const { return mode_; }
    size_t size() const { return entries_.size(); }
    const GridPath* find(uint32_t start, uint32_t goal) {
        if (mode_ == PathCacheMode::Off) return nullptr;
        auto it = entries_.find({start, goal});
        if (it == entries_.end()) { ++misses; return nullptr; }
        ++hits;
        it->second.lastUse = ++clock_;
        return &it->second.path;
    }
    void store(uint32_t start, uint32_t goal, const GridPath& p) {
        if (mode_ == PathCacheMode::Off || !capacity_) return;
        auto& e = entries_[{start, goal}];
        e.path = p; e.lastUse = ++clock_;
        while (entries_.size() > capacity_) {
            auto victim = entries_.begin();
            for (auto it = entries_.begin(); it != entries_.end(); ++it) if (it->second.lastUse < victim->second.lastUse) victim = it;
            entries_.erase(victim);
            ++evictions;
        }
    }
    void clear() { invalidated += entries_.size(); entries_.clear(); }
    // Cells changed on a grid `width` cells wide. opened: some cell became passable or cheaper (any cached path may now
    // be beaten). A closed cell breaks a path through it and every diagonal step of a path that cuts its corner.
    void cellsChanged(const std::vector<uint32_t>& cells, bool opened, uint32_t width) {
        if (mode_ != PathCacheMode::Cost || opened) { clear(); return; }
        std::vector<uint32_t> sorted(cells);
        std::sort(sorted.begin(), sorted.end());
        for (auto it = entries_.begin(); it != entries_.end();) {
            bool hit = false;
            const auto& pc = it->second.path.cells;
            auto has = [&](uint32_t c) { return std::binary_search(sorted.begin(), sorted.end(), c); };
            for (size_t i = 0; i < pc.size() && !hit; ++i) {
                hit = has(pc[i]);
                if (!hit && i + 1 < pc.size()) {
                    const uint32_t a = pc[i], b = pc[i + 1], ax = a % width, ay = a / width, bx = b % width, by = b / width;
                    const bool diag = ax != bx && ay != by && (ax + 1 == bx || bx + 1 == ax) && (ay + 1 == by || by + 1 == ay);
                    if (diag) hit = has(ay * width + bx) || has(by * width + ax);
                }
            }
            // a closed cell can't make an unreachable pair reachable; the closed start or goal itself is in cells
            if (!hit && !it->second.path.found()) hit = std::binary_search(sorted.begin(), sorted.end(), it->first.first) ||
                                                        std::binary_search(sorted.begin(), sorted.end(), it->first.second);
            if (hit) { it = entries_.erase(it); ++invalidated; } else ++it;
        }
    }
    // Link switched (link index as in GridLinks).
    void linkChanged(uint32_t link, bool enabled) {
        if (mode_ != PathCacheMode::Cost || enabled) { clear(); return; }
        for (auto it = entries_.begin(); it != entries_.end();) {
            bool uses = false;
            for (uint32_t v : it->second.path.viaLink) if (v == link + 1) { uses = true; break; }
            if (uses) { it = entries_.erase(it); ++invalidated; } else ++it;
        }
    }
};

struct PathSchedulerConfig {
    uint32_t budgetPerTick = 4096;   // A* expansions per tick (>= 1)
    uint32_t maxActive = 4;          // searches in flight
    uint32_t agingTicks = 30;        // +1 priority per this many waited ticks (0: no aging)
    size_t cacheEntries = 256;
    PathCacheMode cacheMode = PathCacheMode::Exact;
};
struct PathRequestInfo { uint32_t id = 0, start = 0, goal = 0; int32_t priority = 0; uint64_t submitTick = 0; };
struct PathCompletion {
    uint32_t id = 0;
    GridPath path;
    uint64_t submitTick = 0, doneTick = 0;
    uint32_t expansions = 0;   // over every tick of this request (0 for cache hits)
    bool cached = false;
};

class GridPathScheduler {
    struct Active { PathRequestInfo req; std::unique_ptr<GridAStarQuery> q; uint32_t expansions = 0; };
    const NavGrid* grid_ = nullptr;
    const GridLinks* links_ = nullptr;
    PathSchedulerConfig cfg_;
    GridPathCache cache_;
    std::vector<PathRequestInfo> pending_;
    std::vector<Active> active_;
    uint32_t nextId_ = 1;
    int64_t effective(const PathRequestInfo& r, uint64_t tick) const {
        const uint64_t waited = tick > r.submitTick ? tick - r.submitTick : 0;
        return int64_t(r.priority) + (cfg_.agingTicks ? int64_t(waited / cfg_.agingTicks) : 0);
    }
    bool before(const PathRequestInfo& a, const PathRequestInfo& b, uint64_t tick) const {
        const int64_t ea = effective(a, tick), eb = effective(b, tick);
        if (ea != eb) return ea > eb;
        if (a.submitTick != b.submitTick) return a.submitTick < b.submitTick;
        return a.id < b.id;
    }
    void sortPending(uint64_t tick) {
        std::sort(pending_.begin(), pending_.end(), [&](const PathRequestInfo& a, const PathRequestInfo& b) { return before(a, b, tick); });
    }
    void begin(Active& a) {
        a.q = std::make_unique<GridAStarQuery>();
        a.q->begin(*grid_, a.req.start, a.req.goal, links_);
    }
    // Cache hits among pending requests complete at once (no budget).
    void serveHits(uint64_t tick, std::vector<PathCompletion>& out) {
        for (auto it = pending_.begin(); it != pending_.end();) {
            if (const GridPath* p = cache_.find(it->start, it->goal)) {
                out.push_back({it->id, *p, it->submitTick, tick, 0, true});
                it = pending_.erase(it);
            } else ++it;
        }
    }
public:
    GridPathScheduler(const NavGrid& grid, const GridLinks* links = nullptr, PathSchedulerConfig cfg = {})
        : grid_(&grid), links_(links), cfg_(cfg), cache_(cfg.cacheEntries, cfg.cacheMode) {
        if (!cfg_.budgetPerTick) cfg_.budgetPerTick = 1;
        if (!cfg_.maxActive) cfg_.maxActive = 1;
    }
    const PathSchedulerConfig& config() const { return cfg_; }
    GridPathCache& cache() { return cache_; }
    size_t pending() const { return pending_.size(); }
    size_t active() const { return active_.size(); }

    uint32_t submit(uint32_t start, uint32_t goal, int32_t priority, uint64_t tick) {
        const uint32_t id = nextId_++;
        pending_.push_back({id, start, goal, priority, tick});
        return id;
    }
    bool cancel(uint32_t id) {
        for (auto it = pending_.begin(); it != pending_.end(); ++it) if (it->id == id) { pending_.erase(it); return true; }
        for (auto it = active_.begin(); it != active_.end(); ++it) if (it->req.id == id) { active_.erase(it); return true; }
        return false;
    }
    bool setPriority(uint32_t id, int32_t priority) {
        for (auto& r : pending_) if (r.id == id) { r.priority = priority; return true; }
        for (auto& a : active_) if (a.req.id == id) { a.req.priority = priority; return true; }
        return false;
    }
    // The grid changed (cells whose cost changed; opened: some became passable or cheaper).
    void gridChanged(const std::vector<uint32_t>& cells, bool opened) {
        cache_.cellsChanged(cells, opened, grid_->width);
        for (auto& a : active_) { a.expansions += a.q->expanded(); begin(a); }   // restart on the new grid
    }
    // A link was switched in the GridLinks this scheduler searches with.
    void linkChanged(uint32_t link, bool enabled) {
        cache_.linkChanged(link, enabled);
        for (auto& a : active_) { a.expansions += a.q->expanded(); begin(a); }
    }

    // One tick: cache hits, then up to budgetPerTick expansions in priority order.
    std::vector<PathCompletion> tick(uint64_t tick) {
        std::vector<PathCompletion> out;
        serveHits(tick, out);
        sortPending(tick);
        uint32_t budget = cfg_.budgetPerTick;
        for (;;) {
            // fill the active set from the best pending requests
            while (active_.size() < cfg_.maxActive && !pending_.empty()) {
                if (const GridPath* p = cache_.find(pending_.front().start, pending_.front().goal)) {   // finished earlier this tick
                    out.push_back({pending_.front().id, *p, pending_.front().submitTick, tick, 0, true});
                    pending_.erase(pending_.begin());
                    continue;
                }
                Active a;
                a.req = pending_.front();
                pending_.erase(pending_.begin());
                begin(a);
                active_.push_back(std::move(a));
            }
            if (active_.empty() || !budget) break;
            std::stable_sort(active_.begin(), active_.end(), [&](const Active& a, const Active& b) { return before(a.req, b.req, tick); });
            Active& a = active_.front();
            if (!a.q->step(budget)) break;   // budget spent on the most urgent search
            PathCompletion c{a.req.id, a.q->result(), a.req.submitTick, tick, a.expansions + a.q->expanded(), false};
            const uint32_t s = a.req.start, g = a.req.goal;
            cache_.store(s, g, c.path);
            out.push_back(std::move(c));
            active_.erase(active_.begin());
            if (cache_.mode() != PathCacheMode::Off) {   // requests for the same pair are served from the cache now
                const GridPath p = out.back().path;   // a copy: out grows below
                for (auto it = active_.begin(); it != active_.end();)
                    if (it->req.start == s && it->req.goal == g) { ++cache_.hits; out.push_back({it->req.id, p, it->req.submitTick, tick, 0, true}); it = active_.erase(it); }
                    else ++it;
                for (auto it = pending_.begin(); it != pending_.end();)
                    if (it->start == s && it->goal == g) { ++cache_.hits; out.push_back({it->id, p, it->submitTick, tick, 0, true}); it = pending_.erase(it); }
                    else ++it;
            }
        }
        return out;
    }

    // Batch backend (GPU): cache hits complete at once into `hits`; up to `max` further requests leave the queue in
    // scheduling order (requests already in flight on the CPU stay there). Call again after finishBatch until it
    // returns nothing: repeats of a batched request are then served from the cache, as tick() would.
    std::vector<PathRequestInfo> takeBatch(uint64_t tick, size_t max, std::vector<PathCompletion>& hits) {
        serveHits(tick, hits);
        sortPending(tick);
        std::vector<PathRequestInfo> batch;
        std::vector<PathRequestInfo> rest;
        for (const auto& r : pending_) {
            bool repeat = false;   // a repeat of a batched request waits for its cached result (as tick() serves it)
            for (const auto& b : batch) repeat |= b.start == r.start && b.goal == r.goal;
            if (batch.size() < max && !repeat) batch.push_back(r); else rest.push_back(r);
        }
        pending_ = std::move(rest);
        return batch;
    }
    PathCompletion finishBatch(const PathRequestInfo& r, GridPath path, uint32_t expansions, uint64_t tick) {
        cache_.store(r.start, r.goal, path);
        return {r.id, std::move(path), r.submitTick, tick, expansions, false};
    }
};

} // namespace nemi::nav
