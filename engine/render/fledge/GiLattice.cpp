// Calls gi_lattice.fdg for GiUpdateScheduler.h, GiAttention.h, GiWorldDirtyAccumulator.h and GiCpuTraceBudget.h.
#include "engine/render/fledge/LitScene.h"
#include "engine/render/GiAttention.h"
#include "engine/render/GiCpuTraceBudget.h"
#include "engine/render/GiWorldDirtyAccumulator.h"
#include <cmath>
#include <cstddef>

namespace nemi::render {
using namespace lit;

static_assert(sizeof(GiUpdateScheduler::Slot) == sizeof(GiSlot) && offsetof(GiUpdateScheduler::Slot, taken) == offsetof(GiSlot, taken));
static_assert(sizeof(GiUpdateScheduler::Lattice) == sizeof(GiLattice) && offsetof(GiUpdateScheduler::Lattice, ring) == offsetof(GiLattice, turn_x));
static_assert(sizeof(GiDirtyRegion) == sizeof(GiRegion) && offsetof(GiDirtyRegion, bits) == offsetof(GiRegion, reasons));
static_assert(sizeof(GiAttentionSource) == sizeof(GiSource) && offsetof(GiAttentionSource, importance) == offsetof(GiSource, importance));

void GiUpdateScheduler::configure(float3 origin, float spacing, int nx, int ny, int nz) {
    const Lattice next{origin, spacing, {nx, ny, nz}, {0, 0, 0}};
    if (!nemi_fdg_gi_good(value(next))) throw std::invalid_argument("invalid GI probe lattice");
    lattice_ = next;
    slots_.assign(size_t(nx) * size_t(ny) * size_t(nz), Slot{});
    serial_ = 0;
    batches_ = 0;
    invalidateAll(GiDirtyReason::Geometry);
}

size_t GiUpdateScheduler::pending() const { return size_t(nemi_fdg_gi_count(list(slots_)).waiting); }
size_t GiUpdateScheduler::inFlight() const { return size_t(nemi_fdg_gi_count(list(slots_)).taken); }

void GiUpdateScheduler::resetClean() {
    nemi_fdg_gi_clean(list(slots_), serial_);
    serial_ += int64_t(slots_.size());
}

void GiUpdateScheduler::invalidateAll(GiDirtyReason reason) {
    nemi_fdg_gi_mark_all(list(slots_), giDirtyBit(reason), serial_);
    serial_ += int64_t(slots_.size());
}

size_t GiUpdateScheduler::take(const int32_t* ids, size_t count, std::vector<uint32_t>* affected) {
    serial_ += int64_t(count);
    if (affected) affected->insert(affected->end(), ids, ids + count);
    return count;
}

size_t GiUpdateScheduler::invalidate(GiBounds bounds, GiDirtyReason reason, float influenceRadius, std::vector<uint32_t>* affectedIndices) {
    if (!nemi_fdg_gi_good_box(v3(bounds.min), v3(bounds.max), influenceRadius)) throw std::invalid_argument("invalid GI dirty bounds");
    if (!configured()) return 0;
    std::vector<int32_t> ids(slots_.size());
    const int32_t count = nemi_fdg_gi_mark(list(slots_), value(lattice_), v3(bounds.min), v3(bounds.max), influenceRadius, giDirtyBit(reason), serial_, list(ids));
    return take(ids.data(), size_t(count), affectedIndices);
}

size_t GiUpdateScheduler::invalidateRegions(std::vector<GiDirtyRegion>& regions, std::vector<uint32_t>* affectedIndices) {
    if (!configured()) return 0;
    const ThreadMemory memory;
    const auto ids = nemi_fdg_gi_mark_regions(list(slots_), value(lattice_), listAs<fl_arr_GiRegion>(regions), serial_);
    return take(ids.ptr, size_t(ids.len), affectedIndices);
}

std::vector<GiProbeTicket> GiUpdateScheduler::claim(size_t budget, float3 focus, const std::function<float(float3)>& weight) {
    if (!std::isfinite(focus.x) || !std::isfinite(focus.y) || !std::isfinite(focus.z)) throw std::invalid_argument("nonfinite GI focus");
    std::vector<GiProbeTicket> result;
    if (budget == 0 || !configured()) return result;
    const ThreadMemory memory;
    const int32_t many = int32_t(std::min(budget, slots_.size()));
    const bool oldest = (batches_ & 3u) == 3u;
    fl_arr_GiTicket found;
    if (const auto* known = weight.target<GiAttentionWeight>()) {
        found = nemi_fdg_gi_claim_near(list(slots_), value(lattice_), many, v3(focus), oldest, known->floor, listAs<fl_arr_GiSource>(known->sources));
    } else {
        std::vector<float> weights;
        if (weight) {
            weights.resize(slots_.size());
            for (size_t i = 0; i < slots_.size(); ++i)
                if (slots_[i].reasons && !slots_[i].taken) weights[i] = weight(position(uint32_t(i)));
        }
        found = nemi_fdg_gi_claim(list(slots_), value(lattice_), many, v3(focus), oldest, list(weights));
    }
    if (found.len) ++batches_;
    result.reserve(size_t(found.len));
    for (int64_t i = 0; i < found.len; ++i) {
        const GiTicket& t = found.ptr[i];
        result.push_back({uint32_t(t.at), uint64_t(t.revision), uint8_t(t.reasons), back(t.place)});
    }
    return result;
}

bool GiUpdateScheduler::complete(const GiProbeTicket& ticket) {
    return ticket.index < slots_.size() && nemi_fdg_gi_finish(list(slots_), int32_t(ticket.index), int64_t(ticket.revision));
}

bool GiUpdateScheduler::abort(const GiProbeTicket& ticket) { return ticket.index < slots_.size() && nemi_fdg_gi_give_back(list(slots_), int32_t(ticket.index)); }

float3 GiUpdateScheduler::position(uint32_t i) const {
    if (i >= slots_.size()) throw std::out_of_range("GI probe index");
    return back(nemi_fdg_gi_place(value(lattice_), int32_t(i)));
}

std::vector<uint32_t> GiUpdateScheduler::scroll(int dx, int dy, int dz, GiDirtyReason reason) {
    std::vector<uint32_t> fresh;
    if (!configured() || (dx == 0 && dy == 0 && dz == 0)) return fresh;
    const ThreadMemory memory;
    lattice_ = value(nemi_fdg_gi_moved(value(lattice_), dx, dy, dz));
    const auto ids = nemi_fdg_gi_scroll(list(slots_), value(lattice_), dx, dy, dz, giDirtyBit(reason), serial_);
    take(ids.ptr, size_t(ids.len), &fresh);
    return fresh;
}

float GiAttentionWeight::operator()(float3 p) const { return nemi_fdg_gi_weight(v3(p), floor, listAs<fl_arr_GiSource>(sources)); }

std::function<float(float3)> makeGiAttentionWeight(const GiAttentionParams& params, std::vector<GiAttentionSource> units) {
    GiAttentionWeight weight{params.floor, {{params.cameraFocus, params.cameraRadius, params.cameraImportance}}};
    if (params.hasCursor) weight.sources.push_back(params.cursor);
    weight.sources.insert(weight.sources.end(), units.begin(), units.end());
    return weight;
}

void GiWorldDirtyAccumulator::submit(const GiWorldChange& event) {
    const uint8_t bit = giDirtyBit(event.reason);
    bool good = bit == 1 || bit == 2 || bit == 4 || bit == 8;
    if (good && event.hasPrevious) good = nemi_fdg_gi_good_box(v3(event.previous.min), v3(event.previous.max), 0);
    int fault = good ? append(event.current, bit, event.transportRadius) : -2;
    if (fault == -2) throw std::invalid_argument("invalid GI world-change event");
    ++eventCount_;
    if (fault != -3 && event.hasPrevious) fault = append(event.previous, bit, event.transportRadius);
    if (fault == -3) throw std::invalid_argument("GI change extent overflow");
}

int GiWorldDirtyAccumulator::append(GiBounds bounds, uint8_t bit, float radius) {
    // Once all is marked, boxes only add their bits: one place is enough to check them.
    if (regions_.capacity() <= kMaxRegions) regions_.reserve(kMaxRegions + 1);
    const size_t many = regions_.size();
    regions_.emplace_back();
    const int32_t now = nemi_fdg_gi_change(listAs<fl_arr_GiRegion>(regions_), int32_t(many), {v3(bounds.min), v3(bounds.max), bit}, radius);
    if (fullBits_) {
        regions_.resize(many);
        if (now == -2) return -2;
        fullBits_ |= bit;
        return 0;
    }
    if (now == -1) fullBits_ = uint8_t(regions_[0].bits);
    regions_.resize(now < -1 ? many : size_t(std::max(now, 0)));
    return now;
}

GiWorldDirtyAccumulator::Stats GiWorldDirtyAccumulator::flush(GiUpdateScheduler& scheduler, std::vector<uint32_t>* affectedIndices) {
    Stats stats;
    stats.events = eventCount_;
    stats.fullVolume = fullBits_ != 0;
    if (fullBits_ != 0) {
        for (auto reason : {GiDirtyReason::Lighting, GiDirtyReason::Geometry, GiDirtyReason::Material, GiDirtyReason::Environment})
            if (fullBits_ & giDirtyBit(reason)) scheduler.invalidateAll(reason);
        stats.regions = 1;
        stats.probeMarks = scheduler.size();
        if (affectedIndices)
            for (uint32_t i = 0; i < scheduler.size(); ++i) affectedIndices->push_back(i);
    } else {
        stats.regions = regions_.size();
        stats.probeMarks = scheduler.invalidateRegions(regions_, affectedIndices);
    }
    clear();
    return stats;
}

size_t GiCpuTraceBudget::choose(size_t pending) const { return size_t(nemi_fdg_gi_choose(int64_t(pending), targetMs_, costPerProbeMs_, int32_t(maxProbes_))); }

void GiCpuTraceBudget::observe(size_t claimed, double elapsedMilliseconds) { costPerProbeMs_ = nemi_fdg_gi_observe(costPerProbeMs_, int64_t(claimed), elapsedMilliseconds); }
} // namespace nemi::render
