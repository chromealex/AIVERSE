#include "Volume.h"
#include "Call.h"

namespace nemi::fledge::volume {
using detail::ThreadMemory;
using detail::copiedAs;
using detail::items;
using detail::value;

namespace {
std::span<const Layer> layers(const Block& b) { return b.layers; }
} // namespace

std::string problem(const Block& b) {
    const ThreadMemory memory;
    return detail::text(nemi_fdg_volume_problem(value(b.lattice), items(layers(b)), items(b.start)));
}
std::vector<Point> points(const Block& b) {
    const ThreadMemory memory;
    const auto numbers = copiedAs<float>(nemi_fdg_volume_points(value(b.lattice), items(layers(b)), items(b.start)));
    std::vector<Point> out(numbers.size() * sizeof(float) / sizeof(Point));
    if (!out.empty()) std::memcpy(out.data(), numbers.data(), numbers.size() * sizeof(float));
    return out;
}
std::vector<Rule> rules(const Block& b) {
    const ThreadMemory memory;
    return copiedAs<Rule>(nemi_fdg_volume_rules(value(b.lattice), items(layers(b)), items(b.start)));
}
std::vector<uint32_t> groups(const Block& b) {
    const ThreadMemory memory;
    return copiedAs<uint32_t>(nemi_fdg_volume_groups(value(b.lattice), items(layers(b)), items(b.start)));
}
std::vector<uint32_t> solids(const Block& b) {
    const ThreadMemory memory;
    return copiedAs<uint32_t>(nemi_fdg_volume_solids(value(b.lattice), items(layers(b)), items(b.start)));
}
Control control(const Block& b) {
    const ThreadMemory memory;
    const auto c = nemi_fdg_volume_control(value(b.lattice), items(layers(b)), items(b.start));
    Control out;
    static_assert(sizeof out == sizeof c);
    std::memcpy(&out, &c, sizeof out);
    return out;
}
std::vector<Sample> run(const Block& b, std::span<const float> spheres) {
    const ThreadMemory memory;
    return copiedAs<Sample>(nemi_fdg_volume_run(value(b.lattice), items(layers(b)), items(b.start), items(spheres)));
}
std::vector<Frame> frames(const Block& b, std::span<const Sample> samples) {
    const ThreadMemory memory;
    return copiedAs<Frame>(nemi_fdg_volume_frames(value(b.lattice), items(layers(b)), items(b.start), items(samples)));
}
} // namespace nemi::fledge::volume
