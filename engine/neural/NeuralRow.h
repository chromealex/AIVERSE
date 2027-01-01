// SYNAPSE (engine/neural): a NeuralModel as the row of numbers that Fledge reads and writes (engine/fledge/neural_model.fdg).
#pragma once
#include "NeuralModel.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::neural {

// With `numbers` the row holds the numbers of every tensor. Without them a tensor has its place in tensorsOf() instead.
std::vector<int64_t> rowOf(const NeuralModel& model, bool numbers);
// Every constant: the initializers, then the tensors in the attributes of the nodes.
std::vector<const TensorData*> tensorsOf(const NeuralModel& model);
// The model of a row that came from `file`, which still holds plain floats.
NeuralModel modelOf(std::span<const int64_t> row, std::span<const uint8_t> file);

}  // namespace nemi::neural
