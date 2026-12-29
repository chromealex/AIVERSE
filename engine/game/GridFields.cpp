// Grid fields: setup, kernels (map_fields.fdg), emitters, per-cell effects, hooks for vision / pathing / speed, hashing and saves.
// See GridFields.h for the state / config split and the determinism contract.
#include "GridFields.h"
#include "engine/game/fledge/MatchSession.h"
#include "Systems.h"
#include "../core/Archive.h"
#include "engine/fledge/MapFields.h"
#include <algorithm>
#include <bit>
#include <stdexcept>

namespace nemi::game {

using namespace detail;

namespace {
constexpr size_t kMaxCrossings = 4096;

// rows of characters from a map key that is either an array of strings or {"rows": [...]}
const Json& rowsOf(const Json& j) { return j.isObject() ? j["rows"] : j; }
char rowChar(const Json& rows, int x, int y, char def) {
    if (!rows.isArray() || y < 0 || size_t(y) >= rows.size()) return def;
    const std::string s = rows[size_t(y)].str();
    return x >= 0 && size_t(x) < s.size() ? s[size_t(x)] : def;
}
} // namespace

namespace {
GridFieldsData& dataOf(const World& w) {
    static GridFieldsData kNone;   // no fields: every query sees zero fields (never written: writers check the store)
    const GridFieldsConfig* c = w.resourceConst<GridFieldsConfig>();
    return c && c->data ? *c->data : kNone;
}
GridFieldsScratch& scratchOf(const World& w) {
    static GridFieldsScratch kNone;
    const GridFieldsConfig* c = w.resourceConst<GridFieldsConfig>();
    return c && c->scratch ? *c->scratch : kNone;
}
} // namespace

const GridFieldsData* gridFieldsData(const World& w) {
    const GridFieldsConfig* c = w.resourceConst<GridFieldsConfig>();
    return c && c->data ? c->data.get() : nullptr;
}
uint64_t gridFieldCellsVisited(const World& w) { return scratchOf(w).cellsVisited; }
int gridFieldAddHook(World& w, int field, int32_t value, bool fall) {
    const GridFieldsConfig* c = w.resourceConst<GridFieldsConfig>();
    if (!c || !c->data) return -1;
    GridFieldsData& D = *c->data;
    if (field < 0 || size_t(field) >= D.defs.size()) return -1;
    D.hooks.push_back({int16_t(field), value, fall});
    D.hooksOf[size_t(field)].push_back(int(D.hooks.size() - 1));
    return int(D.hooks.size() - 1);
}
void gridFieldSetSpreadScale(World& w, int field, Real scale) {
    const GridFieldsConfig* c = w.resourceConst<GridFieldsConfig>();
    if (!c || !c->data || field < 0) return;
    auto& sc = c->data->spreadScale;
    if (sc.size() <= size_t(field)) sc.resize(size_t(field) + 1, 65536);
    sc[size_t(field)] = int64_t((fxClamp(scale, Real{}, Real::fromInt(1)) * Real::fromInt(65536)).floorInt());   // scale 0..1 as a Q16 fraction
}

int gridFieldFind(const GridFieldsData& D, const std::string& id) {
    for (size_t i = 0; i < D.defs.size(); ++i) if (D.defs[i].id == id) return int(i);
    return -1;
}

GridFieldStore* gridFieldStore(Simulation& sim) { return sim.world().resource<GridFieldStore>(); }

int gridFieldLayers(const GridFieldsData& D, int field) {
    return field >= 0 && size_t(field) < D.layerCount.size() ? D.layerCount[size_t(field)] : 0;
}

static fledge::FieldBoard boardOf(const GridFieldsData& D, size_t fi, GridFieldStore::Field& f) {
    const GridFieldDef& d = D.defs[fi];
    const int block = D.blockEffect[fi];
    return {f.w, f.h, f.layers, f.cw, f.ch, d.def, d.min, d.max, block >= 0 ? d.effects[size_t(block)].above : 0, f.v, f.live, f.hashDirty,
            block >= 0 ? std::span(f.blockOn) : std::span<uint8_t>(), {}};
}
// The hooks of a field as the kernels read them.
static std::vector<int32_t> hooksOf(const GridFieldsData& D, size_t fi) {
    std::vector<int32_t> out;
    for (int hk : D.hooksOf[fi]) {
        const GridFieldHook& h = D.hooks[size_t(hk)];
        out.insert(out.end(), {hk, h.value, h.fall});
    }
    return out;
}
// What a kernel told: cells that block now or not any more, and hooks for the scripts. Returns how many cells of the field changed.
static int fieldApply(Simulation& sim, GameCore& m, size_t fi, size_t other, const fledge::FieldChanges& done) {
    GridFieldsData& D = dataOf(sim.world());
    GridFieldStore& st = *gridFieldStore(sim);
    st.fields[fi].version += uint32_t(done.changed);
    st.fields[other].version += uint32_t(done.otherChanged);
    scratchOf(sim.world()).cellsVisited += uint64_t(done.looked);
    for (const auto& e : done.events) {
        if (e.name >= 0) {
            if (st.crossings.size() < kMaxCrossings) st.crossings.push_back({uint16_t(e.name), uint8_t(e.a), e.b, e.c});
            continue;
        }
        const size_t at = e.name == -1 ? fi : other;
        const int res = D.defs[at].resolution, w = st.fields[at].w, x = e.a % w * res, y = e.a / w * res;
        m.state(sim).grid.block(x, y, std::min(res, D.mapW - x), std::min(res, D.mapH - y), e.b ? 1 : -1);
    }
    return done.changed;
}
// Calls fill(board) with a field that exists and tells the game what it did.
template <class F> static int fieldChange(Simulation& sim, GameCore& m, int field, F&& fill) {
    GridFieldStore* st = gridFieldStore(sim);
    if (!st || field < 0 || size_t(field) >= st->fields.size()) return 0;
    const GridFieldsData& D = dataOf(sim.world());
    const auto hooks = hooksOf(D, size_t(field));
    fledge::FieldBoard board = boardOf(D, size_t(field), st->fields[size_t(field)]);
    board.hooks = hooks;
    return fieldApply(sim, m, size_t(field), size_t(field), fill(board));
}

// ================================================================= setup

static void fieldInitStore(Simulation& sim) {
    GridFieldsData& D = dataOf(sim.world());
    GridFieldStore& st = sim.world().setResource<GridFieldStore>();
    st.fields.assign(D.defs.size(), {});
    for (size_t fi = 0; fi < D.defs.size(); ++fi) {
        const GridFieldDef& d = D.defs[fi];
        GridFieldStore::Field& f = st.fields[fi];
        f.w = (D.mapW + d.resolution - 1) / d.resolution;
        f.h = (D.mapH + d.resolution - 1) / d.resolution;
        f.layers = D.layerCount[fi];
        f.cw = (f.w + kFieldChunk - 1) / kFieldChunk;
        f.ch = (f.h + kFieldChunk - 1) / kFieldChunk;
        f.v.assign(size_t(f.layers) * f.cells(), d.def);
        f.live.assign(size_t(f.cw * f.ch), 0);
        f.chunkHash.assign(size_t(f.cw * f.ch), 0);
        f.hashDirty.assign(size_t(f.cw * f.ch), 1);
        if (D.blockEffect[fi] >= 0) f.blockOn.assign(f.cells(), 0);
    }
}

void setupGridFields(Simulation& sim, GameCore& m, const Json& map) {
    sim.world().eraseResource<GridFieldsConfig>();
    auto data = std::make_shared<GridFieldsData>();
    GridFieldsData& D = *data;
    D.defs = m.rules().gridFields;
    applyMapGridFields(D.defs, map, m.rules());
    if (D.defs.empty()) return;
    sim.world().setResource<GridFieldsConfig>(GridFieldsConfig{std::move(data), std::make_shared<GridFieldsScratch>()});
    GameState& gs = m.state(sim);
    const MapGrid& g = gs.grid;
    D.mapW = g.w; D.mapH = g.h;
    const size_t nf = D.defs.size();
    D.layerCount.assign(nf, 1);
    for (size_t i = 0; i < nf; ++i) if (D.defs[i].perPlayer) D.layerCount[i] = int(sideEconomySlots(sim.world()));
    D.blockEffect.assign(nf, -1);
    D.hooksOf.assign(nf, {});
    for (size_t i = 0; i < nf; ++i)
        for (size_t e = 0; e < D.defs[i].effects.size(); ++e) {
            const FieldEffectKind k = D.defs[i].effects[e].kind;
            if (k == FieldEffectKind::BlockMove && D.blockEffect[i] < 0) D.blockEffect[i] = int(e);
            if (k == FieldEffectKind::BlockVision) D.blocksVision = true;
            if (k == FieldEffectKind::Speed) D.hasSpeed = true;
        }
    // emitters per type (rules fields only: their indices don't move when a map adds fields)
    const Rules& R = m.rules();
    D.emitters.assign(R.types.size(), {});
    for (size_t t = 0; t < R.types.size(); ++t)
        for (auto& e : R.types[t].fieldEmit) {
            D.emitters[t].push_back({e});
            if (std::find(D.emitPeriods.begin(), D.emitPeriods.end(), e.period) == D.emitPeriods.end()) D.emitPeriods.push_back(e.period);
        }
    std::sort(D.emitPeriods.begin(), D.emitPeriods.end());
    // static fuel masks (terrain characters / material layers) and ground heights for flow
    const Json& terrRows = map["terrain"]["rows"];
    const Json& matRows = rowsOf(map["terrainMaterial"]);
    D.fuelMask.assign(nf, {});
    D.ground.assign(nf, {});
    for (size_t fi = 0; fi < nf; ++fi) {
        const GridFieldDef& d = D.defs[fi];
        const int res = d.resolution, fw = (D.mapW + res - 1) / res, fh = (D.mapH + res - 1) / res;
        D.fuelMask[fi].assign(d.kernels.size(), {});
        for (size_t k = 0; k < d.kernels.size(); ++k) {
            const FieldFuelDef& fu = d.kernels[k].fuel;
            if (fu.materials.empty() && fu.terrain.empty()) continue;
            auto& mask = D.fuelMask[fi][k];
            mask.assign(size_t(fw) * size_t(fh), 0);
            for (int y = 0; y < fh; ++y)
                for (int x = 0; x < fw; ++x) {
                    const int mx = std::min(D.mapW - 1, x * res + res / 2), my = std::min(D.mapH - 1, y * res + res / 2);
                    bool ok = false;
                    if (!fu.terrain.empty()) ok = fu.terrain.find(rowChar(terrRows, mx, my, '.')) != std::string::npos;
                    if (!ok && !fu.materials.empty()) {
                        const char c = rowChar(matRows, mx, my, ' ');
                        ok = c >= '0' && c <= '9' && std::find(fu.materials.begin(), fu.materials.end(), uint8_t(c - '0')) != fu.materials.end();
                    }
                    mask[size_t(y * fw + x)] = ok;
                }
        }
        for (auto& k : d.kernels) {
            if (k.kind != FieldKernelKind::Flow || !D.ground[fi].empty()) continue;
            D.ground[fi].assign(size_t(fw) * size_t(fh), 0);
            for (int y = 0; y < fh; ++y)
                for (int x = 0; x < fw; ++x) {
                    const Real wx = Real::fromInt(x * res) + Real::fromRatio(res, 2), wz = Real::fromInt(y * res) + Real::fromRatio(res, 2);
                    const int mx = std::min(D.mapW - 1, x * res), my = std::min(D.mapH - 1, y * res);
                    const Real hgt = g.hf ? g.surfaceHeight(wx, wz) : R.levelHeight * g.levelAt(mx, my);
                    D.ground[fi][size_t(y * fw + x)] = (q16(hgt) * k.unitsPerHeight) >> kQ16FracBits;
                }
        }
    }
    fieldInitStore(sim);
    GridFieldStore& st = *gridFieldStore(sim);
    // initial values (map "gridFields".<id>: "values" RLE, "fill" rects / circles), written like every other change
    for (size_t fi = 0; fi < nf; ++fi) {
        if (!D.defs[fi].initial.isObject()) continue;
        GridFieldStore::Field& f = st.fields[fi];
        std::vector<int32_t> vals;
        std::string err;
        if (!buildInitialField(D.defs[fi], D.mapW, D.mapH, f.layers, vals, &err)) throw std::runtime_error(err);
        fieldChange(sim, m, int(fi), [&](const fledge::FieldBoard& b) { return fledge::fieldTake(b, vals); });
    }
    st.crossings.clear();
}

// ================================================================= cell writes

bool gridFieldCellOf(const GridFieldsData& D, int field, Real x, Real z, int& cx, int& cz) {
    if (field < 0 || size_t(field) >= D.defs.size()) return false;
    const int res = D.defs[size_t(field)].resolution;
    const int64_t mx = x.floorInt(), mz = z.floorInt();
    cx = int(mx >= 0 ? mx / res : -1); cz = int(mz >= 0 ? mz / res : -1);
    const int fw = (D.mapW + res - 1) / res, fh = (D.mapH + res - 1) / res;
    return mx >= 0 && mz >= 0 && cx < fw && cz < fh;
}

Vec3 gridFieldCenterOf(const GridFieldsData& D, int field, int cx, int cz) {
    const int res = field >= 0 && size_t(field) < D.defs.size() ? D.defs[size_t(field)].resolution : 1;
    return {Real::fromInt(cx * res) + Real::fromRatio(res, 2), Real{}, Real::fromInt(cz * res) + Real::fromRatio(res, 2)};
}

int32_t gridFieldGet(Simulation& sim, int field, int cx, int cz, int layer) {
    GridFieldsData& D = dataOf(sim.world());
    const GridFieldStore* st = gridFieldStore(sim);
    if (!st || field < 0 || size_t(field) >= st->fields.size()) return 0;
    const auto& f = st->fields[size_t(field)];
    if (cx < 0 || cz < 0 || cx >= f.w || cz >= f.h || layer < 0 || layer >= f.layers) return D.defs[size_t(field)].def;
    return f.v[size_t(layer) * f.cells() + size_t(cz * f.w + cx)];
}

bool gridFieldWrite(Simulation& sim, GameCore& m, int field, int cx, int cz, int layer, int32_t v, int mode) {
    return fieldChange(sim, m, field, [&](const fledge::FieldBoard& b) {
        if (cx < 0 || cz < 0 || cx >= b.w || cz >= b.h || layer < 0 || layer >= b.layers) return fledge::FieldChanges{};
        return fledge::fieldWrite(b, (layer * b.h + cz) * b.w + cx, v, mode);
    }) != 0;
}

int gridFieldFillRect(Simulation& sim, GameCore& m, int field, int cx0, int cz0, int cx1, int cz1, int layer, int32_t v, int mode) {
    if (cx0 > cx1) std::swap(cx0, cx1);
    if (cz0 > cz1) std::swap(cz0, cz1);
    return fieldChange(sim, m, field, [&](const fledge::FieldBoard& b) { return fledge::fieldBox(b, cx0, cz0, cx1, cz1, layer, v, mode); });
}

int gridFieldFillCircle(Simulation& sim, GameCore& m, int field, Real x, Real z, Real radius, int layer, int32_t v, int mode) {
    GridFieldsData& D = dataOf(sim.world());
    int cx, cz;
    if (field < 0 || size_t(field) >= D.defs.size()) return 0;
    if (radius <= Real{}) return gridFieldCellOf(D, field, x, z, cx, cz) ? int(gridFieldWrite(sim, m, field, cx, cz, layer, v, mode)) : 0;
    return fieldChange(sim, m, field, [&](const fledge::FieldBoard& b) {
        return fledge::fieldCircle(b, x, z, radius, D.defs[size_t(field)].resolution, layer, v, mode);
    });
}

// ================================================================= kernels

// ================================================================= emitters and effects

static int32_t fieldValueFor(const GridFieldStore::Field& f, const GridFieldDef& d, const FieldEffectDef& e, size_t cell, uint8_t owner, Simulation& sim, const GameCore& m) {
    if (!d.perPlayer) return f.v[cell];
    if (e.who == FieldWho::Own) return owner >= 1 && int(owner) < f.layers ? f.v[size_t(owner) * f.cells() + cell] : d.def;
    int32_t best = INT32_MIN;
    for (int l = 1; l < f.layers; ++l) {
        if (e.who == FieldWho::Enemies && !m.hostile(sim, uint8_t(l), owner)) continue;
        best = std::max(best, f.v[size_t(l) * f.cells() + cell]);
    }
    return best == INT32_MIN ? d.def : best;
}

namespace {
} // namespace

void tickGridFields(Simulation& sim, GameCore& m) { runMatchSystem(sim, MatchSystem::Gridfields); }

Real gridFieldSpeedMul(Simulation& sim, const GameCore& m, Vec3 pos, uint8_t owner) {
    GridFieldsData& D = dataOf(sim.world());
    Real mul = Real::fromInt(1);
    const GridFieldStore* st = gridFieldStore(sim);
    if (!st) return mul;
    for (size_t fi = 0; fi < D.defs.size(); ++fi)
        for (const FieldEffectDef& e : D.defs[fi].effects) {
            if (e.kind != FieldEffectKind::Speed) continue;
            int cx, cz;
            if (!gridFieldCellOf(D, int(fi), pos.x, pos.z, cx, cz)) continue;
            const auto& f = st->fields[fi];
            if (fieldValueFor(f, D.defs[fi], e, size_t(cz * f.w + cx), owner, sim, m) >= e.above) mul = mul * e.mul;
        }
    return mul;
}

void gridFieldVisionBlockers(Simulation& sim, const std::function<void(int, int, int64_t)>& raise) {
    GridFieldsData& D = dataOf(sim.world());
    GridFieldStore* st = gridFieldStore(sim);
    if (!st) return;
    for (size_t fi = 0; fi < D.defs.size(); ++fi)
        for (const FieldEffectDef& e : D.defs[fi].effects) {
            if (e.kind != FieldEffectKind::BlockVision) continue;
            const int res = D.defs[fi].resolution, w = st->fields[fi].w;
            const int64_t hgt = (q16(e.height) * 64) >> kQ16FracBits;
            for (const int32_t cell : fledge::fieldCells(boardOf(D, fi, st->fields[fi]), e.above, false)) {
                const int x = cell % w * res, y = cell / w * res;
                for (int my = y; my < std::min(D.mapH, y + res); ++my)
                    for (int mx = x; mx < std::min(D.mapW, x + res); ++mx) raise(mx, my, hgt);
            }
        }
}

void gridFieldReveal(Simulation& sim, const std::function<void(uint8_t, size_t)>& see) {
    GridFieldsData& D = dataOf(sim.world());
    GridFieldStore* st = gridFieldStore(sim);
    if (!st) return;
    const int np = int(sideEconomySlots(sim.world()));
    for (size_t fi = 0; fi < D.defs.size(); ++fi)
        for (const FieldEffectDef& e : D.defs[fi].effects) {
            if (e.kind != FieldEffectKind::Reveal) continue;
            const int res = D.defs[fi].resolution, w = st->fields[fi].w;
            const int32_t cells = int32_t(st->fields[fi].cells());
            const bool toAll = e.all || !D.defs[fi].perPlayer;
            for (const int32_t i : fledge::fieldCells(boardOf(D, fi, st->fields[fi]), e.above, !toAll)) {
                const int layer = i / cells, x = i % cells % w * res, y = i % cells / w * res;
                if (!toAll && layer < 1) continue;
                for (int my = y; my < std::min(D.mapH, y + res); ++my)
                    for (int mx = x; mx < std::min(D.mapW, x + res); ++mx)
                        for (int p = toAll ? 1 : layer; p < (toAll ? np : layer + 1); ++p) see(uint8_t(p), size_t(my * D.mapW + mx));
            }
        }
}

// ================================================================= hashing and saves

void hashGridFields(Simulation& sim, Hasher& h) {
    GridFieldStore* st = gridFieldStore(sim);
    if (!st) return;
    h.u32(uint32_t(st->fields.size()));
    for (auto& f : st->fields) {
        for (int c = 0; c < f.cw * f.ch; ++c) {
            if (f.hashDirty[size_t(c)]) {
                Hasher ch;
                const int x0 = (c % f.cw) * kFieldChunk, y0 = (c / f.cw) * kFieldChunk;
                for (int l = 0; l < f.layers; ++l)
                    for (int y = y0; y < std::min(f.h, y0 + kFieldChunk); ++y)
                        ch.bytes(&f.v[size_t(l) * f.cells() + size_t(y * f.w + x0)], size_t(std::min(kFieldChunk, f.w - x0)) * sizeof(int32_t));
                const_cast<GridFieldStore::Field&>(f).chunkHash[size_t(c)] = ch.value();
                const_cast<GridFieldStore::Field&>(f).hashDirty[size_t(c)] = 0;
            }
            h.u64(f.chunkHash[size_t(c)]);
        }
    }
    h.u32(uint32_t(st->crossings.size()));
    for (auto& c : st->crossings) { h.u32(c.hook); h.u32(c.layer); h.i32(c.cell); h.i32(c.value); }
}

namespace {
// run-length encoding of int32 cells (most cells repeat their neighbour)
void ioRun(Archive& a, std::vector<int32_t>& v, size_t expect) {
    uint32_t n = uint32_t(v.size());
    io(a, n);
    if (a.writing()) {
        auto runs = fledge::fieldRuns(v);
        if constexpr (std::endian::native == std::endian::little)
            if (!a.trace) return a.block(runs.data(), runs.size() * sizeof(int32_t));   // the same bytes at once
        for (size_t i = 0; i < runs.size(); i += 2) {
            uint32_t run = uint32_t(runs[i]);
            int32_t val = runs[i + 1];
            io(a, run); io(a, val);
        }
        return;
    }
    if (n != expect) { a.fail(); return; }
    size_t i = 0;
    while (i < n && a.ok()) {
        uint32_t run = 0; int32_t val = 0;
        io(a, run); io(a, val);
        if (run == 0 || i + run > n) { a.fail(); return; }
        std::fill(v.begin() + ptrdiff_t(i), v.begin() + ptrdiff_t(i + run), val);
        i += run;
    }
}
} // namespace

void ioGridFields(Simulation& sim, Archive& a) {
    GridFieldsData& D = dataOf(sim.world());
    GridFieldStore* st = gridFieldStore(sim);
    if (!st) return;
    uint32_t nf = uint32_t(st->fields.size());
    nemi::io(a, nf);
    if (!a.writing() && nf != st->fields.size()) { a.fail(); return; }
    for (size_t fi = 0; fi < st->fields.size() && a.ok(); ++fi) {
        auto& f = st->fields[fi];
        ioRun(a, f.v, f.v.size());
        std::vector<int32_t> blk(f.blockOn.begin(), f.blockOn.end());
        ioRun(a, blk, f.blockOn.size());
        if (!a.writing()) {
            for (size_t i = 0; i < f.blockOn.size(); ++i) f.blockOn[i] = uint8_t(blk[i] != 0);
            fledge::fieldCount(boardOf(D, fi, f));
            std::fill(f.hashDirty.begin(), f.hashDirty.end(), uint8_t(1));
            ++f.version;
        }
    }
    uint32_t nc = a.count(st->crossings.size(), 14);
    if (!a.writing()) st->crossings.assign(nc, {});
    for (auto& c : st->crossings) { nemi::io(a, c.hook); nemi::io(a, c.layer); nemi::io(a, c.cell); nemi::io(a, c.value); }
}

} // namespace nemi::game
