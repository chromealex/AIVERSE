#pragma once
// Gives a gfx::Device to code in Fledge: an exported function takes `door` as a ptr and works on it with gpu.fdg, gpu_draw.fdg,
// gpu_rays.fdg and gpu_trace.fdg. For as long as devices are C++ classes to their callers.
#include "engine/gfx/Gfx.h"
#include <map>
#include <memory>
#include <set>

namespace nemi::gfx {

class DeviceDoor {
public:
    explicit DeviceDoor(Device& device);
    ~DeviceDoor();
    DeviceDoor(const DeviceDoor&) = delete;
    DeviceDoor& operator=(const DeviceDoor&) = delete;
    // Keep the object where reads or shaders that take some frames are asked for: their tickets belong to it.
    void* door() { return &c_; }
    Device& device() { return device_; }

private:
    struct More;   // NemiGpuMore of gpu.c
    struct C {
        int64_t (*call)(C*, int32_t op, int64_t a, int64_t b, const More*);
        int64_t* list;
        DeviceDoor* self;
    };
    struct Reading;
    struct Asked;

    static int64_t enter(C* c, int32_t op, int64_t a, int64_t b, const More* more);
    int64_t rest(int op, int64_t a, int64_t b, const More* more);
    int64_t call(int op, int64_t a, int64_t b, const More& m);
    int64_t draw(int op, int64_t a, int64_t b, const More& m);
    int64_t rays(int op, int64_t a, int64_t b, const More& m);
    int64_t trace(int op, int64_t a, int64_t b, const More& m);
    int64_t can(int what, int a, int b) const;
    int64_t fact(int what) const;
    template<class Ask> int64_t read(Ask&& ask);
    int64_t took(int64_t ticket, int64_t part, const More& m);

    C c_;
    Device& device_;
    int64_t tickets_ = 0;
    std::map<int64_t, std::shared_ptr<Reading>> reads_;
    std::map<int64_t, Asked> asked_;
    std::vector<Device::GpuTiming> times_[2];
    std::vector<Device::ModelGpuCounter> counters_;
    std::vector<Device::GpuPassFrame> frames_;
    Device::GpuPassFrame frame_;
    std::vector<TextureResourceInfo> textures_;
    std::set<std::string> labels_;   // the device keeps the pointers
};

} // namespace nemi::gfx
