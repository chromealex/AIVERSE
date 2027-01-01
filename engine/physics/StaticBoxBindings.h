#pragma once
#include "engine/physics/StaticBoxBatch.h"
#include "engine/physics/fledge/BodyRules.h"
#include <algorithm>
#include <cmath>
#include "engine/physics/StaticBoxReference.h"
#include <map>
#include <memory>
#include <optional>

namespace nemi::physics {
struct StaticBoxDesired {
    std::uint64_t entityKey=0; // full packed generation/index; zero is valid
    StaticBoxAssetRef asset;
    std::uint32_t ownerToken=0; // host-owned token namespace
    bool operator==(const StaticBoxDesired&) const = default;
};
struct StaticBoxSyncResult {
    std::size_t attached=0, removed=0, failed=0;
    bool inputValid=true;
};

// Derived transient resource cache, never a second simulation authority.
// Call on the Scene owner thread after ECS structural writes, before queries
// and stepping. Before World clear/restore/replacement, clear explicitly;
// packed entity IDs may recur after a reset. Backend must outlive this cache.
template<class Backend>
class StaticBoxBindings {
    using Batch=StaticBoxBatch<Backend>;
    struct Entry { StaticBoxDesired desired; std::unique_ptr<Batch> batch; };
public:
    explicit StaticBoxBindings(Backend backend):backend_(backend) {}
    StaticBoxBindings(const StaticBoxBindings&)=delete;
    StaticBoxBindings& operator=(const StaticBoxBindings&)=delete;
    StaticBoxBindings(StaticBoxBindings&&)=delete;
    StaticBoxBindings& operator=(StaticBoxBindings&&)=delete;

    // Resolver returns const vector<StaticBoxInput>* or nullptr for unavailable
    // asset. Its result need only live through this call; never stored here.
    // Reconcile removes stale entries before creating replacements. Failure
    // is per entity, not an atomic world transaction; no stale fallback body.
    template<class ResolveAsset>
    StaticBoxSyncResult sync(std::vector<StaticBoxDesired> desired,ResolveAsset&& resolveAsset) {
        StaticBoxSyncResult result;
        const auto wish=[](const StaticBoxDesired& d) {
            const auto& [x,y,z]=d.asset.translationM;
            return fledge::BoxWish{d.entityKey,d.asset.assetId,d.asset.revision,x,y,z,d.ownerToken};
        };
        std::vector<fledge::BoxWish> wanted,held;
        for(const auto& d:desired)wanted.push_back(wish(d));
        for(const auto& [key,entry]:entries_)held.push_back(wish(entry.desired));
        const auto changes=fledge::boxChanges(wanted,held);
        if(!changes.valid) {
            result.inputValid=false; result.failed=desired.size(); result.removed=entries_.size(); clear(); return result;
        }
        std::size_t at=0;
        for(auto it=entries_.begin();it!=entries_.end();) {
            if(changes.gone[at++]) {it=entries_.erase(it);++result.removed;}
            else ++it;
        }
        for(const int i:changes.order) {
            const auto& d=desired[std::size_t(i)];
            const auto* boxes=(validStaticBoxRef(d.asset)&&d.ownerToken)?resolveAsset(d.asset):nullptr;
            auto it=entries_.find(d.entityKey);
            if(!boxes) {
                if(it!=entries_.end()) {entries_.erase(it);++result.removed;}
                ++result.failed;continue;
            }
            if(it!=entries_.end())continue;
            auto batch=std::make_unique<Batch>(backend_);
            if(!batch->attach(d.asset.translationM,*boxes,d.ownerToken)) {++result.failed;continue;}
            entries_.emplace(d.entityKey,Entry{d,std::move(batch)});++result.attached;
        }
        return result;
    }
    void clear() {entries_.clear();}
    std::size_t size() const {return entries_.size();}
    // Look up by actual leased body handle, never by truncated entity index.
    // Valid only in the same scene after reconciliation; host also checks ECS.
    std::optional<StaticBoxDesired> owner(std::uint32_t body) const {
        if(!body)return std::nullopt;
        for(const auto& [key,entry]:entries_) {
            const auto& hs=entry.batch->handles();
            if(std::find(hs.begin(),hs.end(),body)!=hs.end())return entry.desired;
        }
        return std::nullopt;
    }
private:
    Backend backend_;
    std::map<std::uint64_t,Entry> entries_;
};
} // namespace nemi::physics
