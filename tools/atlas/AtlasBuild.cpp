#include "AtlasBuild.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <map>
#include <span>

#include "apps/editor/fledge/Atlas.h"
#include "engine/pack/PackWriter.h"
#include "tools/atlas/AtlasMesh.h"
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
std::string parentDir(const std::string& path) {
    size_t slash = path.find_last_of('/');
    return slash == std::string::npos ? std::string() : path.substr(0, slash);
}
struct Prepared {
    std::string path;
    FileProps props;
    Image trimmed;
    int offX = 0, offY = 0, srcW = 0, srcH = 0;
    uint64_t hash = 0, fileBytes = 0;
    bool opaque = true;
    std::string sheet;          // frame of this framed sheet ("" = a whole image)
    std::vector<float> mesh;
};

struct SheetRec {               // a framed sheet: the frames carry its pixels
    Sheet grid;
    uint64_t fileBytes = 0;
};

uint64_t imageHash(const Image& img) {
    uint64_t h = pack::hashBytes(img.rgba.data(), img.rgba.size());
    return h ^ (uint64_t(uint32_t(img.width)) << 32 | uint32_t(img.height)) * 0x9E3779B97F4A7C15ull;
}

Image crop(const Image& src, const fledge::AtlasSeen& part, int x, int y) {
    if (part.w == src.width && part.h == src.height) return src;
    Image out;
    out.width = part.w;
    out.height = part.h;
    out.rgba.resize(size_t(out.width) * size_t(out.height) * 4);
    for (int row = 0; row < out.height; ++row) std::memcpy(out.px(0, row), src.px(x + part.x, y + part.y + row), size_t(out.width) * 4);
    return out;
}

size_t zstdSize(const std::string& s) {
    const size_t n = fledge::zstd(s, 3).size();
    return n ? n : s.size();
}

