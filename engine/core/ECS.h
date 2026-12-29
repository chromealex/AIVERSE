// Minimal, deterministic sparse-set ECS.
//
// Determinism rules:
//  * iteration order = dense order of the first component in the query; it depends only on
//    the sequence of add/remove calls, which is itself deterministic in a lockstep simulation;
//  * entity ids are recycled LIFO with a generation counter;
//  * no pointers/addresses ever influence logic (no unordered_map keyed by pointer, etc.).
//
// Structural changes while iterating: adding components of OTHER types and creating entities is
// fine; destroying entities or removing components must go through destroyLater()/flush().
#pragma once
#include <atomic>
#include <algorithm>
#include <cstdint>
#include <span>
#include <vector>
#include <memory>
#include <cassert>
#include <tuple>
#include <map>
#include <mutex>
#include <set>
#include <thread>
#include <typeinfo>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace nemi { struct MatchCrossing; }
namespace nemi {

struct Entity {
    uint32_t index = UINT32_MAX;
    uint32_t gen = 0;
    constexpr bool valid() const { return index != UINT32_MAX; }
    constexpr bool operator==(const Entity&) const = default;
    constexpr uint64_t packed() const { return (uint64_t(gen) << 32) | index; }
    static constexpr Entity fromPacked(uint64_t p) { return {uint32_t(p & 0xffffffffu), uint32_t(p >> 32)}; }
};
inline constexpr Entity kNullEntity{};

namespace detail {
// Atomic: tools build simulations on worker threads (the editor's world preview), and two types first used
// at the same time on two threads must not get the same id (each type's own id is a thread-safe static).
inline uint32_t nextComponentTypeId() { static std::atomic<uint32_t> counter{0}; return counter.fetch_add(1, std::memory_order_relaxed); }
template <class T> uint32_t componentTypeId() { static const uint32_t id = nextComponentTypeId(); return id; }
} // namespace detail

class IPool {
public:
    virtual ~IPool() = default;
    virtual void remove(uint32_t index) = 0;
    virtual bool has(uint32_t index) const = 0;
    virtual void clear() = 0;
    // Snapshots for rollback netcode: deep copy that reuses this pool's memory when possible.
    virtual std::unique_ptr<IPool> clone() const = 0;
    virtual void copyFrom(const IPool& other) = 0;
    virtual void setPaged(bool enabled) = 0;
    virtual void prepareParallelWrite() = 0;
    virtual size_t sharedPageCount() const = 0;
    virtual size_t size() const = 0;
    // Of paged pools: the state now, to be held by any number of worlds and written by none. Pages that did not change
    // since the last one are the same memory.
    virtual std::shared_ptr<IPool> kept() const = 0;
    // Whether a world holds the state that kept() gave last.
    virtual bool sharedWithSnapshot() const = 0;
    // A pool that kept() gave has only pages. It is read as any other; to be written it has to be cloned.
    bool packed() const { return packed_; }
protected:
    bool packed_ = false;
};

template <class T>
class Pool final : public IPool {
public:
    static constexpr uint32_t kNone=UINT32_MAX;
    static constexpr size_t kCowPageElements=256;

    // A pool that is written is always one array of each: slots, entities, data. So systems, vector code and Fledge see the
    // same memory with snapshots and without. Paged only adds what a snapshot needs: which pages of 256 components
    // changed since the last one.
    void setPaged(bool enabled) override {
        if(enabled==paged_)return;
        if(packed_)unpack();
        pages_.clear();clean_.clear();
        if(enabled)clean_.resize(pagesOf(data_.size()),0);
        sparseCow_.reset();denseCow_.reset();kept_.reset();
        paged_=enabled;
    }
    void prepareParallelWrite() override {
        if(!paged_)return;
        kept_.reset();
        std::fill(clean_.begin(),clean_.end(),uint8_t(0));
    }
    size_t sharedPageCount() const override {
        size_t result=0;
        for(size_t i=0;i<pages_.size();++i)
            if((packed_||clean_[i])&&(pages_[i].use_count()>1))++result;
        return result;
    }
    bool sharedWithSnapshot() const override { return kept_&&kept_.use_count()>1; }

    std::shared_ptr<IPool> kept() const override {
        std::lock_guard lock(keptMutex_);
        if(kept_)return kept_;
        // Build first: a component whose copy throws leaves this pool as it was.
        auto fresh=std::make_shared<Pool<T>>();
        fresh->paged_=fresh->packed_=true;
        auto pages=pages_;
        pages.resize(clean_.size());
        for(size_t i=0;i<pages.size();++i) {
            if(clean_[i])continue;
            const size_t begin=i*kCowPageElements,end=std::min(begin+kCowPageElements,data_.size());
            pages[i]=std::make_shared<std::vector<T>>(data_.begin()+ptrdiff_t(begin),data_.begin()+ptrdiff_t(end));
        }
        auto sparse=sparseCow_?sparseCow_:std::make_shared<const std::vector<uint32_t>>(sparse_);
        auto dense=denseCow_?denseCow_:std::make_shared<const std::vector<Entity>>(dense_);
        fresh->pages_=pages;fresh->sparseCow_=sparse;fresh->denseCow_=dense;
        pages_=std::move(pages);
        std::fill(clean_.begin(),clean_.end(),uint8_t(1));
        sparseCow_=std::move(sparse);denseCow_=std::move(dense);
        kept_=std::move(fresh);
        return kept_;
    }

