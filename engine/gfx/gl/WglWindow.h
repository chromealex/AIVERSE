#pragma once
#if defined(_WIN32)
#include "../Gfx.h"
#include "GLApi.h"
#include <stdexcept>

namespace aiverse::gfx {
// Windows permits SetPixelFormat only once for a window. Studio can
// destroy and reopen a device without destroying the underlying child.
inline HGLRC createWglCoreContext(HDC dc, int interval) {
    if (!dc) return nullptr;
    if (!GetPixelFormat(dc)) {
        PIXELFORMATDESCRIPTOR pfd{};
        pfd.nSize=sizeof pfd; pfd.nVersion=1;
        pfd.dwFlags=PFD_DRAW_TO_WINDOW|PFD_SUPPORT_OPENGL|PFD_DOUBLEBUFFER;
        pfd.iPixelType=PFD_TYPE_RGBA; pfd.cColorBits=32; pfd.cDepthBits=24; pfd.cStencilBits=8;
        const int format=ChoosePixelFormat(dc,&pfd);
        if (!format || !SetPixelFormat(dc,format,&pfd)) return nullptr;
    }
    const HDC previousDC=wglGetCurrentDC();
    const HGLRC previous=wglGetCurrentContext();
    HGLRC bootstrap=wglCreateContext(dc);
    if (!bootstrap) return nullptr;
    if (!wglMakeCurrent(dc,bootstrap)) { wglDeleteContext(bootstrap);return nullptr; }
    using Create=HGLRC(WINAPI*)(HDC,HGLRC,const int*);
    const auto create=reinterpret_cast<Create>(wglGetProcAddress("wglCreateContextAttribsARB"));
    const int attributes[]={0x2091,3,0x2092,3,0x9126,0x1,0}; // core 3.3
    HGLRC context=create?create(dc,nullptr,attributes):nullptr;
    wglMakeCurrent(nullptr,nullptr);
    wglDeleteContext(bootstrap);
    if (!context || !wglMakeCurrent(dc,context) || !loadGLFunctions()) {
        wglMakeCurrent(previousDC,previous);
        if (context) wglDeleteContext(context);
        if (previous) loadGLFunctions();
        return nullptr;
    }
    using Swap=BOOL(WINAPI*)(int);
    if (auto set=reinterpret_cast<Swap>(wglGetProcAddress("wglSwapIntervalEXT"))) set(interval);
    return context;
}

class WglWindow {
public:
    explicit WglWindow(HWND window) : window_(window), dc_(GetDC(window)), owner_(GetCurrentThreadId()) {
        // Studio schedules all child views together, without per-child vsync.
        context_=createWglCoreContext(dc_,0);
        if (!context_) {
            if(dc_)ReleaseDC(window_,dc_);
            throw std::runtime_error("Studio requires a Vulkan or OpenGL 3.3 driver");
        }
    }
    WglWindow(const WglWindow&)=delete;
    WglWindow& operator=(const WglWindow&)=delete;
    ~WglWindow() {
        if (wglGetCurrentContext()==context_) wglMakeCurrent(nullptr,nullptr);
        wglDeleteContext(context_);
        ReleaseDC(window_,dc_);
    }
    bool activate() const {
        if (GetCurrentThreadId()!=owner_) return false;
        if (wglGetCurrentContext()==context_) return true;
        if (!wglMakeCurrent(dc_,context_)) return false;
        if (loadGLFunctions()) return true;
        wglMakeCurrent(nullptr,nullptr);
        return false;
    }
    bool present() const { return activate() && SwapBuffers(dc_); }
private:
    HWND window_;
    HDC dc_;
    DWORD owner_;
    HGLRC context_=nullptr;
};

std::unique_ptr<Device> createWglWindowDevice(HWND window);
bool activateWglDevice(Device& device);
// Destination is borrowed until this call returns. Never retain its GL name.
bool blitWglColor(Device& device,TextureHandle source,GLuint destination,int width,int height);
} // namespace aiverse::gfx
#endif
