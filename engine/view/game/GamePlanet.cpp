#include "GamePlanet.h"
#include <algorithm>
#include <cmath>
#include "engine/nav/MapGrid.h"
#include "engine/spatial/CubeSphere.h"

namespace nemi::game {

using namespace render;

namespace {
constexpr float kTwoPi = 6.28318531f;
float3 toF(const Vec3& v) { return {float(v.x.toDouble()), float(v.y.toDouble()), float(v.z.toDouble())}; }
float num(const Json& j, float def) { return j.isNumber() ? float(j.toDouble(def)) : def; }
float3 color255(const Json& j, float3 def) {
    if (!j.isArray() || j.size() < 3) return def;
    float3 c{float(j[0].toDouble()), float(j[1].toDouble()), float(j[2].toDouble())};
    return c.x > 1.0f || c.y > 1.0f || c.z > 1.0f ? c * (1.0f / 255.0f) : c;
}
} // namespace

int PlanetWorld::find(const std::string& id) const {
    for (size_t i = 0; i < bodies.size(); ++i) if (bodies[i].id == id) return int(i);
    return -1;
}

float3 PlanetWorld::center(int body, double seconds) const {
    if (sim && body >= 0 && size_t(body) < sim->bodies.size()) { // the simulation's orbit maths (Fixed), as worldPosition
        const Vec3 v = sim->bodyPosition(body, fromQ16(int64_t(std::llround(seconds * double(kQ16One)))));
        return toF(v);
    }
    float3 c;
    for (int guard = 0; body >= 0 && body < int(bodies.size()) && guard < 16; ++guard) {
        const PlanetBody& b = bodies[size_t(body)];
        if (b.parent < 0) return c + b.pos;
        const double turns = double(b.phase) + (b.period > 0 ? seconds / double(b.period) : 0.0);
        const float a = float((turns - std::floor(turns)) * double(kTwoPi));
        c += float3{std::cos(a), 0, std::sin(a)} * b.orbitRadius;
        body = b.parent;
    }
    return c;
}

int PlanetWorld::starOf(int) const {
    for (size_t i = 0; i < bodies.size(); ++i) if (bodies[i].star()) return int(i);
    return -1;
}

PlanetWorld loadPlanetWorld(const Json& map, std::vector<std::string>* warnings) {
    PlanetWorld w;
    const Json& wj = map["world"];
    if (!wj.isObject() || !wj["bodies"].isArray()) return w;
    auto warn = [&](const std::string& m) { if (warnings) warnings->push_back("world: " + m); };
    w.forestManifest = wj["terraweaveForest"];
    std::vector<std::string> parents;
    for (const Json& bj : wj["bodies"].items()) {
        PlanetBody b;
        b.id = bj.getStr("id", "body" + std::to_string(w.bodies.size()));
        const std::string kind = bj.getStr("kind", "planet");
        b.kind = kind == "star" ? PlanetBody::Kind::Star : kind == "moon" ? PlanetBody::Kind::Moon : kind == "plane" ? PlanetBody::Kind::Plane : PlanetBody::Kind::Planet;
        b.radius = std::max(1.0f, num(bj["radius"], 32));
        b.faceSize = b.star() ? 0 : int(std::clamp<int64_t>(bj["faceSize"].integer(0), 0, 1024));
        if (bj.has("seaLevel")) b.seaLevel = num(bj["seaLevel"], 0);
        b.orbitAltitude = num(bj["orbitAltitude"], b.radius * 0.15f);
        const Json& o = bj["orbit"];
        parents.push_back(o.isObject() ? o.getStr("around") : "");
        if (o.isObject()) { b.orbitRadius = num(o["radius"], 0); b.period = num(o["period"], 0); b.phase = num(o["phase"], 0); }
        if (bj["pos"].isArray() && bj["pos"].size() >= 3) b.pos = {num(bj["pos"][0], 0), num(bj["pos"][1], 0), num(bj["pos"][2], 0)};
        const Json& vis = bj["visual"];
        b.color = color255(vis["color"], b.star() ? float3{1.0f, 0.86f, 0.63f} : float3{0.7f, 0.7f, 0.7f});
        if (const Json& a = vis["atmosphere"]; a.isObject() || (a.type() == Json::Type::Bool && a.boolean())) {
            b.atmosphere = true;
            b.atmoColor = color255(a["color"], b.atmoColor);
            b.atmoHeight = std::clamp(num(a["height"], b.atmoHeight), 0.005f, 0.5f);
        } else if (!vis.has("atmosphere") && b.kind == PlanetBody::Kind::Planet) b.atmosphere = true;
        // TerraWeave flora (GamePlanetFlora): planets get trees and rocks unless "flora": false
        b.floraDensity = b.kind == PlanetBody::Kind::Planet ? 0.22f : 0.0f;
        if (const Json& fl = vis["flora"]; fl.type() == Json::Type::Bool) b.floraDensity = fl.boolean() ? 0.22f : 0.0f;
        else if (fl.isObject()) {
            b.floraDensity = std::clamp(num(fl["density"], 0.22f), 0.0f, 1.0f);
            b.floraScale = std::clamp(num(fl["scale"], b.floraScale), 0.001f, 10.0f);
        }
        if (b.surface()) {
            const int N = b.faceSize, S = (N + 1) * (N + 1);
            const Json& t = bj["terrain"];
            b.corners.assign(size_t(6 * S), 0);
            const Json& cj = t["corners"];
            if (cj.isArray() && cj.size() > 0) {
                if (cj.size() != b.corners.size()) warn("body '" + b.id + "': terrain.corners has " + std::to_string(cj.size()) + " values, expected " + std::to_string(b.corners.size()));
                for (size_t i = 0; i < cj.size() && i < b.corners.size(); ++i) b.corners[i] = int16_t(cj[i].integer());
            }
            // detail surface keys (docs/terrain.md "Detail surface", planets)
            const std::string st = t.getStr("style");
            b.style = st == "smooth" ? 1 : st == "classic" ? 0 : -1;
            if (const Json& dl = t["detailLook"]; dl.isObject()) {
                b.detailScale = int(std::clamp<int64_t>(dl["scale"].integer(0), 0, 16));
                b.roughness = num(dl["roughness"], -1);
                b.craters = num(dl["craters"], -1);
            }
            if (const Json& dj = t["detail"]; dj.isObject()) {
                b.detailK = int(std::clamp<int64_t>(dj["scale"].integer(4), 1, 16));
                if (dj["blob"].isString()) {
                    std::string err;
                    if (!decodePlanetDetail(dj["blob"].str(), N, b.detailK, b.detail, &err)) warn("body '" + b.id + "': " + err);
                }
            }
            b.flags.assign(size_t(6 * N * N), kCellGround);
            const Json& faces = t["faces"];
            for (size_t f = 0; f < faces.size() && f < 6; ++f) {
                const Json& rows = faces[f]["rows"];
                for (size_t y = 0; y < rows.size() && int(y) < N; ++y) {
                    const std::string r = rows[y].str();
                    for (size_t x = 0; x < r.size() && int(x) < N; ++x) b.flags[(f * size_t(N) + y) * size_t(N) + x] = cellFlagsFromChar(r[x]);
                }
            }
        }
        w.bodies.push_back(std::move(b));
    }
    for (size_t i = 0; i < w.bodies.size(); ++i) {
        if (parents[i].empty()) continue;
        int p = w.find(parents[i]);
        if (p < 0 || p == int(i)) warn("body '" + w.bodies[i].id + "': unknown orbit.around '" + parents[i] + "'");
        else w.bodies[i].parent = p;
    }
    w.start = std::max(0, w.find(wj.getStr("start")));
    if (wj.getStr("start").empty()) for (size_t i = 0; i < w.bodies.size(); ++i) if (w.bodies[i].surface()) { w.start = int(i); break; }
    return w;
}

bool decodePlanetDetail(const std::string& bytes, int N, int k, std::vector<int16_t>& out, std::string* err) {
    const size_t M = size_t(N) * size_t(k), n = 6 * (M + 1) * (M + 1);
    if (bytes.size() != n * 2) {
        if (err) *err = "terrain.detail: expected " + std::to_string(n * 2) + " bytes (6 * (faceSize*scale+1)^2 int16), got " + std::to_string(bytes.size());
        out.clear();
        return false;
    }
    out.resize(n);
    for (size_t i = 0; i < n; ++i) out[i] = int16_t(uint16_t(uint8_t(bytes[2 * i])) | uint16_t(uint8_t(bytes[2 * i + 1])) << 8);
    return true;
}

std::string encodePlanetDetail(const std::vector<int16_t>& v) {
    std::string out(v.size() * 2, '\0');
    for (size_t i = 0; i < v.size(); ++i) { out[2 * i] = char(uint16_t(v[i]) & 0xff); out[2 * i + 1] = char(uint16_t(v[i]) >> 8); }
    return out;
}

void loadPlanetDetailFiles(PlanetWorld& w, const Json& map, const ContentReader& read, std::vector<std::string>* warnings) {
    const Json& bodies = map["world"]["bodies"];
    if (!bodies.isArray() || !read) return;
    for (const Json& bj : bodies.items()) {
        const Json& dj = bj["terrain"]["detail"];
        if (!dj.isObject() || dj.has("blob") || !dj["file"].isString()) continue;
        const int i = w.find(bj.getStr("id"));
        if (i < 0) continue;
        PlanetBody& b = w.bodies[size_t(i)];
        if (!b.surface() || !b.detail.empty()) continue;
        std::string bytes, err;
        if (!read(dj.getStr("file"), bytes)) err = "terrain.detail: cannot read '" + dj.getStr("file") + "'";
        else decodePlanetDetail(bytes, b.faceSize, b.detailK, b.detail, &err);
        if (!err.empty() && warnings) warnings->push_back("world: body '" + b.id + "': " + err);
    }
}

PlanetWorld planetWorldFromSim(std::shared_ptr<const Surface> surf, const std::vector<uint8_t>& gridFlags, const PlanetWorld& visual) {
    PlanetWorld w;
    if (!surf || surf->bodies.empty()) return w;
    w.sim = surf;
    w.forestManifest = visual.forestManifest;
    w.start = surf->startBody;
    for (size_t i = 0; i < surf->bodies.size(); ++i) {
        const BodyDef& d = surf->bodies[i];
        PlanetBody b;
        const int vi = visual.find(d.id);
        if (vi >= 0) b = visual.bodies[size_t(vi)];   // visual keys (atmosphere, colour, sea present)
        b.id = d.id;
        b.kind = d.kind == BodyKind::Star ? PlanetBody::Kind::Star : d.kind == BodyKind::Moon ? PlanetBody::Kind::Moon : d.kind == BodyKind::Plane ? PlanetBody::Kind::Plane : PlanetBody::Kind::Planet;
        if (vi < 0) { // no JSON: defaults per kind
            b.atmosphere = b.kind == PlanetBody::Kind::Planet;
            if (b.kind == PlanetBody::Kind::Star) b.color = {1.0f, 0.86f, 0.63f};
        }
        b.radius = float(d.radius.toDouble());
        b.faceSize = d.faceSize;
        // an ocean only where the map asked for one (seaLevel key); the sim defaults the level to 0 everywhere
        b.seaLevel = vi >= 0 && visual.bodies[size_t(vi)].seaLevel > -1e8f ? float(d.seaLevel.toDouble()) : -1e9f;
        b.orbitAltitude = float(d.orbitAltitude.toDouble());
        b.parent = d.parent;
        b.orbitRadius = float(d.orbitRadius.toDouble()); b.period = float(d.orbitPeriod.toDouble()); b.phase = float(d.orbitPhase.toDouble());
        b.pos = toF(d.pos);
        if (d.hasSurface()) {
            const int N = d.faceSize;
            const size_t n = size_t(6 * (N + 1) * (N + 1));
            b.corners.assign(surf->corners.begin() + long(d.cornerBase), surf->corners.begin() + long(d.cornerBase + n));
            b.flags.assign(size_t(6 * N * N), kCellGround);
            for (int f = 0; f < 6; ++f)
                for (int y = 0; y < N; ++y)
                    for (int x = 0; x < N; ++x) {
                        const size_t c = size_t(surf->gridCell(int(i), f, x, y));
                        if (c < gridFlags.size()) b.flags[(size_t(f) * size_t(N) + size_t(y)) * size_t(N) + size_t(x)] = gridFlags[c];
                    }
        } else { b.corners.clear(); b.flags.clear(); }
        w.bodies.push_back(std::move(b));
    }
    return w;
}

// ------------------------------------------------------------------ surface (view_planet.fdg)

namespace {
template <class T> std::span<T> own(const std::vector<T>& v) { return {const_cast<T*>(v.data()), v.size()}; }
fledge::OrbAreas areasOf(const PlanetSurface::Rect (&r)[6]) { return {r[0], r[1], r[2], r[3], r[4], r[5]}; }
} // namespace

fledge::OrbGround PlanetSurface::coarse() const { return {n_, 1, radius_, own(dirs_), own(heights_), own(normals_), own(canon_)}; }
fledge::OrbGround PlanetSurface::fine() const { return {n_, k_, radius_, own(ddirs_), own(dh_), own(dn_), own(dcanon_)}; }

void PlanetSurface::range() {
    fledge::ViewSpan span = fledge::orbSpan(heights_, {1e9f, -1e9f});
    if (k_) span = fledge::orbSpan(dh_, span);
    minH_ = span.low; maxH_ = span.high;
}

void PlanetSurface::init(const PlanetBody& b) {
    k_ = 0; m_ = 0; ddirs_.clear(); dn_.clear(); dh_.clear(); dcanon_.clear();
    n_ = std::max(1, b.faceSize);
    radius_ = b.radius;
    const size_t all = size_t(6 * (n_ + 1) * (n_ + 1));
    dirs_.resize(all); normals_.resize(all); heights_.resize(all); canon_.resize(all);
    flags_ = b.flags;
    fledge::orbCorners(coarse(), spatial::CubeSphere(n_).edges(), b.corners);
    range();
}

void PlanetSurface::updateHeights(const PlanetBody& b, const Rect (&rect)[6]) {
    fledge::orbRenewCorners(coarse(), b.corners, areasOf(rect));
    range();
}

fledge::OrbSource PlanetSurface::source(const PlanetBody& b) const {
    return {b.detailK, b.detail, flags_, {dp_.roughness, dp_.craters, dp_.seed}};
}

void PlanetSurface::initDetail(const PlanetBody& b, const PlanetDetailParams& p) {
    k_ = 0; m_ = 0; ddirs_.clear(); dn_.clear(); dh_.clear(); dcanon_.clear();
    if (p.k <= 0 || heights_.empty()) return;
    dp_ = p;
    k_ = p.k; m_ = n_ * k_;
    const size_t all = size_t(6 * (m_ + 1)) * size_t(m_ + 1);
    ddirs_.resize(all); dn_.resize(all); dh_.resize(all); dcanon_.resize(all);
    fledge::orbFine(fine(), coarse(), source(b));
    range();
}

void PlanetSurface::resynthDetail(const PlanetBody& b, const Rect (&r)[6]) {
    if (!k_) return;
    const fledge::OrbAreas areas = areasOf(r);
    fledge::orbFine(fine(), coarse(), source(b), &areas);
    range();
}

bool PlanetSurface::updateDetail(const std::vector<int16_t>& detail, Rect (&sr)[6]) {
    for (auto& r : sr) r = {};
    if (!k_ || detail.size() != dh_.size()) return false;
    fledge::OrbAreas areas{};
    if (!fledge::orbTaken(fine(), detail, areas)) return false;
    for (size_t f = 0; f < 6; ++f) sr[f] = {areas[f].x0, areas[f].y0, areas[f].x1, areas[f].y1};
    range();
    return true;
}

uint8_t PlanetSurface::cellFlags(int face, int x, int y) const {
    const size_t i = (size_t(face) * size_t(n_) + size_t(y)) * size_t(n_) + size_t(x);
    return i < flags_.size() ? flags_[i] : uint8_t(kCellGround);
}

float3 PlanetSurface::dirFromFace(int face, float a, float b) const { return fledge::orbWay(n_, face, a, b); }

void PlanetSurface::faceFromDir(float3 d, int& face, float& a, float& b) const {
    const fledge::OrbSpot s = fledge::orbSpot(n_, d);
    face = s.face; a = s.a; b = s.b;
}

float PlanetSurface::heightAt(float3 dir) const { return fledge::orbHeight(n_, std::max(k_, 1), drawn(), dir); }

fledge::OrbGround PlanetSurface::drawnGround() const {
    fledge::OrbGround out;
    out.cells = n_; out.k = std::max(1, k_); out.radius = radius_;
    out.heights = {const_cast<float*>(drawn().data()), drawn().size()};
    return out;
}

float PlanetSurface::coarseHeightAt(float3 dir) const { return fledge::orbHeight(n_, 1, heights_, dir); }

float3 PlanetSurface::surfacePoint(float3 dir) const {
    dir = normalize(dir);
    return dir * (radius_ + heightAt(dir));
}

float3 PlanetSurface::normalAt(float3 dir) const { return fledge::orbNormal(n_, std::max(k_, 1), radius_, drawn(), dir); }

bool PlanetSurface::raycast(float3 o, float3 d, float3& hit, float seaLevel) const {
    const float far = fledge::orbHit(n_, std::max(k_, 1), radius_, drawn(), o, d, maxH_, seaLevel);
    if (far < 0) return false;
    hit = o + d * far;
    return true;
}

// ------------------------------------------------------------------ seam-aware field blur

void PlanetFieldBlur::operator()(std::vector<uint8_t>& f, int r) {
    const Surface* S = S_.get();
    if (!S || r <= 0 || f.size() != size_t(S->W) * size_t(S->H)) return;
    if (r != radius_ || pad_.size() != S->bodies.size()) { // grid cell of every padded pixel
        radius_ = r;
        pad_.assign(S->bodies.size(), {});
        for (size_t i = 0; i < S->bodies.size(); ++i)
            if (const BodyDef& b = S->bodies[i]; b.hasSurface()) pad_[i] = fledge::orbAround(S->W, int(b.rowBase), b.faceSize, r);
    }
    src_ = f;
    for (size_t i = 0; i < S->bodies.size(); ++i)
        if (const BodyDef& b = S->bodies[i]; !pad_[i].empty()) fledge::orbBlur(src_, f, pad_[i], S->W, int(b.rowBase), b.faceSize, r);
}

} // namespace nemi::game
