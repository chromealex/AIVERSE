// engine/world/NereidRipples.h, NereidRippleIndex.h and the choice of rings in engine/render/NereidRippleGpuSelection.h in Fledge:
// ripples.fdg, key_spans.fdg.
#include "engine/fledge/Call.h"
#include "engine/world/NereidRipples.h"

namespace nemi::world {
using namespace fledge::detail;
namespace {
static_assert(sizeof(NereidRipple) == sizeof(Ripple) && offsetof(NereidRipple, kind) == offsetof(Ripple, kind) && offsetof(NereidRipple, directionZ) == offsetof(Ripple, way_z));
static_assert(sizeof(NereidRippleIndexEntry) == sizeof(KeySpan) && offsetof(NereidRippleIndexEntry, index) == offsetof(KeySpan, index));
static_assert(sizeof(NereidRippleShaderPacket) == 128 * sizeof(float));
Items floats(NereidRippleShaderPacket& p) { return {&p, 128, sizeof(float)}; }
// Where Fledge keeps the best while it looks. The calls with it leave no memory.
struct Best {
    double scores[16];
    int32_t at[16];
};
#define BEST(b) items(std::span(b.scores)), items(std::span(b.at))
Items boxes(std::span<const NereidRippleIndexEntry> e) { return items(e); }
} // namespace

void NereidRippleIndex::rebuild(std::vector<NereidRippleIndexEntry> entries) {
    const ThreadMemory memory;
    entries_ = std::move(entries);
    valid_ = nemi_fdg_spans_order(boxes(entries_));
    if (!valid_) entries_.clear();
}
bool NereidRippleIndex::query(uint64_t body, double minX, double maxX, double minZ, double maxZ, std::vector<size_t>& out, size_t& inspected) const {
    out.clear();
    if (!valid_ || !std::isfinite(minX) || !std::isfinite(maxX) || !std::isfinite(minZ) || !std::isfinite(maxZ) || minX > maxX || minZ > maxZ) return false;
    const ThreadMemory memory;
    const auto list = nemi_fdg_spans_touching(boxes(entries_), body, minX, maxX, minZ, maxZ);
    out.assign(list.ptr, list.ptr + list.len - 1);
    inspected += size_t(list.ptr[list.len - 1]);
    return true;
}

std::shared_ptr<const render::NereidRippleSelectionSource> NereidRippleField::selectionSource(double originX, double originZ) const {
    static_assert(sizeof(render::NereidRippleSelectionEvent) == sizeof(RippleEvent) && sizeof(render::NereidRippleExactEvent) == sizeof(RipplePlace));
    auto source = std::make_shared<render::NereidRippleSelectionSource>();
    source->events.resize(ripples_.size());
    source->exact.resize(ripples_.size());
    const auto n = size_t(nemi_fdg_ripple_events(items(std::span(ripples_)), originX, originZ, items(std::span(source->events)), items(std::span(source->exact))));
    source->events.resize(n);
    source->exact.resize(n);
    if (!render::validRippleSelectionSource(*source)) return {};
    return source;
}
render::NereidRippleSelectionQuery NereidRippleField::selectionQuery(std::shared_ptr<const render::NereidRippleSelectionSource> source, uint64_t waterId, double originX,
                                                                     double originZ, double minX, double maxX, double minZ, double maxZ, size_t maxPacket) const {
    render::NereidRippleSelectionQuery q;
    q.source = std::move(source);
    const auto body = render::rippleSelectionBody(waterId);
    q.row.bounds = {float(minX - originX), float(minZ - originZ), float(maxX - originX), float(maxZ - originZ)};
    q.row.bodyBudget = {body[0], body[1], uint32_t(std::min(packetBudget_, std::clamp(maxPacket, size_t(1), size_t(16)))), 1};
    q.exactBounds = {minX, minZ, maxX, maxZ};
    return q.valid() ? q : render::NereidRippleSelectionQuery{};
}

NereidRippleShaderPacket NereidRippleField::shaderPacket(uint64_t waterId, double originX, double originZ, double targetX, double targetZ) const {
    NereidRippleShaderPacket out{};
    Best best;
    const RippleCount n = nemi_fdg_ripple_nearest(items(std::span(ripples_)), waterId, originX, originZ, targetX, targetZ, int32_t(packetBudget_), BEST(best), floats(out));
    queryStats_ = {size_t(n.seen), size_t(n.touching), size_t(n.chosen), false, false};
    return out;
}
NereidRippleShaderPacket NereidRippleField::shaderPacketForTile(uint64_t waterId, double originX, double originZ, double minX, double maxX, double minZ, double maxZ,
                                                                size_t maxPacket) const {
    NereidRippleShaderPacket out{};
    queryStats_ = {};
    if (waterId == 0 || !(minX <= maxX && minZ <= maxZ)) return out;
    bool rebuilt = false, indexed = false;
    if (indexEnabled_ && ripples_.size() >= 16) { // for fewer it is not worth it
        if (indexDirty_) {
            const ThreadMemory memory;
            index_.entries().resize(ripples_.size());
            const int32_t n = nemi_fdg_ripple_spans(items(std::span(ripples_)), boxes(index_.entries()));
            index_.entries().resize(size_t(std::max(n, 0)));
            index_.setValid(n >= 0);
            indexDirty_ = false;
            rebuilt = true;
        }
        indexed = index_.valid() && std::isfinite(minX) && std::isfinite(maxX) && std::isfinite(minZ) && std::isfinite(maxZ);
    }
    Best best;
    const RippleCount n = nemi_fdg_ripple_of_tile(items(std::span(ripples_)), boxes(index_.entries()), indexed, waterId, originX, originZ,
                                                  {.west = minX, .east = maxX, .south = minZ, .north = maxZ},
                                                  int32_t(std::min(packetBudget_, std::clamp(maxPacket, size_t(1), size_t(16)))), BEST(best), floats(out));
    queryStats_ = {size_t(n.seen), size_t(n.touching), size_t(n.chosen), indexed, rebuilt};
    return out;
}

void NereidRippleField::note(const lib::nereid::WaterPresentationEvent& item) {
    const auto& e = item.event;
    NereidRipple r;
    r.waterId = uint64_t(e.water.packed());
    r.sourceId = uint64_t(item.source.packed());
    r.kind = e.kind;
    r.x = e.position.x.toDouble();
    r.y = e.position.y.toDouble();
    r.z = e.position.z.toDouble();
    r.initialRadius = float(e.radius.toDouble());
    r.amplitude = float(e.strength.toDouble());
    r.directionX = float(item.movementDirection.x.toDouble());
    r.directionZ = float(item.movementDirection.y.toDouble());
    ripples_.push_back(r);
}
void NereidRippleField::begin(size_t old) {
    if (old == ripples_.size()) return;
    const auto n = size_t(nemi_fdg_ripple_begin(items(std::span(ripples_).subspan(old))));
    ripples_.resize(old + n);
    if (ripples_.size() > limit_) ripples_.erase(ripples_.begin(), ripples_.end() - std::ptrdiff_t(limit_));
    indexDirty_ |= n > 0;
}
void NereidRippleField::grow(std::span<const double> flow, float seconds) {
    indexDirty_ = true;
    ripples_.resize(size_t(nemi_fdg_ripple_grow(items(std::span(ripples_)), items(flow), seconds)));
}
void NereidRippleField::blow(std::span<const NereidVisualWind> wind, float seconds) {
    static_assert(sizeof(NereidVisualWind) == sizeof(RippleWind));
    indexDirty_ = true;
    nemi_fdg_ripple_blow(items(std::span(ripples_)), items(wind), seconds);
}
} // namespace nemi::world

namespace nemi::render {
using namespace fledge::detail;
NereidDeferredRipplePacket resolveDeferredRipplePacket(const NereidRippleSelectionQuery& q) {
    NereidDeferredRipplePacket out;
    static_assert(sizeof(out) == 128 * sizeof(float));
    if (!q.canDefer()) return out;
    const auto& b = q.exactBounds;
    world::Best best;
    nemi_fdg_ripple_of_events(items(std::span(q.source->events)), items(std::span(q.source->exact)), uint64_t(q.row.bodyBudget[1]) << 32 | q.row.bodyBudget[0],
                              {.west = b[0], .east = b[2], .south = b[1], .north = b[3]}, int32_t(q.row.bodyBudget[2]), BEST(best), Items{&out, 128, sizeof(float)});
    return out;
}
} // namespace nemi::render
