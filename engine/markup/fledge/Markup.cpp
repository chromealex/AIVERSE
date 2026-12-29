// The C++ side of engine/markup: marks, texts, pictures and changes. The code is in engine/fledge/markup_shapes.fdg, markup_report.fdg,
// markup_picture.fdg and markup_changes.fdg. Causes and replays are in MarkupStories.cpp.
#include "engine/fledge/Call.h"
#include "engine/markup/MarkupClip.h"
#include "engine/markup/MarkupEdits.h"
#include "engine/markup/MarkupImage.h"
#include "engine/markup/MarkupOpaqueCapture.h"
#include "engine/markup/MarkupPerf.h"
#include "engine/markup/MarkupPixelPicking.h"
#include "engine/markup/MarkupPostExecution.h"
#include "engine/markup/MarkupReactiveCoverage.h"
#include "engine/markup/MarkupUiCoverage.h"

namespace nemi::markup {
using namespace nemi::fledge::detail;

namespace {
using Frame = std::array<uint64_t, 4>;

Frame row(FrameKey f) { return {f.epoch, f.serial, f.width, f.height}; }

template <class T, size_t N> std::span<T> all(std::array<T, N>& list) { return list; }
template <class T> std::span<T> all(std::vector<T>& list) { return list; }

std::span<const float> points(const Stroke& s) {
    static_assert(sizeof(Point) == 2 * sizeof(float));
    return {s.points.empty() ? nullptr : &s.points[0].x, s.points.size() * 2};
}

std::span<const uint64_t> numbers(const std::vector<PixelOwner>& owners) {
    static_assert(sizeof(PixelOwner) == 2 * sizeof(uint64_t));
    return {owners.empty() ? nullptr : &owners[0].world, owners.size() * 2};
}

struct Marks {
    std::vector<int32_t> tools, counts;
    std::vector<float> points;
    std::vector<fl_str> notes;

    explicit Marks(const std::vector<Stroke>& strokes) {
        for(const auto& s : strokes) {
            tools.push_back(int(s.tool));
            counts.push_back(int(s.points.size()));
            const auto p = markup::points(s);
            points.insert(points.end(), p.begin(), p.end());
            notes.push_back(given(s.note));
        }
    }
};
// The first arguments of the calls about all marks of a picture.
#define MARKS(m) items(all((m).tools)), items(all((m).counts)), items(all((m).points))

std::optional<std::string> said(const fl_str& s) {
    if(s.len == 0) return {};
    return text(s);
}

std::optional<Unorm8RegionStats> stats(bool good, const std::array<uint64_t, 5>& n) {
    if(!good) return {};
    return Unorm8RegionStats{n[0], n[1], n[2], n[3], uint8_t(n[4])};
}

std::optional<Unorm8RegionStats> underMark(FrameKey frame, const Stroke& s, std::span<const uint8_t> mask, uint64_t& budget) {
    std::array<uint64_t, 5> n{};
    auto f = row(frame);
    const SmallMemory memory;
    return stats(nemi_fdg_mark_mask(items(all(f)), int(s.tool), items(points(s)), items(mask), items(std::span(&budget, 1)), items(all(n))), n);
}
} // namespace

// ---- Marks ----

std::optional<Point> imagePoint(ViewRect r, double x, double y) noexcept {
    std::array<double, 4> at{r.x, r.y, r.width, r.height};
    std::array<float, 2> out{};
    const SmallMemory memory;
    if(!nemi_fdg_mark_point(items(all(at)), x, y, items(all(out)))) return {};
    return Point{out[0], out[1]};
}

bool validNote(std::string_view v) noexcept { return v.size() <= MaxNoteBytes && nemi_fdg_mark_note_good(given(v)); }

bool hasText(std::string_view v) noexcept { return nemi_fdg_mark_says(given(v)); }

bool hasInstruction(const std::vector<Stroke>& strokes, std::string_view comment) noexcept {
    return hasText(comment) || std::any_of(strokes.begin(), strokes.end(), [](const Stroke& s) { return hasText(s.note); });
}

std::optional<Bounds> bounds(const Stroke& s) noexcept {
    std::array<float, 4> b{};
    const SmallMemory memory;
    if(!nemi_fdg_mark_bounds(items(points(s)), items(all(b)))) return {};
    return Bounds{b[0], b[1], b[2], b[3]};
}

std::optional<Bounds> diagnosticMarkBounds(FrameKey frame, const Stroke& stroke) {
    std::array<float, 4> b{};
    auto f = row(frame);
    const SmallMemory memory;
    if(!nemi_fdg_mark_reach(items(all(f)), int(stroke.tool), items(points(stroke)), items(all(b)))) return {};
    return Bounds{b[0], b[1], b[2], b[3]};
}

namespace {
struct Seen {
    std::array<float, 7> camera;
    std::vector<uint64_t> ids;
    std::vector<float> places;
    std::vector<uint32_t> types;

