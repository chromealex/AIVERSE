// OpenGL on Linux laptops with two GPUs: EGL draws on the GPU of the X server, the integrated one. The drivers
// move a process to the discrete GPU when an environment variable is set before EGL starts:
//   Mesa (amdgpu, nouveau, xe)     DRI_PRIME=pci-<address>
//   NVIDIA's own driver            __NV_PRIME_RENDER_OFFLOAD=1
// The GPUs come from /sys/class/drm. Nothing is changed when the boot GPU is not surely an integrated one, so a
// desktop with the monitor on its graphics card stays on that card. Vulkan chooses by itself (GpuPreference.h).
#pragma once
#include "engine/gfx/GpuPreference.h"
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>
#include <vector>

namespace aiverse::platform {

struct LinuxGpu {
    std::string address;      // "0000:01:00.0"
    std::string driver;       // "i915", "amdgpu", "nvidia", "nouveau" ...
    unsigned vendor = 0;      // PCI vendor
    bool boot = false;        // the firmware's GPU, on a laptop the one with the panel
    uint64_t vramBytes = 0;   // amdgpu reports it, others 0
};

inline gfx::GpuKind linuxGpuKind(const LinuxGpu& g) {
    if (g.vendor == 0x10de) return gfx::GpuKind::Discrete;
    if (g.vendor == 0x8086) return g.address.find(":00:02.") != std::string::npos ? gfx::GpuKind::Integrated : gfx::GpuKind::Discrete;
    // An AMD APU shows its small carve-out of system memory as VRAM. One set up with 3 GB or more counts as
    // discrete here, which only means that the system's choice stays.
    if (g.vendor == 0x1002 && g.vramBytes) return g.vramBytes < (uint64_t(3) << 30) ? gfx::GpuKind::Integrated : gfx::GpuKind::Discrete;
    return gfx::GpuKind::Other;
}

inline std::vector<LinuxGpu> readLinuxGpus(const std::filesystem::path& drm = "/sys/class/drm") {
    namespace fs = std::filesystem;
    std::vector<LinuxGpu> out;
    std::error_code ec;
    auto text = [](const fs::path& p) { std::string s; std::ifstream f(p); std::getline(f, s); return s; };
    for (fs::directory_iterator it(drm, ec), end; !ec && it != end; it.increment(ec)) {
        const std::string name = it->path().filename().string();
        if (name.rfind("card", 0) != 0 || name.size() < 5 || !std::all_of(name.begin() + 4, name.end(), [](char c) { return c >= '0' && c <= '9'; }))
            continue;   // "card0-eDP-1" is a connector
        std::error_code one;
        const fs::path dev = fs::canonical(it->path() / "device", one);
        if (one) continue;
        LinuxGpu g;
        g.address = dev.filename().string();
        g.vendor = unsigned(std::strtoul(text(dev / "vendor").c_str(), nullptr, 16));
        g.boot = text(dev / "boot_vga") == "1";
        g.vramBytes = std::strtoull(text(dev / "mem_info_vram_total").c_str(), nullptr, 10);
        g.driver = fs::canonical(dev / "driver", one).filename().string();
        out.push_back(std::move(g));
    }
    std::sort(out.begin(), out.end(), [](const LinuxGpu& a, const LinuxGpu& b) { return a.address < b.address; });
    return out;
}

struct GpuOffload { std::string variable, value, address; };   // empty variable: leave everything as it is

inline GpuOffload chooseGpuOffload(const std::vector<LinuxGpu>& gpus, gfx::GpuPreference pref) {
    if (pref != gfx::GpuPreference::HighPerformance) return {};
    const auto boot = std::find_if(gpus.begin(), gpus.end(), [](const LinuxGpu& g) { return g.boot; });
    if (boot == gpus.end() || linuxGpuKind(*boot) != gfx::GpuKind::Integrated) return {};
    const LinuxGpu* best = nullptr;
    for (const LinuxGpu& g : gpus)
        if (linuxGpuKind(g) == gfx::GpuKind::Discrete && !g.driver.empty() && g.driver != "vfio-pci" && (!best || g.vramBytes > best->vramBytes)) best = &g;
    if (!best) return {};
    if (best->driver == "nvidia") return {"__NV_PRIME_RENDER_OFFLOAD", "1", best->address};
    std::string tag = "pci-" + best->address;
    std::replace_if(tag.begin(), tag.end(), [](char c) { return c == ':' || c == '.'; }, '_');
    return {"DRI_PRIME", tag, best->address};
}

// Call before the first EGL call. A choice the person made with either variable always stays.
inline GpuOffload applyGpuOffload(gfx::GpuPreference pref) {
    if (std::getenv("DRI_PRIME") || std::getenv("__NV_PRIME_RENDER_OFFLOAD")) return {};
    GpuOffload o = chooseGpuOffload(readLinuxGpus(), pref);
    if (!o.variable.empty()) setenv(o.variable.c_str(), o.value.c_str(), 1);
    return o;
}

} // namespace aiverse::platform
