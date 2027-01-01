#pragma once
// anatomy-damage: optional pure bridge translating anatomical trauma events into
// NewWound inputs for engine/mechanics/WoundsDisease.h (no duplicate blood/infection owner).

#include "AnatomyTypes.h"
#include "engine/mechanics/WoundsDisease.h"
#include <vector>

namespace nemi::lib::mechanics {

class AnatomyWoundsBridge final {
public:
    static std::vector<NewWound> buildRequests(const AnatomyProfileDef& profile,
                                               int64_t bodyId,
                                               const AnatomyStepResult& result) {
        std::vector<NewWound> requests;
        if (bodyId <= 0) return requests;
        for (const AnatomyWoundRequest& w : anatomyWoundRequests(profile, result)) requests.push_back({bodyId, w.type, w.zone, w.severity});
        return requests;
    }
};

} // namespace nemi::lib::mechanics
