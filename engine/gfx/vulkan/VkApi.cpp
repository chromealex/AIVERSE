#include "VkApi.h"

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace nemi::gfx::vk {

PFN_vkGetInstanceProcAddr vkGetInstanceProcAddr = nullptr;
#define NEMI_VK_DEFINE(name) PFN_##name name = nullptr;
NEMI_VK_GLOBAL_FUNCS(NEMI_VK_DEFINE)
NEMI_VK_INSTANCE_FUNCS(NEMI_VK_DEFINE)
NEMI_VK_SURFACE_FUNCS(NEMI_VK_DEFINE)
NEMI_VK_DEVICE_FUNCS(NEMI_VK_DEFINE)
NEMI_VK_SWAPCHAIN_FUNCS(NEMI_VK_DEFINE)
#undef NEMI_VK_DEFINE

bool loadLoader() {
    if (vkGetInstanceProcAddr) return true;
#if defined(_WIN32)
    HMODULE lib = LoadLibraryA("vulkan-1.dll");
    if (!lib) return false;
    vkGetInstanceProcAddr = reinterpret_cast<PFN_vkGetInstanceProcAddr>(reinterpret_cast<void*>(GetProcAddress(lib, "vkGetInstanceProcAddr")));
#else
#if defined(__ANDROID__)
    void* lib = dlopen("libvulkan.so", RTLD_NOW | RTLD_LOCAL);
#elif defined(__APPLE__)
    // macOS: the Vulkan SDK / Homebrew loader over MoltenVK, or MoltenVK alone.
    void* lib = dlopen("libvulkan.1.dylib", RTLD_NOW | RTLD_LOCAL);
    if (!lib) lib = dlopen("libvulkan.dylib", RTLD_NOW | RTLD_LOCAL);
    if (!lib) lib = dlopen("libMoltenVK.dylib", RTLD_NOW | RTLD_LOCAL);
#else
    void* lib = dlopen("libvulkan.so.1", RTLD_NOW | RTLD_LOCAL);
    if (!lib) lib = dlopen("libvulkan.so", RTLD_NOW | RTLD_LOCAL);
#endif
    if (!lib) return false;
    vkGetInstanceProcAddr = reinterpret_cast<PFN_vkGetInstanceProcAddr>(dlsym(lib, "vkGetInstanceProcAddr"));
#endif
    if (!vkGetInstanceProcAddr) return false;
#define NEMI_VK_LOAD(name) name = reinterpret_cast<PFN_##name>(vkGetInstanceProcAddr(nullptr, #name));
    NEMI_VK_GLOBAL_FUNCS(NEMI_VK_LOAD)
#undef NEMI_VK_LOAD
    return vkCreateInstance != nullptr; // vkEnumerateInstanceVersion is missing on 1.0 loaders
}

bool loadInstanceFunctions(VkInstance instance) {
    bool ok = true;
#define NEMI_VK_LOAD(name) name = reinterpret_cast<PFN_##name>(vkGetInstanceProcAddr(instance, #name)); ok = ok && name;
    NEMI_VK_INSTANCE_FUNCS(NEMI_VK_LOAD)
#undef NEMI_VK_LOAD
    // absent without VK_KHR_surface (offscreen devices); a later offscreen instance keeps a window instance's entries
#define NEMI_VK_LOAD(name) if (auto f = reinterpret_cast<PFN_##name>(vkGetInstanceProcAddr(instance, #name))) name = f;
    NEMI_VK_SURFACE_FUNCS(NEMI_VK_LOAD)
#undef NEMI_VK_LOAD
    return ok;
}

// The entry points are process-wide. The first device gets its own driver entries (vkGetDeviceProcAddr, no loader
// hop). Any later device - a second device next to a live one, e.g. an offscreen compute device beside the window's
// (engine/compute/ComputeRuntime.h) - switches every entry to the loader's trampolines, which dispatch by the handle
// they are called with and so stay valid for every device of the process; device-specific entries of the new device
// would break the first one. Each pointer flips from one valid value to another, so a device in use meanwhile on
// another thread keeps working. Entries the new device lacks (swapchain on headless) keep their earlier value.
static bool g_deviceLoaded = false;

bool loadDeviceFunctions(VkInstance instance, VkDevice device) {
    bool ok = true;
    if (!g_deviceLoaded) {
#define NEMI_VK_LOAD(name) name = reinterpret_cast<PFN_##name>(vkGetDeviceProcAddr(device, #name)); ok = ok && name;
        NEMI_VK_DEVICE_FUNCS(NEMI_VK_LOAD)
#undef NEMI_VK_LOAD
#define NEMI_VK_LOAD(name) name = reinterpret_cast<PFN_##name>(vkGetDeviceProcAddr(device, #name));
        NEMI_VK_SWAPCHAIN_FUNCS(NEMI_VK_LOAD)   // absent on headless devices
#undef NEMI_VK_LOAD
        g_deviceLoaded = ok;
        return ok;
    }
#define NEMI_VK_LOAD(name) if (auto f = reinterpret_cast<PFN_##name>(vkGetInstanceProcAddr(instance, #name))) name = f; else ok = false;
    NEMI_VK_DEVICE_FUNCS(NEMI_VK_LOAD)
#undef NEMI_VK_LOAD
#define NEMI_VK_LOAD(name) if (auto f = reinterpret_cast<PFN_##name>(vkGetInstanceProcAddr(instance, #name))) name = f;
    NEMI_VK_SWAPCHAIN_FUNCS(NEMI_VK_LOAD)
#undef NEMI_VK_LOAD
    return ok;
}

} // namespace nemi::gfx::vk
