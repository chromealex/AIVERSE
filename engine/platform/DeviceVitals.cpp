// Linux, Android and Windows tell it in Fledge (engine/system/fledge/vitals.fdg).
#include "DeviceVitals.h"
#include "HostRules.h"

#include <mutex>
#include <string>
#include <thread>

#if defined(__EMSCRIPTEN__)
#include <emscripten.h>
#elif defined(__APPLE__)
#include <TargetConditionals.h>
#include <mach/mach.h>
#include <objc/message.h>
#include <objc/runtime.h>
#include <sys/sysctl.h>
#include <sys/types.h>
#include <unistd.h>
#else
#include "engine/system/fledge/Glue.h"
#endif

namespace nemi::platform {

#if !defined(__EMSCRIPTEN__) && !defined(__APPLE__)
namespace {
using namespace native;

struct Told { int64_t used, free, all; };   // bytes, -1 for unknown
Told told() {
    const Memory memory;
    int64_t out[3];
#if defined(_WIN32)
    nemi_system_fdg_memory(true, {out, 3});
#else
    nemi_system_fdg_memory(false, {out, 3});
#endif
    return {out[0], out[1], out[2]};
}
double miB(int64_t bytes) { return bytes < 0 ? -1 : double(bytes) / (1024.0 * 1024.0); }
}  // namespace
#endif

#if defined(__APPLE__)
namespace {
std::string sysctlString(const char* name) {
    size_t size = 0;
    if (sysctlbyname(name, nullptr, &size, nullptr, 0) != 0 || size == 0 || size > 256) return {};
    std::string s(size, '\0');
    if (sysctlbyname(name, s.data(), &size, nullptr, 0) != 0) return {};
    while (!s.empty() && s.back() == '\0') s.pop_back();
    return s;
}
}  // namespace
#endif

#if defined(__EMSCRIPTEN__)
// clang-format off
EM_JS(double, nemi_vitals_device_memory_gib, (), { return (typeof navigator !== 'undefined' && navigator.deviceMemory) ? navigator.deviceMemory : 0; });
EM_JS(double, nemi_vitals_heap_bytes, (), { return (typeof HEAPU8 !== 'undefined' && HEAPU8) ? HEAPU8.length : 0; });
// clang-format on
#endif

MemoryVitals memoryVitals() {
    MemoryVitals m;
#if defined(__EMSCRIPTEN__)
    // the wasm heap is the process footprint the page controls; the browser reports no available memory
    m.rssMiB = nemi_vitals_heap_bytes() / (1024.0 * 1024.0);
#elif defined(__APPLE__)
    task_vm_info_data_t info{};
    mach_msg_type_number_t count = TASK_VM_INFO_COUNT;
    if (task_info(mach_task_self(), TASK_VM_INFO, reinterpret_cast<task_info_t>(&info), &count) == KERN_SUCCESS)
        m.rssMiB = double(info.phys_footprint) / (1024.0 * 1024.0);   // what iOS's memory limit counts
    vm_statistics64_data_t vm{};
    mach_msg_type_number_t vmCount = HOST_VM_INFO64_COUNT;
    vm_size_t page = 0;
    if (host_page_size(mach_host_self(), &page) == KERN_SUCCESS &&
        host_statistics64(mach_host_self(), HOST_VM_INFO64, reinterpret_cast<host_info64_t>(&vm), &vmCount) == KERN_SUCCESS)
        m.availMiB = double(uint64_t(vm.free_count + vm.inactive_count) * page) / (1024.0 * 1024.0);
#else
    const Told t = told();
    m.rssMiB = miB(t.used);
    m.availMiB = miB(t.free);
#endif
    return m;
}

ThermalState thermalState() {
#if defined(__ANDROID__)
    static std::mutex one;
    static int64_t row[2];
    const std::lock_guard lock(one);
    const Memory memory;
    return ThermalState(detail::heatLevel(nemi_system_fdg_android_heat({row, 2}), true));   // ATHERMAL_STATUS_NONE 0 ... SHUTDOWN 6
#elif defined(__APPLE__)
    // [[NSProcessInfo processInfo] thermalState]: nominal 0, fair 1, serious 2, critical 3 (macOS 10.10.3+, iOS 11+)
    Class cls = objc_getClass("NSProcessInfo");
    if (!cls) return ThermalState::Unknown;
    id info = reinterpret_cast<id (*)(Class, SEL)>(objc_msgSend)(cls, sel_registerName("processInfo"));
    SEL sel = sel_registerName("thermalState");
    if (!info || !class_respondsToSelector(object_getClass(info), sel)) return ThermalState::Unknown;
    return ThermalState(detail::heatLevel(int(reinterpret_cast<long (*)(id, SEL)>(objc_msgSend)(info, sel)), false));
#else
    return ThermalState::Unknown;
#endif
}

DeviceDescription deviceDescription() {
    DeviceDescription d;
    d.cpuCores = int(std::thread::hardware_concurrency());
#if defined(__EMSCRIPTEN__)
    d.ramMiB = int64_t(nemi_vitals_device_memory_gib() * 1024.0);
#elif defined(__APPLE__)
    uint64_t mem = 0;
    size_t len = sizeof mem;
    if (sysctlbyname("hw.memsize", &mem, &len, nullptr, 0) == 0) d.ramMiB = int64_t(mem / (1024ull * 1024ull));
    d.os = sysctlString("kern.osproductversion");
#if TARGET_OS_IPHONE
    d.model = sysctlString("hw.machine");   // "iPhone15,2"
#else
    d.model = sysctlString("hw.model");     // "MacBookPro18,1"
#endif
#else
    if (const int64_t all = told().all; all > 0) d.ramMiB = all / (1024 * 1024);
    const Memory memory;
#if defined(_WIN32)
    nemi_system_fdg_windows_version(into(d.os));
#elif defined(__ANDROID__)
    nemi_system_fdg_android_property(given("ro.build.version.release"), into(d.os));
    nemi_system_fdg_android_property(given("ro.product.model"), into(d.model));
#else
    nemi_system_fdg_linux_release(into(d.os));
#endif
#endif
    return d;
}

}  // namespace nemi::platform
