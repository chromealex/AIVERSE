#pragma once
#include "StudioPreviewSessions.h"
#include <algorithm>
#include <utility>
#include <vector>

namespace aiverse::studio {
// Render-owner only. At most one unread output per live session; callers
// cannot drain another owner's frames. No GPU reservations live here.
template<class Output> class StudioPreviewDelivery {
public:
    using Id=StudioPreviewSessions::Id;
    void prune(const StudioPreviewSessions& sessions){
        std::erase_if(ready_,[&](const auto& out){return !sessions.isCurrent(out.frame);});
    }
    bool pending(Id session)const{
        return std::any_of(ready_.begin(),ready_.end(),[&](const auto& out){return out.frame.session==session;});
    }
    bool publish(const StudioPreviewSessions& sessions,Output out){
        prune(sessions);
        if(!sessions.isCurrent(out.frame)||pending(out.frame.session)||
           ready_.size()>=StudioPreviewSessions::maxSessions)return false;
        ready_.push_back(std::move(out));
        return true;
    }
    std::vector<Output> take(const StudioPreviewSessions& sessions,Id owner,Id session=0){
        prune(sessions);
        std::vector<Output> result;
        for(auto it=ready_.begin();it!=ready_.end();){
            if(sessions.owns(owner,it->frame.session)&&(!session||session==it->frame.session)){
                result.push_back(std::move(*it));it=ready_.erase(it);
            }else ++it;
        }
        return result;
    }
    void clear(){ready_.clear();}
    size_t size()const{return ready_.size();}
private:
    std::vector<Output> ready_;
};
}
