#pragma once
// The network that finds a person in a picture: engine/fledge/capture_net.fdg.
#include <array>
#include <cstdint>
#include <map>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

struct CaptureWishes {
    std::string model, set;
    int decoder = 0, width = 0, height = 0, runs = 0;   // lines or maps; `runs`: processor, GPU, either
    float ratio = 2, padding = 1.25f, least = .3f;
    bool follows = true, bgr = false;
    std::array<float, 3> mean{}, spread{};
};

// The next four give false and the reason. `sets`: the known lists of points.
bool readCaptureWishes(const std::map<std::string, std::string>& told, const std::vector<std::string>& sets, CaptureWishes& wishes, std::string& error);
bool captureNetSize(std::span<const int64_t> shape, int& width, int& height, std::string& error);
bool captureNetOutputs(int decoder, const std::vector<std::string>& names, std::array<int, 2>& used, std::string& error);
// How many points, how wide and how high what tells their places is.
bool captureNetLayout(int decoder, std::span<const int64_t> first, std::span<const int64_t> second, const std::string& set, int points, std::array<int, 3>& sizes, std::string& error);
// `found` has a place and how sure it is for each point, `box` the middle and the size of what the network saw. Gives how many points are sure enough.
int capturePlaces(std::span<const float> found, std::span<const float, 4> box, int width, int height, float least, std::span<float> points, std::span<float> sure);

} // namespace nemi::fledge