    explicit Seen(const SceneContext& s)
        : camera{s.cameraEye[0], s.cameraEye[1], s.cameraEye[2], s.cameraTarget[0], s.cameraTarget[1], s.cameraTarget[2], s.fovY} {
        for(const auto& e : s.candidates) {
            ids.push_back(e.entity);
            places.insert(places.end(), {e.screen.x, e.screen.y, e.position[0], e.position[1], e.position[2]});
            types.push_back(e.type);
        }
    }
};
} // namespace

bool validSceneContext(const SceneContext& s, FrameKey key) noexcept {
    Seen seen(s);
    auto f = row(key);
    const ThreadMemory memory;
    return nemi_fdg_mark_seen_good(items(all(f)), s.serial, items(all(seen.camera)), items(all(seen.ids)), items(all(seen.places)), items(all(seen.types)));
}

std::optional<std::string> agentClipboardText(const Annotation& a, const ClipboardContext& ctx) {
    std::array<uint64_t, 8> about{a.frame.epoch, a.frame.serial, a.frame.width, a.frame.height,
                                  ctx.frame.epoch, ctx.frame.serial, ctx.frame.width, ctx.frame.height};
    Marks m(a.strokes);
    std::vector<uint64_t> tick, map;
    if(ctx.tick) tick.push_back(*ctx.tick);
    if(ctx.mapIndex) map.push_back(*ctx.mapIndex);
    std::optional<Seen> seen;
    if(ctx.scene) seen.emplace(*ctx.scene);
    const ThreadMemory memory;
    if(!seen)
        return said(nemi_fdg_mark_brief(items(all(about)), MARKS(m), items(all(m.notes)), given(a.comment), items(all(tick)), items(all(map)), given(ctx.commit), 0, {},
                                        false, false, {}, {}, {}));
    return said(nemi_fdg_mark_brief(items(all(about)), MARKS(m), items(all(m.notes)), given(a.comment), items(all(tick)), items(all(map)), given(ctx.commit),
                                    ctx.scene->serial, items(all(seen->camera)), ctx.scene->orthographic, ctx.scene->truncated, items(all(seen->ids)),
                                    items(all(seen->places)), items(all(seen->types))));
}

// ---- What the pixels belong to ----

bool validPixelOwnership(const PixelOwnership& m, FrameKey frame, PixelOwnerDomain expected) noexcept {
    if(m.rgba.size() > kMost || m.depth.size() > kMost) return false;
    auto mine = row(m.frame), f = row(frame);
    const SmallMemory memory;
    return nemi_fdg_mark_owned_good(items(all(mine)), items(all(f)), int(m.domain), int(expected), int(m.coverage), items(numbers(m.owners)), int(m.rgba.size()),
                                    int(m.depth.size()));
}

std::optional<RegionPixelReport> inspectPixelRegion(const PixelOwnership& map, FrameKey frame, const Stroke& stroke, std::uint64_t& budget, PixelOwnerDomain expected) {
    if(!validPixelOwnership(map, frame, expected)) return {};
    auto f = row(frame);
    std::vector<PixelHit> hits;
    const auto depth = [](void* to, int32_t i, float low, float high) {
        auto& list = *static_cast<std::vector<PixelHit>*>(to);
        list.resize(size_t(i) + 1);
        list[size_t(i)].minDepth = low;
        list[size_t(i)].maxDepth = high;
    };
    const ThreadMemory memory;
    const auto n = nemi_fdg_mark_region(items(all(f)), int(stroke.tool), items(points(stroke)), items(std::span(map.rgba)), items(std::span(map.depth)),
                                        items(numbers(map.owners)), items(std::span(&budget, 1)), {depth, &hits});
    if(n.len == 0) return {};
    RegionPixelReport out;
    out.shape = RegionPixelReport::Shape(n.ptr[0]);
    out.pixels = n.ptr[1];
    out.nonEcs = n.ptr[2];
    out.unresolved = n.ptr[3];
    out.budgetExceeded = n.ptr[4] != 0;
    out.invalidToken = n.ptr[5] != 0;
    for(size_t i = 0; i < hits.size(); ++i) {
        const uint64_t* at = n.ptr + 6 + i * 4;
        hits[i].owner = {at[0], at[1]};
        hits[i].pixels = at[2];
        hits[i].depthPixels = at[3];
    }
    out.hits = std::move(hits);
    return out;
}

std::optional<std::string> pixelOwnershipReport(const Annotation& a, const PixelOwnership& map) {
    if(!validPixelOwnership(map, a.frame)) return {};
    auto f = row(a.frame);
    Marks m(a.strokes);
    const ThreadMemory memory;
    return said(nemi_fdg_mark_owners(items(all(f)), MARKS(m), int(map.coverage), items(std::span(map.rgba)), items(std::span(map.depth)), items(numbers(map.owners)),
                                     items(std::span(map.draws))));
}

std::optional<PixelOwnership> decodeOpaqueMetadata(FrameKey frame, std::vector<PixelOwner> owners, std::span<const std::uint8_t> metadata,
                                                   std::span<const std::uint8_t> mainDepth, PixelOwnerDomain domain) {
    const auto n = std::size_t(frame.width) * frame.height;
    if(!frame.valid() || n > PixelOwnership::MaxPixels || metadata.size() != n * 4 * sizeof(float) || mainDepth.size() != n * sizeof(float)) return {};
    PixelOwnership out;
    out.frame = frame;
    out.coverage = PixelCoverage::OpaqueOnly;
    out.owners = std::move(owners);
    out.domain = domain;
    out.rgba.resize(n * 4);
    out.depth.resize(n);
    if(!validPixelOwnership(out, frame, domain)) return {};
    const ThreadMemory memory;
    nemi_fdg_mark_owned(items(std::span(reinterpret_cast<const float*>(metadata.data()), n * 4)), items(std::span(reinterpret_cast<const float*>(mainDepth.data()), n)),
                        int(out.owners.size()), items(all(out.rgba)), items(all(out.depth)));
    return out;
}

// ---- Masks ----

bool validUiAlphaSize(std::uint32_t w, std::uint32_t h) noexcept { return nemi_fdg_mark_mask_size(w, h); }

std::optional<std::vector<std::uint8_t>> decodeUnorm8Channel(std::uint32_t w, std::uint32_t h, std::span<const std::uint8_t> rgba, unsigned channel) {
    if(channel >= 4 || !validUiAlphaSize(w, h) || rgba.size() != std::size_t(w) * h * 4) return {};
    std::vector<std::uint8_t> out(std::size_t(w) * h);
    const SmallMemory memory;
    nemi_fdg_mark_channel(items(rgba), int(channel), items(all(out)));
    return out;
}

std::optional<Unorm8RegionStats> inspectUnorm8Region(std::uint32_t w, std::uint32_t h, std::span<const std::uint8_t> mask, std::uint32_t x0, std::uint32_t y0,
                                                     std::uint32_t x1, std::uint32_t y1, std::uint64_t& budget) noexcept {
    std::array<uint64_t, 5> n{};
    if(mask.size() > kMost) return {};
    const SmallMemory memory;
    return stats(nemi_fdg_mark_mask_region(w, h, items(mask), x0, y0, x1, y1, items(std::span(&budget, 1)), items(all(n))), n);
}

std::optional<Unorm8RegionStats> ReactiveCoverage::inspect(FrameKey current, const Stroke& stroke, std::uint64_t& budget) const {
    if(!available(current)) return {};
    return underMark(frame, stroke, weights, budget);
}

std::optional<UiAlphaStats> UiAlphaEvidence::inspect(FrameKey current, const Stroke& stroke, std::uint64_t& budget) const {
    if(!available(current)) return {};
    const auto s = underMark(frame, stroke, alpha, budget);
    if(!s) return {};
    return UiAlphaStats{s->pixels, s->intermediate, s->saturated, s->sum, s->maxValue};
}

std::optional<std::string> reactiveCoverageReport(const Annotation& a, const ReactiveCoverage& c) {
    if(c.frame != a.frame) return {};
    auto f = row(a.frame);
    Marks m(a.strokes);
    std::array<uint32_t, 5> draws{c.draws.rigid, c.draws.animated, c.draws.mesh, c.draws.water, c.draws.callbacks};
    const ThreadMemory memory;
    return said(nemi_fdg_mark_reactive(items(all(f)), MARKS(m), items(all(draws)), c.available(a.frame) ? 2 : c.done ? 0 : 1, items(std::span(c.weights))));
}

// ---- The interface over the picture ----

void UiCoverage::add(double left, double top, double right, double bottom, bool transformed) {
    if(draws != UINT32_MAX) ++draws;
    if(fullFrame) return;
    auto f = row(frame);
    std::array<float, 4> box{};
    const SmallMemory memory;
    switch(nemi_fdg_mark_drawn(items(all(f)), left, top, right, bottom, transformed, regions.size() < MaxBounds, items(all(box)))) {
    case 1: regions.push_back({box[0], box[1], box[2], box[3]}); break;
    case 2: uncertain(); break;
    default: break;
    }
}

namespace {
std::span<const float> numbers(const std::vector<Bounds>& boxes) {
    static_assert(sizeof(Bounds) == 4 * sizeof(float));
    return {boxes.empty() ? nullptr : &boxes[0].left, boxes.size() * 4};
}
} // namespace

std::optional<bool> UiCoverage::possibleOverlap(FrameKey current, const Stroke& stroke) const {
    if(!matches(current)) return {};
    auto f = row(frame);
    const SmallMemory memory;
    const int over = nemi_fdg_mark_overlaps(items(all(f)), int(stroke.tool), items(points(stroke)), fullFrame, items(numbers(regions)));
    if(over < 0) return {};
    return over > 0;
}

std::optional<std::string> uiCoverageReport(const Annotation& a, const UiCoverage& ui) {
    if(!ui.matches(a.frame)) return {};
    auto f = row(a.frame);
    Marks m(a.strokes);
    const auto* e = ui.alphaEvidence.get();
    const int alpha = e && e->available(a.frame) ? 2 : e && e->frame == a.frame && !e->done ? 1 : 0;
    const ThreadMemory memory;
    return said(nemi_fdg_mark_interface(items(all(f)), MARKS(m), ui.draws, ui.fullFrame, items(numbers(ui.regions)), alpha,
                                        items(e ? std::span<const uint8_t>(e->alpha) : std::span<const uint8_t>())));
}

// ---- Effects and times ----

bool postEffectId(std::string_view id) noexcept { return nemi_fdg_mark_effect_name(given(id)); }

bool PostExecution::matches(FrameKey current) const noexcept {
    auto f = row(current), mine = row(frame);
    std::array<uint64_t, 5> n{viewId, sequence, sourceWidth, sourceHeight, quality};
    const SmallMemory memory;
    return nemi_fdg_mark_effects_good(items(all(f)), items(all(mine)), items(all(n)), manualExposure, manualEV, int(std::min(effects.size(), MaxEffects + 1)));
}

std::optional<std::string> postExecutionReport(FrameKey current, const PostExecution& p) {
    if(!p.matches(current)) return {};
    auto f = row(current);
    std::array<uint64_t, 6> n{p.viewId, p.sequence, p.sourceWidth, p.sourceHeight, p.quality, p.compositorPasses};
    std::array<bool, 9> is{p.sceneReady, p.hdr, p.compositeEncoded, p.toneMapping, p.manualExposure, p.graphFallback, p.reactiveAccepted, p.velocityAccepted, p.truncated};
    std::vector<fl_str> names;
    std::vector<uint8_t> did;
    for(const auto& e : p.effects) {
        names.push_back(given(e.id));
        did.push_back(uint8_t(e.authored | e.requested << 1 | e.prepared << 2 | e.encoded << 3 | e.degraded << 4));
    }
    const ThreadMemory memory;
    return said(nemi_fdg_mark_effects(items(all(f)), items(all(n)), items(all(is)), p.manualEV, items(all(names)), items(all(did))));
}

std::string perfLabel(const char* s) {
    const ThreadMemory memory;
    return text(nemi_fdg_mark_label(given(s ? s : "")));
}

namespace {
struct Parts {
    std::vector<fl_str> names;
    std::vector<double> ms;
    explicit Parts(const std::vector<PerfEntry>& list) {
        for(const auto& e : list) {
            names.push_back(given(e.label));
            ms.push_back(e.ms);
        }
    }
};
} // namespace

std::vector<PerfEntry> perfAggregate(const std::vector<PerfEntry>& in) {
    Parts parts(in);
    std::vector<PerfEntry> out;
    const ThreadMemory memory;
    const auto names = nemi_fdg_mark_parts(items(all(parts.names)), items(all(parts.ms)));
    for(int64_t i = 0; i < names.len; ++i) out.push_back({text(names.ptr[i]), parts.ms[size_t(i)]});
    return out;
}

std::string perfReport(const PerfFrame& f) {
    Parts cpu(f.cpu), gpu(f.gpu);
    std::array<uint32_t, 3> n{f.drawCalls, f.gpuEncoders, f.gpuDropped};
    const ThreadMemory memory;
    return text(nemi_fdg_mark_time(f.serial, given(f.backend), items(all(cpu.names)), items(all(cpu.ms)), items(all(n)), f.gpuAvailable ? f.gpuFrameMs : -1.,
                                   items(all(gpu.names)), items(all(gpu.ms))));
}

// ---- Pictures ----

std::optional<Image> attachmentImage(FrameKey frame, std::span<const std::uint8_t> rgba, const std::vector<Stroke>& strokes, int maxSide) {
    auto f = row(frame);
    Marks m(strokes);
    std::array<int32_t, 2> size{};
    const ThreadMemory memory;
    if(!nemi_fdg_mark_sheet_size(items(all(f)), int64_t(rgba.size()), MARKS(m), maxSide, items(all(size)))) return {};
    Image out{size[0], size[1], {}};
    out.rgba.resize(std::size_t(out.width) * out.height * 4);
    if(!nemi_fdg_mark_sheet(items(all(f)), items(rgba), MARKS(m), out.width, out.height, items(all(out.rgba)))) return {};
    return out;
}

std::optional<ClipFrame> clipDownscale(std::span<const std::uint8_t> rgba, int w, int h, int maxSide) {
    std::array<int32_t, 2> size{};
    const SmallMemory memory;
    const int factor = nemi_fdg_mark_small(w, h, int64_t(rgba.size()), maxSide, items(all(size)));
    if(factor == 0) return {};
    ClipFrame out;
    out.width = size[0];
    out.height = size[1];
    out.rgba.resize(std::size_t(out.width) * out.height * 4);
    nemi_fdg_mark_shrink(items(rgba), w, h, factor, items(all(out.rgba)));
    return out;
}

bool ClipRing::push(ClipFrame f) {
    std::vector<uint64_t> serials, sizes;
    std::vector<double> times;
    for(const auto& old : frames_) {
        serials.push_back(old.serial);
        sizes.push_back(old.rgba.size());
        times.push_back(old.seconds);
    }
    int gone;
    {
        const SmallMemory memory;
        gone = nemi_fdg_mark_room(items(all(serials)), items(all(sizes)), items(all(times)), f.width, f.height, f.rgba.size(), f.serial, f.seconds, limits_.seconds,
                                  limits_.maxFrames, limits_.maxBytes);
    }
    if(gone < 0) return false;
    for(; gone > 0; --gone) {
        bytes_ -= frames_.front().rgba.size();
        frames_.pop_front();
    }
    bytes_ += f.rgba.size();
    frames_.push_back(std::move(f));
    return true;
}

// ---- Changes ----

bool editName(std::string_view s) noexcept { return nemi_fdg_mark_name_good(given(s)); }

std::optional<std::array<double, 3>> checkedFieldValue(FieldKind kind, std::span<const double> values) noexcept {
    if(!nemi_fdg_mark_values_good(int(kind), items(values))) return {};
    std::array<double, 3> out{};
    std::copy(values.begin(), values.end(), out.begin());
    return out;
}

std::optional<std::string> entityTarget(std::uint64_t packed) {
    const auto index = std::uint32_t(packed);
    if(index == UINT32_MAX) return {};
    return "entity:" + std::to_string(index) + ":" + std::to_string(packed >> 32);
}

std::optional<std::string> editDecimal(double v, bool integer) {
    const ThreadMemory memory;
    return said(nemi_fdg_mark_decimal(v, integer));
}

bool ObjectEditBuilder::set(std::string_view component, std::string_view field, std::span<const double> value) {
    const auto* f = world() || removed_ ? nullptr : schema_->find(component, field);
    if(!f) return false;
    const ThreadMemory memory;
    auto op = said(nemi_fdg_mark_set(int(ops_.size()), given(component), given(field), int(f->kind), items(value)));
    if(op) ops_.push_back(std::move(*op));
    return op.has_value();
}

bool ObjectEditBuilder::remove() {
    if(world() || removed_ || !schema_->remove || ops_.size() >= 16) return false;
    ops_.push_back("{\"op\":\"remove\"}");
    removed_ = true;
    return true;
}

bool ObjectEditBuilder::spawn(std::string_view type, std::uint32_t owner, std::span<const double, 3> point) {
    if(!world() || !schema_->spawn) return false;
    const ThreadMemory memory;
    auto op = said(nemi_fdg_mark_make(int(ops_.size()), given(type), owner, items(point)));
    if(op) ops_.push_back(std::move(*op));
    return op.has_value();
}

std::optional<std::string> ObjectEditBuilder::payload() const {
    GivenTexts ops(ops_);
    const ThreadMemory memory;
    return said(nemi_fdg_mark_payload(ops));
}

namespace {
MarkupChange numbers(const HistoryEntry& e) {
    MarkupChange out{};
    out.author = int(e.author);
    out.domain = int(e.domain);
    out.outcome = int(e.outcome);
    out.carry = int(e.carry);
    out.apply = int(e.logic);
    out.chosen = e.chosen ? int(*e.chosen) : 0;
    out.same = int(e.parity);
    out.options = e.options;
    out.version = e.moduleVersion;
    out.differences = int(e.differences.size());
    out.keep = e.persist;
    return out;
}
enum Ask { Become, Choose, Take, Carry };
bool may(const HistoryEntry* e, Ask ask, int x, size_t y = 0) { return e && nemi_fdg_mark_may(numbers(*e), ask, x, int64_t(y)); }

std::string stateName(int which, int i) {
    const ThreadMemory memory;
    return text(nemi_fdg_mark_state_name(which, i));
}
} // namespace

bool mayPersist(EditDomain domain, std::string_view language) noexcept { return nemi_fdg_mark_may_keep(int(domain), given(language)); }
std::string outcomeName(EditOutcome o) { return stateName(0, int(o)); }
std::string carryName(CarryOver c) { return stateName(1, int(c)); }
std::string logicName(LogicApply l) { return stateName(2, int(l)); }

std::string historyLine(const HistoryEntry& e) {
    const ThreadMemory memory;
    return text(nemi_fdg_mark_change_line(numbers(e), given(e.target), given(e.buildId)));
}

bool EditHistory::add(HistoryEntry e) {
    if(!nemi_fdg_mark_may_add(int(entries_.size()), given(e.id), given(e.target), given(e.summary), find(e.id) != nullptr, numbers(e))) return false;
    e.persist = mayPersist(e.domain, e.language);
    entries_.push_back(std::move(e));
    return true;
}

bool EditHistory::outcome(std::string_view id, EditOutcome next) {
    auto* e = find(id);
    if(!may(e, Become, int(next))) return false;
    e->outcome = next;
    return true;
}

bool EditHistory::choose(std::string_view id, LogicOption option) {
    auto* e = find(id);
    if(!may(e, Choose, int(option))) return false;
    e->chosen = option;
    // Lua preview is never persisted, even if the edit is accepted.
    if(option == LogicOption::LuaPreviewNow) e->persist = false;
    return true;
}

bool EditHistory::logic(std::string_view id, LogicApply apply, std::uint32_t moduleVersion) {
    auto* e = find(id);
    if(!may(e, Take, int(apply), moduleVersion)) return false;
    e->logic = apply;
    e->moduleVersion = apply == LogicApply::AppliedLive ? moduleVersion : 0;
    return true;
}

bool EditHistory::parity(std::string_view id, std::vector<std::string> differences) {
    auto* e = find(id);
    if(!e) return false;
    std::vector<int32_t> lengths;
    for(const auto& d : differences) lengths.push_back(int(std::min(d.size(), kMost)));
    if(!nemi_fdg_mark_may_compare(numbers(*e), items(all(lengths)))) return false;
    e->parity = differences.empty() ? Parity::Match : Parity::Differs;
    e->differences = std::move(differences);
    return true;
}

bool EditHistory::carry(std::string_view id, CarryOver next, std::string buildId) {
    auto* e = find(id);
    if(!may(e, Carry, int(next), buildId.size())) return false;
    if(next == CarryOver::InBuild) e->buildId = std::move(buildId);
    e->carry = next;
    return true;
}

PauseGate::Action PauseGate::step(int what, std::uint64_t epoch, bool yes, bool still, FrameKey frame) noexcept {
    auto f = row(frame);
    const SmallMemory memory;
    return Action(nemi_fdg_mark_pause(items(all(state_)), what, epoch, yes, still, items(all(f))));
}

} // namespace nemi::markup
