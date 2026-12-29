// Visual detail surface (see GameTerrainDetail.h).
#include "GameTerrainDetail.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include "GameTerrainSurface.h"

namespace nemi::game::terrain {

namespace {
fledge::GroundCells cells(const MapGrid& g, float levelHeight, bool flatDig) {
    fledge::GroundCells c{g.w, g.h, g.flags, g.level, g.height, {}, g.corner, levelHeight};
    if (flatDig) c.dig = g.dig;
    return c;
}
fledge::GroundShape shapeOf(const DetailParams& p) { return {p.seed, p.bevel, p.wobble, p.noise}; }
fledge::GroundArea areaOf(const DetailSurface& s, int i0, int j0, int i1, int j1) {
    return i1 <= i0 || j1 <= j0 ? fledge::GroundArea{0, 0, s.sw(), s.sh()} : fledge::GroundArea{i0, j0, i1, j1};
}
} // namespace

void DetailSurface::init(int width, int height, int scale) {
    w = width; h = height; k = std::max(1, scale);
    hgt.assign(size_t(sw()) * size_t(sh()), 0.0f);
}

float DetailSurface::at(int i, int j) const {
    i = std::clamp(i, 0, sw() - 1); j = std::clamp(j, 0, sh() - 1);
    return hgt[size_t(j) * size_t(sw()) + size_t(i)];
}

float DetailSurface::sample(float x, float z) const {
    if (!valid()) return 0;
    const float fx = std::clamp(x, 0.0f, float(w)) * float(k), fz = std::clamp(z, 0.0f, float(h)) * float(k);
    const int i = std::min(int(fx), sw() - 2), j = std::min(int(fz), sh() - 2);
    // the mesh's triangles: diagonal (0,0)-(1,1) in every sample quad
    return quadSurface(at(i, j), at(i + 1, j), at(i, j + 1), at(i + 1, j + 1), fx - float(i), fz - float(j));
}

int detailScaleFor(int w, int h, int want, size_t maxSamples) {
    int k = 1;
    while (k * 2 <= std::max(want, 1) && size_t(w * k * 2 + 1) * size_t(h * k * 2 + 1) <= maxSamples) k *= 2;
    return k;
}

int synthMargin(const DetailParams& p, int k) { return fledge::groundFineReach(shapeOf(p), k); }

void synthLevels(const MapGrid& g, float lh, bool flatDig, const DetailParams& p, DetailSurface& out, int i0, int j0, int i1, int j1) {
    fledge::groundFineLevels(cells(g, lh, flatDig), shapeOf(p), out.k, out.hgt, areaOf(out, i0, j0, i1, j1));
}

void synthCorners(const MapGrid& g, const DetailParams& p, DetailSurface& out, int i0, int j0, int i1, int j1) {
    fledge::groundFineCorners(cells(g, 0, false), shapeOf(p), out.k, out.hgt, areaOf(out, i0, j0, i1, j1));
}

bool decodeDetail(const std::string& bytes, int w, int h, int k, DetailSurface& out, std::string* err) {
    if (k < 1 || k > 16 || w <= 0 || h <= 0) { if (err) *err = "terrain.detail: scale must be 1..16"; return false; }
    const size_t n = size_t(w * k + 1) * size_t(h * k + 1);
    if (bytes.size() != n * 2) {
        if (err) *err = "terrain.detail: expected " + std::to_string(n * 2) + " bytes ((w*scale+1) x (h*scale+1) int16), got " + std::to_string(bytes.size());
        return false;
    }
    out.init(w, h, k);
    std::vector<int16_t> steps(n);
    std::memcpy(steps.data(), bytes.data(), bytes.size());
    fledge::groundFineRead(steps, out.hgt);
    return true;
}

std::string encodeDetail(const DetailSurface& d) {
    const std::vector<int16_t> steps = detailToInt16(d);
    return std::string(reinterpret_cast<const char*>(steps.data()), steps.size() * 2);
}

DetailSurface resampleDetail(const DetailSurface& d, int k) {
    DetailSurface o;
    o.init(d.w, d.h, k);
    fledge::groundFineResampled(d.samples(), o.k, o.hgt);
    return o;
}

bool loadMapDetail(const Json& map, const ContentReader& read, DetailSurface& out, std::vector<uint8_t>& splat, std::string* err) {
    const Json& d = map["terrain"]["detail"];
    splat.clear();
    if (!d.isObject() || !d.has("file")) return false;
    const int w = int(map["size"][0].integer(0)), h = int(map["size"][1].integer(0)), k = int(d.getInt("scale", 4));
    std::string bytes;
    if (!read || !read(d.getStr("file"), bytes)) { if (err) *err = "terrain.detail: cannot read '" + d.getStr("file") + "'"; return false; }
    if (!decodeDetail(bytes, w, h, k, out, err)) return false;
    if (d.has("splat")) {
        std::string sb;
        const size_t n = size_t(out.sw()) * size_t(out.sh()) * 4;
        if (read(d.getStr("splat"), sb) && sb.size() == n) splat.assign(sb.begin(), sb.end());
        else if (err) *err = "terrain.detail.splat: missing or wrong size (ignored)";
    }
    return true;
}

void detailFromInt16(int w, int h, int k, const std::vector<int16_t>& v, DetailSurface& out) {
    out.init(w, h, k);
    fledge::groundFineRead(v, out.hgt);
}

std::vector<int16_t> detailToInt16(const DetailSurface& d) {
    std::vector<int16_t> v(d.hgt.size());
    fledge::groundFineWrite(d.hgt, v);
    return v;
}

} // namespace nemi::game::terrain
