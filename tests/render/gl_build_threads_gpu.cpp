// Programs of the GL backend built by threads with contexts of their own and kept in a folder (opengl/build_threads.fdg), on a real EGL
// context: a driver without KHR_parallel_shader_compile draws right as soon as warmPipelineColorStatus says so, a shader that does not
// compile fails there, and a second device takes its programs from the folder, or builds them when the files are spoiled.
#include "engine/gfx/Gfx.h"
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>
#include <array>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <thread>
#include <vector>

using namespace nemi::gfx;

namespace {
constexpr int kSize = 16, kPrograms = 24;
int failures = 0;
void check(bool ok, const std::string& what) {
    if (!ok) { ++failures; std::fprintf(stderr, "FAIL: %s\n", what.c_str()); }
}
struct Context {
    EGLDisplay display = EGL_NO_DISPLAY;
    EGLSurface surface = EGL_NO_SURFACE;
    EGLContext context = EGL_NO_CONTEXT;
    bool init() {
        auto getPlatformDisplay = reinterpret_cast<PFNEGLGETPLATFORMDISPLAYEXTPROC>(
            eglGetProcAddress("eglGetPlatformDisplayEXT"));
        if (getPlatformDisplay) display = getPlatformDisplay(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, nullptr);
        if (display == EGL_NO_DISPLAY) display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
        EGLint major = 0, minor = 0;
        if (display == EGL_NO_DISPLAY || !eglInitialize(display, &major, &minor) || !eglBindAPI(EGL_OPENGL_ES_API)) return false;
        const EGLint configAttribs[] = {EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
            EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8, EGL_DEPTH_SIZE, 24, EGL_NONE};
        EGLConfig config = nullptr; EGLint count = 0;
        if (!eglChooseConfig(display, configAttribs, &config, 1, &count) || count != 1) return false;
        const EGLint surfaceAttribs[] = {EGL_WIDTH, kSize, EGL_HEIGHT, kSize, EGL_NONE};
        surface = eglCreatePbufferSurface(display, config, surfaceAttribs);
        const EGLint contextAttribs[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
        context = eglCreateContext(display, config, EGL_NO_CONTEXT, contextAttribs);
        return surface != EGL_NO_SURFACE && context != EGL_NO_CONTEXT &&
               eglMakeCurrent(display, surface, surface, context) == EGL_TRUE;
    }
    ~Context() {
        if (display == EGL_NO_DISPLAY) return;
        eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (context != EGL_NO_CONTEXT) eglDestroyContext(display, context);
        if (surface != EGL_NO_SURFACE) eglDestroySurface(display, surface);
        eglTerminate(display);
    }
};

const char* kVs = "layout(location=0) in vec2 aPos; void main() { gl_Position = vec4(aPos, 0.0, 1.0); }";
std::string fragment(int i) {
    return "precision highp float; out vec4 c; void main() { c = vec4(" + std::to_string(i) + ".0 / 255.0, 0.5, 1.0, 1.0); }";
}
using Status = Device::PipelineColorWarmStatus;

// Builds kPrograms programs, two pipelines each, and draws with every one.
void run(const std::string& what) {
    auto dev = createGLDevice(Backend::GLES3);
    if (!dev) { check(false, what + ": device"); return; }
    dev->setDeferredShaderBuild(true);
    const float verts[] = {-1, -1, 3, -1, -1, 3};
    BufferDesc vb; vb.type = BufferType::Vertex; vb.size = sizeof verts; vb.data = verts;
    const BufferHandle hVb = dev->createBuffer(vb);
    const auto pipeline = [&](const std::string& fs) {
        ShaderDesc sd; sd.glslVertex = kVs; sd.glslFragment = fs.c_str();
        PipelineDesc pd; pd.shader = dev->createShader(sd); pd.attrCount = 1; pd.stride = 8;
        pd.attrs[0] = {0, VertexFormat::Float2, 0};
        pd.cull = CullMode::None; pd.depthTest = false; pd.depthWrite = false;
        return dev->createPipeline(pd);
    };
    std::vector<PipelineHandle> pipes;
    for (int i = 0; i < 2 * kPrograms; ++i) pipes.push_back(pipeline(fragment(i % kPrograms)));
    const PipelineHandle bad = pipeline("precision highp float; out vec4 c; void main() { c = nothing; }");
    const auto wait = [&](PipelineHandle p) {
        const auto end = std::chrono::steady_clock::now() + std::chrono::seconds(60);
        Status s;
        while ((s = dev->warmPipelineColorStatus(p, PixelFormat::RGBA8)) == Status::Pending && std::chrono::steady_clock::now() < end)
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        return s;
    };
    for (int i = 2 * kPrograms - 1; i >= 0; --i) {
        check(wait(pipes[size_t(i)]) == Status::Ready, what + ": program " + std::to_string(i) + " " + dev->lastError());
        dev->beginFrame(kSize, kSize);
        dev->beginPass(PassDesc{});
        dev->setPipeline(pipes[size_t(i)]);
        dev->setVertexBuffer(hVb, 0);
        dev->draw(3);
        dev->endPass();
        dev->endFrame();
        std::array<uint8_t, 4> p{};
        glReadPixels(8, 8, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, p.data());
        check(p[0] == i % kPrograms && p[2] == 255, what + ": pixel of program " + std::to_string(i) + " is " + std::to_string(p[0]));
    }
    check(wait(bad) == Status::Failed, what + ": a shader that does not compile");
    check(glGetError() == GL_NO_ERROR, what + ": GL error");
    for (int i = 0; i < 8; ++i) pipeline(fragment(100 + i));   // still being built when the device goes
}
} // namespace

int main() {
    namespace fs = std::filesystem;
    const fs::path folder = fs::temp_directory_path() / ("nemi-gl-programs-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    setenv("MESA_EXTENSION_OVERRIDE", "-GL_KHR_parallel_shader_compile", 1);   // else the driver has threads of its own
    setenv("NEMI_GL_BUILD_THREADS", "2", 1);
    setenv("NEMI_GL_PROGRAM_CACHE", folder.string().c_str(), 1);
    {
        Context egl;
        if (!egl.init()) { std::fprintf(stderr, "SKIP: EGL ES3 pbuffer context unavailable\n"); return 77; }
        const auto files = [&] {
            int n = 0;
            if (fs::exists(folder)) for (const auto& f : fs::directory_iterator(folder)) n += f.path().extension() == ".glp";
            return n;
        };
        run("built");
        const int kept = files();
        std::printf("%d programs in the folder\n", kept);
        check(kept >= kPrograms, "programs in the folder: " + std::to_string(kept));
        run("from the folder");
        for (const auto& f : fs::directory_iterator(folder)) std::ofstream(f.path(), std::ios::binary) << "spoiled file";
        run("spoiled files");
        setenv("NEMI_GL_PROGRAM_CACHE", "0", 1);
        run("no folder");
    }
    std::error_code e;
    fs::remove_all(folder, e);
    std::printf(failures ? "gl_build_threads FAILED\n" : "gl_build_threads ok\n");
    return failures != 0;
}
