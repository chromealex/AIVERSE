#include "NativeHotReload.h"
#include "NativeAbi.h"
#include "engine/pack/Sha256.h"
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif
#if defined(_WIN32)
#include <windows.h>
#elif !defined(__EMSCRIPTEN__)
#include <dlfcn.h>
#endif

namespace aiverse::game {

// Platform gate only; hosts use it in Debug builds (GameClient: !NDEBUG), tests in any configuration.
#if defined(__EMSCRIPTEN__) || defined(__ANDROID__) || (defined(__APPLE__) && defined(TARGET_OS_IPHONE) && TARGET_OS_IPHONE)
bool nativeHotReloadAvailable() noexcept { return false; }
std::optional<LoadedNativeCode> loadNativeCode(const std::string&, const std::string&, std::string* why) {
    if (why) *why = "native hot reload is available only on desktop platforms";
    return std::nullopt;
}
#else
bool nativeHotReloadAvailable() noexcept { return true; }

namespace {
struct Library {
#if defined(_WIN32)
    HMODULE h = nullptr;
    void* symbol(const char* n) const { return reinterpret_cast<void*>(GetProcAddress(h, n)); }
#else
    void* h = nullptr;
    void* symbol(const char* n) const { return dlsym(h, n); }
#endif
    // Never unloaded while the process runs (see NativeHotReload.h).
};
} // namespace

std::optional<LoadedNativeCode> loadNativeCode(const std::string& path, const std::string& expectedId, std::string* why) {
    auto fail = [&](const std::string& r) -> std::optional<LoadedNativeCode> { if (why) *why = r; return std::nullopt; };
    std::ifstream in(path, std::ios::binary);
    if (!in) return fail("cannot read the library");
    const std::string bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    if (bytes.empty() || bytes.size() > (256u << 20)) return fail("library size");
    const auto digest = pack::sha256(bytes.data(), bytes.size());
    const std::string hash = pack::toHex(digest.data(), digest.size());
    namespace fs = std::filesystem;
    std::error_code ec;
    const fs::path copy = fs::temp_directory_path(ec) /
                          ("aiverse-live-" + expectedId + "-" + hash.substr(0, 16) + fs::path(path).extension().string());
    if (ec) return fail("no temporary folder");
    if (!fs::exists(copy, ec)) {
        std::ofstream out(copy, std::ios::binary);
        out.write(bytes.data(), std::streamsize(bytes.size()));
        if (!out) return fail("cannot stage the library copy");
    }
    auto lib = std::make_shared<Library>();
#if defined(_WIN32)
    lib->h = LoadLibraryW(copy.wstring().c_str());
#else
    lib->h = dlopen(copy.string().c_str(), RTLD_NOW | RTLD_LOCAL);
#endif
    if (!lib->h) return fail("the library does not load (missing engine symbols? build the host with exports)");
    using Entry = const AiverseNativeModuleAbi* (*)();
    const auto entry = reinterpret_cast<Entry>(lib->symbol(kNativeModuleAbiSymbol));
    if (!entry) return fail("no aiverse_native_module_abi_v1 export");
    const AiverseNativeModuleAbi* abi = entry();
    if (!abi || abi->abi != kNativeModuleAbi) return fail("native module ABI version differs");
    if (abi->moduleSize != sizeof(NativeModule) || abi->stateSize != sizeof(NativeState))
        return fail("NativeModule layout differs from this engine");
    if (!abi->toolchain || std::strcmp(abi->toolchain, nativeToolchainId()) != 0)
        return fail("built with another compiler or standard library");
    if (!abi->id || expectedId != abi->id) return fail("module id differs");
    if (!abi->create || !abi->destroy) return fail("incomplete ABI table");
    NativeModule* raw = abi->create();
    if (!raw) return fail("factory returned null");
    LoadedNativeCode out;
    out.id = abi->id;
    out.version = abi->version;
    out.sha256 = hash;
    out.instance = std::shared_ptr<NativeModule>(raw, [lib, destroy = abi->destroy](NativeModule* m) { destroy(m); });
    return out;
}
#endif

std::vector<std::string> offerNativeCodeFolder(NativeModules& modules, const std::string& folder, const std::string& id,
                                               std::string* why) {
    std::vector<std::string> offered;
    namespace fs = std::filesystem;
    std::error_code ec;
    for (const auto& item : fs::directory_iterator(folder, ec)) {
        const std::string name = item.path().filename().string();
        const std::string ext = item.path().extension().string();
        if (!item.is_regular_file() || (ext != ".so" && ext != ".dylib" && ext != ".dll")) continue;
        if (name.rfind(id + ".", 0) != 0 && name.rfind("lib" + id + ".", 0) != 0) continue;
        auto code = loadNativeCode(item.path().string(), id, why);
        if (!code) continue;
        if (modules.offerCode(id, code->sha256, code->instance, why)) offered.push_back(code->sha256);
    }
    return offered;
}

} // namespace aiverse::game