std::string pageName(const std::string& groupKey, int n, const std::string& ext) {
    return std::string(kAtlasDir) + fledge::atlasPageName(groupKey) + "-" + std::to_string(n) + ext;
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

    int maxTex = cfg.maxTextureSize > 0 ? cfg.maxTextureSize : cfg.pack.maxPage / 4;
    std::map<std::string, std::vector<Prepared>> groups; // group key -> members, sorted by path
    std::map<std::string, SheetRec> sheetRecs;
    std::vector<std::string> paths;
    for (const SourceImage* s : sorted) paths.push_back(s->path);
    const std::vector<fledge::AtlasProps> props = propsOf(cfg, paths);
    for (size_t n = 0; n < sorted.size(); ++n) {
        const SourceImage* s = sorted[n];
        FileProps p = propsFrom(props[n]);
        if (p.group.empty() || !isImagePath(s->path)) continue;
        ++st.candidates;
        if (p.noAtlas) { st.excluded.push_back({s->path, "noAtlas"}); continue; }
        if (p.repeat) { st.excluded.push_back({s->path, "wrap: repeat"}); continue; }
        Image img;
        if (!decodeImageFile(s->bytes, img)) { st.excluded.push_back({s->path, "cannot decode"}); st.warnings.push_back("atlas: cannot decode " + s->path); continue; }
        // a framed sheet becomes one item per frame; anything else is one item
        int cols = 1, rows = 1;
        if (auto sh = cfg.sheets.find(s->path); sh != cfg.sheets.end() && p.frames) {
            int fw = sh->second.first, fh = sh->second.second;
            if (fw == 0 && fh == 0) { fw = img.width; fh = img.height; }
            if (fw > 0 && fh > 0 && img.width % fw == 0 && img.height % fh == 0) {
                cols = img.width / fw;
                rows = img.height / fh;
            } else {
                st.warnings.push_back("atlas: " + s->path + ": frames: the frame size does not divide the sheet (or differs between its uses), kept whole");
                p.trim = p.rotate = p.mesh = p.tight = false;
            }
        }
        const int fw = img.width / cols, fh = img.height / rows;
        int pad = p.padding >= 0 ? p.padding : cfg.pack.padding, ext = p.extrude >= 0 ? p.extrude : cfg.pack.extrude;
        const int sizeLimit = std::min(maxTex, cfg.pack.maxPage - 2 * ext - (p.mips ? (1 << cfg.mipLevels) : 0));
        if (p.mips && p.tight) {
            st.warnings.push_back("atlas: " + s->path + ": tight packing is off in groups with mipmaps");
            p.tight = false;
        }
        std::vector<Prepared> frames;
        bool tooLarge = false;
        for (int f = 0; f < cols * rows && !tooLarge; ++f) {
            Prepared pr;
            pr.path = cols * rows > 1 ? sheetFramePath(s->path, f) : s->path;
            pr.sheet = cols * rows > 1 ? s->path : std::string();
            pr.props = p;
            pr.srcW = fw;
            pr.srcH = fh;
            pr.fileBytes = cols * rows > 1 ? 0 : s->bytes.size();
            const int cx = (f % cols) * fw, cy = (f / cols) * fh;
            Image cell;
            if (cols * rows > 1) cell = crop(img, {0, 0, fw, fh, 0}, cx, cy);
            const Image& src = cols * rows > 1 ? cell : img;
            const fledge::AtlasSeen seen = fledge::atlasSeen(src.rgba, fw, fh, p.trim);
            pr.trimmed = crop(src, seen, 0, 0);
            pr.offX = seen.x;
            pr.offY = seen.y;
            pr.opaque = seen.solid;
            tooLarge = std::max(seen.w, seen.h) > sizeLimit || pad < 0;
            pr.hash = imageHash(pr.trimmed);
            frames.push_back(std::move(pr));
        }
        if (tooLarge) {
            st.excluded.push_back({s->path, "too large (" + std::to_string(fw) + "x" + std::to_string(fh) + " > " + std::to_string(maxTex) + ")"});
            if (pad >= 0 && sizeLimit > 0 && cols * rows == 1) st.resizeFixes[s->path] = sizeLimit;
            continue;
        }
        if (cols * rows > 1) {
            SheetRec& rec = sheetRecs[s->path];
            rec.grid.cols = cols; rec.grid.rows = rows;
            rec.grid.sourceW = img.width; rec.grid.sourceH = img.height;
            rec.fileBytes = s->bytes.size();
        }
        // the frames of a sheet share one group (one page set): opaque only when all of them are
        const bool opaque = std::all_of(frames.begin(), frames.end(), [](const Prepared& f) { return f.opaque; });
        std::string key = opaque ? props[n].solidKey : props[n].clearKey;
        if (props[n].tight && !p.tight) key.resize(key.rfind('|'));   // it was turned off above
        for (auto& pr : frames) groups[key].push_back(std::move(pr));
    }

    for (auto it = groups.begin(); it != groups.end();) {
        // A page holding a single image saves no texture switch and only adds padding: keep it standalone.
        if (it->second.size() == 1) { st.excluded.push_back({it->second[0].path, "alone in group " + it->first}); it = groups.erase(it); }
        else ++it;
    }
    for (auto& [key, members] : groups) {
        // dedupe identical trimmed pixels
        std::vector<int> uniqueOf(members.size(), -1);
        std::vector<size_t> uniques;
        std::multimap<uint64_t, size_t> byHash;
        for (size_t i = 0; i < members.size(); ++i) {
            auto range = byHash.equal_range(members[i].hash);
            for (auto it = range.first; it != range.second; ++it) {
                const Image &a = members[it->second].trimmed, &b = members[i].trimmed;
                if (a.width == b.width && a.height == b.height && a.rgba == b.rgba) { uniqueOf[i] = int(it->second); break; }
            }
            if (uniqueOf[i] < 0) { uniqueOf[i] = int(i); byHash.emplace(members[i].hash, i); uniques.push_back(i); }
            else ++st.duplicates;
        }
        for (size_t u : uniques)   // identical pixels: identical mesh
            if (members[u].props.mesh) members[u].mesh = buildMesh(members[u].trimmed, members[u].props.meshVertices);
        PackSettings ps = cfg.pack;
        bool mips = members[0].props.mips;
        ps.tight = members[0].props.tight;
        ps.padding = 0;
        ps.extrude = 0;
        for (auto& m : members) {
            ps.padding = std::max(ps.padding, m.props.padding >= 0 ? m.props.padding : cfg.pack.padding);
            ps.extrude = std::max(ps.extrude, m.props.extrude >= 0 ? m.props.extrude : cfg.pack.extrude);
        }
        if (mips) { // mip-safe: neighbours stay apart and aligned down to the smallest used level
            int a = 1 << cfg.mipLevels;
            ps.align = a;
            ps.padding = std::max(ps.padding, a);
        }
        std::vector<size_t> itemOf(members.size(), 0);
        for (size_t k = 0; k < uniques.size(); ++k) itemOf[uniques[k]] = k;
        std::vector<PackItem> items;
        for (size_t u : uniques) {
            PackItem it;
            it.w = members[u].trimmed.width;
            it.h = members[u].trimmed.height;
            it.allowRotate = members[u].props.rotate;
            it.cluster = parentDir(members[u].path);
            it.key = members[u].path;
            if (ps.tight) it.mesh = members[u].mesh;
            items.push_back(std::move(it));
        }
        PackedPages pp = packRects(items, ps);
        if (!pp.ok) { if (error) *error = "atlas group '" + key + "': " + pp.error; return false; }

        GroupStats gs;
        gs.name = key;
        gs.textures = int(members.size());
        gs.unique = int(uniques.size());
        gs.pages = int(pp.pages.size());
        int firstPage = int(out.manifest.pages().size());
        std::vector<Image> imgs(pp.pages.size());
        std::vector<bool> alpha(pp.pages.size(), false);
        for (size_t p = 0; p < pp.pages.size(); ++p) {
            imgs[p].width = pp.pages[p].w;
            imgs[p].height = pp.pages[p].h;
            imgs[p].rgba.assign(size_t(imgs[p].width) * size_t(imgs[p].height) * 4, 0);
            gs.pageArea += uint64_t(imgs[p].width) * uint64_t(imgs[p].height);
        }
        for (size_t k = 0; k < uniques.size(); ++k) {
            const Prepared& m = members[uniques[k]];
            const Placement& pl = pp.placements[k];
            Image& page = imgs[size_t(pl.page)];
            const fledge::AtlasPlace at{pl.page, pl.x, pl.y, pl.rotated};
            if (ps.tight) {
                const RowMask mask = writtenMask(items[k], ps, pl.rotated);
                std::vector<int32_t> shape{mask.y0};
                shape.insert(shape.end(), mask.rows.begin(), mask.rows.end());
                fledge::atlasDraw(page.rgba, page.width, m.trimmed.rgba, m.trimmed.width, m.trimmed.height, at, shape);
            } else fledge::atlasDraw(page.rgba, page.width, m.trimmed.rgba, m.trimmed.width, m.trimmed.height, at, ps.extrude);
            if (!m.opaque) alpha[size_t(pl.page)] = true;
            gs.usedArea += uint64_t(m.trimmed.width) * uint64_t(m.trimmed.height);
        }
        for (size_t p = 0; p < pp.pages.size(); ++p) {
            Page pg;
            pg.group = key;
            pg.width = imgs[p].width;
            pg.height = imgs[p].height;
            pg.alpha = alpha[p];
            pg.mips = mips;
            std::string bytes;
            if (cfg.pageFormat == "png") {
                pg.file = pageName(key, int(p), ".png");
                bytes = encodePng(imgs[p]);
            } else {
                pg.file = pageName(key, int(p), ".rtex");
                std::string plain = encodeRtex(imgs[p], pg.alpha, mips, false), delta = encodeRtex(imgs[p], pg.alpha, mips, true);
                bytes = zstdSize(delta) < zstdSize(plain) ? std::move(delta) : std::move(plain);
            }
            st.pageBytes += bytes.size();
            st.gpuBytesAfter += uint64_t(pg.width) * uint64_t(pg.height) * 4;
            out.files.push_back({pg.file, std::move(bytes)});
            out.manifest.pagesMut().push_back(pg);
            out.pageImages.push_back(std::move(imgs[p]));
        }
        for (size_t i = 0; i < members.size(); ++i) {
            const Prepared& m = members[i];
            const Placement& pl = pp.placements[itemOf[size_t(uniqueOf[i])]];
            Region r;
            r.page = firstPage + pl.page;
            r.x = pl.x; r.y = pl.y;
            r.w = m.trimmed.width; r.h = m.trimmed.height;
            r.rotated = pl.rotated;
            r.offsetX = m.offX; r.offsetY = m.offY;
            r.sourceW = m.srcW; r.sourceH = m.srcH;
            r.mesh = members[size_t(uniqueOf[i])].mesh;
            out.manifest.add(m.path, r);
            if (!m.sheet.empty()) {
                if (out.manifest.findSheet(m.sheet)) continue;   // counted with its first frame
                const SheetRec& rec = sheetRecs[m.sheet];
                out.manifest.addSheet(m.sheet, rec.grid);
                out.consumed.push_back(m.sheet);
                st.sourceBytes += rec.fileBytes;
                st.gpuBytesBefore += uint64_t(rec.grid.sourceW) * uint64_t(rec.grid.sourceH) * 4;
                ++st.atlasedSheets;
                continue;
            }
            out.consumed.push_back(m.path);
            st.sourceBytes += m.fileBytes;
            st.gpuBytesBefore += uint64_t(m.srcW) * uint64_t(m.srcH) * 4;
        }
        st.atlased += gs.textures;
        st.pages += gs.pages;
        st.usedArea += gs.usedArea;
        st.pageArea += gs.pageArea;
        st.groups.push_back(gs);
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
