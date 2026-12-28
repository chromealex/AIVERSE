// What C++ code calls of engine/fledge/soft_ground.fdg.
#include "SoftGround.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <numeric>
#include <stdexcept>

namespace nemi::ground {
using fledge::detail::ThreadMemory;
using fledge::detail::items;
using fledge::detail::value;
namespace {
struct Table {
    std::vector<std::string> names;
    std::vector<GroundMaterial> list;
};
const Table& table() {
    static const Table t = [] {
        const ThreadMemory memory;
        Table out;
        out.names = fledge::detail::texts(nemi_fdg_ground_names());
        const auto traits = nemi_fdg_ground_traits();
        static_assert(offsetof(GroundMaterial, packedColour) + sizeof(uint32_t) == offsetof(GroundMaterial, soft) + sizeof(*traits.ptr));
        for (size_t i = 0; i < size_t(traits.len); ++i) {
            GroundMaterial m{};
            std::memcpy(&m.soft, &traits.ptr[i], sizeof(*traits.ptr));
            m.name = out.names[i].c_str();
            out.list.push_back(m);
        }
        return out;
    }();
    return t;
}
fledge::detail::Value traits(const GroundMaterial& m) { return {&m.soft, offsetof(GroundMaterial, packedColour) + sizeof(uint32_t) - offsetof(GroundMaterial, soft)}; }
bool possible(const GroundConfig& c) { return c.size[0] >= 1 && c.size[1] >= 1 && c.size[0] <= 4096 && c.size[1] <= 4096 && size_t(c.size[0]) * size_t(c.size[1]) <= kMaxCells; }
// A field, in the order in which every function takes it. A function that changes it is followed by take().
#define FIELD items(std::span(config_.size)), config_.cell, traits(*material_), items(std::span(height_)), items(std::span(top_)), items(std::span(tile_)), items(std::span(now))
} // namespace

std::span<const GroundMaterial> materials() { return table().list; }
int findMaterial(std::string_view name) {
    const auto& names = table().names;
    const auto at = std::find(names.begin(), names.end(), name);
    return at != names.end() ? int(at - names.begin()) : -1;
}

GroundField::GroundField(const GroundConfig& config) : config_(config) {
    if (!possible(config)) throw std::invalid_argument("soft ground needs 1.." + std::to_string(kMaxCells) + " cells");
    if (!(config.cell >= .01f && config.cell <= 1)) throw std::invalid_argument("cell: 0.01 to 1 m");
    if (!(config.depth >= 0 && config.depth <= kMaxDepth)) throw std::invalid_argument("depth: 0 to 4 m");
    if (findMaterial(config.material) < 0) throw std::invalid_argument("unknown ground '" + config.material + "'");
    height_.assign(size_t(config.size[0]) * size_t(config.size[1]), nemi_fdg_ground_fixed(double(config.depth)));
    top_ = height_;
    tile_.assign(size_t(tiles()[0]) * size_t(tiles()[1]), 1);
    prepare();
}
void GroundField::prepare() {
    material_ = &materials()[size_t(findMaterial(config_.material))];
    const ThreadMemory memory;
    const auto limits = nemi_fdg_ground_limits(traits(*material_), config_.cell);
    straight_ = limits.ptr[0]; corner_ = limits.ptr[1];
}
std::array<int64_t, 7> GroundField::state() const { return {packed_, tick_, version_, busy_[0], busy_[1], busy_[2], busy_[3]}; }
void GroundField::take(const std::array<int64_t, 7>& s) {
    packed_ = s[0]; tick_ = uint32_t(s[1]); version_ = uint32_t(s[2]);
    for (size_t i = 0; i < 4; ++i) busy_[i] = int32_t(s[3 + i]);
}
bool GroundField::restore() {
    if (!possible(config_) || !(config_.cell >= .01f && config_.cell <= 1) || findMaterial(config_.material) < 0) return false;
    const size_t n = size_t(config_.size[0]) * size_t(config_.size[1]);
    if (height_.size() != n || top_.size() != n || tile_.size() != size_t(tiles()[0]) * size_t(tiles()[1])) return false;
    prepare();
    const ThreadMemory memory;
    auto now = state();
    return nemi_fdg_ground_sound(FIELD);
}
void GroundField::heap(float x, float z, float radius, float height) {
    const ThreadMemory memory;
    auto now = state();
    nemi_fdg_ground_heap(FIELD, x, z, radius, height);
    take(now);
}
void GroundField::fall(float height) {
    const ThreadMemory memory;
    auto now = state();
    nemi_fdg_ground_fall(FIELD, height);
    take(now);
}
float GroundField::heightAt(float x, float z) const {
    const ThreadMemory memory;
    auto now = state();
    return nemi_fdg_ground_height(FIELD, x, z);
}
float GroundField::pressed(int x, int z) const {
    if (!inside(x, z)) return 0;
    const size_t i = size_t(x) + size_t(config_.size[0]) * size_t(z);
    return float(top_[i] - height_[i]) / float(kMetre);
}
int64_t GroundField::volume() const { return std::accumulate(height_.begin(), height_.end(), int64_t(0)); }
GroundTrack GroundField::press(const GroundTool& tool) {
    const ThreadMemory memory;
    auto now = state();
    const auto t = nemi_fdg_ground_press(FIELD, value(tool));
    take(now);
    return {t.height, t.sink, t.cells, bool(t.carried)};
}
bool GroundField::step() {
    const ThreadMemory memory;
    auto now = state();
    const bool moves = nemi_fdg_ground_step(FIELD);
    take(now);
    return moves;
}
uint64_t GroundField::checksum() const {
    const ThreadMemory memory;
    auto now = state();
    return nemi_fdg_ground_checksum(FIELD);
}

} // namespace nemi::ground
