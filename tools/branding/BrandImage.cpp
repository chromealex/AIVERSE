#include "tools/branding/BrandImage.h"
#include "apps/editor/fledge/Pictures.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>

#define STB_IMAGE_WRITE_STATIC
#define STB_IMAGE_WRITE_IMPLEMENTATION
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"   // stb_image_write uses sprintf (deprecated in Apple's SDK)
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "stb_image_write.h"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace fs = std::filesystem;

namespace nemi::branding {

namespace {

uint8_t to8(float v) { return uint8_t(std::lround(std::clamp(v, 0.0f, 1.0f) * 255.0f)); }

fledge::Pixels pixels(const Image& img) { return {img.rgba, img.width, img.height}; }
fledge::Canvas canvas(Image& img) { return {img.rgba, img.width, img.height}; }
fledge::Paint paint(Color c) { return {c.r, c.g, c.b, c.a}; }

} // namespace

bool loadImageFile(const std::string& path, Image& out, std::string* err) {
    std::ifstream f(path, std::ios::binary);
    if (!f) { if (err) *err = "cannot open " + path; return false; }
    std::stringstream ss;
    ss << f.rdbuf();
    if (!atlas::decodeImageFile(ss.str(), out) || out.empty()) { if (err) *err = "cannot decode image " + path; return false; }
    return true;
}

Image makeImage(int w, int h, Color fill) {
    Image img;
    img.width = std::max(1, w);
    img.height = std::max(1, h);
    img.rgba.resize(size_t(img.width) * size_t(img.height) * 4);
    const uint8_t px[4] = {to8(fill.r), to8(fill.g), to8(fill.b), to8(fill.a)};
    for (size_t i = 0; i < img.rgba.size(); i += 4) std::memcpy(&img.rgba[i], px, 4);
    return img;
}

Image resize(const Image& src, int w, int h) {
    w = std::max(1, w);
    h = std::max(1, h);
    if (src.empty()) return makeImage(w, h);
    if (src.width == w && src.height == h) return src;
    Image out;
    out.width = w;
    out.height = h;
    out.rgba = fledge::resizedPicture(pixels(src), w, h);
    return out;
}

Image fitContain(const Image& src, int w, int h) {
    if (src.empty()) return makeImage(w, h);
    double k = std::min(double(w) / src.width, double(h) / src.height);
    return resize(src, std::max(1, int(std::lround(src.width * k))), std::max(1, int(std::lround(src.height * k))));
}

Image fitCover(const Image& src, int w, int h) {
    if (src.empty()) return makeImage(w, h);
    double k = std::max(double(w) / src.width, double(h) / src.height);
    Image big = resize(src, std::max(w, int(std::lround(src.width * k))), std::max(h, int(std::lround(src.height * k))));
    Image out = makeImage(w, h);
    int ox = (big.width - w) / 2, oy = (big.height - h) / 2;
    for (int y = 0; y < h; ++y) std::memcpy(out.px(0, y), big.px(ox, oy + y), size_t(w) * 4);
    return out;
}

bool hasAlpha(const Image& img) {
    for (size_t i = 3; i < img.rgba.size(); i += 4) if (img.rgba[i] != 255) return true;
    return false;
}

bool cornersTransparent(const Image& img) {
    if (img.empty()) return false;
    int n = 0;
    for (auto [x, y] : {std::pair{0, 0}, {img.width - 1, 0}, {0, img.height - 1}, {img.width - 1, img.height - 1}})
        if (img.px(x, y)[3] < 128) ++n;
    return n >= 3;
}

Color edgeColor(const Image& img) {
    if (img.empty()) return {1, 1, 1, 1};
    const auto c = fledge::pictureEdge(pixels(img));
    return {c.r, c.g, c.b, c.a};
}

void flatten(Image& img, Color bg) { fledge::flattenPicture(img.rgba, paint(bg)); }

void blit(Image& dst, const Image& src, int x0, int y0, float opacity) { fledge::blitPicture(canvas(dst), pixels(src), x0, y0, opacity); }

void fillRect(Image& dst, int x, int y, int w, int h, Color c) {
    fledge::fillPicture(canvas(dst), x, y, std::max(1, w), std::max(1, h), paint(c));
}

void maskRoundedRect(Image& img, float radius) { fledge::maskPicture(canvas(img), fledge::PictureMask::Rounded, radius); }
void maskCircle(Image& img) { fledge::maskPicture(canvas(img), fledge::PictureMask::Circle, 0); }
void maskSquircle(Image& img) { fledge::maskPicture(canvas(img), fledge::PictureMask::Squircle, 0); }

void drawQuad(Image& dst, const Image& src, float cx, float cy, float w, float h, float rad, float opacity, float u0, float v0, float u1, float v1) {
    fledge::drawPicture(canvas(dst), pixels(src), {cx, cy, w, h, rad, opacity, u0, v0, u1, v1});
}

int textWidth(const std::string& text, int scale) { return int(text.size()) * 6 * scale; }

void drawText(Image& dst, int x, int y, const std::string& text, Color c, int scale) {
    fledge::drawLetters(canvas(dst), x, y, text, paint(c), scale);
}

std::string encodePng(const Image& img) {
    std::string out;
    stbi_write_png_to_func([](void* ctx, void* data, int size) { static_cast<std::string*>(ctx)->append(static_cast<const char*>(data), size_t(size)); },
                           &out, img.width, img.height, 4, img.rgba.data(), img.width * 4);
    return out;
}

std::string pictureAnswer(const std::string& what, const std::string& a, const std::string& b) {
    Image img;
    if (what == "png") {
        img.width = std::stoi(a);
        img.height = int(b.size() / 4) / std::max(1, img.width);
        img.rgba.assign(b.begin(), b.end());
        return encodePng(img);
    }
    std::string fault;
    if (!loadImageFile(a, img, &fault)) return "!" + fault;
    std::string out = std::to_string(img.width) + " " + std::to_string(img.height) + " ";
    out.append(img.rgba.begin(), img.rgba.end());
    return out;
}

bool writeFile(const std::string& path, const std::string& bytes, std::string* err) {
    std::error_code ec;
    if (fs::path(path).has_parent_path()) fs::create_directories(fs::path(path).parent_path(), ec);
    std::ofstream f(path, std::ios::binary);
    f.write(bytes.data(), std::streamsize(bytes.size()));
    if (!f) { if (err) *err = "cannot write " + path; return false; }
    return true;
}

bool writePng(const std::string& path, const Image& img, std::string* err) { return writeFile(path, encodePng(img), err); }

std::string encodeIco(const std::vector<Image>& images) {
    std::vector<int32_t> sizes;
    std::vector<std::string> parts;
    for (const Image& img : images) {
        sizes.insert(sizes.end(), {img.width, img.height});
        parts.push_back(img.width >= 256 ? encodePng(img) : fledge::iconBitmap(pixels(img)));
    }
    return fledge::icoFile(sizes, parts);
}

std::string encodeIcns(const std::vector<std::pair<std::string, Image>>& entries) {
    std::string names;
    std::vector<std::string> parts;
    for (const auto& [type, img] : entries) {
        names += type.substr(0, 4);
        if (type != "is32" && type != "il32") {
            parts.push_back(encodePng(img));
            continue;
        }
        parts.push_back(fledge::iconRuns(img.rgba)); // 16 / 32 px at 1x: the classic format Finder always reads, alpha on its own
        names += type == "is32" ? "s8mk" : "l8mk";
        std::string& mask = parts.emplace_back();
        for (size_t i = 3; i < img.rgba.size(); i += 4) mask += char(img.rgba[i]);
    }
    return fledge::icnsFile(names, parts);
}

} // namespace nemi::branding
