// The host side of the rules for laptops with two GPUs in engine/fledge/host_rules.fdg: reads /sys/class/drm and sets the variable.
#include "GpuOffload.h"

#include "engine/fledge/Call.h"

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <memory>
#include <system_error>

namespace nemi::platform {
using namespace fledge::detail;

gfx::GpuKind linuxGpuKind(const LinuxGpu& g) { return gfx::GpuKind(nemi_fdg_gpu_kind(given(g.address), int32_t(g.vendor), int64_t(g.vramBytes))); }

std::vector<LinuxGpu> readLinuxGpus(const std::filesystem::path& drm) {
    namespace fs = std::filesystem;
    std::vector<LinuxGpu> out;
    std::error_code ec;
    auto text = [](const fs::path& p) { std::string s; std::ifstream f(p); std::getline(f, s); return s; };
    for (fs::directory_iterator it(drm, ec), end; !ec && it != end; it.increment(ec)) {
        if (!nemi_fdg_gpu_card(given(it->path().filename().string()))) continue;   // "card0-eDP-1" is a connector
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

GpuOffload chooseGpuOffload(const std::vector<LinuxGpu>& gpus, gfx::GpuPreference pref) {
    if (pref != gfx::GpuPreference::HighPerformance) return {};
    const size_t n = gpus.size();
    GivenTexts addresses, drivers;
    std::vector<int32_t> vendors;
    std::vector<int64_t> memory;
    const std::unique_ptr<bool[]> boot(new bool[n + 1]);
    for (size_t i = 0; i < n; ++i) {
        addresses.list.push_back(given(gpus[i].address));
        drivers.list.push_back(given(gpus[i].driver));
        vendors.push_back(int32_t(gpus[i].vendor));
        memory.push_back(int64_t(gpus[i].vramBytes));
        boot[i] = gpus[i].boot;
    }
    const ThreadMemory own;
    const std::vector<std::string> said = texts(nemi_fdg_gpu_offload(addresses, drivers, items(std::span(vendors)), items(std::span(memory)), items(std::span(boot.get(), n))));
    return said.empty() ? GpuOffload{} : GpuOffload{said[0], said[1], said[2]};
}

GpuOffload applyGpuOffload(gfx::GpuPreference pref) {
    if (std::getenv("DRI_PRIME") || std::getenv("__NV_PRIME_RENDER_OFFLOAD")) return {};
    GpuOffload o = chooseGpuOffload(readLinuxGpus(), pref);
    if (!o.variable.empty()) setenv(o.variable.c_str(), o.value.c_str(), 1);
    return o;
}

} // namespace nemi::platform
