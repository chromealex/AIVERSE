// What C++ code calls of engine/fledge/soft_body.fdg.
#include "SoftBody.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <stdexcept>

namespace nemi::ground {
using fledge::detail::ThreadMemory;
using fledge::detail::items;
using fledge::detail::value;
namespace {
struct Table {
    std::vector<std::string> names;
    std::vector<SoftMaterial> list;
};
const Table& table() {
    static const Table t = [] {
        const ThreadMemory memory;
        Table out;
        out.names = fledge::detail::texts(nemi_fdg_soft_names());
        const auto traits = nemi_fdg_soft_traits();
        static_assert(offsetof(SoftMaterial, colour) + sizeof(uint32_t) == offsetof(SoftMaterial, density) + sizeof(*traits.ptr));
        for (size_t i = 0; i < size_t(traits.len); ++i) {
            SoftMaterial m{};
            std::memcpy(&m.density, &traits.ptr[i], sizeof(*traits.ptr));
            m.name = out.names[i].c_str();
            out.list.push_back(m);
        }
        return out;
    }();
    return t;
}
// SoftBodyConfig without the name of the material.
struct Numbers { std::array<float, 3> at, size; std::array<int, 3> cells; std::array<float, 3> speed; };
Numbers given(const SoftBodyConfig& c) { return {c.at, c.size, c.cells, c.speed}; }
fledge::detail::Value traits(const SoftMaterial& m) { return {&m.density, offsetof(SoftMaterial, colour) + sizeof(uint32_t) - offsetof(SoftMaterial, density)}; }
fledge::detail::Value traits(const GroundMaterial& m) { return {&m.soft, offsetof(GroundMaterial, packedColour) + sizeof(uint32_t) - offsetof(GroundMaterial, soft)}; }
} // namespace

std::span<const SoftMaterial> softMaterials() { return table().list; }
int findSoftMaterial(std::string_view name) {
    const auto& names = table().names;
    const auto at = std::find(names.begin(), names.end(), name);
    return at != names.end() ? int(at - names.begin()) : -1;
}

SoftBody::SoftBody(const SoftBodyConfig& config) : config_(config) {
    if (!restore()) throw std::invalid_argument("soft body: 1..16 cells, sides of 0.02..20 m, at most 500 m away, a known material");
}
bool SoftBody::restore() {
    const int material = findSoftMaterial(config_.material);
    const ThreadMemory memory;
    const Numbers numbers = given(config_);
    if (material < 0 || !nemi_fdg_soft_possible(value(numbers))) return false;
    material_ = &softMaterials()[size_t(material)];
    const size_t n = size_t(config_.cells[0] + 1) * size_t(config_.cells[1] + 1) * size_t(config_.cells[2] + 1);
    point_.assign(n, {}); speed_.assign(n, {}); carried_.assign(n, 0);
    link_ = fledge::detail::copiedAs<Link>(nemi_fdg_soft_build(value(numbers), items(std::span(point_)), items(std::span(speed_))));
    return true;
}
float SoftBody::step(float seconds, GroundField* ground, std::span<const SoftPress> presses) {
    if (!(seconds > 0)) return 0;
    const ThreadMemory memory;
    std::array<int64_t, 1> weight{};
    std::array<int64_t, 7> state = ground ? ground->state() : std::array<int64_t, 7>{};
    std::array<int, 2> size{};
    std::span<int32_t> height, top;
    std::span<uint32_t> tiles;
    if (ground) { size = ground->config_.size; height = ground->height_; top = ground->top_; tiles = ground->tile_; }
    const Numbers numbers = given(config_);
    const float push = nemi_fdg_soft_step(value(numbers), traits(*material_), items(std::span(point_)), items(std::span(speed_)),
        items(std::span(link_)), items(std::span(carried_)), seconds, items(presses), items(std::span(weight)), items(std::span(size)), ground ? ground->config_.cell : 1.f,
        traits(ground ? ground->material() : materials()[0]), items(height), items(top), items(tiles), items(std::span(state)));
    if (ground) ground->take(state);
    onGround_ = weight[0];
    ++version_;
    return push;
}
std::array<float, 3> SoftBody::centre() const {
    std::array<int64_t, 3> s{};
    for (const auto& p : point_) for (size_t i = 0; i < 3; ++i) s[i] += p[i];
    std::array<float, 3> r;
    for (size_t i = 0; i < 3; ++i) r[i] = float(double(s[i]) / double(point_.size()) / kUnit);
    return r;
}
std::array<float, 3> SoftBody::extent() const {
    std::array<float, 3> r;
    for (size_t i = 0; i < 3; ++i) {
        const auto [low, high] = std::minmax_element(point_.begin(), point_.end(), [&](const Point& a, const Point& b) { return a[i] < b[i]; });
        r[i] = float((*high)[i] - (*low)[i]) / kUnit;
    }
    return r;
}
float SoftBody::dent() const { const ThreadMemory memory; return nemi_fdg_soft_dent(items(std::span(link_))); }
uint64_t SoftBody::checksum() const {
    const ThreadMemory memory;
    return nemi_fdg_soft_checksum(items(std::span(point_)), items(std::span(speed_)), items(std::span(link_)));
}

} // namespace nemi::ground
