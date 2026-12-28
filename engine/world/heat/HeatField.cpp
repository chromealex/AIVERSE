// What C++ code calls of engine/fledge/heat.fdg.
#include "HeatField.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <stdexcept>
#include <string>

namespace nemi::heat {
using fledge::detail::ThreadMemory;
using fledge::detail::items;
using fledge::detail::value;
namespace {
struct Table {
    std::vector<std::string> names;
    std::vector<HeatMaterial> list;
};
const Table& table() {
    static const Table t = [] {
        const ThreadMemory memory;
        Table out;
        out.names = fledge::detail::texts(nemi_fdg_heat_names());
        const auto traits = nemi_fdg_heat_traits();
        static_assert(offsetof(HeatMaterial, liquidColour) + sizeof(uint32_t) == offsetof(HeatMaterial, capacity) + sizeof(*traits.ptr));
        for (size_t i = 0; i < size_t(traits.len); ++i) {
            HeatMaterial m{};
            std::memcpy(&m.capacity, &traits.ptr[i], sizeof(*traits.ptr));
            m.name = out.names[i].c_str();
            out.list.push_back(m);
        }
        return out;
    }();
    return t;
}
void check(const HeatConfig& c) {
    const ThreadMemory memory;
    if (const std::string why = fledge::detail::text(nemi_fdg_heat_problem(value(c))); !why.empty()) throw std::invalid_argument(why);
}
// The arrays of a field, in the order in which every function takes them.
#define FIELD value(config_), items(std::span(laws_)), items(std::span(matter_)), items(std::span(was_)), items(std::span(energy_)), items(std::span(airT_)), items(std::span(airG_))
} // namespace

std::span<const HeatMaterial> materials() { return table().list; }
int findMaterial(std::string_view name) {
    const auto& names = table().names;
    const auto at = std::find(names.begin(), names.end(), name);
    return at != names.end() ? int(at - names.begin()) : name == "water" ? 0 : -1;       // liquid ice: give it more than 273 K
}

HeatField::HeatField(const HeatConfig& c) : config_(c) {
    check(c);
    const size_t n = size_t(c.size[0]) * size_t(c.size[1]) * size_t(c.size[2]);
    matter_.assign(n, 0); was_.assign(n, 0); energy_.assign(n, 0);
    rates();
    calm();
}
void HeatField::rates() {
    const ThreadMemory memory;
    std::array<int32_t, 2> out{};                             // passes, flow of still air
    laws_ = fledge::detail::copiedAs<HeatLaw>(nemi_fdg_heat_rates(value(config_), int32_t(used_), items(std::span(out))));
    passes_ = out[0]; stillFlow_ = out[1];
}
bool HeatField::restore() {
    try { check(config_); } catch (const std::invalid_argument&) { return false; }
    const size_t n = size_t(config_.size[0]) * size_t(config_.size[1]) * size_t(config_.size[2]);
    if (matter_.size() != n || was_.size() != n || energy_.size() != n) return false;
    const ThreadMemory memory;
    if (!nemi_fdg_heat_sound(items(std::span(matter_)), items(std::span(energy_)))) return false;
    rates();
    calm();
    return true;
}
void HeatField::fill(std::array<int, 3> from, std::array<int, 3> to, uint8_t m, float kelvin) {
    if (m && !(used_ >> (m - 1) & 1)) { used_ |= 1u << (m - 1); if (const int before = passes_; rates(), passes_ != before) calm(); }
    const ThreadMemory memory;
    nemi_fdg_heat_fill(FIELD, items(std::span(from)), items(std::span(to)), m, kelvin);
    version_ += uint32_t((to[0] - from[0]) * (to[1] - from[1]) * (to[2] - from[2]));
}
void HeatField::set(int x, int y, int z, uint8_t m, float kelvin) {
    if (inside(x, y, z) && m <= materials().size()) fill({x, y, z}, {x + 1, y + 1, z + 1}, m, kelvin);
}
bool HeatField::box(std::array<int, 3> from, std::array<int, 3> size, std::string_view material, float kelvin) {
    const int m = material == "air" ? -1 : findMaterial(material);
    if (m < 0 && material != "air") return false;
    std::array<int, 3> to;
    for (size_t a = 0; a < 3; ++a) {
        to[a] = int(std::min<int64_t>(config_.size[a], int64_t(from[a]) + size[a]));
        from[a] = std::max(0, from[a]);
        if (from[a] >= to[a]) return true;
    }
    fill(from, to, uint8_t(m + 1), kelvin);
    return true;
}
void HeatField::calm() {
    airT_.assign(matter_.size(), outsideTemperature());
    airG_.assign(matter_.size(), stillFlow_);
}
void HeatField::setAmbient(float k) { config_.ambient = std::clamp(k, 0.f, 4000.f); calm(); }
void HeatField::air(const HeatAir& a) { const ThreadMemory memory; nemi_fdg_heat_blow(FIELD, stillFlow_, a.at[0], a.at[1], a.at[2], a.radius, a.kelvin, a.wind); }
float HeatField::kelvin(int x, int y, int z) const {
    if (!inside(x, y, z)) return config_.ambient;
    const ThreadMemory memory;
    const size_t i = index(x, y, z);
    return float(nemi_fdg_heat_temperature(value(laws_[matter_[i]]), matter_[i], energy_[i], airT_[i])) / kKelvin;
}
std::vector<int32_t> HeatField::temperatures() const {
    const ThreadMemory memory;
    std::vector<int32_t> out(cells());
    nemi_fdg_heat_temperatures(FIELD, items(std::span(out)));
    return out;
}
float HeatField::melted(size_t i) const {
    if (!matter_[i]) return 0;
    const HeatLaw& l = laws_[matter_[i]];
    if (l.meltTo <= l.meltFrom) return energy_[i] >= l.meltTo ? 1.f : 0.f;
    return std::clamp(float(energy_[i] - l.meltFrom) / float(l.meltTo - l.meltFrom), 0.f, 1.f);
}
int64_t HeatField::energy() const { int64_t e = 0; for (int32_t v : energy_) e += v; return e; }
void HeatField::takeEnergies(std::span<const int32_t> e) { if (e.size() == energy_.size()) std::copy(e.begin(), e.end(), energy_.begin()); }
uint64_t HeatField::checksum() const { const ThreadMemory memory; return nemi_fdg_heat_checksum(items(std::span(matter_)), items(std::span(energy_))); }

void HeatField::conduct() {
    // Work arrays that stay from call to call: taking so much from the system each time cost a quarter of the work.
    thread_local std::vector<int32_t> temperature, flow;
    const size_t cells = size_t(config_.size[0] + 2) * size_t(config_.size[1] + 2) * size_t(config_.size[2] + 2);
    if (temperature.size() < cells) { temperature.resize(cells); flow.resize(cells); }
    const ThreadMemory memory;
    nemi_fdg_heat_conduct(FIELD, passes_, stillFlow_, items(std::span(temperature)), items(std::span(flow)));
}
HeatReport HeatField::settle() {
    const ThreadMemory memory;
    HeatReport r;
    nemi_fdg_heat_settle(FIELD, tick_++, items(std::span(reinterpret_cast<int32_t*>(&r), sizeof r / sizeof(int32_t))));
    if (r != HeatReport{}) ++version_;
    return r;
}
HeatReport HeatField::step() { conduct(); return settle(); }

} // namespace nemi::heat
