#include "AtlasBuild.h"

#include <algorithm>
#include <cstdio>
#include <stdexcept>
#include <map>
#include <span>

#include "apps/editor/fledge/Atlas.h"
#include "engine/pack/PackWriter.h"
#include "engine/fledge/Zstd.h"

#define STB_IMAGE_WRITE_STATIC
#define STB_IMAGE_WRITE_IMPLEMENTATION
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"   // stb_image_write uses sprintf (deprecated in Apple's SDK)
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#endif
#include "stb_image_write.h"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace nemi::atlas {

namespace {

std::string lower(std::string s) { for (char& c : s) c = char(std::tolower(static_cast<unsigned char>(c))); return s; }
bool endsWith(const std::string& s, const std::string& e) { return s.size() >= e.size() && s.compare(s.size() - e.size(), e.size(), e) == 0; }
size_t zstdSize(const std::string& s) {
    const size_t n = fledge::zstd(s, 3).size();
    return n ? n : s.size();
}

FileProps propsFrom(const fledge::AtlasProps& a) {
    FileProps p;
    p.group = a.group; p.kind = a.kind;
    p.noAtlas = a.noAtlas; p.repeat = a.repeat; p.rotate = a.rotate; p.mips = a.mips; p.trim = a.trim; p.splitAlpha = a.splitAlpha;
    p.mesh = a.mesh; p.tight = a.tight; p.frames = a.frames;
    p.padding = a.padding; p.extrude = a.extrude; p.meshVertices = a.corners;
    return p;
}

std::vector<fledge::AtlasProps> propsOf(const AtlasConfig& c, std::span<const std::string> paths) {
    JsonRows rules;
    rules.list(2);
    rules.add(c.groups);
    rules.add(c.files);
    std::vector<uint8_t> grids;
    for (auto& path : paths) grids.push_back(c.sheets.count(path) != 0);
    return fledge::atlasProps(rules, paths, grids, c.trim);
}

void addSheets(const std::vector<fledge::AtlasSheet>& found, std::map<std::string, std::pair<int, int>>& out) {
    for (auto& s : found) {
        const std::pair<int, int> size{s.wide, s.tall};
        auto [it, fresh] = out.emplace(s.path, size);
        if (!fresh && it->second != size) it->second = {-1, -1};
    }
}

} // namespace

bool isImagePath(const std::string& path) {
    std::string l = lower(path);
    return endsWith(l, ".png") || endsWith(l, ".jpg") || endsWith(l, ".jpeg") || endsWith(l, ".tga");
}

std::string encodePng(const Image& img) {
    std::string out;
    stbi_write_png_to_func([](void* ctx, void* data, int size) { static_cast<std::string*>(ctx)->append(static_cast<const char*>(data), size_t(size)); },
                           &out, img.width, img.height, 4, img.rgba.data(), img.width * 4);
    return out;
}

// ------------------------------------------------------------------ config
AtlasConfig AtlasConfig::fromGame(const Json& game, const std::string& profile) {
    AtlasConfig c;
    c.profile = profile;
    const Json& a = game["atlas"];
    JsonRows rows;
    rows.add(a);
    const fledge::AtlasNumbers n = fledge::atlasNumbers(rows, profile);
    c.enabled = n.enabled; c.trim = n.trim; c.maxTextureSize = n.mostTexture; c.mipLevels = n.mipLevels; c.pageFormat = n.png ? "png" : "rtex";
    // GLES3 / WebGL2 / Metal sample any size; multiples of 4 keep pages block-compression friendly
    // and waste far less memory than powers of two (pow2 stays available for old formats).
    c.pack.maxPage = n.mostPage; c.pack.pow2 = n.pow2; c.pack.padding = n.padding; c.pack.extrude = n.extrude;
    if (a.has("groups")) c.groups = a["groups"];
    if (a.has("files")) c.files = a["files"];
    return c;
}

std::string AtlasConfig::key() const {
    if (!enabled) return "off";
    return "p" + std::to_string(pack.maxPage);
}

