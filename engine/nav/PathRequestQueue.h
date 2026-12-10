// Path request queue for searches that run whole (NAV): the scheduling rules of GridPathScheduler (PathScheduler.h)
// over any key and any search the caller runs, e.g. the map grid's findPath (flat, HPA*, composite, planets).
//
// Order: effective priority (priority + waited ticks / agingTicks), then submit tick, then id. tick() runs requests in
// that order while the work budget lasts; a search is not resumable, so the first search of a tick always runs and a
// search may overrun the budget once (its whole work is charged). Work units are the caller's (expansions, or 1 per
// search). Cache: key -> result with the version it was computed at (least recently used first out); a hit needs the
// same version, so bumping the version on every world change makes a hit equal a fresh search bit for bit. Requests
// for a key that completes this tick are served from the cache in the same tick. Only cacheable requests are stored
// (e.g. not searches that read per-tick state). Everything is integer and ordered: the same request stream gives the
// same completions on every machine.
#pragma once
#include <algorithm>
#include <cstdint>
#include <map>
#include <vector>

namespace aiverse::nav {

struct PathQueueConfig {
    uint32_t budgetPerTick = 8;   // work units per tick (>= 1)
    uint32_t agingTicks = 30;     // +1 priority per this many waited ticks (0: no aging)
    size_t cacheEntries = 256;    // 0: no cache
};

template <class Key, class Result>
class PathRequestQueue {
public:
    struct Request { uint32_t id = 0; Key key{}; int32_t priority = 0; uint64_t submitTick = 0; bool cacheable = true; };
    struct Completion {
        uint32_t id = 0;
        Result result{};
        bool found = false;
        uint64_t submitTick = 0, doneTick = 0;
        uint32_t work = 0;   // 0 for cache hits
        bool cached = false;
    };
    uint64_t hits = 0, misses = 0, evictions = 0, stale = 0;

    explicit PathRequestQueue(PathQueueConfig cfg = {}) { configure(cfg); }
    void configure(PathQueueConfig cfg) {
        cfg_ = cfg;
        if (!cfg_.budgetPerTick) cfg_.budgetPerTick = 1;
        trim();
    }
    const PathQueueConfig& config() const { return cfg_; }
    size_t pending() const { return pending_.size(); }
    size_t cached() const { return cache_.size(); }

    uint32_t submit(const Key& key, int32_t priority, uint64_t tick, bool cacheable = true) {
        const uint32_t id = nextId_++;
        pending_.push_back({id, key, priority, tick, cacheable});
        return id;
    }
    bool cancel(uint32_t id) {
        for (auto it = pending_.begin(); it != pending_.end(); ++it) if (it->id == id) { pending_.erase(it); return true; }
        return false;
    }
    bool setPriority(uint32_t id, int32_t priority) {
        for (auto& r : pending_) if (r.id == id) { r.priority = priority; return true; }
        return false;
    }
    void clearCache() { cache_.clear(); }
    void clear() { pending_.clear(); cache_.clear(); }

    // search(key, Result& out, uint32_t& work) -> found. version: the world version the results belong to.
    template <class Search>
    std::vector<Completion> tick(uint64_t tick, uint64_t version, Search&& search) {
        std::vector<Completion> out;
        std::sort(pending_.begin(), pending_.end(), [&](const Request& a, const Request& b) { return before(a, b, tick); });
        uint32_t budget = cfg_.budgetPerTick;
        std::vector<Request> rest;
        bool ranAny = false;
        for (auto& r : pending_) {
            if (r.cacheable) {
                if (const Entry* e = find(r.key, version)) { out.push_back({r.id, e->result, e->found, r.submitTick, tick, 0, true}); continue; }
            }
            if (ranAny && !budget) { rest.push_back(r); continue; }
            Completion c{r.id, Result{}, false, r.submitTick, tick, 0, false};
            uint32_t work = 0;
            c.found = search(r.key, c.result, work);
            c.work = std::max<uint32_t>(work, 1);
            budget -= std::min(budget, c.work);
            ranAny = true;
            if (r.cacheable) store(r.key, version, c.result, c.found);
            out.push_back(std::move(c));
        }
        pending_ = std::move(rest);
        return out;
    }

private:
    struct Entry { Result result{}; bool found = false; uint64_t version = 0, lastUse = 0; };
    PathQueueConfig cfg_;
    std::vector<Request> pending_;
    std::map<Key, Entry> cache_;
    uint32_t nextId_ = 1;
    uint64_t clock_ = 0;
    int64_t effective(const Request& r, uint64_t tick) const {
        const uint64_t waited = tick > r.submitTick ? tick - r.submitTick : 0;
        return int64_t(r.priority) + (cfg_.agingTicks ? int64_t(waited / cfg_.agingTicks) : 0);
    }
    bool before(const Request& a, const Request& b, uint64_t tick) const {
        const int64_t ea = effective(a, tick), eb = effective(b, tick);
        if (ea != eb) return ea > eb;
        if (a.submitTick != b.submitTick) return a.submitTick < b.submitTick;
        return a.id < b.id;
    }
    const Entry* find(const Key& k, uint64_t version) {
        if (!cfg_.cacheEntries) return nullptr;
        auto it = cache_.find(k);
        if (it == cache_.end()) { ++misses; return nullptr; }
        if (it->second.version != version) { cache_.erase(it); ++stale; ++misses; return nullptr; }
        ++hits;
        it->second.lastUse = ++clock_;
        return &it->second;
    }
    void store(const Key& k, uint64_t version, const Result& r, bool found) {
        if (!cfg_.cacheEntries) return;
        auto& e = cache_[k];
        e.result = r; e.found = found; e.version = version; e.lastUse = ++clock_;
        trim();
    }
    void trim() {
        while (cache_.size() > cfg_.cacheEntries) {
            auto victim = cache_.begin();
            for (auto it = cache_.begin(); it != cache_.end(); ++it) if (it->second.lastUse < victim->second.lastUse) victim = it;
            cache_.erase(victim);
            ++evictions;
        }
    }
};

} // namespace aiverse::nav
