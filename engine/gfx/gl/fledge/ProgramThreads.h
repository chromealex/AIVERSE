// Threads that build GLES programs for drivers that cannot do it in the background, and the files with the binaries of programs
// (NEMI_GL_PROGRAM_CACHE, NEMI_GL_BUILD_THREADS; Android sets them). opengl/shaders.fdg decides what is built and kept, see Host there.
#pragma once
#if defined(__linux__)
#include "engine/gfx/fledge/Arguments.h"
#include "engine/gfx/gl/GLApi.h"
#include "engine/gfx/gl/ProgramBuildPool.h"
#include <EGL/egl.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <memory>
#include <string>
#include <sys/stat.h>
#include <unordered_map>

namespace nemi::gfx::detail {

class ProgramThreads {
public:
    explicit ProgramThreads(int usual) {
        if (const char* d = std::getenv("NEMI_GL_PROGRAM_CACHE"); d && *d && std::strcmp(d, "0") != 0) {
            folder_ = d;
            ::mkdir(d, 0700);   // a folder that was named may not exist yet
        }
        if (const char* t = std::getenv("NEMI_GL_BUILD_THREADS")) usual = std::atoi(t);
        threads_ = std::max(0, std::min(usual, int(std::thread::hardware_concurrency()) - 1));
    }
    bool keeps() const { return !folder_.empty(); }