    // Append-only detached frames allocate the next slot in dense order.
    // The value may alias a prior row. Append it directly without a second
    // materialization, and publish membership only after every column grew.
    template<class U>
    T& appendSequential(Entity e, U&& value) {
        const size_t pos = dense_.size();
        if (paged_ || pos != sparse_.size() || pos != e.index || !e.valid())
            throw std::logic_error("Pool requires the next contiguous entity");
        data_.push_back(std::forward<U>(value));
        try {
            dense_.push_back(e);
            try { sparse_.push_back(e.index); }
            catch (...) { dense_.pop_back(); throw; }
        } catch (...) { data_.pop_back(); throw; }
        return data_.back();
    }

    template <class... Args>
    T& emplace(Entity e,Args&&... args) {
        assert(!packed_);
        if(e.index<sparse_.size()&&sparse_[e.index]!=kNone) {
            T& current=dataAt(sparse_[e.index]);
            // Naming the aggregate avoids a GCC 13 gimplifier ICE for Combat.
            T replacement{std::forward<Args>(args)...};
            current=std::move(replacement);
            return current;
        }
        changesIndex();
        if(e.index>=sparse_.size())sparse_.resize(e.index+1,kNone);
        // Commit sparse membership only after both dense columns append.
        // A throwing component constructor/move must not leave a phantom
        // Entity in the pool.
        const size_t pos=dense_.size();
        if(paged_) {
            if(pos%kCowPageElements==0&&clean_.size()==pos/kCowPageElements)clean_.push_back(0);
            changes(pos);
        }
        data_.push_back(T{std::forward<Args>(args)...});
        try {dense_.push_back(e);}
        catch(...) {data_.pop_back();throw;}
        sparse_[e.index]=static_cast<uint32_t>(pos);
        return data_.back();
    }

    void remove(uint32_t index) override {
        if(!has(index))return;
        assert(!packed_);
        changesIndex();
        const uint32_t pos=sparse_[index];
        const uint32_t last=static_cast<uint32_t>(dense_.size()-1);
        if(paged_) {changes(pos);changes(last);}
        if(pos!=last) {
            dense_[pos]=dense_[last];
            data_[pos]=std::move(data_[last]);
            sparse_[dense_[pos].index]=pos;
        }
        dense_.pop_back();data_.pop_back();
        sparse_[index]=kNone;
        if(paged_) {
            clean_.resize(pagesOf(data_.size()));
            if(pages_.size()>clean_.size())pages_.resize(clean_.size());
        }
    }

    // Borrowed until structural change. A snapshot has pages instead of one array.
    const std::vector<T>* contiguousData() const { return packed_ ? nullptr : &data_; }

