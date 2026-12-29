#include "engine/xr/ArProbe.h"

#include "engine/xr/ArRows.h"

#include <cstdio>
#include <utility>

namespace nemi::xr {

namespace {
const char* trackingName(ArTracking t) { return t == ArTracking::Tracking ? "tracking" : t == ArTracking::Limited ? "limited" : "none"; }
} // namespace

ArProbe::ArProbe(std::unique_ptr<ArBackend> backend, Sink sink, std::string why, double interval)
    : sink_(std::move(sink)), interval_(interval) {
    if (!backend) {
        report("AR probe: no backend: " + (why.empty() ? std::string("unknown") : why));
        return;
    }
    name_ = backend->label;
    session_ = std::make_unique<ArSession>(std::move(backend));
    tryStart();
}

void ArProbe::frame(double dt) {
    if (!session_) return;
    time_ += dt;
    if (!started_) {   // e.g. waiting for the camera permission: retry once a second for a minute
        if (time_ - lastTry_ >= 1.0 && time_ < 60.0) {
            lastTry_ = time_;
            tryStart();
        }
        return;
    }
    const ArChanges ch = session_->update(time_);
    planesSeen_ += int(ch.planesAdded.size());
    if (ch.trackingChanged) report(std::string("AR probe: tracking ") + trackingName(session_->tracking()));
    if (!anchor_ && session_->tracking() == ArTracking::Tracking && !session_->planes().empty()) {
        const XrPose& cam = session_->camera();
        const auto hits = session_->hitTest(cam.position, lib::gameplay::enhanced::xrRotate(cam.orientation, {0, 0, -1}));
        if (!hits.empty() && (anchor_ = session_->createAnchor(hits.front()))) {
            char far[32];
            std::snprintf(far, sizeof far, "%.2f", double(hits.front().distance));
            report("AR probe: anchor " + std::to_string(anchor_) + " on plane " + std::to_string(hits.front().plane) + " at " + far + " m");
        }
    }
    if (time_ - lastReport_ >= interval_) {
        lastReport_ = time_;
        report(summary());
    }
}

std::string ArProbe::summary() const {
    if (!session_) return "AR probe: no session";
    ProbeCount n{};
    for (const auto& [id, p] : session_->planes()) ++(p.kind == ArPlaneKind::Vertical ? n.walls : n.floors);
    n.seen = planesSeen_;
    n.pins = int(session_->anchors().size());
    ArDepthImage d;
    if (session_->depthImage(d)) {
        n.wide = d.width;
        n.high = d.height;
    }
    const rows::fc::ThreadMemory memory;
    return rows::fc::text(nemi_fdg_ar_probe(rows::fc::given(name_), int32_t(session_->tracking()), n, rows::glow(session_->light()),
                                            rows::stand(session_->camera()), rows::fc::value(session_->fov()), rows::fc::items(std::span(d.metres))));
}

void ArProbe::tryStart() {
    ArSessionConfig config;
    config.depth = true;   // only reported in the summary; the client draws occlusion only when a game asks
    started_ = session_->start(config);
    const std::string err = started_ ? std::string() : session_->backend()->startError;
    if (started_ || err != lastError_)
        report(std::string("AR probe: backend=") + name_ + (started_ ? " started" : " failed to start") + (err.empty() ? std::string() : ": " + err));
    lastError_ = err;
}

} // namespace nemi::xr
