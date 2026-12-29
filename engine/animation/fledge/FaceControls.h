#pragma once
// The controls of a face from their file: engine/fledge/face_rig.fdg.
#include "engine/animation/fledge/Sections.h"
#include "engine/data/Json.h"

namespace nemi::fledge {

struct FaceControl {
    std::string parameter, part, shape;
    int node = -1, channel = -1;
    FaceRule rule;
};

// Throws std::invalid_argument with the reason if the file is wrong.
class FaceControls {
public:
    explicit FaceControls(const Json& file);
    // `names`: the shapes of each node. `channels`: how many its mesh has. `usable`: parameters that have a usual value.
    std::vector<FaceControl> read(const std::vector<std::string>& nodes, const std::vector<std::vector<std::string>>& names, const std::vector<int>& channels,
                                  const std::vector<std::string>& usable) const;

private:
    JsonRows paper_;
};

} // namespace nemi::fledge