    // Detached presentation pools have no World::alive guard. Check the dense generation too.
    bool hasEntity(Entity e) const { return has(e.index) && entityAt(indexOf(e.index)) == e; }
    bool has(uint32_t index) const override {
        const auto& sparse=packed_?*sparseCow_:sparse_;
        return index<sparse.size()&&sparse[index]!=kNone;
    }
    void clear() override {
        packed_=false;
        sparse_.clear();dense_.clear();data_.clear();
        pages_.clear();clean_.clear();
        sparseCow_.reset();denseCow_.reset();kept_.reset();
    }
    // Of a snapshot: a pool with the same state that can be written.
    std::unique_ptr<IPool> clone() const override {
        auto result=std::make_unique<Pool<T>>(*this);
        if(packed_)result->unpack();
        return result;
    }
    void copyFrom(const IPool& other) override {
        const auto& from=static_cast<const Pool<T>&>(other);
        if(&from==this)return;
        if(!from.packed_||packed_||!paged_) {
            *this=from;
            if(packed_)unpack();
            return;
        }
        // Back to a snapshot: only the pages that differ.
        kept_.reset();
        const size_t n=from.denseCow_->size();
        if(!sparseCow_||sparseCow_!=from.sparseCow_)sparse_=*from.sparseCow_;
        if(!denseCow_||denseCow_!=from.denseCow_)dense_=*from.denseCow_;
        sparseCow_.reset();denseCow_.reset();
        if(data_.size()>n)data_.erase(data_.begin()+ptrdiff_t(n),data_.end());
        pages_.resize(from.pages_.size());
        clean_.resize(from.pages_.size(),0);
        for(size_t p=0;p<pages_.size();++p) {
            if(clean_[p]&&pages_[p]==from.pages_[p])continue;
            const auto& page=*from.pages_[p];
            const size_t begin=p*kCowPageElements,have=std::min(page.size(),data_.size()-std::min(begin,data_.size()));
            clean_[p]=0;
            std::copy(page.begin(),page.begin()+ptrdiff_t(have),data_.begin()+ptrdiff_t(begin));
            data_.insert(data_.end(),page.begin()+ptrdiff_t(have),page.end());
            pages_[p]=from.pages_[p];clean_[p]=1;
        }
        sparseCow_=from.sparseCow_;denseCow_=from.denseCow_;
    }
    T* tryGet(uint32_t index) {
        if(!has(index))return nullptr;
        return &dataAt(indexOf(index));
    }
    const T* tryGet(uint32_t index) const {
        if(!has(index))return nullptr;
        return &dataAt(indexOf(index));
    }
    T& get(uint32_t index) {
        assert(has(index));return dataAt(indexOf(index));
    }
    const T& get(uint32_t index) const {
        assert(has(index));return dataAt(indexOf(index));
    }
    size_t size() const override {return packed_?denseCow_->size():dense_.size();}
    Entity entityAt(size_t i) const {
        return packed_?(*denseCow_)[i]:dense_[i];
    }
    T& dataAt(size_t i) {
        assert(!packed_);
        if(paged_)changes(i);
        return data_[i];
    }
    const T& dataAt(size_t i) const {
        if(!packed_)return data_[i];
        return (*pages_[i/kCowPageElements])[i%kCowPageElements];
    }

    // The arrays of a pool that can be written, for systems that take whole columns (Columns.h). Who writes `data` says which
    // rows by touched(), or all by prepareParallelWrite().
    std::span<const uint32_t> slots() const {assert(!packed_);return sparse_;}
    std::span<const Entity> owners() const {assert(!packed_);return dense_;}
    std::span<T> values() {assert(!packed_);return data_;}
    std::span<const T> values() const {assert(!packed_);return data_;}
    void touched(size_t row) {if(paged_)changes(row);}
private:
    using Page=std::shared_ptr<const std::vector<T>>;
    static size_t pagesOf(size_t n) {return (n+kCowPageElements-1)/kCowPageElements;}
    // Several lanes may write one page: after prepareParallelWrite() these only read.
    void changes(size_t row) {
        if(kept_)kept_.reset();
        uint8_t& clean=clean_[row/kCowPageElements];
        if(clean)clean=0;
    }
    void changesIndex() {
        if(!paged_)return;
        kept_.reset();sparseCow_.reset();denseCow_.reset();
    }
    void unpack() {
        std::vector<T> data;
        data.reserve(denseCow_->size());
        for(const auto& page:pages_)data.insert(data.end(),page->begin(),page->end());
        auto sparse=*sparseCow_;
        auto dense=*denseCow_;
        data_=std::move(data);sparse_=std::move(sparse);dense_=std::move(dense);
        clean_.assign(pages_.size(),1);
        kept_.reset();
        packed_=false;
    }
    size_t indexOf(uint32_t index) const {
        return packed_?(*sparseCow_)[index]:sparse_[index];
    }
    static inline std::mutex keptMutex_;
    bool paged_=false;
    std::vector<uint32_t> sparse_;
    std::vector<Entity> dense_;
    std::vector<T> data_;
    // Of the last snapshot. Of a pool that is written, a page counts only where clean_ says so, an index only where it is there.
    mutable std::shared_ptr<const std::vector<uint32_t>> sparseCow_;
    mutable std::shared_ptr<const std::vector<Entity>> denseCow_;
    mutable std::vector<Page> pages_;
    mutable std::vector<uint8_t> clean_;
    mutable std::shared_ptr<IPool> kept_; // nothing changed since
};

// World API access recorded while a Simulation audits system access (SystemAccess.h). components / resources:
// every non-const World call (add/remove/get/tryGet/each/eachExisting/resource<T>()). reads / resourceReads: const
// reads (has/tryGetConst/eachExistingConst/countExisting/resourceConst). structural: create/destroy/add/remove.
// prepareExistingWrite<T>() records each owner borrow. Direct Pool access is not seen.
// names: type ids -> typeid names, filled only while an audit is attached.
// Only the thread that attached the audit (owner) records: access from worker lanes is not seen.
struct WorldAccessAudit {
    std::vector<uint32_t> components, resources;            // type ids, unsorted, may repeat
    std::vector<uint32_t> reads, resourceReads;             // const reads, unsorted, may repeat
    bool structural = false;
    std::map<uint32_t, const char*> names;
    std::thread::id owner = std::this_thread::get_id();
    bool onOwner() const { return std::this_thread::get_id() == owner; }
    static void push(std::vector<uint32_t>& v, uint32_t id){ if(v.empty()||v.back()!=id)v.push_back(id); }
    void noteComponent(uint32_t id){ if(onOwner())push(components,id); }
    void noteResource(uint32_t id){ if(onOwner())push(resources,id); }
    void noteRead(uint32_t id){ if(onOwner())push(reads,id); }
    void noteResourceRead(uint32_t id){ if(onOwner())push(resourceReads,id); }
    void noteStructural(){ if(onOwner())structural=true; }
    void noteName(uint32_t id, const char* name){ if(onOwner())names.try_emplace(id,name); }
    void clear(){ components.clear(); resources.clear(); reads.clear(); resourceReads.clear(); structural=false; }
};

class World {
public:
    World() = default;
    friend struct ::nemi::MatchCrossing;   // engine/game/fledge
    World(World&&) = default;
    World& operator=(World&&) = default;
    World(const World& o) { copyFrom(o); }
    World& operator=(const World& o) { if (this != &o) copyFrom(o); return *this; }

