#include "NeuralPlan.h"
#include "Call.h"

namespace nemi::fledge::neural {
using namespace detail;

namespace {
// A runtime error is a file that no check foresaw, such as sizes that do not fit in 32 bits.
std::string why(int32_t status) {
    const char* text = nemi_fdg_error();
    return status == 1 && text ? text : "the network is damaged or too large";
}
} // namespace

std::vector<int64_t> readNetwork(std::span<const uint8_t> file, std::string& error) {
    if (file.size() > kMost) {
        error = "the file is larger than 2 GB";
        return {};
    }
    const ThreadMemory memory;
    fl_arr_long row{};
    if (const int32_t status = nemi_fdg_neural_read(items(file), &row)) {
        error = why(status);
        return {};
    }
    return copiedAs<int64_t>(row);
}

std::vector<uint8_t> writeNetwork(std::span<const int64_t> network) {
    const ThreadMemory memory;
    return copiedAs<uint8_t>(nemi_fdg_neural_write(items(network)));
}

std::vector<int32_t> planNetwork(std::span<const int64_t> network, const PlanSettings& settings, NumberAt number, const void* from, std::string& error) {
    std::vector<fl_str> names;
    std::vector<int32_t> sizes;
    std::vector<int64_t> axes;
    for (const auto& [name, shape] : settings.shapes) {
        names.push_back(given(name));
        sizes.push_back(int32_t(shape.size()));
        axes.insert(axes.end(), shape.begin(), shape.end());
    }
    struct Source {
        NumberAt number;
        const void* from;
    } source{number, from};
    const auto read = [](void* context, int32_t tensor, int32_t at) {
        const auto* s = static_cast<const Source*>(context);
        return s->number(s->from, tensor, at);
    };
    const ThreadMemory memory;
    fl_arr_int row{};
    const int32_t status = nemi_fdg_neural_plan(items(network), {names.data(), int64_t(names.size())}, items(std::span<const int32_t>(sizes)),
                                                items(std::span<const int64_t>(axes)), settings.other, settings.seed,
                                                (settings.fuse ? 1 : 0) | (settings.exact ? 2 : 0), settings.answers, view(settings.numbers), {read, &source}, &row);
    if (status) {
        error = why(status);
        return {};
    }
    return copiedAs<int32_t>(row);
}

} // namespace nemi::fledge::neural
