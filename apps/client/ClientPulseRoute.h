#pragma once
// Only the primary displayed view is reproduced. Gameplay, input, camera controllers,
// streaming state and temporal history remain under their original owners.
#include "engine/fledge/ClientFiles.h"
#include "engine/pulse/Recorder.h"
#include "engine/render/Math3D.h"

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace nemi::client {

class ClientPulseRoute {
    using Pose = pulse::OrbitPose;
    struct Point { uint64_t frame; Pose pose; };
    std::vector<Point> points_;
    std::string region_;
    size_t cursor_ = 0;
    bool failed_ = false;

    static render::Camera camera(const Pose& p) {
        render::Camera cam;
        cam.target = {p.target[0], p.target[1], p.target[2]};
        cam.distance = p.distance;
        cam.pitch = p.pitch;
        cam.yaw = p.yaw;
        cam.fovY = p.fovY;
        cam.ortho = p.ortho;
        cam.zNear = p.zNear;
        cam.zFar = p.zFar;
        cam.orthoHalfHeightOverride = p.halfHeight;
        cam.designAspect = p.aspect;
        cam.lensShift = {p.shift[0], p.shift[1]};
        return cam;
    }

    // The lines are read in Fledge (engine/fledge/pulse_route.fdg).
    bool read(const char* path) {
        constexpr size_t maxBytes = 16u << 20;
        if (!path || !*path || !std::filesystem::is_regular_file(std::filesystem::symlink_status(path))) return false;
        const auto length = std::filesystem::file_size(path);
        if (!length || length > maxBytes) return false;
        std::ifstream input(path, std::ios::binary);
        std::string text(size_t(length), '\0');
        if (!input.read(text.data(), std::streamsize(length)) || input.peek() != std::char_traits<char>::eof()) return false;
        fledge::files::Route way = fledge::files::readRoute(text);
        points_.reserve(way.frames.size());
        for (size_t i = 0; i < way.frames.size(); ++i) {
            const auto& v = way.views[i];
            const auto& size = way.sizes[i];
            points_.push_back({way.frames[i], {{v[0], v[1], v[2]}, v[3], v[4], v[5], v[6], size[2] != 0, v[7], v[8], v[9], v[10], {v[11], v[12]},
                                               size[0], size[1]}});
        }
        region_ = std::move(way.region);
        return !points_.empty();
    }

public:
    bool load(const char* path, const char* fly) noexcept {
        failed_ = true;
        if ((fly && *fly) || !points_.empty()) return false;
        try { failed_ = !read(path); } catch (...) {}
        return !failed_;
    }
    bool failed() const { return failed_; }
    bool complete() const { return !failed_ && !points_.empty() && cursor_ == points_.size(); }
    bool publishable() const { return !failed_ && (points_.empty() || complete()); }

    void apply(pulse::Frame& sample, render::Camera& view, int width, int height) {
        if (failed_ || points_.empty() || sample.startup) return;
        if (cursor_ == points_.size() || sample.region.view() != region_ ||
            points_[cursor_].pose.width != width || points_[cursor_].pose.height != height) {
            failed_ = true;
            return;
        }
        sample.routeFrame = points_[cursor_].frame;
        view = camera(points_[cursor_].pose);
    }

    // Advance only after the following callback closes the interval and the recorder accepts it.
    void recorded(const pulse::Frame& sample, bool accepted) {
        if (failed_ || points_.empty()) return;
        if (sample.startup && !cursor_) return;
        if (!accepted || cursor_ == points_.size() || sample.routeFrame != points_[cursor_].frame ||
            sample.pose != points_[cursor_].pose) failed_ = true;
        else ++cursor_;
    }
};
} // namespace nemi::client