    // Quiescent owner handoff only. A map move can allocate a sentinel on
    // MSVC. Exchange storage directly, including the active audit binding,
    // just as a move-based exchange would. The journal mutex is static.
    friend void swap(World& a, World& b) noexcept {
        const auto exchange = []<class T>(T& lhs, T& rhs) noexcept {
            static_assert(std::is_nothrow_swappable_v<T>);
            using std::swap;
            swap(lhs, rhs);
        };
        exchange(a.trackedChanges_, b.trackedChanges_);
        exchange(a.accessAudit_, b.accessAudit_);
        exchange(a.pools_, b.pools_);
        exchange(a.cowSnapshots_, b.cowSnapshots_);
        exchange(a.resources_, b.resources_);
        exchange(a.resourceOps_, b.resourceOps_);
        exchange(a.gens_, b.gens_);
        exchange(a.alive_, b.alive_);
        exchange(a.free_, b.free_);
        exchange(a.pendingDestroy_, b.pendingDestroy_);
    }

    // Deep copy of every pool and resource (rollback snapshots). Pools and resources that already
    // exist here are assigned in place so a ring of snapshots stops allocating after warm-up.
    // Opt-in pool-level copy-on-write snapshots. The switch must be made at
    // tick boundaries; outstanding mutable references must not survive it.
    // Copies share untouched pools/resources, and detach on mutable access.
    void enableCowSnapshots(bool enable=true) {
        if(enable==cowSnapshots_)return;
        // Transactional mode conversion: construct ALL replacement pools before
        // exposing any of them. If a component copy throws, the original World
        // (and all snapshots) remain in their old mode and are still usable.
        std::vector<std::shared_ptr<IPool>> converted;
        converted.reserve(pools_.size());
        for(const auto& p:pools_) {
            if(!p) {converted.emplace_back();continue;}
            auto next=std::shared_ptr<IPool>(p->clone());
            next->setPaged(enable);
            converted.push_back(std::move(next));
        }
        std::vector<std::shared_ptr<void>> detached;
        if(!enable) {
            // Test ownership BEFORE staging a second reference: otherwise
            // copying resources_ into a temporary makes every entry look
            // shared, needlessly deep-copying immutable/unique resources.
            detached.reserve(resources_.size());
            for(size_t i=0;i<resources_.size();++i) {
                const auto& resource=resources_[i];
                if(resource && (resource.use_count() != 1))
                    detached.push_back(resourceOps_[i].make(resource.get()));
                else detached.push_back(resource);
            }
        }
        pools_.swap(converted);
        if(!enable)resources_.swap(detached);
        cowSnapshots_=enable;
    }
    bool cowSnapshotsEnabled() const {return cowSnapshots_;}
    // Attach (or detach with nullptr) a mutable-access recorder. Diagnostics only: no effect on state or hashes.
    void setAccessAudit(WorldAccessAudit* audit){accessAudit_=audit;if(audit)audit->owner=std::this_thread::get_id();}
    WorldAccessAudit* accessAudit() const {return accessAudit_;}

