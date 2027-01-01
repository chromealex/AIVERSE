// Skeletons (engine/fledge/spine_*.fdg): the corners of what is drawn after steps of their animations, next to those of the C++ that was
// here before (tests/data/spine/*.want).
#include "engine/spine/SpineSkeleton.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace nemi::spine;

namespace {
int faults = 0, numbers = 0;
void check(bool ok, const std::string& what) {
    if (!ok && ++faults < 20) std::printf("FAULT: %s\n", what.c_str());
}
std::string text(const std::string& name) {
    std::ifstream file(std::string(SPINE_DATA) + "/" + name, std::ios::binary);
    std::stringstream all;
    all << file.rdbuf();
    return all.str();
}

void compare(const std::string& name) {
    const auto data = readSkeleton(text(name + ".json"), text("rigs.atlas"));
    Skeleton skeleton(data);
    AnimationState state(data);
    DrawList list;
    std::istringstream want(text(name + ".want"));
    size_t motions = 0, events = 0, got = 0;
    want >> motions >> events;
    check(motions == data->animations.size(), name + ": animations");
    for (const std::string& motion : data->animations) {
        state.setAnimation(0, motion, true);
        for (int k = 0; k < 8; ++k) {
            state.play(skeleton, list, 0.17f, [&](const TrackEvent&) { ++got; });
            size_t corners = 0, indices = 0, runs = 0;
            want >> corners >> indices >> runs;
            const std::string at = name + ", " + motion + ", step " + std::to_string(k);
            check(corners == list.vertices.size() && indices == list.indices.size() && runs == list.batches.size(), at + ": counts");
            for (size_t i = 0; i < corners; ++i) {
                float x = 0, y = 0, u = 0, v = 0;
                want >> x >> y >> u >> v;
                if (i >= list.vertices.size()) continue;
                const auto& c = list.vertices[i];
                const auto close = [](float a, float b, float room) { return std::fabs(a - b) <= room * std::max(1.f, std::fabs(b)); };
                check(close(c.x, x, 0.01f) && close(c.y, y, 0.01f) && close(c.u, u, 0.001f) && close(c.v, v, 0.001f), at + ": corner " + std::to_string(i));
                ++numbers;
            }
        }
    }
    check(got == events && !want.fail(), name + ": " + std::to_string(got) + " events, not " + std::to_string(events));
}
} // namespace

int main() {
    compare("rig_small");
    compare("rig_middle");
    compare("rig_large");
    std::printf("%d corners, %d faults\n", numbers, faults);
    return faults != 0;
}
