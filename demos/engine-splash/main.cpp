// Small browser viewer for the engine's actual CPU splash timeline. No game or renderer startup.
#include "engine/splash/SplashData.h"
#include <emscripten.h>

using namespace aiverse::splash;

extern "C" EMSCRIPTEN_KEEPALIVE void drawIntro(float seconds, int width, int height) {
    static const Spec spec = projectSpec({});
    static const std::vector<ImageSize> sizes{{1536, 512}};
    for (const DrawItem& d : evaluate(spec, sizes, seconds, float(width), float(height))) {
        EM_ASM({
            const ctx = Module.ctx; const image = Module.image;
            ctx.save();
            ctx.translate($0, $1);
            ctx.rotate($2);
            ctx.globalAlpha = Math.min(1, $3);
            ctx.drawImage(image, $4 * image.width, $5 * image.height,
                          ($6 - $4) * image.width, ($7 - $5) * image.height,
                          -$8 / 2, -$9 / 2, $8, $9);
            ctx.restore();
        }, d.cx, d.cy, d.rotation, d.opacity, d.uv[0], d.uv[1], d.uv[2], d.uv[3], d.w, d.h);
    }
}
