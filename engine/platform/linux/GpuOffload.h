// OpenGL on Linux laptops with two GPUs: EGL draws on the GPU of the X server, the integrated one. The drivers
// move a process to the discrete GPU when an environment variable is set before EGL starts:
//   Mesa (amdgpu, nouveau, xe)     DRI_PRIME=pci-<address>
//   NVIDIA's own driver            __NV_PRIME_RENDER_OFFLOAD=1
// The GPUs come from /sys/class/drm. Nothing is changed when the boot GPU is not surely an integrated one, so a
// desktop with the monitor on its graphics card stays on that card. Vulkan chooses by itself (GpuPreference.h).
// The rules are Fledge (engine/fledge/host_rules.fdg).
#pragma once
#include "engine/gfx/GpuPreference.h"
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace nemi::platform {

struct LinuxGpu {
    std::string address;      // "0000:01:00.0"
    std::string driver;       // "i915", "amdgpu", "nvidia", "nouveau" ...
    unsigned vendor = 0;      // PCI vendor
    bool boot = false;        // the firmware's GPU, on a laptop the one with the panel
    uint64_t vramBytes = 0;   // amdgpu reports it, others 0
};

gfx::GpuKind linuxGpuKind(const LinuxGpu& gpu);
std::vector<LinuxGpu> readLinuxGpus(const std::filesystem::path& drm = "/sys/class/drm");

struct GpuOffload { std::string variable, value, address; };   // empty variable: leave everything as it is

GpuOffload chooseGpuOffload(const std::vector<LinuxGpu>& gpus, gfx::GpuPreference pref);

// Call before the first EGL call. A choice the person made with either variable always stays.
GpuOffload applyGpuOffload(gfx::GpuPreference pref);

} // namespace nemi::platform