    void copyFrom(const World& o) {
        if(o.cowSnapshots_) {
            // What is written stays with its world; copies share what kept() gives.
            pools_.resize(o.pools_.size());
            for(size_t i=0;i<pools_.size();++i) {
                if(!o.pools_[i]) {pools_[i].reset();continue;}
                auto state=o.pools_[i]->packed()?o.pools_[i]:o.pools_[i]->kept();
                if(cowSnapshots_&&pools_[i]&&!pools_[i]->packed())pools_[i]->copyFrom(*state);
                else pools_[i]=std::move(state);
            }
            resources_=o.resources_;
            resourceOps_=o.resourceOps_;
        } else {
            pools_.resize(o.pools_.size());
            for (size_t i=0;i<o.pools_.size();++i) {
                if(!o.pools_[i])pools_[i].reset();
                else if(pools_[i] && (pools_[i].use_count() == 1))pools_[i]->copyFrom(*o.pools_[i]);
                else pools_[i]=std::shared_ptr<IPool>(o.pools_[i]->clone());
            }
            resources_.resize(o.resources_.size());
            resourceOps_.resize(o.resourceOps_.size());
            for (size_t i=0;i<o.resources_.size();++i) {
                const ResourceOps& op=o.resourceOps_[i];
                if(!o.resources_[i])resources_[i].reset();
                else if(resources_[i] && (resources_[i].use_count() == 1) && resourceOps_[i].assign==op.assign)
                    op.assign(resources_[i].get(),o.resources_[i].get());
                else resources_[i]=op.make(o.resources_[i].get());
                resourceOps_[i]=op;
            }
        }
        trackedChanges_=o.trackedChanges_;
        cowSnapshots_=o.cowSnapshots_;
        gens_=o.gens_;alive_=o.alive_;free_=o.free_;pendingDestroy_=o.pendingDestroy_;
    }

    // Opt-in conservative tracking of mutable World API access. Direct pool
    // and parallel writers require explicit notification at their barrier.
    template<class T> void trackComponentChanges() {
        trackedChanges_.try_emplace(detail::componentTypeId<T>());
    }
    template<class T> void notifyComponentChange(Entity e) {
        if(accessAudit_)accessAudit_->noteName(detail::componentTypeId<T>(),typeid(T).name());
        recordComponentChange(detail::componentTypeId<T>(),e);
    }
    // Worker-owned journals: no World mutation until the scheduler barrier.
    struct ComponentChangeBatch {
        static constexpr size_t kMaxEntries=65536;
        std::set<uint64_t> entities;
        bool overflow=false;
        void record(Entity e) {
            if(!e.valid() || overflow)return;
            if(entities.size()>=kMaxEntries && !entities.contains(e.packed())) {
                overflow=true; entities.clear(); return;
            }
            entities.insert(e.packed());
        }
    };
    // Merge at a worker barrier; registry configuration/drain must be quiescent.
    template<class T> void mergeComponentChanges(const ComponentChangeBatch& batch) {
        mergeComponentChangesById(detail::componentTypeId<T>(),batch);
    }
    void mergeComponentChangesById(uint32_t id,const ComponentChangeBatch& batch) {
        std::lock_guard lock(changeJournalMutex_);
        auto it=trackedChanges_.find(id);
        if(it==trackedChanges_.end())return;
        if(batch.overflow) {it->second.overflow=true;it->second.entities.clear();return;}
        for(auto id:batch.entities)it->second.record(Entity::fromPacked(id));
    }
    template<class T> void resetComponentChanges() {
        trackedChanges_.erase(detail::componentTypeId<T>());
    }
    template<class T> bool componentChangesTracked() const {
        return trackedChanges_.contains(detail::componentTypeId<T>());
    }
    // Read without consuming: reconciliation may fail and must retain candidates.
    template<class T> ComponentChangeBatch peekComponentChanges() const {
        const auto it=trackedChanges_.find(detail::componentTypeId<T>());
        return it==trackedChanges_.end()?ComponentChangeBatch{}:it->second;
    }
    template<class T> ComponentChangeBatch drainComponentChanges() {
        auto it=trackedChanges_.find(detail::componentTypeId<T>());
        if(it==trackedChanges_.end())return {};
        ComponentChangeBatch result;
        std::swap(result,it->second);
        return result;
    }
    // Legacy consumer must not silently mistake overflow for no changes.
    template<class T> std::set<uint64_t> takeComponentChanges() {
        auto it=trackedChanges_.find(detail::componentTypeId<T>());
        if(it==trackedChanges_.end())return {};
        if(it->second.overflow)throw std::overflow_error("ECS change journal requires full scan");
        return drainComponentChanges<T>().entities;
    }

    Entity create() {
        if (accessAudit_) accessAudit_->noteStructural();
        if (!free_.empty()) {
            uint32_t idx = free_.back(); free_.pop_back();
            alive_[idx] = 1;
            return {idx, gens_[idx]};
        }
        uint32_t idx = static_cast<uint32_t>(gens_.size());
        gens_.push_back(0); alive_.push_back(1);
        return {idx, 0};
    }

    bool alive(Entity e) const { return e.valid() && e.index < gens_.size() && alive_[e.index] && gens_[e.index] == e.gen; }

    void destroy(Entity e) {
        if (!alive(e)) return;
        if (accessAudit_) accessAudit_->noteStructural();
        for(const auto& [id,changes]:trackedChanges_) {
            if(id<pools_.size() && pools_[id] && pools_[id]->has(e.index))
                recordComponentChange(id,e);
        }
        for (auto& p : pools_) if (p && p->has(e.index)) {
            ownPool(p);
            p->remove(e.index);
        }
        alive_[e.index] = 0;
        ++gens_[e.index];
        free_.push_back(e.index);
    }
    void destroyLater(Entity e) { if (accessAudit_) accessAudit_->noteStructural(); pendingDestroy_.push_back(e); }
    void flush() {
        for (size_t i = 0; i < pendingDestroy_.size(); ++i) destroy(pendingDestroy_[i]);
        pendingDestroy_.clear();
    }