FileProps AtlasConfig::classify(const std::string& path) const { return propsFrom(propsOf(*this, {&path, 1})[0]); }

// ------------------------------------------------------------------ build
bool buildAtlas(const std::vector<SourceImage>& input, const AtlasConfig& cfg, AtlasOutput& out, std::string* error) {
    out = AtlasOutput{};
    AtlasStats& st = out.stats;
    st.enabled = cfg.enabled;
    st.profile = cfg.profile;
    st.maxPage = cfg.pack.maxPage;
    if (!cfg.enabled) return true;
    std::vector<const SourceImage*> sorted;
    for (auto& s : input) sorted.push_back(&s);
    std::stable_sort(sorted.begin(), sorted.end(), [](auto* a, auto* b) { return a->path < b->path; });
    JsonRows rules;
    rules.list(2);
    rules.add(cfg.groups);
    rules.add(cfg.files);
    std::vector<fledge::AtlasSource> sources;
    for (auto* s : sorted) {
        const auto sheet = cfg.sheets.find(s->path);
        if (sheet == cfg.sheets.end()) sources.push_back({s->path, false, 0, 0});
        else sources.push_back({s->path, true, sheet->second.first, sheet->second.second});
    }
    Image open;
    const auto read = [&](size_t i) -> fledge::AtlasPixels {
        open = {};
        if (!decodeImageFile(sorted[i]->bytes, open)) return {};
        return {open.width, open.height, open.rgba.data()};
    };
    const auto page = [&](int w, int h) {
        out.pageImages.push_back({w, h, std::vector<uint8_t>(size_t(w) * size_t(h) * 4)});
        return out.pageImages.back().rgba.data();
    };
    const PackSettings& p = cfg.pack;
    fledge::AtlasDrawing made;
    try {
        made = fledge::drawAtlases(rules, sources, {p.maxPage, p.padding, p.extrude, p.align, p.minPage, p.pow2, p.tight},
                                   {cfg.trim, cfg.maxTextureSize, cfg.mipLevels}, read, page);
    } catch (const std::runtime_error& e) {
        if (error) *error = e.what();
        return false;
    }
    st.candidates = made.candidates;
    st.duplicates = made.copies;
    st.gpuBytesBefore = uint64_t(made.gpuBefore);
    st.warnings = std::move(made.warnings);
    for (auto& left : made.leftOut) {
        st.excluded.push_back({left.path, left.reason});
        if (left.fits >= 0) st.resizeFixes[left.path] = left.fits;
    }
    for (auto& g : made.groups) {
        st.atlased += g.textures;
        st.pages += g.pages;
        st.usedArea += g.used;
        st.pageArea += g.area;
        st.groups.push_back({std::move(g.name), g.textures, g.unique, g.pages, g.used, g.area});
    }
    for (size_t i = 0; i < made.pages.size(); ++i) {
        const Image& image = out.pageImages[i];
        Page pg{kAtlasDir + made.pages[i].file, made.pages[i].group, image.width, image.height, made.pages[i].alpha, made.pages[i].mips};
        std::string bytes;
        if (cfg.pageFormat == "png") {
            pg.file += ".png";
            bytes = encodePng(image);
        } else {
            pg.file += ".rtex";
            std::string plain = encodeRtex(image, pg.alpha, pg.mips, false), delta = encodeRtex(image, pg.alpha, pg.mips, true);
            bytes = zstdSize(delta) < zstdSize(plain) ? std::move(delta) : std::move(plain);
        }
        st.pageBytes += bytes.size();
        st.gpuBytesAfter += uint64_t(pg.width) * uint64_t(pg.height) * 4;
        out.files.push_back({pg.file, std::move(bytes)});
        out.manifest.pagesMut().push_back(std::move(pg));
    }
    for (auto& t : made.textures) out.manifest.add(t.path, {t.page, t.x, t.y, t.w, t.h, t.left, t.top, t.sourceW, t.sourceH, t.turned, std::move(t.mesh)});
    for (auto& s : made.sheets) out.manifest.addSheet(s.path, {s.across, s.down, s.w, s.h});
    st.atlasedSheets = int(made.sheets.size());
    for (const int i : made.used) {
        out.consumed.push_back(sorted[size_t(i)]->path);
        st.sourceBytes += sorted[size_t(i)]->bytes.size();
    }
    if (!out.manifest.empty()) {
        std::string m = out.manifest.serialize();
        st.pageBytes += m.size();
        out.files.push_back({kManifestPath, std::move(m)});
    }
    std::sort(out.consumed.begin(), out.consumed.end());
    return true;
}

