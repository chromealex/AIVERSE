// Which GPU a two-GPU machine uses (docs/gpu-choice.md): the choice itself, game.json "gpu", the order of the
// overrides and the Linux OpenGL offload on fake /sys/class/drm trees.
#include "engine/platform/GraphicsSettings.h"
#if defined(__linux__)
#include "engine/platform/linux/GpuOffload.h"
#include <unistd.h>
#endif
#include <cstdio>
#include <cstdlib>
#include <fstream>

using namespace nemi;
using gfx::GpuKind;
using gfx::GpuPreference;

static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL line %d: %s\n", __LINE__, #c); ++failures; } } while (0)

static void choice() {
    const uint64_t gb = uint64_t(1) << 30;
    const std::vector<gfx::GpuCandidate> laptop = {{GpuKind::Integrated, 16 * gb}, {GpuKind::Discrete, 6 * gb}, {GpuKind::Software, 32 * gb}};
    CHECK(gfx::chooseGpu(laptop, GpuPreference::HighPerformance) == 1);   // although the shared memory is larger
    CHECK(gfx::chooseGpu(laptop, GpuPreference::LowPower) == 0);
    CHECK(gfx::chooseGpu(laptop, GpuPreference::System) == 0);            // the driver's first
    CHECK(gfx::chooseGpu({{GpuKind::Software}, {GpuKind::Discrete}, {GpuKind::Integrated}}, GpuPreference::System) == 1);
    CHECK(gfx::chooseGpu({{GpuKind::Discrete, 4 * gb}, {GpuKind::Discrete, 12 * gb}}, GpuPreference::HighPerformance) == 1);
    CHECK(gfx::chooseGpu({{GpuKind::Discrete, 8 * gb}, {GpuKind::Discrete, 8 * gb}}, GpuPreference::HighPerformance) == 0);
    CHECK(gfx::chooseGpu({{GpuKind::Integrated}, {GpuKind::Discrete, gb, false}}, GpuPreference::HighPerformance) == 0);   // cannot present
    CHECK(gfx::chooseGpu({{GpuKind::Discrete}}, GpuPreference::LowPower) == 0);
    CHECK(gfx::chooseGpu({{GpuKind::Discrete, gb, false}}, GpuPreference::HighPerformance) == -1);
    CHECK(gfx::chooseGpu({}, GpuPreference::HighPerformance) == -1);
}

static void manifest() {
    using platform::gpuPreferenceFor;
    using platform::withGpuPreference;
    const Json none = Json::parse("{}"), low = Json::parse(R"({"gpu":"low-power"})");
    const Json mac = Json::parse(R"({"gpu":{"macos":"low-power"}})");
    CHECK(gpuPreferenceFor(none, "windows") == GpuPreference::HighPerformance);
    CHECK(gpuPreferenceFor(low, "windows") == GpuPreference::LowPower);
    CHECK(gpuPreferenceFor(mac, "macos") == GpuPreference::LowPower);
    CHECK(gpuPreferenceFor(mac, "windows") == GpuPreference::HighPerformance);
    CHECK(platform::gpuSettingsProblems(none["gpu"]).empty() && platform::gpuSettingsProblems(mac["gpu"]).empty());
    CHECK(platform::gpuSettingsProblems(Json::string("fast")).size() == 1);
    CHECK(platform::gpuSettingsProblems(Json::parse(R"({"android":"system","web":1})")).size() == 2);
    CHECK(withGpuPreference(low, "", GpuPreference::HighPerformance).isNull());
    CHECK(withGpuPreference(none, "", GpuPreference::System) == Json::string("system"));
    const Json one = withGpuPreference(low, "windows", GpuPreference::HighPerformance);
    CHECK(one == Json::parse(R"({"linux":"low-power","macos":"low-power","web":"low-power"})"));
    Json game = Json::object();
    for (const char* p : platform::kGpuPlatforms) { const Json v = withGpuPreference(game, p, GpuPreference::LowPower); game.set("gpu", v); }
    CHECK(game["gpu"] == Json::string("low-power"));   // every platform agrees: one string again
}

static void setEnv(const char* n, const char* v) {
#if defined(_WIN32)
    _putenv_s(n, v ? v : "");
#else
    if (v) setenv(n, v, 1); else unsetenv(n);
#endif
}

