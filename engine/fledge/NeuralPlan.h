#pragma once
// Files and plans of neural networks, written in Fledge: engine/fledge/neural_onnx.fdg and neural_plan.fdg. A network crosses as the row of
// numbers that neural_model.fdg describes; engine/neural/NeuralRow.h makes it and reads it.
#include <cstdint>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace nemi::fledge::neural {

// The network of an ONNX file, or an empty row and why. Floats that stand plainly in the file stay there.
std::vector<int64_t> readNetwork(std::span<const uint8_t> file, std::string& error);
std::vector<uint8_t> writeNetwork(std::span<const int64_t> network);

struct PlanSettings {
    std::vector<std::pair<std::string, std::vector<int64_t>>> shapes;
    int64_t other = 1;
    bool fuse = true, exact = false;
    int64_t seed = 0;
    int32_t answers = 0;                // questions of earlier tries that `numbers` answers
    std::span<const float> numbers;
};

// Number `at` of the tensor whose place in the row is `tensor`.
using NumberAt = double (*)(const void* from, int32_t tensor, int32_t at);

// The row of a plan (neural_plan.row), or an empty one and why.
std::vector<int32_t> planNetwork(std::span<const int64_t> network, const PlanSettings& settings, NumberAt number, const void* from, std::string& error);

} // namespace nemi::fledge::neural
