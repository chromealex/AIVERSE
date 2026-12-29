// Opaque, game-independent named animation event edges. No gameplay authority.
#pragma once
#include "engine/animation/fledge/ClipRules.h"
#include <algorithm>
#include <cstdint>
#include <map>
#include <string>
#include <string_view>
#include <vector>
namespace nemi::lib::animation {
struct AnimationActionFrame {
    uint64_t revision=0,generation=0;
    std::map<std::string,uint64_t> counters;
    std::map<std::string,bool> flags;
};
struct AnimationActionChanges {
    bool generationChanged=false;
    std::vector<std::string> increased,activated,deactivated;
    bool increasedCounter(std::string_view key) const {
        return std::find(increased.begin(),increased.end(),key)!=increased.end();
    }
    bool becameActive(std::string_view key) const {
        return std::find(activated.begin(),activated.end(),key)!=activated.end();
    }
    bool becameInactive(std::string_view key) const {
        return std::find(deactivated.begin(),deactivated.end(),key)!=deactivated.end();
    }
};
class AnimationActionEdges {
public:
    AnimationActionChanges observe(const AnimationActionFrame& source) {
        AnimationActionChanges events;
        if(!ready_ || source.generation!=last_.generation) {
            events.generationChanged=ready_;
            last_=source;ready_=true;
            return events;
        }
        if(source.revision<last_.revision)return events;
        const auto marks=fledge::markChanges(last_.counters,source.counters,last_.flags,source.flags);
        size_t i=0;
        for(const auto& [key,value]:source.counters)
            if(marks.grown[i++])events.increased.push_back(key);
        i=0;
        for(const auto& [key,value]:source.flags)
            if(const auto turned=marks.turned[i++])(turned==2?events.activated:events.deactivated).push_back(key);
        last_=source;return events;
    }
    void reset(){ready_=false;last_={};}
    bool initialized() const {return ready_;}
private:
    AnimationActionFrame last_;
    bool ready_=false;
};
} // namespace nemi::lib::animation