static void overrides() {
    setEnv("NEMI_GPU", nullptr);
    platform::AppConfig cfg;
    CHECK(platform::resolveGpuPreference(cfg) == GpuPreference::HighPerformance);
    platform::applyGpuSettings(cfg, Json::parse(R"({"gpu":"system"})"), "linux");
    CHECK(platform::resolveGpuPreference(cfg) == GpuPreference::System && gfx::gpuPreference() == GpuPreference::System);
    platform::AppConfig args;
    args.gpu = "high-performance";   // --gpu came first and wins over game.json
    platform::applyGpuSettings(args, Json::parse(R"({"gpu":"low-power"})"), "linux");
    CHECK(platform::resolveGpuPreference(args) == GpuPreference::HighPerformance);
    setEnv("NEMI_GPU", "low-power");
    CHECK(platform::resolveGpuPreference(args) == GpuPreference::LowPower);
    setEnv("NEMI_GPU", "turbo");   // unknown: as if unset
    CHECK(platform::resolveGpuPreference(args) == GpuPreference::HighPerformance);
    setEnv("NEMI_GPU", nullptr);
}

#if defined(__linux__)
static void offload() {
    namespace fs = std::filesystem;
    const fs::path root = fs::temp_directory_path() / ("nemi_gpu_preference_" + std::to_string(::getpid()));
    int trees = 0;
    auto tree = [&](const std::vector<platform::LinuxGpu>& gpus) {
        const fs::path base = root / std::to_string(trees++), drm = base / "drm";
        fs::create_directories(drm / "card0-eDP-1");
        for (size_t i = 0; i < gpus.size(); ++i) {
            const fs::path dev = base / "pci" / gpus[i].address, driver = base / "drivers" / gpus[i].driver;
            fs::create_directories(dev); fs::create_directories(driver); fs::create_directories(drm / ("card" + std::to_string(i)));
            char vendor[16]; std::snprintf(vendor, sizeof vendor, "0x%04x\n", gpus[i].vendor);
            std::ofstream(dev / "vendor") << vendor;
            std::ofstream(dev / "boot_vga") << (gpus[i].boot ? "1\n" : "0\n");
            if (gpus[i].vramBytes) std::ofstream(dev / "mem_info_vram_total") << gpus[i].vramBytes << "\n";
            fs::create_directory_symlink(driver, dev / "driver");
            fs::create_directory_symlink(dev, drm / ("card" + std::to_string(i)) / "device");
        }
        return platform::readLinuxGpus(drm);
    };
    const uint64_t mb = 1 << 20;
    const platform::LinuxGpu intel{"0000:00:02.0", "i915", 0x8086, true, 0}, apu{"0000:05:00.0", "amdgpu", 0x1002, true, 512 * mb};
    const platform::LinuxGpu nvidia{"0000:01:00.0", "nvidia", 0x10de, false, 0}, nouveau{"0000:01:00.0", "nouveau", 0x10de, false, 0};
    const platform::LinuxGpu radeon{"0000:03:00.0", "amdgpu", 0x1002, false, 8192 * mb};
    const auto high = GpuPreference::HighPerformance;
    CHECK(tree({intel, nvidia}).size() == 2);
    auto o = platform::chooseGpuOffload(tree({intel, nvidia}), high);
    CHECK(o.variable == "__NV_PRIME_RENDER_OFFLOAD" && o.value == "1");
    o = platform::chooseGpuOffload(tree({intel, nouveau}), high);
    CHECK(o.variable == "DRI_PRIME" && o.value == "pci-0000_01_00_0");
    o = platform::chooseGpuOffload(tree({radeon, apu}), high);
    CHECK(o.variable == "DRI_PRIME" && o.value == "pci-0000_03_00_0");
    CHECK(platform::chooseGpuOffload(tree({intel, radeon}), GpuPreference::LowPower).variable.empty());
    CHECK(platform::chooseGpuOffload(tree({intel, radeon}), GpuPreference::System).variable.empty());
    CHECK(platform::chooseGpuOffload(tree({intel}), high).variable.empty());
    CHECK(platform::chooseGpuOffload(tree({}), high).variable.empty());
    // A desktop: the monitor is on the graphics card, the processor's own GPU is idle.
    platform::LinuxGpu card = radeon, idle = intel;
    card.boot = true; idle.boot = false;
    CHECK(platform::chooseGpuOffload(tree({idle, card}), high).variable.empty());
    platform::LinuxGpu passed = nvidia;   // given to a virtual machine
    passed.driver = "vfio-pci";
    CHECK(platform::chooseGpuOffload(tree({intel, passed}), high).variable.empty());
    setEnv("DRI_PRIME", "0");   // the person's own choice stays
    CHECK(platform::applyGpuOffload(high).variable.empty() && std::string(std::getenv("DRI_PRIME")) == "0");
    setEnv("DRI_PRIME", nullptr);
    fs::remove_all(root);
}
#endif

int main() {
    choice();
    manifest();
    overrides();
#if defined(__linux__)
    offload();
#endif
    if (!failures) std::puts("gpu preference: ok");
    return failures ? 1 : 0;
}