    template <class T, class... Args> T& add(Entity e, Args&&... args) {
        assert(alive(e));
        if (accessAudit_) accessAudit_->noteStructural();
        notifyComponentChange<T>(e);
        return pool<T>().emplace(e, std::forward<Args>(args)...);
    }
    template <class T> void remove(Entity e) {
        if (!has<T>(e)) return;
        if (accessAudit_) accessAudit_->noteStructural();
        notifyComponentChange<T>(e);
        pool<T>().remove(e.index);
    }
    template <class T> bool has(Entity e) const {
        auto* p = poolIfExists<T>();
        return alive(e) && p && p->has(e.index);
    }
    template <class T> T* tryGet(Entity e) {
        if (!alive(e)) return nullptr;
        auto* p = poolIfExists<T>();
        if(p && p->has(e.index))notifyComponentChange<T>(e);
        return p ? p->tryGet(e.index) : nullptr;
    }
    // Never detaches a shared pool. Safe for declared read-only jobs if no
    // structural changes run concurrently.
    template <class T> const T* tryGetConst(Entity e) const {
        if(!alive(e))return nullptr;
        const auto* p=poolIfExists<T>();
        return p?p->tryGet(e.index):nullptr;
    }
    template <class T> T& get(Entity e) { assert(alive(e)); notifyComponentChange<T>(e); return pool<T>().get(e.index); }

    // Iterate entities having all components. fn(Entity, A&, B&, ...)
    template <class First, class... Rest, class Fn>
    void each(Fn&& fn) {
        auto& first = pool<First>();
        const size_t n = first.size(); // snapshot: entities created during iteration are skipped
        for (size_t i = 0; i < n && i < first.size(); ++i) {
            Entity e = first.entityAt(i);
            if constexpr (sizeof...(Rest) == 0) {
                notifyComponentChange<First>(e);
                fn(e, first.dataAt(i));
            } else {
                if ((pool<Rest>().has(e.index) && ...)) {
                    notifyComponentChange<First>(e);
                    (notifyComponentChange<Rest>(e), ...);
                    fn(e, first.dataAt(i), pool<Rest>().get(e.index)...);
                }
            }
        }
    }
    // No implicit pool registration. Suitable for read-only/query scopes in
    // opt-in jobs once all structural writes have been stopped.
    // Unlike each<T>(), absent component types do not mutate the pool registry.
    template <class T, class Fn>
    void eachExisting(Fn&& fn) {
        auto* p = poolIfExists<T>();
        if (!p) return;
        const size_t n = p->size();
        for (size_t i = 0; i < n && i < p->size(); ++i) {
            notifyComponentChange<T>(p->entityAt(i));
            fn(p->entityAt(i), p->dataAt(i));
        }
    }

    // Stable range iteration for already-registered component pools. No pool
    // creation and no structural writes permitted until all lanes complete.
    template <class T, class Fn>
    void eachExistingRange(size_t begin,size_t end,Fn&& fn) {
        auto* p=poolIfExists<T>();
        if(!p)return;
        const size_t n=p->size();
        if(end>n)end=n;
        for(size_t i=begin;i<end;++i)
            fn(p->entityAt(i),p->dataAt(i));
    }
    template <class T> size_t countExisting() const {
        auto* p=poolIfExists<T>();
        return p?p->size():0;
    }

    template <class T, class Fn>
    void eachExistingConst(Fn&& fn) const {
        const auto* p=poolIfExists<T>();
        if(!p)return;
        const size_t n=p->size();
        for(size_t i=0;i<n;++i)
            fn(p->entityAt(i),p->dataAt(i));
    }

    // Resolve COW once on the caller before launching disjoint write lanes.
    // A null result means the type was never registered; no registry mutation.
    // Scheduler barrier: prepare all declared writable component pools
    // before launching worker lanes. No new pools are registered here.
    void prepareExistingWriteIds(const std::vector<uint32_t>& typeIds) {
        for(uint32_t id:typeIds) {
            if(id>=pools_.size() || !pools_[id])continue;
            auto& pool=pools_[id];
            ownPool(pool);
            pool->prepareParallelWrite();
        }
    }

    template <class T> Pool<T>* prepareExistingWrite() {
        auto* pool=poolIfExists<T>();
        if(pool) {
            // Direct Pool writes on workers are invisible to the owner-thread audit.
            // Declare the actual writable borrow once, before the parallel barrier.
            if(accessAudit_) {
                const auto id=detail::componentTypeId<T>();
                accessAudit_->noteComponent(id);
                accessAudit_->noteName(id,typeid(T).name());
            }
            pool->prepareParallelWrite();
        }
        return pool;
    }

