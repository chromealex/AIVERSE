// SYNAPSE ONNX files, see OnnxReader.h. The format is engine/fledge/neural_onnx.fdg.
#include "OnnxReader.h"
#include "NeuralRow.h"
#include "engine/fledge/NeuralPlan.h"
#include <fstream>
#include <iterator>

namespace nemi::neural {

bool loadOnnx(std::span<const uint8_t> bytes, NeuralModel& out, std::string& error) {
    out = NeuralModel{};
    std::string why;
    const auto row = fledge::neural::readNetwork(bytes, why);
    if (row.empty()) { error = "ONNX: " + why; return false; }
    out = modelOf(row, bytes);
    return true;
}

bool loadOnnxFile(const std::string& path, NeuralModel& out, std::string& error) {
    std::ifstream f(path, std::ios::binary);
    if (!f) { error = "ONNX: cannot open the model file"; return false; }
    std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    return loadOnnx(bytes, out, error);
}

std::vector<uint8_t> saveOnnx(const NeuralModel& model) { return fledge::neural::writeNetwork(rowOf(model, true)); }

}  // namespace nemi::neural
