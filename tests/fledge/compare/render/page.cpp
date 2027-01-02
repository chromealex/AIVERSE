#include "engine/render/LumaWeaveHybridAoAutoAlphaAtlas.h"
#if __has_include("engine/fledge/x_page_game.fdg")
#define NEW 1
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#endif
#include "trace_device.h"
#include <random>
using namespace nemi;
using namespace nemi::render;
using namespace nemi::render::hybrid;
#ifdef NEW
bool HybridAoResourceAlphaPolicy::valid() const { return false; }
#endif
static std::mt19937 r;
static uint32_t below(uint32_t n) { return uint32_t(r() % n); }
static bool one(uint32_t n) { return below(n) == 0; }
static std::vector<double> script, said;
template<class T> static T w(T x) { script.push_back(double(x)); return x; }
static void p(double x) { said.push_back(x); }
static void page(const std::optional<HybridAoAlphaPage>& x) {
    if (!x) return p(-1);
    for (double v : {double(x->offset), double(x->width), double(x->height), double(x->flags), double(x->uvError), double(x->alphaError), double(x->certified)}) p(v);
}
static std::vector<uint8_t> bytes(size_t n, int kind) {
    std::vector<uint8_t> out(n);
    const uint8_t flat = uint8_t(r());
    for (auto& x : out) x = uint8_t(kind == 0 ? r() : kind == 1 ? flat : one(3) ? 0 : 255);
    if (one(60) && n) out.pop_back();
    w(out.size());
    for (auto x : out) w(int(x));
    return out;
}
int main() {
    static_assert(sizeof(ModelAlphaCoverage) == 80);
    size_t pages = 0, atlases = 0, cells = 0, kept = 0, seen = 0;
    for (int game = 0; game < 4000; ++game) {
        r.seed(uint32_t(game) + 5000), script.clear(), said.clear();
        TraceDevice d;
        struct Atlas : HybridAoAutoAlphaAtlas {} q;
        std::vector<std::shared_ptr<const ModelAlphaCoverage>> all;
        const bool big = game % 800 == 7;
        const int mode = int(below(3)), tight = int(below(3));
        const int ops = w(big ? 24 : 3 + int(below(40)));
        for (int op = 0; op < ops; ++op) {
            int what = big ? (op < 12 ? 0 : op == 12 ? 2 : op == 20 ? 4 : op == 21 ? 1 : 3) : op == 0 ? 0 : op == 1 ? 2 : int(below(14));
            if (what > 7) what = what < 10 ? 0 : what < 12 ? 3 : 7;
            if ((what == 5 || what == 6) && !one(3)) what = 3;
            w(what), p(-77);
            if (what == 0) {
                const uint32_t x = w(big ? 4096u : one(40) ? 0u : 1 + below(one(4) ? 90 : 9)), y = w(big ? 2048u : 1 + below(one(4) ? 70 : 9));
                const int kind = int(below(3));
                std::vector<uint8_t> px;
                if (big) { px.resize(size_t(x) * y * 4); for (size_t i = 0; i < px.size(); ++i) px[i] = uint8_t(i * 7); w(-double(px.size())); }
                else px = bytes(size_t(x) * y * 4, kind);
                const bool near = w(one(2)), repeat = w(one(2)), copies = w(!one(3));
                const uint8_t lo = uint8_t(w(one(6) ? int(below(256)) : 255)), hi = uint8_t(w(one(6) ? int(below(256)) : 0));
                std::vector<std::vector<uint8_t>> data;
                std::vector<ModelAlphaMipView> mips;
                if ((copies || one(20)) && !one(3) && !big) {
                    uint32_t a = x, b = y;
                    while (a > 1 || b > 1) {
                        a = std::max(1u, a / 2), b = std::max(1u, b / 2);
                        if (one(60)) ++a;
                        mips.push_back({a, b, {}, one(3) ? 1u : 4u, 0});
                        if (mips.back().stride == 4) mips.back().alphaOffset = one(4) ? below(4) : 3;
                        if (one(12)) break;
                    }
                }
                w(mips.size());
                data.reserve(20);
                for (auto& m : mips) {
                    w(m.width), w(m.height), w(m.stride), w(m.alphaOffset);
                    data.push_back(bytes(size_t(m.width) * m.height * m.stride, kind)), m.pixels = data.back();
                }
                all.push_back(retainModelAlphaCoverage(x, y, px, near, repeat, copies, lo, hi, mips));
                const auto& c = all.back();
                if (!c) p(-1);
                else {
                    ++kept;
                    for (size_t v : {size_t(c->width), size_t(c->height), size_t(c->mipLo), size_t(c->mipHi), size_t(c->baseRedMax), c->alpha.size(), size_t(c->spatial.width), size_t(c->spatial.height), c->spatial.cells.size()}) p(double(v));
                    uint64_t sum = 0;
                    for (auto v : c->alpha) sum = (sum * 31 + v) % 1000003;
                    for (auto v : c->spatial.cells) sum = (sum * 31 + v) % 1000003;
                    p(double(sum));
                }
            }
            if (what == 1) all[size_t(w(int(below(uint32_t(all.size())))))].reset();
            if (what == 2) {
                HybridAoResourceAlphaPolicy y;
                const uint64_t domain = w(uint64_t(one(30) ? 0 : one(9) ? 2 : 1));
                y.enabled = w(!one(30)), y.mode = HybridAoResourceAlphaMode(w(one(12) ? int(below(4)) : big ? 1 : mode));
                y.maxTexels = w(tight ? 2097152u : 1 + below(200)), y.maxPages = w(tight == 1 ? 1 + below(4) : 4096u), y.epoch = w(uint64_t(one(30) ? 0 : 1));
                y.uvError = float(w(double(one(40) ? .3f : 1e-6f))), y.alphaError = float(w(double(1e-5f)));
                p(q.begin(domain, y));
            }
            if (what == 3) { const auto x = q.resolveCoverage(all[size_t(w(int(below(uint32_t(all.size())))))]); page(x); if (x) ++pages, cells += x->flags >> 4; }
            if (what == 4) {
                const auto a = q.seal();
                if (!a) p(-1);
                else {
                    ++atlases, p(double(a->revision)), p(double(a->texels.size()));
                    uint64_t sum = 0;
                    for (auto v : a->texels) sum = (sum * 31 + v) % 1000003;
                    p(double(sum));
                }
            }
            if (what == 5) q.cancel();
            if (what == 6) q.reset();
            if (what == 7) {
                const int i = one(12) ? -1 : int(below(uint32_t(all.size())));
                w(i);
                Model m;
                Image im;
                if (i >= 0) im.rayAlphaCoverage = all[size_t(i)];
                const auto* c = im.rayAlphaCoverage.get();
                const bool small = one(3);
                const uint32_t card = 100 + uint32_t(op) * 2, mask = card + 1;
                im.tex = {w(one(20) ? 0u : card)}, im.virtualAlphaMask = {w(one(20) ? 0u : mask)}, im.rayAlphaTexture = {w(one(20) ? 7u : small ? mask : card)};
                im.width = w(int(c ? c->width : 4) + one(30)), im.height = w(int(c ? c->height : 4)), im.nearest = w((c && c->nearest) != one(30)), im.repeat = w((c && c->repeat) != one(30));
                im.proceduralGraphRetired = w(one(30)), im.gpuCompressed = w(one(30)), im.importedLinearRadiance = w(one(30)), im.virtualFallbackMaxDimension = w(small ? 2 : 0), im.virtualFallbackPreserveAlpha = w(!one(12));
                for (uint32_t id : {card, mask}) {
                    gfx::TextureInfo t;
                    t.width = im.width + one(40), t.height = im.height, t.format = (id == mask) != one(40) ? gfx::PixelFormat::R8 : gfx::PixelFormat::RGBA8;
                    if (!one(40)) d.textures[id] = t;
                }
                m.images.push_back(im);
                Material look;
                look.baseTex = w(one(12)) ? -1 : 0;
                const auto x = q.resolve(d, m, look);
                page(x), seen += bool(x);
            }
            p(q.texelCount()), p(q.pageCount()), p(q.spatialPageCount()), p(double(modelAlphaCoverageBytes.load()));
        }
#ifdef NEW
        gfx::DeviceDoor door(d);
        const fledge::detail::ThreadMemory memory;
        const auto got = nemi_fdg_page_game(door.door(), {script.data(), int64_t(script.size())});
        said.assign(got.ptr, got.ptr + got.len);
#endif
        uint64_t h = 14695981039346656037ull;
        for (double x : said) { if (x == 0) x = 0; uint64_t b; std::memcpy(&b, &x, 8); h = (h ^ b) * 1099511628211ull, h ^= h >> 29; }
        std::printf("%d %016llx %zu\n", game, (unsigned long long)h, said.size());
    }
    std::fprintf(stderr, "kept %zu pages %zu cells %zu atlases %zu textures %zu\n", kept, pages, cells, atlases, seen);
    std::fflush(stdout), std::_Exit(0);
}
