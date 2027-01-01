#include "AtlasFormat.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <deque>

#include "engine/fledge/Call.h"

namespace nemi::atlas {

namespace {
using namespace fledge::detail;

fl_arr_u32 texels(const void* bytes, size_t count) { return {static_cast<uint32_t*>(const_cast<void*>(bytes)), int64_t(count)}; }
fl_arr_int numbers(const int* from, size_t count) { return {const_cast<int*>(from), int64_t(count)}; }
std::array<int, 10> listed(const Region& r) { return {r.page, r.x, r.y, r.w, r.h, r.offsetX, r.offsetY, r.sourceW, r.sourceH, int(r.rotated)}; }
} // namespace

std::string sheetFramePath(std::string_view sheet, int frame) { return std::string(sheet) + "#" + std::to_string(frame); }

void meshRows(const std::vector<float>& poly, int w, int h, std::vector<int>& rows) {
    const ThreadMemory memory;
    const fl_arr_int found = nemi_fdg_atlas_rows(view(poly), w, h);
    rows.assign(found.ptr, found.ptr + found.len);
}

// ------------------------------------------------------------------ manifest
// "textures": { "<path>": [page, x, y, w, h, offsetX, offsetY, sourceW, sourceH, rotated] }
// "meshes":   { "<path>": [x0, y0, x1, y1, ...] }  content pixels * kMeshUnits (optional)
// "sheets":   { "<path>": [cols, rows, sourceW, sourceH] }  frames are "<path>#<i>" (optional)
bool Manifest::parse(const std::string& source, std::string* error) {
    pages_.clear();
    regions_.clear();
    sheets_.clear();
    const ThreadMemory memory;
    std::deque<std::string> names;
    const auto tell = [](void* to, fl_str name) { static_cast<std::deque<std::string>*>(to)->push_back(text(name)); };
    fl_arr_int all{};
    if (nemi_fdg_atlas_read(given(source), {tell, &names}, &all) != 0) {
        const char* why = nemi_fdg_error();
        if (error) *error = why ? why : "atlas manifest: stopped";
        return false;
    }
    const int* at = all.ptr;
    auto name = [&, next = names.begin()]() mutable { return std::move(*next++); };
    pages_.resize(size_t(*at++));
    for (Page& p : pages_) {
        p.file = name();
        p.group = name();
        p.width = at[0], p.height = at[1], p.alpha = at[2] != 0, p.mips = at[3] != 0;
        at += 4;
    }
    for (int left = *at++; left > 0; --left) {
        Region r{at[0], at[1], at[2], at[3], at[4], at[5], at[6], at[7], at[8], at[9] != 0, {}};
        const int corners = at[10];
        at += 11;
        for (int i = 0; i < corners; ++i) r.mesh.push_back(float(*at++) / float(kMeshUnits));
        regions_.emplace_hint(regions_.end(), name(), std::move(r));
    }
    for (int left = *at++; left > 0; --left, at += 4) sheets_.emplace_hint(sheets_.end(), name(), Sheet{at[0], at[1], at[2], at[3]});
    return true;
}

std::string Manifest::serialize() const {
    std::vector<std::string> names;
    std::vector<int> all{int(pages_.size())};
    for (const Page& p : pages_) {
        names.push_back(p.file);
        names.push_back(p.group);
        all.insert(all.end(), {p.width, p.height, int(p.alpha), int(p.mips)});
    }
    all.push_back(int(regions_.size()));
    for (const auto& [path, r] : regions_) { // std::map: sorted, deterministic
        names.push_back(path);
        const auto row = listed(r);
        all.insert(all.end(), row.begin(), row.end());
        all.push_back(int(r.mesh.size()));
        for (const float v : r.mesh) all.push_back(int(std::lround(double(v) * kMeshUnits)));
    }
    all.push_back(int(sheets_.size()));
    for (const auto& [path, sh] : sheets_) {
        names.push_back(path);
        all.insert(all.end(), {sh.cols, sh.rows, sh.sourceW, sh.sourceH});
    }
    const ThreadMemory memory;
    return text(nemi_fdg_atlas_written(GivenTexts(names), numbers(all.data(), all.size())));
}

const Region* Manifest::find(std::string_view path) const {
    auto it = regions_.find(path);
    return it == regions_.end() ? nullptr : &it->second;
}

const Sheet* Manifest::findSheet(std::string_view path) const {
    auto it = sheets_.find(path);
    return it == sheets_.end() ? nullptr : &it->second;
}

void regionUVs(const Region& r, int pageW, int pageH, float out[8]) {
    float iw = 1.0f / float(pageW), ih = 1.0f / float(pageH);
    float x0 = float(r.x) * iw, y0 = float(r.y) * ih;
    if (!r.rotated) {
        float x1 = float(r.x + r.w) * iw, y1 = float(r.y + r.h) * ih;
        const float v[8] = {x0, y0, x1, y0, x1, y1, x0, y1};
        std::memcpy(out, v, sizeof(v));
    } else { // stored turned 90 degrees clockwise: occupies h x w page pixels
        float x1 = float(r.x + r.h) * iw, y1 = float(r.y + r.w) * ih;
        const float v[8] = {x1, y0, x1, y1, x0, y1, x0, y0};
        std::memcpy(out, v, sizeof(v));
    }
}

// ------------------------------------------------------------------ .rtex
bool isRtex(const std::string& b) { return b.size() >= 24 && std::memcmp(b.data(), "RTEX", 4) == 0; }

std::string encodeRtex(const Image& img, bool alpha, bool mips, bool deltaFilter) {
    const size_t count = size_t(img.width) * size_t(img.height);
    std::string s(24 + count * 4, '\0');
    const ThreadMemory memory;
    nemi_fdg_atlas_encode(texels(img.rgba.data(), count), img.width, img.height, (alpha ? 1 : 0) | (mips ? 2 : 0) | (deltaFilter ? 4 : 0),
                          texels(s.data(), 6 + count));
    return s;
}

bool decodeRtex(const std::string& b, Image& out, uint32_t* flags) {
    if (!isRtex(b)) return false;
    uint32_t head[6];
    std::memcpy(head, b.data(), sizeof head);
    const ThreadMemory memory;
    if (!nemi_fdg_atlas_is_page(texels(head, 6), int64_t(b.size()))) return false;
    out.width = int(head[2]);
    out.height = int(head[3]);
    out.rgba.assign(b.begin() + 24, b.end());
    if (head[4] & 4u) nemi_fdg_atlas_decode(out.width, out.height, {out.rgba.data(), int64_t(out.rgba.size())});
    if (flags) *flags = head[4];
    return true;
}

bool extractRegionInto(const Image& page, const Region& r, Image& out, int dx, int dy) {
    const auto row = listed(r);
    const ThreadMemory memory;
    return nemi_fdg_atlas_extract(texels(page.rgba.data(), page.rgba.size() / 4), page.width, page.height, numbers(row.data(), row.size()), view(r.mesh),
                                  texels(out.rgba.data(), out.rgba.size() / 4), out.width, out.height, dx, dy);
}

bool extractRegion(const Image& page, const Region& r, Image& out) {
    if (r.sourceW <= 0 || r.sourceH <= 0) return false;
    out.width = r.sourceW;
    out.height = r.sourceH;
    out.rgba.assign(size_t(r.sourceW) * size_t(r.sourceH) * 4, 0);
    return extractRegionInto(page, r, out, 0, 0);
}

// ------------------------------------------------------------------ CPU image source
bool loadPageImage(const std::string& bytes, const ImageSource::DecodeFn& decodePng, Image& out) {
    if (isRtex(bytes)) return decodeRtex(bytes, out);
    return decodePng && decodePng(bytes, out);
}

ImageSource::ImageSource(ReadFn read, DecodeFn decodePng) : read_(std::move(read)), decodePng_(std::move(decodePng)) {
    std::string text;
    if (read_ && read_(kManifestPath, text)) manifest_.parse(text); // a broken manifest = no atlas
}

bool ImageSource::page(int index) {
    if (cachedPage_ == index) return true;
    std::string bytes;
    cachedPage_ = -1;
    if (index < 0 || size_t(index) >= manifest_.pages().size()) return false;
    if (!read_(manifest_.pages()[size_t(index)].file, bytes) || !loadPageImage(bytes, decodePng_, cache_)) return false;
    cachedPage_ = index;
    return true;
}

bool ImageSource::loadImage(const std::string& path, Image& out) {
    Image decoded;
    if (atlased(path)) {
        if (!load(path, decoded)) return false;
    } else {
        std::string bytes;
        if (!read_ || !read_(path, bytes) || !loadPageImage(bytes, decodePng_, decoded)) return false;
    }
    out = std::move(decoded);
    return true;
}

bool ImageSource::load(const std::string& path, Image& out) {
    if (const Region* r = manifest_.find(path)) return page(r->page) && extractRegion(cache_, *r, out);
    const Sheet* sh = manifest_.findSheet(path);
    if (!sh) return false;
    out.width = sh->sourceW;
    out.height = sh->sourceH;
    out.rgba.assign(size_t(out.width) * size_t(out.height) * 4, 0);
    // frames in page order: each page decoded once
    std::vector<std::pair<int, int>> order;
    for (int i = 0; i < sh->cols * sh->rows; ++i) order.push_back({manifest_.frame(path, i)->page, i});
    std::sort(order.begin(), order.end());
    for (auto [pg, i] : order) {
        const Region* f = manifest_.frame(path, i);
        if (!page(pg) || !extractRegionInto(cache_, *f, out, (i % sh->cols) * sh->frameW(), (i / sh->cols) * sh->frameH())) return false;
    }
    return true;
}

} // namespace nemi::atlas
