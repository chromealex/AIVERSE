// SYNAPSE: SYNDS1 dataset files. The format is engine/fledge/neural_examples.fdg: file I/O, outside the GPU twin rule.
#include "engine/neural/NeuralDataset.h"

#include "engine/fledge/Call.h"

#include <bit>
#include <fstream>

namespace nemi::neural {
using namespace fledge::detail;

bool NeuralDataset::add(uint32_t tick, uint32_t entity, uint32_t episode, float reward, const std::vector<float>& obs,
                        const std::vector<float>& act) {
    if (obs.empty() || act.empty()) return false;
    if (rows_ == 0) { obs_ = uint32_t(obs.size()); act_ = uint32_t(act.size()); }
    if (obs.size() != obs_ || act.size() != act_) return false;
    data_.push_back(std::bit_cast<float>(tick));
    data_.push_back(std::bit_cast<float>(entity));
    data_.push_back(std::bit_cast<float>(episode));
    data_.push_back(reward);
    data_.insert(data_.end(), obs.begin(), obs.end());
    data_.insert(data_.end(), act.begin(), act.end());
    ++rows_;
    return true;
}

std::vector<uint8_t> NeuralDataset::bytes() const {
    const ThreadMemory memory;
    return copiedAs<uint8_t>(nemi_fdg_net_examples_write(items(std::span(data_)), obs_, act_));
}

bool NeuralDataset::save(const std::string& path, std::string& error) const {
    std::ofstream f(path, std::ios::binary);
    if (!f) { error = "cannot write dataset file"; return false; }
    const std::vector<uint8_t> b = bytes();
    f.write(reinterpret_cast<const char*>(b.data()), std::streamsize(b.size()));
    if (!f) { error = "dataset write failed"; return false; }
    return true;
}

bool NeuralDataset::load(const std::vector<uint8_t>& b, NeuralDataset& out, std::string& error) {
    out.clear();
    if (b.size() > kMost) { error = "the dataset is larger than 2 GB"; return false; }
    const ThreadMemory memory;
    const Items file = items(std::span(b));
    fl_arr_long sizes{};
    if (nemi_fdg_net_examples_sizes(file, &sizes)) { error = nemi_fdg_error(); return false; }
    out.obs_ = uint32_t(sizes.ptr[0]);
    out.act_ = uint32_t(sizes.ptr[1]);
    out.data_.resize((b.size() - 16) / 4);
    nemi_fdg_net_examples_read(items(std::span(out.data_)), file);
    out.rows_ = out.data_.size() / out.stride();
    return true;
}

uint32_t NeuralDataset::tick(size_t row) const { return std::bit_cast<uint32_t>(data_[row * stride()]); }
const float* NeuralDataset::observation(size_t row) const { return data_.data() + row * stride() + 4; }
const float* NeuralDataset::action(size_t row) const { return data_.data() + row * stride() + 4 + obs_; }

} // namespace nemi::neural
