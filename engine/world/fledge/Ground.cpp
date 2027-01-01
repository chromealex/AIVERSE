// Which tiles of a large ground are there, how fine they are drawn and how high they are, in Fledge: ground_stream.fdg, sparse_ground.fdg,
// authored_ground.fdg. engine/world/TerraWeaveStreaming.h, TerraWeaveSparseTerrainAuthoring.h, TerraWeaveWorldHeightSource.h.
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveSparseTerrainAuthoring.h"
#include "engine/world/TerraWeaveStreaming.h"
#include "engine/world/TerraWeaveWorldHeightSource.h"

namespace nemi::terraweave {
using namespace fledge::detail;
namespace {
static_assert(sizeof(world::Cell) == sizeof(GroundSquare) && offsetof(world::Cell, z) == offsetof(GroundSquare, z));
static_assert(sizeof(TerraStreamObserver) == sizeof(StreamEye) && offsetof(TerraStreamObserver, priority) == offsetof(StreamEye, rank));
static_assert(sizeof(RectCm) == 4 * sizeof(int64_t));

// A function that Fledge asks. What it throws goes on after the call.
template <class Out, class In, class Fn> struct Asked {
    const Fn& fn;
    std::exception_ptr error{};
    static Out ask(void* user, In x, In z) {
        auto& me = *static_cast<Asked*>(user);
        if (me.error) return Out{};
        try { return me.fn(x, z); } catch (...) { me.error = std::current_exception(); }
        return Out{};
    }
    void after() const { if (error) std::rethrow_exception(error); }
};

StreamRules rules(const TerraStreamingSettings& s) {
    return {.tile = s.tileSizeCm, .reach = s.collisionRadiusCm, .slack = s.hysteresisCm, .most = int32_t(std::min<size_t>(s.maxPinnedTiles, 513)),
            .grass = s.grassRadiusCm, .still = s.grassDeadZoneCm, .snap = s.grassSnapCm};
}
GroundFineness fineness(const SparseTerrainLod& s) {
    const auto n = [](uint32_t v) { return int32_t(std::min(v, 130u)); };
    return {.far1 = s.distancesCm[0], .far2 = s.distancesCm[1], .far3 = s.distancesCm[2], .n0 = n(s.resolutions[0]), .n1 = n(s.resolutions[1]),
            .n2 = n(s.resolutions[2]), .n3 = n(s.resolutions[3]), .probe = n(s.flatProbeResolution)};
}
} // namespace

void validateTerraStreamingSettings(const TerraStreamingSettings& s) {
    if (!nemi_fdg_stream_good(rules(s))) throw std::invalid_argument("TerraWeave streaming settings");
}

TerraStreamingPlan TerraWeaveStreamingPlanner::update(std::span<const TerraStreamObserver> observers) {
    if (observers.size() > 256) throw std::invalid_argument("TerraWeave streaming observer budget");
    const StreamRules r = rules(settings_);
    if (const int32_t fault = nemi_fdg_stream_fault(r, items(observers)))
        throw std::invalid_argument(fault == 1 ? "TerraWeave streaming observer" : "TerraWeave streaming radius covers too many tiles");
    int64_t s[13]{};
    if (grassCentre_) s[5] = 1, s[6] = grassCentre_->first, s[7] = grassCentre_->second;
    TerraStreamingPlan plan;
    {
        const ThreadMemory memory;
        plan.pinnedCells = copiedAs<world::Cell>(nemi_fdg_stream_plan(r, items(observers), items(std::span(pinned_)), items(std::span(s))));
    }
    pinned_ = plan.pinnedCells;
    std::sort(pinned_.begin(), pinned_.end());
    plan.overflowTiles = size_t(s[0]);
    plan.entered = size_t(s[1]), plan.left = size_t(s[2]);
    plan.pinnedChanged = plan.entered || plan.left;
    if (observers.empty()) return plan;
    plan.primaryXCm = s[3], plan.primaryZCm = s[4];
    grassCentre_ = {s[6], s[7]};
    plan.grassMoved = s[8] != 0;
    plan.grassArea = {s[9], s[10], s[11], s[12]};
    plan.grassValid = s[9] < s[11] && s[10] < s[12];
    return plan;
}

void validateSparseTerrainLod(SparseTerrainLod s) {
    switch (nemi_fdg_ground_fineness_fault(fineness(s))) {
    case 1: throw std::invalid_argument("TerraWeave invalid flat terrain probe");
    case 2: throw std::invalid_argument("TerraWeave terrain LODs must nest");
    case 3: throw std::invalid_argument("TerraWeave invalid terrain LOD distance");
    }
}

world::Cell SparseTerrainAuthoring::cellAt(int64_t xCm, int64_t zCm) const {
    int32_t at[2];
    if (!nemi_fdg_ground_tile_at(xCm, zCm, chunkMetres_, items(std::span(at)))) throw std::out_of_range("TerraWeave authored tile outside collision world");
    return {at[0], 0, at[1]};
}

bool SparseTerrainAuthoring::ensure(int64_t xCm, int64_t zCm) {
    const auto cell = cellAt(xCm, zCm);
    const auto at = std::lower_bound(chunks_.begin(), chunks_.end(), cell);
    if (at != chunks_.end() && *at == cell) return false;
    if (chunks_.size() >= kMaxChunks) throw std::length_error("TerraWeave authored terrain chunk budget");
    chunks_.insert(at, cell);
    return true;
}

EarthworkChange SparseTerrainAuthoring::paint(EarthworkBrush brush) {
    if (brush.radiusCm < 1 || brush.radiusCm > 50000) throw std::invalid_argument("TerraWeave sparse brush radius");
    auto next = chunks_;
    {
        const ThreadMemory memory;
        int32_t fault[1]{};
        const auto came = nemi_fdg_ground_touched(items(std::span(chunks_)), brush.centerXcm, brush.centerZcm, brush.radiusCm, chunkMetres_, items(std::span(fault)));
        if (fault[0] == 1) throw std::out_of_range("TerraWeave authored tile outside collision world");
        if (fault[0]) throw std::length_error("TerraWeave authored stroke tile budget");
        for (int64_t i = 0; i < came.len; ++i) next.push_back({came.ptr[i].x, 0, came.ptr[i].z});
    }
    if (next.size() > kMaxChunks) throw std::length_error("TerraWeave authored chunk budget");
    std::sort(next.begin(), next.end());
    auto change = ground_.sculpt(brush);
    chunks_.swap(next);
    invalidateFlatness();
    return change;
}

void SparseTerrainAuthoring::restore(std::span<const world::Cell> cells) {
    if (cells.size() > kMaxChunks) throw std::length_error("TerraWeave restore chunk budget");
    std::vector<world::Cell> next(cells.begin(), cells.end());
    if (!nemi_fdg_ground_in_order(items(std::span(next)), chunkMetres_)) throw std::invalid_argument("TerraWeave invalid/duplicate chunk");
    chunks_.swap(next);
    invalidateFlatness();
}

bool SparseTerrainAuthoring::flat(world::Cell cell, uint32_t probeResolution) const {
    if (probeResolution < 3 || probeResolution > 129) throw std::invalid_argument("TerraWeave flat probe resolution");
    const auto key = std::make_pair(cell, probeResolution);
    if (const auto it = flatCache_.find(key); it != flatCache_.end() && it->second.first == ground_.revision()) return it->second.second;
    const int64_t span = int64_t(chunkMetres_) * 100, step = ground_.spacingCm();
    const int64_t ox = cell.x * span, oz = cell.z * span;
    std::vector<int32_t> dug; // what was changed inside
    const auto& changed = ground_.overrides();
    for (auto it = changed.lower_bound({detail::floorDiv(ox + step - 1, step), std::numeric_limits<int64_t>::min()}); it != changed.end() && it->first.x * step <= ox + span; ++it)
        if (const int64_t z = it->first.z * step; z >= oz && z <= oz + span) dug.push_back(it->second);
    const auto height = [&](int64_t x, int64_t z) { return ground_.sampleHeightCm(x, z); };
    Asked<int32_t, int64_t, decltype(height)> asked{height};
    const bool is = nemi_fdg_ground_flat(cell.x, cell.z, chunkMetres_, int32_t(probeResolution), items(std::span(dug)), {asked.ask, &asked});
    asked.after();
    flatCache_[key] = {ground_.revision(), is};
    return is;
}

std::vector<SparseTerrainView> SparseTerrainAuthoring::view(int64_t camXcm, int64_t camZcm, SparseTerrainLod s, int64_t maxDistanceCm) const {
    validateSparseTerrainLod(s);
    if (maxDistanceCm < 0 || maxDistanceCm > kWorldLimitCm) throw std::invalid_argument("TerraWeave invalid view streaming radius");
    if (camXcm <= -kWorldLimitCm || camXcm >= kWorldLimitCm || camZcm <= -kWorldLimitCm || camZcm >= kWorldLimitCm)
        throw std::out_of_range("TerraWeave camera outside world");
    const auto known = [&](int32_t x, int32_t z) { return flat({x, 0, z}, s.flatProbeResolution); };
    Asked<bool, int32_t, decltype(known)> asked{known};
    const ThreadMemory memory;
    const auto found = nemi_fdg_ground_views(items(std::span(chunks_)), camXcm, camZcm, chunkMetres_, fineness(s), maxDistanceCm, {asked.ask, &asked});
    asked.after();
    std::vector<SparseTerrainView> out;
    out.reserve(size_t(found.len));
    for (int64_t i = 0; i < found.len; ++i) {
        const GroundView& v = found.ptr[i];
        out.push_back({{v.x, 0, v.z}, uint32_t(v.corners), uint8_t(v.tier), v.flat != 0,
                       {uint32_t(v.west), uint32_t(v.east), uint32_t(v.north), uint32_t(v.south)}});
    }
    return out;
}

// The height at a place in units of 1/`unit` centimetres.
std::optional<int32_t> AuthoredWorldHeightSnapshot::at(int64_t x, int64_t z, int64_t unit) const {
    const int64_t side = cellSizeCm_ * unit, cx = detail::floorDiv(x, side), cz = detail::floorDiv(z, side);
    const auto it = tiles_.find(world::Cell{int32_t(cx), 0, int32_t(cz)});
    if (it == tiles_.end()) return std::nullopt;
    return nemi_fdg_authored_height(items(std::span(it->second.heightsCm)), int32_t(it->second.resolution), x - cx * side, z - cz * side, side, unit == 1 ? side : unit);
}

std::optional<int32_t> AuthoredWorldHeightSnapshot::sample(int64_t xCm, int64_t zCm) const {
    if (xCm < -kWorldLimitCm || xCm > kWorldLimitCm || zCm < -kWorldLimitCm || zCm > kWorldLimitCm)
        throw std::out_of_range("TerraWeave authored terrain world extent");
    return at(xCm, zCm, 1);
}

std::optional<int32_t> AuthoredWorldHeightSnapshot::sampleQ16(int64_t xQ16cm, int64_t zQ16cm) const {
    constexpr int64_t scale = 65536, limit = kWorldLimitCm * scale;
    if (xQ16cm < -limit || xQ16cm > limit || zQ16cm < -limit || zQ16cm > limit) throw std::out_of_range("TerraWeave authored Q16 terrain extent");
    // Whole centimetres keep the rounding of sample().
    if (xQ16cm % scale == 0 && zQ16cm % scale == 0) return at(xQ16cm / scale, zQ16cm / scale, 1);
    return at(xQ16cm, zQ16cm, scale);
}

std::optional<std::pair<int32_t, int32_t>> AuthoredWorldHeightSnapshot::continuousSlopeQ16(int64_t xQ16cm, int64_t zQ16cm, int64_t radiusCm, int32_t toleranceCm) const {
    const auto height = [&](int64_t x, int64_t z) {
        const auto h = sampleQ16(x, z);
        return h ? int64_t(*h) : -std::numeric_limits<int64_t>::max();
    };
    Asked<int64_t, int64_t, decltype(height)> asked{height};
    int32_t out[2];
    const bool known = nemi_fdg_authored_slope(xQ16cm, zQ16cm, cellSizeCm_, radiusCm, toleranceCm, {asked.ask, &asked}, items(std::span(out)));
    asked.after();
    if (!known) return std::nullopt;
    return std::pair{out[0], out[1]};
}

bool AuthoredWorldHeightSnapshot::coversRect(int64_t x0, int64_t z0, int64_t x1, int64_t z1) const {
    if (x0 >= x1 || z0 >= z1 || x0 < -kWorldLimitCm || z0 < -kWorldLimitCm || x1 > kWorldLimitCm || z1 > kWorldLimitCm) return false;
    const int64_t left = detail::floorDiv(x0, cellSizeCm_), right = detail::floorDiv(x1 - 1, cellSizeCm_);
    const int64_t top = detail::floorDiv(z0, cellSizeCm_), bottom = detail::floorDiv(z1 - 1, cellSizeCm_);
    if ((right - left + 1) * (bottom - top + 1) > 4096) return false;
    for (int64_t z = top; z <= bottom; ++z)
        for (int64_t x = left; x <= right; ++x)
            if (!tiles_.contains(world::Cell{int32_t(x), 0, int32_t(z)})) return false;
    return true;
}

bool AuthoredWorldHeightSnapshot::coveredRectsIn(RectCm area, std::vector<RectCm>& out, size_t maxRects) const {
    out.clear();
    if (area.minX >= area.maxX || area.minZ >= area.maxZ || area.minX < -kWorldLimitCm || area.maxX > kWorldLimitCm || area.minZ < -kWorldLimitCm ||
        area.maxZ > kWorldLimitCm || maxRects > 4096)
        return false;
    std::vector<int32_t> at;
    at.reserve(2 * tiles_.size());
    for (const auto& [cell, tile] : tiles_) at.push_back(cell.x), at.push_back(cell.z);
    const ThreadMemory memory;
    int32_t good[1]{};
    const auto found = nemi_fdg_authored_covered(items(std::span(at)), cellSizeCm_, area.minX, area.minZ, area.maxX, area.maxZ, int64_t(maxRects), items(std::span(good)));
    out.resize(size_t(found.len) / 4);
    if (!out.empty()) std::memcpy(static_cast<void*>(out.data()), found.ptr, out.size() * sizeof(RectCm));
    return good[0] != 0;
}
} // namespace nemi::terraweave