    // Whole columns for a system that takes them as arrays (Columns.h); nullptr if no entity ever had one. Rows that are written
    // have to be told by columnTouched(). Neither creates a pool; both make a snapshot's pool one that has arrays.
    template <class T> const Pool<T>* readColumn() {
        if(accessAudit_) {
            const uint32_t id=detail::componentTypeId<T>();
            accessAudit_->noteRead(id);accessAudit_->noteName(id,typeid(T).name());
        }
        return poolIfExists<T>();
    }
    template <class T> Pool<T>* writeColumn() {
        if(accessAudit_) {
            const uint32_t id=detail::componentTypeId<T>();
            accessAudit_->noteComponent(id);accessAudit_->noteName(id,typeid(T).name());
        }
        return poolIfExists<T>();
    }
    template <class T> void columnTouched(std::span<const int32_t> rows) {
        const uint32_t id=detail::componentTypeId<T>();
        const bool tracked=trackedChanges_.contains(id);
        if(!cowSnapshots_&&!tracked)return;
        auto* pool=poolIfExists<T>();
        for(const int32_t row:rows) {
            pool->touched(size_t(row));
            if(tracked)recordComponentChange(id,pool->entityAt(size_t(row)));
        }
    }
    // Which indices are in use, and by which generation.
    std::span<const uint8_t> livingFlags() const { return alive_; }
    std::span<const uint32_t> generations() const { return gens_; }

    // Read dense entity order without creating a pool or detaching a snapshot.
    template <class T> const Pool<T>* readPool() const { return poolIfExists<T>(); }

    template <class T> size_t count() { return countExisting<T>(); }

    // Hot: called for every component access. The common case (pool exists) stays inline; creating a
    // pool is the rare out-of-line path.
    template <class T> [[gnu::always_inline]] inline Pool<T>& pool() {
        const uint32_t id = detail::componentTypeId<T>();
        if (id < pools_.size()) [[likely]] if (IPool* p = pools_[id].get()) [[likely]] {
            if (p->packed()) [[unlikely]] ownPool(pools_[id]);
            return *static_cast<Pool<T>*>(pools_[id].get());
        }
        return makePool<T>(id);
    }
    template <class T> [[gnu::noinline]] Pool<T>& makePool(uint32_t id) {
        if (id >= pools_.size()) pools_.resize(id + 1);
        if (!pools_[id]) {
            auto fresh=std::make_shared<Pool<T>>();
            if(cowSnapshots_)fresh->setPaged(true);
            pools_[id]=std::move(fresh);
        }
        else ownPool(pools_[id]);
        return *static_cast<Pool<T>*>(pools_[id].get());
    }

    // Singleton "resources" (game config, map graph, etc.) stored outside the ECS pools.
    template <class T, class... Args> T& setResource(Args&&... args) {
        uint32_t id = detail::componentTypeId<T>();
        if (accessAudit_) { accessAudit_->noteResource(id); accessAudit_->noteName(id, typeid(T).name()); }
        if (id >= resources_.size()) { resources_.resize(id + 1); resourceOps_.resize(id + 1); }
        resources_[id] = std::make_shared<T>(std::forward<Args>(args)...);
        resourceOps_[id] = {
            [](const void* src) -> std::shared_ptr<void> { return std::make_shared<T>(*static_cast<const T*>(src)); },
            [](void* dst, const void* src) { *static_cast<T*>(dst) = *static_cast<const T*>(src); }};
        return *static_cast<T*>(resources_[id].get());
    }
    template <class T> T* resource() {
        uint32_t id = detail::componentTypeId<T>();
        if(id>=resources_.size() || !resources_[id])return nullptr;
        if(accessAudit_){accessAudit_->noteResource(id);accessAudit_->noteName(id,typeid(T).name());}
        if(cowSnapshots_ && (resources_[id].use_count() != 1))
            resources_[id]=resourceOps_[id].make(resources_[id].get());
        return static_cast<T*>(resources_[id].get());
    }
    template <class T> const T* resourceConst() const {
        uint32_t id=detail::componentTypeId<T>();
        if(accessAudit_){accessAudit_->noteResourceRead(id);accessAudit_->noteName(id,typeid(T).name());}
        return id<resources_.size()&&resources_[id]
            ? static_cast<const T*>(resources_[id].get()):nullptr;
    }

