#include "FileRules.h"
#include "apps/editor/fledge/BuildFiles.h"
#include "TextureCompress.h"
#include "apps/editor/fledge/Pictures.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <cctype>
#include <cmath>
#include <cstring>

#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_STATIC
#define STB_IMAGE_WRITE_IMPLEMENTATION
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#pragma GCC diagnostic ignored "-Wsign-compare"
#endif
#include "third_party/stb/stb_image.h"
#include "third_party/stb_image_write/stb_image_write.h"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace nemi::build {

namespace {
void appendBytes(void* ctx, void* data, int size) { static_cast<std::string*>(ctx)->append(static_cast<const char*>(data), size_t(size)); }

bool readAll(const std::filesystem::path& p, std::string& out) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return false;
    std::ostringstream s;
    s << f.rdbuf();
    out = s.str();
    return true;
}

// ASTC KTX2 of an image (cached by content + settings + encoder); false with a warning when it can't be made.
bool compressImage(const std::string& path, const std::string& bytes, const fledge::FileOrder& r, const TextureCompressContext& tc,
                   std::string& ktx2, FileRulesReport& report) {
    namespace fs = std::filesystem;
    AstcOptions opt;
    opt.block = r.block; opt.srgb = r.srgb; opt.mipmaps = r.mipmaps; opt.alpha = r.alpha; opt.quality = tc.quality;
    const std::string settings = std::to_string(opt.block) + (opt.srgb ? "s" : "l") + (opt.mipmaps ? "m" : "-") + (opt.alpha ? "a" : "-") + opt.quality + "|" + tc.encoder;
    std::error_code ec;
    const uint64_t key = pack::hashBytes(bytes.data(), bytes.size()) ^ (pack::hashBytes(settings.data(), settings.size()) * 0x9E3779B97F4A7C15ull);
    char name[32];
    std::snprintf(name, sizeof name, "%016llx.ktx2", static_cast<unsigned long long>(key));
    const fs::path cached = tc.cacheDir.empty() ? fs::path() : fs::path(tc.cacheDir) / name;
    if (!cached.empty() && readAll(cached, ktx2) && !ktx2.empty()) return true;
    int iw = 0, ih = 0, comp = 0;
    unsigned char* px = stbi_load_from_memory(reinterpret_cast<const unsigned char*>(bytes.data()), int(bytes.size()), &iw, &ih, &comp, 4);
    if (!px) { report.warnings.push_back(path + ": не удалось прочитать картинку для ASTC, оставлена как есть"); return false; }
    std::string err;
    const bool ok = encodeAstcKtx2(px, iw, ih, opt, tc.encoder, tc.tmpDir.empty() ? (fs::temp_directory_path(ec) / "nemi-astc").string() : tc.tmpDir, ktx2, err);
    stbi_image_free(px);
    if (!ok) { report.warnings.push_back(path + ": ASTC: " + err + " — оставлен PNG"); return false; }
    if (!cached.empty()) {
        fs::create_directories(cached.parent_path(), ec);
        std::ofstream f(cached, std::ios::binary);
        f.write(ktx2.data(), std::streamsize(ktx2.size()));
    }
    return true;
}
} // namespace

bool applyFileRules(pack::PackWriter& w, const std::string& game, const std::string& target, std::vector<std::pair<std::string, int>>& levelRules,
                    FileRulesReport& report, std::string* error, const std::vector<std::string>& fixedImages,
                    const TextureCompressContext* compress) {
    const auto paths = w.paths();
    std::vector<fledge::FileOrder> orders;
    try {
        orders = fledge::fileOrders(game, target, paths, fixedImages);
    } catch (const std::runtime_error& e) {
        if (error) *error = e.what();
        return false;
    }
    std::vector<std::string> drop;
    bool warnedEncoder = false;
    for (size_t i = 0; i < orders.size(); ++i) {
        const auto& path = paths[i];
        const auto& order = orders[i];
        if (order.excluded) {
            std::string bytes;
            w.readInput(path, bytes);
            report.items.push_back({path, "исключён", bytes.size(), 0});
            drop.push_back(path);
            continue;
        }
        if (order.level >= 0) levelRules.push_back({path, order.level});
        if (order.fixed) report.warnings.push_back(path + ": спрайт-лист или атлас тайлов (кадры в пикселях) — размер и формат не меняются");
        if (!order.resize && !order.block) continue;
        std::string bytes;
        if (!w.readInput(path, bytes)) continue;
        const uint64_t original = bytes.size();
        std::string what;
        if (order.resize) {
            int iw = 0, ih = 0, comp = 0;
            unsigned char* px = stbi_load_from_memory(reinterpret_cast<const unsigned char*>(bytes.data()), int(bytes.size()), &iw, &ih, &comp, 4);
            if (!px) { report.warnings.push_back(path + ": не удалось прочитать картинку, оставлена как есть"); continue; }
            const auto [nw, nh] = fledge::orderedSize(iw, ih, order);
            if (nw < iw || nh < ih) {
                const auto out = fledge::shrunkPicture({{px, size_t(iw) * size_t(ih) * 4}, iw, ih}, nw, nh);
                std::string png;
                stbi_write_png_compression_level = 9;
                if (!stbi_write_png_to_func(appendBytes, &png, nw, nh, 4, out.data(), nw * 4)) {
                    stbi_image_free(px);
                    if (error) *error = path + ": PNG encode failed";
                    return false;
                }
                bytes = std::move(png);
                what = std::to_string(iw) + "×" + std::to_string(ih) + " → " + std::to_string(nw) + "×" + std::to_string(nh);
            }
            stbi_image_free(px);
        }
        if (order.block) {
            if (!compress || compress->encoder.empty()) {
                if (!warnedEncoder) report.warnings.push_back("ASTC: astcenc не найден (NEMI_ASTCENC, ~/.nemi/toolchains/astcenc, PATH) — текстуры остаются PNG");
                warnedEncoder = true;
            } else {
                std::string ktx2;
                if (compressImage(path, bytes, order, *compress, ktx2, report)) {
                    bytes = std::move(ktx2);
                    what += std::string(what.empty() ? "" : ", ") + "ASTC " + (order.block == 6 ? "6x6" : "4x4") + (order.srgb ? " sRGB" : " linear") +
                            (order.mipmaps ? " + mips" : "");
                }
            }
        }
        if (what.empty()) continue;
        w.remove({path});
        if (!w.addData(path, bytes, error)) return false;
        report.items.push_back({path, what, original, bytes.size()});
    }
    if (!drop.empty()) w.remove(drop);
    return true;
}

} // namespace nemi::build
