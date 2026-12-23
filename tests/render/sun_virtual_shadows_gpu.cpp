// Shadows of a host with its own shaders (SunVirtualShadows) on a real backend. See the fixture.
#include "sun_virtual_shadows_fixture.h"
#include <memory>
#if defined(AIVERSE_SUN_VSM_TEST_VULKAN)
#include "engine/gfx/vulkan/Vulkan.h"
#elif defined(__EMSCRIPTEN__)
#include <emscripten.h>
#include <emscripten/html5.h>
#elif !defined(AIVERSE_SUN_VSM_TEST_METAL)
#include <EGL/egl.h>
#endif

namespace {
using aiverse::render::test::SunVirtualShadowsFixture;
std::unique_ptr<aiverse::gfx::Device> device;
std::unique_ptr<SunVirtualShadowsFixture> fixture;
constexpr int pools[] = {1024, 256, 96};
int pool = 0;

// 1: another frame, 0: passed, -1: failed
int advance() {
    try {
        if (!fixture) {
            if (!device->supportsPersistentDepthAtlas()) { std::puts("FAIL: no persistent depth atlas"); return -1; }
            fixture = std::make_unique<SunVirtualShadowsFixture>(*device);
            AIVERSE_TEST_CHECK(fixture->init(pools[pool]));
        }
        if (fixture->step()) return 1;
        fixture->report(); fixture->release(); fixture.reset();
        if (++pool < 3) return 1;
        std::puts("PASS sun_virtual_shadows");
        return 0;
    } catch (const std::exception& e) {
        std::printf("FAIL %s: %s\n", e.what(), device->lastError().c_str());
        return -1;
    }
}
int finish(int result) {
    if (device) device->waitIdle();
    fixture.reset(); device.reset();
    return result ? 1 : 0;
}
} // namespace

#if defined(__EMSCRIPTEN__)
int main() {
    EmscriptenWebGLContextAttributes a; emscripten_webgl_init_context_attributes(&a);
    a.majorVersion = 2; a.antialias = false;
    const auto context = emscripten_webgl_create_context("#canvas", &a);
    if (context <= 0 || emscripten_webgl_make_context_current(context) != EMSCRIPTEN_RESULT_SUCCESS) { std::puts("FAIL: no WebGL2"); return 1; }
    device = aiverse::gfx::createGLDevice(aiverse::gfx::Backend::GLES3);
    if (!device) { std::puts("FAIL: no device"); return 1; }
    emscripten_set_main_loop([] { if (advance() <= 0) emscripten_cancel_main_loop(); }, 0, 0);
    return 0;
}
#else
#if defined(AIVERSE_SUN_VSM_TEST_METAL) && defined(__APPLE__)
#define main() aiverseMain(int,char**)   // PlatformMac.mm owns main()
#endif
int main() {
#if defined(AIVERSE_SUN_VSM_TEST_METAL)
    device = aiverse::gfx::createMetalDevice(nullptr);
#elif defined(AIVERSE_SUN_VSM_TEST_VULKAN)
    std::string error; device = aiverse::gfx::createVulkanDevice({}, &error);
    if (!device) { std::printf("SKIP Vulkan: %s\n", error.c_str()); return 77; }
#else
    const EGLDisplay display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (display == EGL_NO_DISPLAY || !eglInitialize(display, nullptr, nullptr) || !eglBindAPI(EGL_OPENGL_ES_API)) return 77;
    const EGLint attributes[] = {EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_RENDERABLE_TYPE, 0x40, EGL_NONE};
    EGLConfig config = nullptr; EGLint count = 0;
    if (!eglChooseConfig(display, attributes, &config, 1, &count) || count < 1) return 77;
    const EGLint size[] = {EGL_WIDTH, 8, EGL_HEIGHT, 8, EGL_NONE}, version[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
    const EGLSurface surface = eglCreatePbufferSurface(display, config, size);
    const EGLContext context = eglCreateContext(display, config, EGL_NO_CONTEXT, version);
    if (surface == EGL_NO_SURFACE || context == EGL_NO_CONTEXT || !eglMakeCurrent(display, surface, surface, context)) return 77;
    device = aiverse::gfx::createGLDevice(aiverse::gfx::Backend::GLES3);
#endif
    if (!device) { std::puts("FAIL: no device"); return 1; }
    int state = 1;
    while (state == 1) state = advance();
    return finish(state);
}
#endif