    template<class T> void eraseResource() {
        uint32_t id=detail::componentTypeId<T>();
        if(accessAudit_){accessAudit_->noteResource(id);accessAudit_->noteName(id,typeid(T).name());}
        if(id<resources_.size())resources_[id].reset();
    }
    // Save states (Simulation::serialize): the entity allocator, restored exactly so ids and recycling match.
    struct EntityState { std::vector<uint32_t> gens; std::vector<uint8_t> alive; std::vector<uint32_t> free; std::vector<Entity> pendingDestroy; };
    EntityState entityState() const { return {gens_, alive_, free_, pendingDestroy_}; }
    size_t poolCount() const { size_t n = 0; for (auto& p : pools_) if (p) ++n; return n; }
    // Runtime-only storage inventory for explicit persistence coverage audits.
    std::vector<uint32_t> activeComponentTypes()const{
        std::vector<uint32_t> out;
        for(size_t i=0;i<pools_.size();++i)if(pools_[i]&&pools_[i]->size())out.push_back(uint32_t(i));
        return out;
    }
    std::vector<uint32_t> activeResourceTypes()const{
        std::vector<uint32_t> out;
        for(size_t i=0;i<resources_.size();++i)if(resources_[i])out.push_back(uint32_t(i));
        return out;
    }
    // Diagnostic counters: pools/resources shared with snapshots rather than copied.
    size_t sharedPoolCount() const {
        size_t count=0;
        for(const auto& p:pools_)if(p && (p->packed()?p.use_count()!=1:p->sharedWithSnapshot()))++count;
        return count;
    }
    size_t sharedCowPageCount() const {
        size_t count=0;
        for(const auto& p:pools_)if(p)count+=p->sharedPageCount();
        return count;
    }
    size_t sharedResourceCount() const {
        size_t count=0;
        for(const auto& resource:resources_)if(resource && (resource.use_count() != 1))++count;
        return count;
    }

    // Validate the entity allocator BEFORE applying untrusted disk state.
    // Dead slots are exactly the unique free-list entries; deferred destroys
    // may contain stale handles because flush() deliberately ignores them.
    static bool validEntityState(const EntityState& s) {
        constexpr size_t kMaxSavedEntities = 16u * 1024u * 1024u;
        const size_t n=s.gens.size();
        if(n>kMaxSavedEntities || s.alive.size()!=n || s.free.size()>n)return false;
        size_t live=0;
        for(uint8_t a:s.alive) {
            if(a>1)return false;
            live+=a;
        }
        if(live+s.free.size()!=n)return false;
        std::vector<uint8_t> seen(n,0);
        for(uint32_t index:s.free) {
            if(index>=n || s.alive[index] || seen[index])return false;
            seen[index]=1;
        }
        return true;
    }
    void restoreEntityState(EntityState s) { gens_ = std::move(s.gens); alive_ = std::move(s.alive); free_ = std::move(s.free); pendingDestroy_ = std::move(s.pendingDestroy); }

    void clear() {
        trackedChanges_.clear();
        pools_.clear(); resources_.clear(); resourceOps_.clear(); gens_.clear(); alive_.clear(); free_.clear(); pendingDestroy_.clear();
    }

private:
    // A snapshot's pool becomes one that this world may write.
    static void ownPool(std::shared_ptr<IPool>& pool) {
        if(pool->packed())pool=std::shared_ptr<IPool>(pool->clone());
    }
    template <class T> const Pool<T>* poolIfExists() const {
        uint32_t id = detail::componentTypeId<T>();
        if (accessAudit_) { accessAudit_->noteRead(id); accessAudit_->noteName(id, typeid(T).name()); }
        return id < pools_.size() && pools_[id] ? static_cast<const Pool<T>*>(pools_[id].get()) : nullptr;
    }
    template <class T> Pool<T>* poolIfExists() {
        uint32_t id=detail::componentTypeId<T>();
        if(id>=pools_.size() || !pools_[id])return nullptr;
        ownPool(pools_[id]);
        return static_cast<Pool<T>*>(pools_[id].get());
    }

    static inline std::mutex changeJournalMutex_;
    void recordComponentChange(uint32_t id,Entity e) {
        if(accessAudit_ && e.valid())accessAudit_->noteComponent(id);
        if(trackedChanges_.empty() || !e.valid())return;
        std::lock_guard lock(changeJournalMutex_);
        auto it=trackedChanges_.find(id);
        if(it!=trackedChanges_.end())it->second.record(e);
    }
    std::map<uint32_t,ComponentChangeBatch> trackedChanges_;
    WorldAccessAudit* accessAudit_=nullptr;   // owner-thread diagnostics only; never copied with the World
    std::vector<std::shared_ptr<IPool>> pools_;
    bool cowSnapshots_=false;
    std::vector<std::shared_ptr<void>> resources_;
    struct ResourceOps {
        std::shared_ptr<void> (*make)(const void*) = nullptr;
        void (*assign)(void*, const void*) = nullptr;
    };
    std::vector<ResourceOps> resourceOps_;
    std::vector<uint32_t> gens_;
    std::vector<uint8_t> alive_;
    std::vector<uint32_t> free_;
    std::vector<Entity> pendingDestroy_;
};

} // namespace nemi
