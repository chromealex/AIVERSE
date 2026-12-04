#pragma once
#include "StudioPreviewSessions.h"
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace aiverse::studio {
// Trusted host only. Each mount has a distinct owner, each owner is bound
// to the actual native WebView identity, never an identity from JSON.
// This does not isolate malicious code sharing a trusted JS realm.
class StudioPreviewWebOwners {
public:
    using Id=StudioPreviewSessions::Id;
    using View=std::uintptr_t;
    Id allocate(View view){
        if(!view||entries_.size()>=StudioPreviewSessions::maxSessions||next_==std::numeric_limits<Id>::max())
            throw std::invalid_argument("Invalid or exhausted preview WebView");
        return next_++;
    }
    void bind(View view,Id session,Id owner){
        if(!view||!session||owner<(Id{1}<<63)||owner>=next_||
           entries_.size()>=StudioPreviewSessions::maxSessions||
           entries_.contains(session))
            throw std::invalid_argument("Invalid preview WebView binding");
        for(const auto& [id,entry]:entries_)if(entry.owner==owner)
            throw std::invalid_argument("Duplicate preview owner");
        entries_.emplace(session,Entry{view,owner});
    }
    Id require(View view,Id session)const{
        auto it=entries_.find(session);
        if(!view||it==entries_.end()||it->second.view!=view)
            throw std::invalid_argument("Unknown preview session for this WebView");
        return it->second.owner;
    }
    void erase(View view,Id session){require(view,session);entries_.erase(session);}
    std::vector<Id> sessions(View view)const{
        std::vector<Id> result;
        if(view)for(const auto& [id,entry]:entries_)if(entry.view==view)result.push_back(id);
        return result;
    }
    void clear(){entries_.clear();}
private:
    struct Entry{View view;Id owner;};
    std::map<Id,Entry> entries_;
    Id next_=Id{1}<<63; // native-only owner namespace; not serialized
};
}
