#pragma once
// Montages and the shapes of a face: montage.fdg, montage_file.fdg and face_rig.fdg.
#include "engine/data/Json.h"
#include "engine/render/Model.h"
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

struct MontagePart {
    float begin = 0, end = 0, whole = 0;   // seconds in the clip, and the whole clip
    int next = -1, first = 0, many = 0;    // the section after it; its marks
};
struct MontageNow {
    int section = -1;
    float time = 0, speed = 1;
    bool enters = false, active = false;
};
struct MontageMark {
    double time;
    int64_t cycle;
    int section, key;
};
enum class MontageFault { None, NoTime, TooFar, TooMany };

bool montagePossible(const std::string& slot, size_t sections, float blendIn, float blendOut);
struct MontageFile {
    struct Mark {
        std::string name;
        float time;
    };
    struct Section {
        std::string name;
        int clip, next;
        float begin, end;
        std::vector<Mark> marks;
    };
    std::string slot;
    int mask = -1; // the bone from which on it plays
    float blendIn = 0, blendOut = 0;
    std::vector<Section> sections;
};
MontageFile readMontage(const render::Model& model, const Json& document); // std::invalid_argument

// "" for a montage that can play. `clips`: how long the clip of each part is, below 0 for no clip. `named`: which marks have a name.
std::string montageFault(const std::vector<std::string>& names, std::span<const MontagePart> parts, std::span<const float> clips, std::span<const float> times,
                         std::span<const uint8_t> named);
MontageFault goMontage(std::span<const MontagePart> parts, std::span<const float> times, MontageNow& now, float seconds, std::vector<MontageMark>& passed);
float montageWeight(const MontagePart& part, float time, float blendIn, float blendOut);

struct FaceRule {
    float gain = 1, bias = 0, half = 0;
    bool adds = false;
};
void faceShapes(std::span<const FaceRule> rules, std::span<const float> told, std::span<float> smooth, std::span<float> shape, bool fresh, float seconds, float weight);

} // namespace nemi::fledge
