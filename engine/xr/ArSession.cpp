// The host side of engine/fledge/ar.fdg: keeps what a session tracks and moves the entities of a scene with it.
#include "engine/xr/ArSession.h"

#include "engine/xr/ArRows.h"

#include <algorithm>
#include <cmath>
#include <utility>

namespace nemi::xr {

using rows::fc::items;

std::unique_ptr<ArBackend> recordedAr(const std::string& text, bool loop) {
    auto source = std::make_unique<ArBackend>();
    source->label = "recorded";
    source->recording.emplace(text, loop);
    return source;
}

bool pollAr(ArBackend& source, double time, ArFrame& out) {
    if (source.native) return source.calls->poll(*source.native, time, out);
    if (source.recording) {
        const ArFrame* frame = source.recording->at(time);
        if (!frame) return false;
        out = *frame;
    } else {
        if (!source.pending) return false;
        out = std::move(*source.pending);
        source.pending.reset();
    }
    for (const auto& [id, anchor] : source.anchors) out.anchors.push_back(anchor);
    return true;
}

XrVec3 arPlaneNormal(const ArPlaneState& p) {
    const ArSpot up = nemi_fdg_ar_spot(rows::stand({{}, p.pose.orientation, true}), 0, 1, 0, 0);
    return {up.x, up.y, up.z};
}

bool arPlaneContains(const ArPlaneState& p, ArVec2 q) {
    return nemi_fdg_ar_inside(rows::numbers(p.polygon), p.extentX, p.extentZ, q.x, q.z);
}

std::vector<std::uint32_t> arTriangulatePlane(const ArPlaneState& p) {
    std::vector<std::uint32_t> idx;
    const std::size_t n = p.polygon.size() >= 3 ? std::min<std::size_t>(p.polygon.size(), 64) : 4;
    idx.reserve((n - 2) * 3);
    for (std::uint32_t i = 1; i + 1 < n; ++i) idx.insert(idx.end(), {0, i, i + 1});
    return idx;
}

struct ArSession::Rows {
    rows::Sheets kept, seen;
    std::vector<std::uint8_t> fate, gone;
    std::vector<ArPin> pins, seenPins;
    ArFrame next;
};

ArSession::ArSession(std::unique_ptr<ArBackend> backend) : backend_(std::move(backend)), rows_(std::make_unique<Rows>()) {}
ArSession::~ArSession() { stop(); }

bool ArSession::start(const ArSessionConfig& config) {
    if (!backend_ || running_) return running_;
    config_ = config;
    if (backend_->native) return running_ = backend_->calls->start(*backend_->native, config, backend_->startError);
    running_ = backend_->startError.empty() && (!backend_->recording || backend_->recording->frameCount());
    return running_;
}

void ArSession::stop() {
    if (running_ && backend_->native) backend_->calls->stop(*backend_->native);
    running_ = false;
}

ArChanges ArSession::update(double time) {
    ArChanges ch;
    if (!running_) return ch;
    ch.anchorsRemoved = std::move(destroyedAnchors_);
    destroyedAnchors_.clear();
    Rows& r = *rows_;
    ArFrame& f = r.next;   // the frame before the last one: its lists have room already
    if (!pollAr(*backend_, time, f)) return ch;
    ch.trackingChanged = f.tracking != frame_.tracking;

    r.seen.clear();
    for (const auto& p : f.planes) r.seen.add(p);
    r.fate.resize(r.seen.list.size());
    r.gone.resize(r.kept.list.size());
    {
        const rows::fc::SmallMemory memory;
        nemi_fdg_ar_compare(items(std::span(r.kept.list)), rows::numbers(r.kept.points), items(std::span(r.seen.list)), rows::numbers(r.seen.points),
                            config_.planesHorizontal, config_.planesVertical, items(std::span(r.fate)), items(std::span(r.gone)));
    }
    enum { LeftOut, Kept, Added, Changed, Again };
    for (std::size_t i = 0; i < r.gone.size(); ++i)
        if (r.gone[i]) {
            ch.planesRemoved.push_back(r.kept.list[i].id);
            planes_.erase(r.kept.list[i].id);
        }
    bool ordered = true;  // are the planes of the frame those that stay, in the order of their ids?
    for (std::size_t i = 0; i < r.fate.size(); ++i) {
        ordered = ordered && r.fate[i] % Again != LeftOut && (i == 0 || r.seen.list[i - 1].id < r.seen.list[i].id);
        const bool again = r.fate[i] >= Again;
        const int fate = r.fate[i] % Again;
        if (fate != Added && fate != Changed) continue;
        const std::uint64_t id = f.planes[i].id;
        (fate == Added ? ch.planesAdded : ch.planesUpdated).push_back(id);
        if (!again) planes_.insert_or_assign(id, std::move(f.planes[i]));
    }
    if (!ch.planesAdded.empty() || !ch.planesUpdated.empty() || !ch.planesRemoved.empty()) {
        if (ordered) std::swap(r.kept, r.seen);
        else {
            r.kept.clear();
            for (const auto& [id, p] : planes_) r.kept.add(p);
        }
    }

    followAnchors(f.anchors, ch);
    std::swap(frame_, f);
    return ch;
}

// An anchor on a removed plane stays (ARCore/ARKit keep it); one the backend no longer reports is lost.
void ArSession::followAnchors(const std::vector<ArAnchorState>& seen, ArChanges& changes) {
    if (anchors_.empty()) return;
    Rows& r = *rows_;
    r.pins.clear();
    r.seenPins.clear();
    for (const auto& [id, a] : anchors_)
        r.pins.push_back({id, rows::stand(a.pose), int32_t(a.tracking), std::find(pendingAnchors_.begin(), pendingAnchors_.end(), id) != pendingAnchors_.end()});
    for (const auto& a : seen) r.seenPins.push_back({a.id, rows::stand(a.pose), int32_t(a.tracking), false});
    pendingAnchors_.clear();
    r.fate.resize(r.pins.size());
    nemi_fdg_ar_follow(items(std::span(r.pins)), items(std::span(r.seenPins)), items(std::span(r.fate)));
    for (std::size_t i = 0; i < r.pins.size(); ++i) {
        const std::uint64_t id = r.pins[i].id;
        if (r.fate[i] == 1) {
            ArAnchorState& a = anchors_.at(id);
            a.pose = rows::pose(r.pins[i].at);
            a.tracking = ArTracking(r.pins[i].seen);
            changes.anchorsUpdated.push_back(id);
        } else if (r.fate[i] == 2) {
            anchors_.erase(id);
            changes.anchorsRemoved.push_back(id);
        }
    }
}

std::vector<ArHit> ArSession::hitTest(XrVec3 o, XrVec3 d, float maxDistance) const {
    const auto& sheets = rows_->kept;
    static thread_local std::vector<ArTouch> touches;
    touches.resize(std::max(touches.size(), sheets.list.size()));
    const int n = nemi_fdg_ar_hits(items(std::span(sheets.list)), rows::numbers(sheets.points), o.x, o.y, o.z, d.x, d.y, d.z, maxDistance,
                                   items(std::span(touches)));
    std::vector<ArHit> hits;
    hits.reserve(std::size_t(n));
    for (int i = 0; i < n; ++i) {
        const ArTouch& t = touches[std::size_t(i)];
        const ArSheet& s = sheets.list[std::size_t(t.sheet)];
        hits.push_back({s.id, ArPlaneKind(s.sort), t.far, rows::pose(t.at)});
    }
    return hits;
}

std::uint64_t ArSession::createAnchor(const XrPose& pose, std::uint64_t plane) {
    if (!running_ || !pose.valid) return 0;
    std::uint64_t id;
    if (backend_->native) id = backend_->calls->createAnchor(*backend_->native, pose, plane);
    else {
        id = backend_->next++;
        backend_->anchors[id] = {id, pose, ArTracking::Tracking, plane};
        if (!backend_->recording) backend_->requests.push_back(id);
    }
    if (id) {
        anchors_[id] = {id, pose, ArTracking::Tracking, plane};
        pendingAnchors_.push_back(id);
    }
    return id;
}

void ArSession::destroyAnchor(std::uint64_t id) {
    if (!anchors_.erase(id) || !backend_) return;
    if (backend_->native) backend_->calls->destroyAnchor(*backend_->native, id);
    backend_->anchors.erase(id);
    std::erase(backend_->requests, id);
    destroyedAnchors_.push_back(id);
}

bool ArSession::cameraImage(ArCameraImage& out) {
    return running_ && backend_->native && backend_->calls->images(*backend_->native, &out, nullptr);
}

bool ArSession::depthImage(ArDepthImage& out) {
    if (!running_ || !config_.depth) return false;
    if (backend_->native) return backend_->calls->images(*backend_->native, nullptr, &out);
    if (!backend_->depth || !backend_->depth->valid()) return false;
    out = *backend_->depth;
    return true;
}

// ---- ECS mirror -------------------------------------------------------------------------------------------
namespace {

Real real(float v) { return Real::fromRatio(std::llround(double(v) * 65536.0), 65536); }
Real turns(float t) {
    t -= std::floor(t);
    return Real::fromRatio(std::llround(double(t) * 65536.0) % 65536, 65536);
}

void place(World& world, Entity e, const XrPose& p, const XrVec3& offset = {}, float yaw = 0) {
    const ArSpot at = nemi_fdg_ar_spot(rows::stand(p), offset.x, offset.y, offset.z, yaw);
    auto& t = world.has<Transform>(e) ? world.get<Transform>(e) : world.add<Transform>(e);
    t.prevPos = t.pos;
    t.pos = {real(at.x), real(at.y), real(at.z)};
    t.yaw = turns(at.yaw);
}

void destroy(World& world, std::map<std::uint64_t, Entity>& m, std::uint64_t id) {
    const auto it = m.find(id);
    if (it == m.end()) return;
    if (world.alive(it->second)) world.destroy(it->second);
    m.erase(it);
}

} // namespace

void ArSceneSync::apply(World& world, const ArSession& session, const ArChanges& changes) {
    for (auto id : changes.planesRemoved) destroy(world, planes_, id);
    for (auto id : changes.anchorsRemoved) destroy(world, anchors_, id);
    for (auto id : changes.planesAdded) planes_[id] = world.create();
    if (!changes.planesAdded.empty() || !changes.planesUpdated.empty()) {
        const auto in = [](const std::vector<std::uint64_t>& list, std::uint64_t id) { return std::find(list.begin(), list.end(), id) != list.end(); };
        for (const auto& [id, p] : session.planes()) {
            const auto it = planes_.find(id);
            if (it == planes_.end() || !world.alive(it->second)) continue;
            if (!in(changes.planesAdded, id) && !in(changes.planesUpdated, id)) continue;
            place(world, it->second, p.pose);
            auto& c = world.has<ArPlane>(it->second) ? world.get<ArPlane>(it->second) : world.add<ArPlane>(it->second);
            c = {id, p.kind, p.extentX, p.extentZ, p.pose.orientation};
        }
    }
    for (const auto& [id, a] : session.anchors()) {
        auto it = anchors_.find(id);
        if (it == anchors_.end() || !world.alive(it->second)) it = anchors_.insert_or_assign(id, world.create()).first;
        place(world, it->second, a.pose);
        auto& c = world.has<ArAnchor>(it->second) ? world.get<ArAnchor>(it->second) : world.add<ArAnchor>(it->second);
        c = {id, a.pose.orientation, a.tracking};
    }
    const auto* attachments = world.readPool<ArAttached>();
    if (!attachments) return;
    for (std::size_t i = 0; i < attachments->size(); ++i) {
        const Entity e = attachments->entityAt(i);
        if (!world.alive(e)) continue;
        const auto& at = attachments->dataAt(i);
        const auto* a = session.anchor(at.anchor);
        if (a && a->pose.valid) place(world, e, a->pose, at.offset, at.yawOffsetTurns);
    }
}

float ArSceneSync::yawOf(const XrQuat& q) { return nemi_fdg_ar_spot(rows::stand({{}, q, true}), 0, 0, 0, 0).yaw; }

} // namespace nemi::xr
