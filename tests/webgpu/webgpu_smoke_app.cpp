// WebGPU web backend smoke app (docs/webgpu.md, stage W1). Production platform + Device, standard shell.
// Clears the screen to a known colour through the platform's frame loop and logs which backend the
// platform picked, so tools/webgpu/smoke.mjs can check both the WebGPU path (?gfx=webgpu) and the
// WebGL2 fallback (navigator.gpu removed, or ?gfx=webgl2) on the same build.
#include "engine/platform/Platform.h"
#include "engine/gfx/Gfx.h"

#include <cstdint>
#include <cstdio>
#include <vector>
#include <emscripten.h>

using namespace aiverse;

namespace {
const char* backendName(gfx::Backend b) {
    switch (b) {
    case gfx::Backend::WebGPU: return "webgpu";
    case gfx::Backend::GLES3: return "webgl2";
    default: return "other";
    }
}
uint64_t g_frames = 0;
}

int aiverseMain(int, char**) {
    platform::AppConfig cfg;
    cfg.title = "AIVERSE WebGPU smoke";
    platform::AppCallbacks cb;
    cb.init = [](gfx::Device& d) {
        // Exercise the resource paths of W1: a vertex buffer with an unaligned update and an RGBA8 texture.
        const float tri[9] = {0, 0, 0, 1, 0, 0, 0, 1, 0};
        gfx::BufferDesc bd;
        bd.type = gfx::BufferType::Vertex;
        bd.usage = gfx::Usage::Dynamic;
        bd.size = sizeof tri;
        bd.data = tri;
        const gfx::BufferHandle b = d.createBuffer(bd);
        const uint8_t three[3] = {1, 2, 3};
        d.updateBuffer(b, three, 3, 5);       // unaligned offset and size
        d.updateBuffer(b, tri, sizeof tri, 64); // grows the dynamic buffer
        const uint8_t px[16] = {255, 0, 0, 255, 0, 255, 0, 255, 0, 0, 255, 255, 255, 255, 255, 255};
        gfx::TextureDesc td;
        td.width = 2; td.height = 2; td.data = px;
        const gfx::TextureHandle t = d.createTexture(td);
        d.updateTexture(t, 1, 1, 1, 1, px, 4);
        std::printf("[webgpu-smoke] init backend=%s name=%s buffer=%d texture=%d\n", backendName(d.info().backend),
                    d.info().name.c_str(), int(b.valid()), int(t.valid()));
        EM_ASM({ Module.aiverseSmokeBackend = UTF8ToString($0); }, backendName(d.info().backend));
    };
    cb.frame = [](gfx::Device& d, double) {
        gfx::PassDesc p;
        p.clearColor[0] = 0.0f; p.clearColor[1] = 0.5f; p.clearColor[2] = 1.0f; p.clearColor[3] = 1.0f;
        d.beginPass(p);
        d.endPass();
        if (++g_frames == 45) {
            // Read the presented frame back through the device (headless browsers do not composite
            // WebGPU canvases into screenshots): the centre pixel must be the clear colour.
            d.captureNextFrame([](int w, int h, std::vector<uint8_t> rgba) {
                int r = -1, g = -1, b = -1;
                if (w > 0 && h > 0 && rgba.size() >= size_t(w) * h * 4) {
                    const size_t o = (size_t(h / 2) * w + w / 2) * 4;
                    r = rgba[o]; g = rgba[o + 1]; b = rgba[o + 2];
                }
                std::printf("[webgpu-smoke] capture %dx%d centre=%d,%d,%d\n", w, h, r, g, b);
                EM_ASM({ Module.aiverseSmokePixel = new Array(3); Module.aiverseSmokePixel[0] = $0; Module.aiverseSmokePixel[1] = $1; Module.aiverseSmokePixel[2] = $2; }, r, g, b);
            });
        }
        if (g_frames % 30 == 0) {
            std::printf("[webgpu-smoke] frame=%llu backend=%s\n", static_cast<unsigned long long>(g_frames),
                        backendName(d.info().backend));
            EM_ASM({ Module.aiverseSmokeFrames = $0; }, double(g_frames));
        }
    };
    return platform::run(cfg, std::move(cb));
}