    // Each thread has a context of its own on a surface of 1x1 and gives back the binary of the linked program. One thread was the
    // fastest on an Adreno 610: with three the driver makes them wait for each other.
    bool start() {
        GLint formats = 0;
        glGetIntegerv(GL_NUM_PROGRAM_BINARY_FORMATS, &formats);
        const EGLDisplay display = eglGetCurrentDisplay();
        if (threads_ <= 0 || formats <= 0 || display == EGL_NO_DISPLAY) return false;
        const EGLint wanted[] = {EGL_RENDERABLE_TYPE, 0x40 /* EGL_OPENGL_ES3_BIT_KHR */, EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_NONE};
        EGLConfig config = nullptr;
        EGLint n = 0;
        if (!eglChooseConfig(display, wanted, &config, 1, &n) || n == 0) return false;
        struct Own { EGLContext context = EGL_NO_CONTEXT; EGLSurface surface = EGL_NO_SURFACE; };
        static thread_local Own own;
        auto pool = std::make_unique<ProgramBuildPool>();
        const int live = pool->start(threads_,
            [display, config] {
                const EGLint context[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
                const EGLint size[] = {EGL_WIDTH, 1, EGL_HEIGHT, 1, EGL_NONE};
                eglBindAPI(EGL_OPENGL_ES_API);
                own.context = eglCreateContext(display, config, EGL_NO_CONTEXT, context);
                if (own.context == EGL_NO_CONTEXT) return false;
                own.surface = eglCreatePbufferSurface(display, config, size);
                if (own.surface != EGL_NO_SURFACE && eglMakeCurrent(display, own.surface, own.surface, own.context)) return true;
                if (own.surface != EGL_NO_SURFACE) eglDestroySurface(display, own.surface);
                eglDestroyContext(display, own.context);
                return false;
            },
            [folder = folder_](ProgramBuildJob& j) { link(folder, j); },
            [display] {
                eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
                eglDestroySurface(display, own.surface);
                eglDestroyContext(display, own.context);
            });
        if (live <= 0) return false;
        pool_ = std::move(pool);
        std::printf("[gfx] %d program build threads\n", live);
        return true;
    }
    void frame() {
        if (!pool_) return;
        pool_->frame();
        if (built_ == told_) return;
        told_ = built_;
        std::printf("[gfx] %u programs built on threads (%.0f ms there), %u stored, %u shaders shared a program\n", built_, ms_, stored_, shared_);
    }

    // Shaders often have the same text: one job serves all of them.
    int64_t build(std::string vertex, std::string fragment, int64_t key) {
        if (!pool_) return 0;
        auto& last = byKey_[key];
        std::shared_ptr<ProgramBuildJob> j = last.lock();
        if (j && j->state.load() != ProgramBuildJob::Claimed) ++shared_;
        else last = j = pool_->submit(std::move(vertex), std::move(fragment), uint64_t(key));
        if (byKey_.size() > 512) std::erase_if(byKey_, [](const auto& x) { return x.second.expired(); });
        jobs_[++lastJob_] = j;
        return lastJob_;
    }
    int64_t job(int what, int64_t id) {
        const auto found = jobs_.find(id);
        if (found == jobs_.end()) return what == State;
        auto& j = *found->second;
        if (what == Want) { pool_->want(found->second); return 0; }
        if (what == State) return j.done() || j.state.load() == ProgramBuildJob::Claimed;
        bool ok = j.done();
        if (!ok && !ProgramBuildPool::claim(j) && j.state.load() != ProgramBuildJob::Claimed) {
            pool_->wait(j);
            ok = true;
        }   // else it was still queued: faster to build it here
        if (ok && !j.counted) { j.counted = true; ++built_; ms_ += j.ms; stored_ += j.stored; }
        if (ok && j.ok) return 1;
        jobs_.erase(found);
        return 0;
    }
    // Row: data, bytes, format.
    bool binary(int64_t id, int64_t key, int64_t* row) {
        if (const auto found = jobs_.find(id); found != jobs_.end()) {
            taken_ = found->second;
            jobs_.erase(found);
            fill(row, taken_->binary, taken_->format);
            return true;
        }
        if (id || folder_.empty()) return false;
        std::ifstream f(path(folder_, uint64_t(key)), std::ios::binary);
        if (!f || !row) return bool(f);
        uint32_t format = 0;
        f.read(reinterpret_cast<char*>(&format), sizeof format);
        file_.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
        if (file_.empty()) return false;
        fill(row, file_, format);
        return true;
    }
    bool keep(int64_t key, uint32_t format, const char* data, size_t bytes) {
        if (folder_.empty()) return false;
        if (!bytes) return std::remove(path(folder_, uint64_t(key)).c_str()) == 0;
        return write(folder_, uint64_t(key), format, data, bytes);
    }

private:
    enum { Want, State, Take };   // shaders.fdg

    static void fill(int64_t* row, std::vector<char>& data, uint32_t format) {
        row[0] = reinterpret_cast<intptr_t>(data.data());
        row[1] = int64_t(data.size());
        row[2] = format;
    }
    static GLuint compile(GLenum type, const std::string& text) {
        const char* p = text.c_str();
        const GLuint id = glCreateShader(type);
        glShaderSource(id, 1, &p, nullptr);
        glCompileShader(id);
        return id;
    }
    static void link(const std::string& folder, ProgramBuildJob& j) {
        const auto start = std::chrono::steady_clock::now();
        const GLuint vertex = compile(GL_VERTEX_SHADER, j.vs), fragment = compile(GL_FRAGMENT_SHADER, j.fs), program = glCreateProgram();
        glAttachShader(program, vertex);
        glAttachShader(program, fragment);
        glProgramParameteri(program, GL_PROGRAM_BINARY_RETRIEVABLE_HINT, GL_TRUE);
        glLinkProgram(program);
        GLint ok = 0, bytes = 0;
        glGetProgramiv(program, GL_LINK_STATUS, &ok);
        if (ok) glGetProgramiv(program, GL_PROGRAM_BINARY_LENGTH, &bytes);
        if (bytes > 0) {
            j.binary.resize(size_t(bytes));
            GLsizei got = 0;
            glGetProgramBinary(program, bytes, &got, &j.format, j.binary.data());
            j.binary.resize(size_t(std::max<GLsizei>(got, 0)));
            j.ok = got > 0;
            // Kept here: this run may never draw with the program.
            if (j.ok) j.stored = write(folder, j.key, j.format, j.binary.data(), j.binary.size());
        }
        glDeleteShader(vertex);
        glDeleteShader(fragment);
        glDeleteProgram(program);
        glFinish();
        j.ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
    }
    static std::string path(const std::string& folder, uint64_t key) {
        char name[32];
        std::snprintf(name, sizeof name, "%016llx.glp", static_cast<unsigned long long>(key));
        return folder + "/" + name;
    }
    static bool write(const std::string& folder, uint64_t key, uint32_t format, const char* data, size_t bytes) {   // any thread
        if (folder.empty() || !bytes) return false;
        const std::string to = path(folder, key), part = to + ".tmp";
        {
            std::ofstream f(part, std::ios::binary | std::ios::trunc);
            f.write(reinterpret_cast<const char*>(&format), sizeof format);
            f.write(data, std::streamsize(bytes));
            if (!f) { f.close(); std::remove(part.c_str()); return false; }
        }
        return std::rename(part.c_str(), to.c_str()) == 0;
    }

    std::string folder_;
    int threads_ = 0;
    std::unique_ptr<ProgramBuildPool> pool_;
    std::map<int64_t, std::weak_ptr<ProgramBuildJob>> byKey_;
    std::unordered_map<int64_t, std::shared_ptr<ProgramBuildJob>> jobs_;
    std::shared_ptr<ProgramBuildJob> taken_;
    std::vector<char> file_;
    int64_t lastJob_ = 0;
    uint32_t built_ = 0, stored_ = 0, shared_ = 0, told_ = 0;
    double ms_ = 0;
};

} // namespace nemi::gfx::detail
#endif
