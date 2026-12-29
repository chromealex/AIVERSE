#pragma once
// Nemi XR · AR device probe (roadmap xr-ar, stage X8b): checks a phone's AR backend end to end without a game.
//
// Runs an ArSession on any backend (the device's own from makeNativeArBackend, or a recorded one in tests), places
// one anchor where the camera's view ray first hits a detected plane, and reports a summary line every `interval`
// seconds through a sink: backend, tracking, planes (horizontal/vertical), anchors, light, camera position. The
// game client starts it in builds with CMake NEMI_AR_PROBE=ON (apps/client/ClientArProbe.cpp); the log goes to
// the device console (Xcode / `xcrun devicectl ... --console`, Android logcat tag nemi-ar).
//
// GPU-TWIN: exempt — diagnostics: one ray against a handful of planes every frame.
#include "engine/xr/ArSession.h"

#include <functional>
#include <memory>
#include <string>

namespace nemi::xr {

class ArProbe {
public:
    using Sink = std::function<void(const std::string&)>;

    ArProbe(std::unique_ptr<ArBackend> backend, Sink sink, std::string why = {}, double interval = 2.0);

    bool started() const { return started_; }
    std::uint64_t anchor() const { return anchor_; }
    int planesSeen() const { return planesSeen_; }
    const ArSession* session() const { return session_.get(); }

    void frame(double dt);
    std::string summary() const;  // the line of the log: engine/fledge/xr_tools.fdg

private:
    void tryStart();
    void report(const std::string& s) { if (sink_) sink_(s); }

    Sink sink_;
    double interval_ = 2.0, time_ = 0, lastReport_ = 0, lastTry_ = 0;
    std::string lastError_ = "-";
    std::string name_;
    std::unique_ptr<ArSession> session_;
    bool started_ = false;
    std::uint64_t anchor_ = 0;
    int planesSeen_ = 0;
};

} // namespace nemi::xr