void collectSheets(const Json& j, std::map<std::string, std::pair<int, int>>& out) {
    JsonRows rows;
    rows.add(j);
    addSheets(fledge::atlasSheets(rows), out);
}

void scanSheets(const pack::PackWriter& w, AtlasConfig& cfg) {
    for (const std::string& p : w.paths()) {
        std::string text;
        if (endsWith(lower(p), ".json") && w.readInput(p, text)) addSheets(fledge::atlasSheets(text), cfg.sheets);
    }
}

bool applyAtlas(pack::PackWriter& w, const AtlasConfig& cfgIn, AtlasStats& stats, std::string* error) {
    AtlasConfig cfg = cfgIn;
    scanSheets(w, cfg);
    stats = AtlasStats{};
    stats.enabled = cfg.enabled;
    stats.profile = cfg.profile;
    stats.maxPage = cfg.pack.maxPage;
    if (!cfg.enabled) return true;
    std::vector<SourceImage> imgs;
    std::vector<std::string> pictures;
    for (const std::string& p : w.paths()) if (isImagePath(p)) pictures.push_back(p);
    const std::vector<fledge::AtlasProps> props = propsOf(cfg, pictures);
    size_t n = 0;
    for (const std::string& p : w.paths()) {
        if (p.rfind(kAtlasDir, 0) == 0) { if (error) *error = "atlas: content already contains " + p + " (reserved folder _atlas/)"; return false; }
        if (!isImagePath(p) || props[n++].group.empty()) continue;
        SourceImage s;
        s.path = p;
        if (!w.readInput(p, s.bytes)) { if (error) *error = "atlas: cannot read " + p; return false; }
        imgs.push_back(std::move(s));
    }
    AtlasOutput out;
    if (!buildAtlas(imgs, cfg, out, error)) return false;
    stats = out.stats;
    if (out.consumed.empty()) return true;
    w.remove(out.consumed);
    for (auto& [path, bytes] : out.files)
        if (!w.addData(path, std::move(bytes), error)) return false;
    return true;
}

void finishStats(AtlasStats& st, const pack::WriteStats& ws) {
    st.storedBytes = 0;
    for (auto& it : ws.items)
        if (it.path.rfind(kAtlasDir, 0) == 0) st.storedBytes += it.storedSize;
}

// ------------------------------------------------------------------ reporting
fledge::AtlasReport AtlasStats::summary() const {
    fledge::AtlasReport r;
    r.enabled = enabled;
    r.profile = profile;
    r.largestPage = maxPage, r.candidates = candidates, r.textures = atlased, r.sheets = atlasedSheets, r.copies = duplicates, r.pages = pages;
    r.source = sourceBytes, r.made = pageBytes, r.stored = storedBytes;
    r.gpuBefore = gpuBytesBefore, r.gpuAfter = gpuBytesAfter, r.used = usedArea, r.area = pageArea;
    for (const auto& g : groups) r.groups.push_back({g.name, g.textures, g.unique, g.pages, g.usedArea, g.pageArea});
    for (const auto& [path, reason] : excluded) {
        const auto fix = resizeFixes.find(path);
        r.leftOut.push_back({path, reason, fix != resizeFixes.end() ? fix->second : -1});
    }
    return r;
}

Json AtlasStats::toJson() const { return Json::parse(fledge::atlasJson(summary())); }
std::string AtlasStats::report() const { return fledge::atlasText(summary()); }

} // namespace nemi::atlas
