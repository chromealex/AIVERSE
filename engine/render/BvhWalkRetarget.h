#pragma once

#include "Animation.h"
#include <map>
#include <string>
#include <vector>

namespace nemi::render {

// BVH source data stays outside the engine package. The caller supplies its text
// and an explicit map from source joint names to target skeleton node IDs.
struct BvhMotion {
    struct Joint {
        std::string name;
        int parent = -1;
        float3 offset{};
        std::vector<std::string> channels;
        size_t firstChannel = 0;
    };
    std::vector<Joint> joints;
    std::vector<std::vector<float>> frames;
    float frameTime = 0;
    float duration() const { return frames.size() > 1 ? float(frames.size() - 1) * frameTime : 0; }
    int find(const std::string& name) const {
        for (size_t i = 0; i < joints.size(); ++i) if (joints[i].name == name) return int(i);
        return -1;
    }
};

// In engine/fledge/motion_capture.fdg. Throws std::invalid_argument for a text that is not such a file.
BvhMotion parseBvhMotion(const std::string& text);

// The whole motion as a clip of the model (engine/fledge/walk_maker.fdg): the turns of the mapped bones, the way of the hips on `targetRoot` and their
// height on the hip bone; in each frame the lower foot stands on the ground.
AnimClip retargetBvhMotion(const BvhMotion& motion, const Model& model, int targetRoot, const std::map<std::string, int>& boneMap);

} // namespace nemi::render
