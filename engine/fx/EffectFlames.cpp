// Fields of fire and smoke over engine/fledge/flame_*.fdg and ray_plans.fdg. Fledge reads and writes the structs in place.
#include "engine/fledge/Call.h"
#include "engine/fledge/generated/nemi_fdg.h"
#include "engine/fx/SpectraFunctionalBatch.h"
#include <cstddef>

namespace nemi::spectra::functional {
namespace {

using fledge::detail::SmallMemory;

template<class T> fl_arr_f32 numbers(const T* first, size_t count) {
    static_assert(std::is_trivially_copyable_v<T> && sizeof(T) % 4 == 0 && alignof(T) == 4);
    return {reinterpret_cast<float*>(const_cast<T*>(first)), int64_t(count * sizeof(T) / 4)};
}
template<class T> fl_arr_f32 numbers(const T& row) { return numbers(&row, 1); }
template<class T> fl_arr_u32 whole(const T* first, size_t count) { return {reinterpret_cast<uint32_t*>(const_cast<T*>(first)), int64_t(count * sizeof(T) / 4)}; }
template<class T> fl_arr_u32 whole(const T& row) { return whole(&row, 1); }
template<class T> fl_arr_vec4 fours(const T* first, size_t count) {
    static_assert(std::is_trivially_copyable_v<T> && sizeof(T) % 16 == 0 && alignof(T) == 4);
    return {reinterpret_cast<vec4*>(const_cast<T*>(first)), int64_t(count * sizeof(T) / 16)};
}
fl_arr_f32 numbers(const render::mat4& m) { return {const_cast<float*>(m.m), 16}; }

// The five rows before the parts and the parts are one array.
static_assert(offsetof(GpuProgram, parts) == 5 * 16 && offsetof(BatchPacket, lo) == offsetof(BatchPacket, count) + 16);
constexpr size_t kProgramRows = 5 + 8 * kMaxParts;
fl_arr_vec4 rowsOf(const GpuProgram& p) { return {reinterpret_cast<vec4*>(const_cast<render::float4*>(&p.head)), int64_t(kProgramRows)}; }

bool pack(const Definition& d, float seconds, float level, GpuProgram& out, fl_arr_u32 kept, fl_arr_vec4 more) {
    float about[9];
    uint32_t counts[3];
    const SmallMemory memory;
    const bool ok = nemi_fdg_flame_pack(numbers(d), whole(d), seconds, level, false, rowsOf(out), fours(out.masks.data(), out.masks.size()), kept, more,
                                        {about, 9}, {counts, 3});
    out.lo = {about[0], about[1], about[2]};
    out.hi = {about[3], about[4], about[5]};
    out.minFeature = about[6];
    out.time = about[7];
    out.globalStrength = about[8];
    out.count = ok ? counts[0] : 0;
    out.maskCount = counts[1];
    out.globalMaskBits = counts[2];
    out.detailLevel = level;
    return ok;
}

// A ray as Fledge takes it, or false.
bool rayOf(float3 eye, float3 direction, float from, float to, std::array<float, 8>& ray) {
    if (!volume::bounded(eye, 1e7f) || !volume::bounded(direction, 1e6f) || !volume::between(from, 0, 1e6f) || !volume::between(to, from, 1e6f) ||
        render::length(direction) < 1e-8f)
        return false;
    const float3 way = render::normalize(direction);
    ray = {eye.x, eye.y, eye.z, way.x, way.y, way.z, from, to};
    return true;
}

volume::RayResult seen(const float* to, int32_t steps) { return {{to[0], to[1], to[2]}, to[3], uint32_t(steps)}; }

} // namespace

bool compileGpuProgram(const Definition& definition, float seconds, float level, GpuProgram& out) {
    if (volume::between(seconds, 0, kMaxTime) && volume::between(level, 0, 3) && definition.valid()) return pack(definition, seconds, level, out, {}, {});
    out.count = 0;
    return false;
}

bool buildSpatialIndex(const GpuProgram& program, SpatialIndex& out) {
    const SmallMemory memory;
    const int32_t parts = nemi_fdg_flame_cells(rowsOf(program), 5, int32_t(program.count), fours(out.rows.data(), out.rows.size()), 0);
    out.parts = std::abs(parts);
    out.worthwhile = parts > 0;
    return out.parts > 0;
}

bool planRay(const GpuProgram& program, float3 eye, float3 direction, float nearDistance, float farDistance, unsigned steps, float hotWeight, bool exact,
             RayPlan& out) {
    std::array<float, 8> ray;
    if (!rayOf(eye, direction, nearDistance, farDistance, ray) || !steps || steps > 256 || !volume::between(hotWeight, 1, exact ? 16.f : 8.f)) return false;
    static_assert(offsetof(GpuProgram, hi) == offsetof(GpuProgram, lo) + 12 && sizeof(RaySegment) == 16);
    const SmallMemory memory;
    const int32_t count = nemi_fdg_flame_ray_plan(rowsOf(program), {ray.data(), 8}, numbers(&program.lo, 2), int32_t(steps), hotWeight, exact,
                                                  fours(out.segments.data(), out.segments.size()), {&out.occupiedLength, 1});
    out.count = size_t(std::abs(count));
    out.fallback = count < 0;
    return true;
}

bool Field::compile(const Definition& definition, bool indexed) {
    if (!definition.valid()) return false;
    definition_ = definition;
    indexed_ = indexed;
    seconds_ = -1;
    return ready_ = true;
}

void Field::at(float seconds) const {
    if (seconds == seconds_) return;
    std::array<uint32_t, kMaxParts> kept;
    more_.resize(kMaxParts);
    pack(definition_, seconds, 3, program_, whole(kept.data(), kept.size()), fours(more_.data(), more_.size()));
    const auto* first = &program_.head;
    rows_.assign(first, first + 5 + 8 * program_.count);
    rows_[0].x = float(program_.count);
    SpatialIndex index;
    if (indexed_ && buildSpatialIndex(program_, index)) {
        rows_[0].z += 131072;
        rows_.insert(rows_.end(), index.rows.begin(), index.rows.end());
    }
    seconds_ = seconds;
}

bool Field::sample(float3 world, float seconds, float level, Sample& out, Detail how) const {
    if (!ready_ || !volume::bounded(world, 1e7f) || !volume::between(seconds, 0, kMaxTime) || !volume::between(level, 0, 3)) return false;
    at(seconds);
    static_assert(sizeof(Sample) == 9 * 4);
    const SmallMemory memory;
    nemi_fdg_flame_look(fours(rows_.data(), rows_.size()), fours(program_.masks.data(), kMaxMasks), fours(more_.data(), more_.size()), how == Detail::Filtered,
                        world.x, world.y, world.z, level, numbers(out));
    return true;
}

bool Field::march(float3 eye, float3 direction, float nearDistance, float farDistance, float seconds, float level, uint32_t steps, float extinction,
                  volume::RayResult& out, const Lighting& light, Detail how) const {
    std::array<float, 8> ray;
    if (!ready_ || !light.valid() || !rayOf(eye, direction, nearDistance, farDistance, ray) || !volume::between(seconds, 0, kMaxTime) ||
        !volume::between(level, 0, 3) || !steps || steps > 256 || !volume::between(extinction, 0, 100))
        return false;
    at(seconds);
    float to[4];
    const SmallMemory memory;
    const int32_t taken = nemi_fdg_flame_march(fours(rows_.data(), rows_.size()), fours(program_.masks.data(), kMaxMasks), false, 1, level,
                                               how == Detail::Filtered, numbers(light), int32_t(light.shadowSteps), {ray.data(), 8}, int32_t(steps), extinction,
                                               {to, 4});
    out = seen(to, taken);
    return true;
}

bool Field::march(const RayPlan& plan, float3 eye, float3 direction, float seconds, float level, float extinction, volume::RayResult& out, const Lighting& light,
                  Detail how) const {
    float all = 0, last = 0;
    if (plan.count > plan.segments.size()) return false;
    for (size_t i = 0; i < plan.count; ++i) {
        const auto& s = plan.segments[i];
        if (!(s.lo >= last && s.hi > s.lo && s.steps >= 1 && s.steps <= 256 && (all += s.steps) <= 256)) return false;
        last = s.hi;
    }
    volume::RayResult result, one;
    if (!march(eye, direction, 0, 0, seconds, level, 1, extinction, one, light, how)) return false;
    float left = 1;
    for (size_t i = 0; i < plan.count && left > 1e-4f; ++i) {
        const auto& s = plan.segments[i];
        if (!march(eye, direction, s.lo, s.hi, seconds, level, uint32_t(s.steps), extinction, one, light, how)) return false;
        result.radiance = result.radiance + one.radiance * left;
        left *= 1 - one.alpha;
        result.steps += one.steps;
    }
    result.alpha = 1 - left;
    out = result;
    return true;
}

bool ScreenQualityPolicy::valid() const { return nemi_fdg_flame_policy_fits(numbers(*this), whole(*this)); }

float projectedVolumePixels(float3 lo, float3 hi, const render::mat4& viewProjection, uint32_t width, uint32_t height, float3 relativeOrigin) {
    const float3 box[] = {lo - relativeOrigin, hi - relativeOrigin};
    return nemi_fdg_flame_pixels(numbers(box, 2), numbers(viewProjection), int32_t(width), int32_t(height));
}

bool chooseScreenQuality(const ScreenQualityPolicy& policy, float pixels, uint32_t tier, uint32_t steps, uint32_t shadows, ScreenQualityState previous,
                         ScreenQualityDecision& out) {
    if (!(pixels >= 0 && std::isfinite(pixels)) || tier > 3 || !steps || steps > 128 || shadows > 8) return false;
    const float detail = nemi_fdg_flame_choose(numbers(policy), whole(policy), pixels, int32_t(tier), int32_t(steps), int32_t(shadows),
                                               previous.initialized ? int32_t(previous.tier) : -1, {&out.tier, 3});
    if (detail < 0) return false;
    out.detailLevel = detail;
    return true;
}

bool TimingQualityPolicy::valid() const { return nemi_fdg_flame_timing_fits(targetMs, int32_t(maxAge), int32_t(overSamples), int32_t(underSamples)); }

void TimingQualityGovernor::clearEvidence() { nemi_fdg_flame_timing_forget({state_.data(), 9}); }

bool TimingQualityGovernor::observe(const TimingQualityPolicy& policy, uint64_t submitted, uint64_t completed, uint64_t now, double ms, bool valid) {
    // A time that says nothing is counted too.
    if (!policy.enabled || !policy.valid() || !valid) ms = 0;
    return nemi_fdg_flame_timing_observe({state_.data(), 9}, policy.targetMs, int32_t(policy.maxAge), int32_t(policy.overSamples), int32_t(policy.underSamples),
                                         int64_t(submitted), int64_t(completed), int64_t(now), ms);
}

TimingQualityLimits TimingQualityGovernor::limits(uint32_t steps, uint32_t shadows, float detail) const {
    TimingQualityLimits l;
    l.detail = nemi_fdg_flame_timing_limits(int32_t(state_[0]), int32_t(steps), int32_t(shadows), detail, {&l.steps, 2});
    return l;
}

bool compileBatch(const BatchSource* sources, size_t count, BatchPacket& out) {
    if (count > kBatchEffects || (count && !sources)) return false;
    for (size_t i = 0; i < count; ++i) {
        const auto& s = sources[i];
        if (!s.definition || !volume::between(s.seconds, 0, kMaxTime) || !volume::between(s.level, 0, 3) || !s.definition->valid()) return false;
    }
    BatchPacket next;
    const fl_arr_vec4 rows = fours(next.parts.data(), next.parts.size()), masks = fours(next.masks.data(), next.masks.size());
    const fl_arr_u32 counts{&next.count, 4};
    const fl_arr_f32 box{&next.lo.x, 7};
    const SmallMemory memory;
    nemi_fdg_flame_batch_begin(rows, masks, counts, box);
    for (size_t i = 0; i < count; ++i) {
        const auto& s = sources[i];
        if (!nemi_fdg_flame_batch_add(rows, masks, counts, box, numbers(*s.definition), whole(*s.definition), int32_t(i), s.seconds, s.level, s.filtered))
            return false;
    }
    out = next;
    return true;
}

bool buildBatchTiles(const BatchPacket& packet, const render::mat4& viewProjection, unsigned width, unsigned height, BatchTiles& out) {
    if (!width || !height || packet.count > kBatchEffects) return false;
    nemi_fdg_flame_tiles(fours(packet.parts.data(), packet.parts.size()), int32_t(packet.count), numbers(viewProjection), int32_t(width), int32_t(height),
                         {out.masks.data(), int64_t(out.masks.size())});
    return true;
}

bool appendBatchTiles(BatchPacket& packet, const BatchTiles& tiles) {
    return nemi_fdg_flame_batch_tiles(fours(packet.parts.data(), packet.parts.size()), {&packet.count, 4},
                                      {const_cast<uint8_t*>(tiles.masks.data()), int64_t(tiles.masks.size())});
}

bool selectBatchScreenQuality(const BatchSource* sources, size_t count, const ScreenQualityPolicy& policy, const render::mat4& viewProjection, unsigned width,
                              unsigned height, unsigned steps, unsigned shadows, std::array<BatchSource, kBatchEffects>& selected, unsigned& primary,
                              unsigned& shadow) {
    if (count > kBatchEffects || (count && !sources) || !policy.valid() || !width || !height || !steps || steps > 128 || shadows > 8) return false;
    auto next = selected;
    unsigned most = 0, dark = 0;
    GpuProgram program;
    for (size_t i = 0; i < count; ++i) {
        auto s = sources[i];
        if (!s.definition || !compileGpuProgram(*s.definition, s.seconds, s.level, program)) return false;
        if (program.count && policy.enabled) {
            ScreenQualityDecision q;
            const float pixels = projectedVolumePixels(program.lo, program.hi, viewProjection, width, height);
            if (!chooseScreenQuality(policy, pixels, unsigned(std::ceil(s.level)), steps, shadows, {}, q)) return false;
            s.level = std::min(s.level, q.detailLevel);
            most = std::max(most, q.steps);
            dark = std::max(dark, q.shadowSteps);
        }
        next[i] = s;
    }
    selected = next;
    primary = most ? most : steps;
    shadow = most ? dark : shadows;
    return true;
}

bool sampleBatch(const BatchPacket& packet, float3 place, BatchOptical& out, unsigned candidates) {
    if (!volume::bounded(place, 1e7f)) return false;
    static_assert(sizeof(BatchOptical) == 5 * 4);
    nemi_fdg_flame_medium(fours(packet.parts.data(), packet.parts.size()), fours(packet.masks.data(), packet.masks.size()), candidates, place.x, place.y, place.z,
                          numbers(out));
    return true;
}

bool marchBatch(const BatchPacket& packet, float3 eye, float3 direction, float nearDistance, float farDistance, unsigned steps, float extinction,
                volume::RayResult& out, const Lighting& light, unsigned candidates) {
    std::array<float, 8> ray;
    if (!light.valid() || !rayOf(eye, direction, nearDistance, farDistance, ray) || !steps || steps > 256 || !volume::between(extinction, 0, 100)) return false;
    float to[4];
    const SmallMemory memory;
    const int32_t taken = nemi_fdg_flame_march(fours(packet.parts.data(), packet.parts.size()), fours(packet.masks.data(), packet.masks.size()), true, candidates,
                                               3, false, numbers(light), int32_t(light.shadowSteps), {ray.data(), 8}, int32_t(steps), extinction, {to, 4});
    out = seen(to, taken);
    return true;
}

float sceneFunctionalCoverage(float3 lo, float3 hi, const render::mat4& viewProjection) {
    const float3 box[] = {lo, hi};
    return nemi_fdg_flame_coverage(numbers(box, 2), numbers(viewProjection));
}

bool SceneFunctionalScheduler::registerAsset(const std::string& name, const SceneFunctionalAsset& asset) {
    if (name.empty() || name.size() > 512 || names_.size() >= maxAssets || names_.count(name) || !asset.valid()) return false;
    names_.emplace(name, kinds_.size());
    kinds_.push_back(asset);
    return true;
}

void SceneFunctionalScheduler::unregisterAsset(const std::string& name) {
    dirty_ = true;
    const auto it = names_.find(name);
    if (it == names_.end()) return;
    const size_t gone = it->second;
    std::erase_if(entries_, [&](const auto& e) { return e.second.kind == gone; });
    names_.erase(it);
    kinds_.erase(kinds_.begin() + ptrdiff_t(gone));
    for (auto& n : names_) n.second -= n.second > gone;
    for (auto& e : entries_) e.second.kind -= e.second.kind > gone;
}

const SceneFunctionalAsset* SceneFunctionalScheduler::asset(const std::string& name) const {
    const auto it = names_.find(name);
    return it == names_.end() ? nullptr : &kinds_[it->second];
}

void SceneFunctionalScheduler::clear() {
    dirty_ = true;
    entries_.clear();
    clock_ = 0;
}

bool SceneFunctionalScheduler::synchronize(const std::vector<SceneFunctionalSource>& rows) {
    dirty_ = true;
    std::map<std::string, Entry> next;
    bool ok = rows.size() <= maxSources;
    for (size_t i = 0; ok && i < rows.size(); ++i) {
        const auto& row = rows[i];
        const auto kind = names_.find(row.effect);
        ok = !row.identity.empty() && row.identity.size() <= 512 && kind != names_.end() && volume::bounded(row.anchor, 1e6f) &&
             volume::between(row.scale, .001f, 100);
        if (!ok) break;
        const auto old = entries_.find(row.identity);
        const bool same = old != entries_.end() && old->second.row.effect == row.effect && old->second.row.revision == row.revision;
        ok = next.emplace(row.identity, Entry{row, same ? old->second.start : clock_, kind->second}).second;
    }
    if (!ok) next.clear();
    entries_ = std::move(next);
    return ok;
}

void SceneFunctionalScheduler::advance(float seconds) {
    if (!(seconds > 0) || !std::isfinite(seconds)) return;
    clock_ += std::min(seconds, .1f);
    dirty_ = true;
}

void SceneFunctionalScheduler::find() const {
    static_assert(sizeof(SceneFunctionalAsset) == 3596 * 4); // KIND of flame_scene.fdg
    if (!dirty_) return;
    order_.clear();
    placed_.clear();
    for (const auto& item : entries_) {
        const Entry& e = item.second;
        const float seconds = float(std::min(double(kMaxTime), std::max(0., clock_ - e.start)));
        order_.push_back(&e);
        placed_.insert(placed_.end(), {float(e.kind), e.row.anchor.x, e.row.anchor.y, e.row.anchor.z, e.row.scale, seconds});
    }
    bounds_.resize(entries_.size() * 10);
    groups_.resize(entries_.size() * 8);
    const SmallMemory memory;
    nemi_fdg_flame_scene_find(numbers(kinds_.data(), kinds_.size()), whole(kinds_.data(), kinds_.size()), numbers(placed_.data(), placed_.size()),
                              numbers(bounds_.data(), bounds_.size()), numbers(groups_.data(), groups_.size()), {found_.data(), 4});
    dirty_ = false;
}

bool SceneFunctionalScheduler::plan(const render::mat4& viewProjection, float3 camera, unsigned width, unsigned height, const ScreenQualityPolicy& policy,
                                    unsigned steps, unsigned shadows, SceneFunctionalPlan& out) const {
    if (!width || !height || !volume::bounded(camera, 1e7f) || !policy.valid() || !steps || steps > 128 || shadows > 8) return false;
    find();
    std::array<float, 3 * kBatchEffects> drawn;
    std::array<int32_t, 10> all;
    int32_t sizes[] = {int32_t(width), int32_t(height), int32_t(steps), int32_t(shadows)};
    {
        const SmallMemory memory;
        nemi_fdg_flame_scene_plan(numbers(kinds_.data(), kinds_.size()), whole(kinds_.data(), kinds_.size()), numbers(placed_.data(), placed_.size()),
                                  numbers(bounds_.data(), bounds_.size()), numbers(groups_.data(), groups_.size()), found_[1], numbers(viewProjection),
                                  numbers(camera), {sizes, 4}, numbers(policy), whole(policy), {drawn.data(), int64_t(drawn.size())}, {all.data(), 10});
    }
    for (size_t i = 0; i < kBatchEffects; ++i) {
        if (int32_t(i) >= all[0]) {
            out.identities[i].clear();
            continue;
        }
        const Entry& e = *order_[size_t(drawn[3 * i])];
        const auto& kind = kinds_[e.kind];
        auto& d = out.definitions[i];
        d = kind.definition;
        d.origin = e.row.anchor + d.origin * e.row.scale;
        d.drift = d.drift * e.row.scale;
        d.scale *= e.row.scale;
        out.seconds[i] = drawn[3 * i + 1];
        out.levels[i] = drawn[3 * i + 2];
        out.filtered[i] = kind.filtered != 0;
        out.identities[i] = e.row.identity;
    }
    out.count = size_t(all[0]);
    out.primarySteps = unsigned(all[8]);
    out.shadowSteps = unsigned(all[9]);
    out.stats = {entries_.size(),   size_t(found_[2] + all[6]), size_t(found_[3] + all[7]), size_t(found_[0]), size_t(all[1]), size_t(all[0]),
                 size_t(all[5]), size_t(found_[1]),          size_t(all[2]),             unsigned(all[3]),  unsigned(all[4])};
    return true;
}

} // namespace nemi::spectra::functional
