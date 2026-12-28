#pragma once
// Draws one full-screen triangle with a pair of GLSL shaders, as the GL backend gives them to the driver, and reads the
// colours back as floats. For tests of the shaders in Fledge (engine/render/shaders).
#include "engine/gfx/ColorSpace.h"
#include "engine/gfx/GlesShaderPrelude.h"
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

struct ShaderPicture {
    EGLDisplay display = EGL_NO_DISPLAY;
    EGLContext context = EGL_NO_CONTEXT;

    // False where there is no OpenGL ES 3 or it cannot draw to floats.
    bool open() {
        display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
        if (display == EGL_NO_DISPLAY || !eglInitialize(display, nullptr, nullptr) || !eglBindAPI(EGL_OPENGL_ES_API)) return false;
        const EGLint wanted[] = {EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT, EGL_NONE};
        EGLConfig config = nullptr;
        EGLint count = 0;
        if (!eglChooseConfig(display, wanted, &config, 1, &count) || !count) return false;
        const EGLint three[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
        context = eglCreateContext(display, config, EGL_NO_CONTEXT, three);
        if (context == EGL_NO_CONTEXT || !eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, context)) return false;
        const auto* names = reinterpret_cast<const char*>(glGetString(GL_EXTENSIONS));
        return names && std::strstr(names, "GL_EXT_color_buffer_float");
    }

    static GLuint compile(GLenum stage, const char* body, bool hdr) {
        const std::string text = std::string(nemi::gfx::kGlesShaderPrelude) + nemi::gfx::colorShaderPrefix(false, hdr) + body;
        const char* source = text.c_str();
        const GLuint shader = glCreateShader(stage);
        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);
        GLint good = 0;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &good);
        if (good) return shader;
        char log[4000]{};
        glGetShaderInfoLog(shader, sizeof log, nullptr, log);
        std::fprintf(stderr, "%s\n", log);
        return 0;
    }

    // Four floats for each pixel, the lowest row first; empty if the shaders do not build. `uniforms` is block U0, `mask` a
    // picture of the same size for tex0 with four bytes for each pixel.
    std::vector<float> draw(const char* vertex, const char* fragment, bool hdr, const void* uniforms, size_t bytes, int width, int height,
                            const std::vector<unsigned char>& mask = {}) {
        const GLuint vs = compile(GL_VERTEX_SHADER, vertex, hdr), fs = compile(GL_FRAGMENT_SHADER, fragment, hdr);
        if (!vs || !fs) return {};
        const GLuint program = glCreateProgram();
        glAttachShader(program, vs);
        glAttachShader(program, fs);
        glLinkProgram(program);
        GLint good = 0;
        glGetProgramiv(program, GL_LINK_STATUS, &good);
        const GLuint block = good ? glGetUniformBlockIndex(program, "U0") : GL_INVALID_INDEX;
        if (block == GL_INVALID_INDEX) return {};
        glUniformBlockBinding(program, block, 0);
        GLuint target, frame, buffers[2];
        glGenTextures(1, &target);
        glBindTexture(GL_TEXTURE_2D, target);
        glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA32F, width, height);
        glGenFramebuffers(1, &frame);
        glBindFramebuffer(GL_FRAMEBUFFER, frame);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, target, 0);
        glGenBuffers(2, buffers);
        glBindBuffer(GL_UNIFORM_BUFFER, buffers[0]);
        glBufferData(GL_UNIFORM_BUFFER, GLsizeiptr(bytes), uniforms, GL_STATIC_DRAW);
        glBindBufferBase(GL_UNIFORM_BUFFER, 0, buffers[0]);
        GLuint picture = 0;
        if (!mask.empty()) {
            glGenTextures(1, &picture);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, picture);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, mask.data());
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        }
        const float corners[] = {-1, -1, 3, -1, -1, 3};
        glBindBuffer(GL_ARRAY_BUFFER, buffers[1]);
        glBufferData(GL_ARRAY_BUFFER, sizeof corners, corners, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
        glViewport(0, 0, width, height);
        glUseProgram(program);
        if (picture) glUniform1i(glGetUniformLocation(program, "tex0"), 0);
        glClearColor(0, 0, 0, 0);
        glClear(GL_COLOR_BUFFER_BIT);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        std::vector<float> out(size_t(width) * size_t(height) * 4);
        glReadPixels(0, 0, width, height, GL_RGBA, GL_FLOAT, out.data());
        const bool failed = glGetError() != GL_NO_ERROR;
        glDeleteBuffers(2, buffers);
        glDeleteFramebuffers(1, &frame);
        glDeleteTextures(1, &target);
        if (picture) glDeleteTextures(1, &picture);
        glDeleteProgram(program);
        glDeleteShader(vs);
        glDeleteShader(fs);
        return failed ? std::vector<float>{} : out;
    }

    ~ShaderPicture() {
        if (display == EGL_NO_DISPLAY) return;
        eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (context != EGL_NO_CONTEXT) eglDestroyContext(display, context);
        eglTerminate(display);
    }
};
