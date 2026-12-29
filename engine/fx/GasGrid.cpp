// The gas of SpectraVolumeGrid.h over gas_box.fdg.
#include "engine/fledge/generated/nemi_fdg.h"
#include "engine/fx/SpectraVolumeGrid.h"

namespace nemi::spectra::volume {
namespace {

// Rows of numbers in place: Config and Source are the tables of volume_records.fdg, Cell the six numbers of gas_box.fdg.
static_assert(sizeof(Cell) == 6 * 4 && sizeof(Source) == 12 * 4 && sizeof(Config) == 23 * 4 && sizeof(Material) == 14 * 4);

template<class T> fl_arr_f32 numbers(const T& row) {
    return {reinterpret_cast<float*>(const_cast<T*>(&row)), int64_t(sizeof(T) / 4)};
}

template<class T> fl_arr_f32 numbers(const std::vector<T>& rows) {
    return {reinterpret_cast<float*>(const_cast<T*>(rows.data())), int64_t(rows.size() * sizeof(T) / 4)};
}

fl_arr_u8 bytes(const std::vector<uint8_t>& v) { return {const_cast<uint8_t*>(v.data()), int64_t(v.size())}; }

} // namespace

Source Source::atTick(uint64_t tick) const {
    Source now = *this;
    if (flickerHz != 0) nemi_fdg_gas_flicker(numbers(now), int64_t(tick));
    return now;
}

bool GasGrid::init(const Config& config) {
    if (!config.valid()) return false;
    GasGrid next;
    next.cfg_ = config;
    const size_t count = size_t(config.dimension) * config.dimension * config.dimension;
    next.cells_.resize(count);
    next.scratch_.resize(count);
    next.solid_.resize(count);
    next.room_.resize(size_t(nemi_fdg_gas_room(int32_t(config.dimension))));
    *this = std::move(next);
    return true;
}

bool GasGrid::setSources(const std::vector<Source>& sources) {
    if (!ready() || sources.size() > kMaxSources) return false;
    for (const auto& s : sources)
        if (!s.valid()) return false;
    sources_ = sources;
    return true;
}

bool GasGrid::setWind(float3 acceleration) {
    if (!ready() || !bounded(acceleration, 100)) return false;
    cfg_.wind = acceleration;
    return true;
}

bool GasGrid::setGravity(float3 gravity) {
    if (!ready() || !bounded(gravity, 100)) return false;
    cfg_.gravity = gravity;
    return true;
}

bool GasGrid::setObstacle(const fx::StaticSdfVolume& sdf) {
    if (!ready() || !sdf.valid()) return false;
    const uint32_t n = cfg_.dimension;
    size_t i = 0;
    for (uint32_t z = 0; z < n; ++z)
        for (uint32_t y = 0; y < n; ++y)
            for (uint32_t x = 0; x < n; ++x, ++i) {
                const float3 center = cfg_.origin + float3{float(x) + .5f, float(y) + .5f, float(z) + .5f} * cfg_.cellSize;
                float distance = 0;
                float3 slope{};
                solid_[i] = sdf.dimension && sdf.sample(center, distance, slope) && distance <= 0;
                if (solid_[i]) cells_[i] = {};
            }
    return true;
}

void GasGrid::clear() {
    std::fill(cells_.begin(), cells_.end(), Cell{});
    tick_ = 0;
}

bool GasGrid::inject(const Source& source, float seconds) {
    if (!ready() || !source.valid() || !between(seconds, 0, 1)) return false;
    nemi_fdg_gas_inject(numbers(cfg_), int32_t(cfg_.dimension), numbers(cells_), bytes(solid_), numbers(source), seconds);
    return true;
}

bool GasGrid::step() {
    if (!ready()) return false;
    nemi_fdg_gas_step(numbers(cfg_), int32_t(cfg_.dimension), int32_t(cfg_.pressureIterations), numbers(cells_), numbers(scratch_), bytes(solid_),
                      numbers(room_), numbers(sources_), int64_t(tick_));
    cells_.swap(scratch_);
    ++tick_;
    return true;
}

bool GasGrid::sample(float3 p, Cell& out) const {
    Cell c;
    if (!ready() || !finite(p) || !nemi_fdg_gas_at(numbers(cfg_), int32_t(cfg_.dimension), numbers(cells_), p.x, p.y, p.z, numbers(c))) return false;
    out = c;
    return true;
}

Stats GasGrid::stats() const {
    double all[5]{};
    nemi_fdg_gas_sum(numbers(cells_), bytes(solid_), {all, 5});
    return {tick_, cells_.size(), size_t(all[4]), all[0], all[1], all[2], float(all[3])};
}

bool GasGrid::march(float3 eye, float3 direction, float opaqueDistance, const Material& material, RayResult& out, uint32_t maxSteps) const {
    if (!ready() || !bounded(eye, 1e7f) || !bounded(direction, 1e6f) || !between(opaqueDistance, 0, 1e7f) || !material.valid() || !maxSteps ||
        maxSteps > 256 || render::length(direction) < 1e-8f)
        return false;
    const std::array<float, 7> ray{eye.x, eye.y, eye.z, direction.x, direction.y, direction.z, opaqueDistance};
    std::array<float, 4> seen{};
    out.steps = uint32_t(nemi_fdg_gas_march(numbers(cfg_), int32_t(cfg_.dimension), numbers(cells_), numbers(material), numbers(ray), int64_t(tick_),
                                            int32_t(maxSteps), numbers(seen)));
    out.radiance = {seen[0], seen[1], seen[2]};
    out.alpha = seen[3];
    return true;
}

} // namespace nemi::spectra::volume
