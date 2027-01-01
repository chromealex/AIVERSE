// Calls of view_marks.fdg, view_orb_marks.fdg and view_ways.fdg.
#include "ViewMarks.h"
#include "engine/fledge/Call.h"

#include <cmath>
#include <memory>

namespace nemi::fledge {
using detail::SmallMemory;
using detail::ThreadMemory;
using detail::items;
using detail::value;
using render::float3;

namespace {
static_assert(sizeof(MarkVertex) == sizeof(::MarkPoint) && offsetof(MarkVertex, rgba) == offsetof(::MarkPoint, rgba));
static_assert(sizeof(MarkLandLook) == sizeof(::LandLook) && offsetof(MarkLandLook, fine) == offsetof(::LandLook, fine));
static_assert(sizeof(MarkRockLook) == sizeof(::RockLook) && offsetof(MarkRockLook, style) == offsetof(::RockLook, style));
static_assert(sizeof(MarkWayLook) == sizeof(::WayLook) && offsetof(MarkWayLook, fine) == offsetof(::WayLook, fine));
static_assert(sizeof(MarkPath) == sizeof(::WayRow) && offsetof(MarkPath, offset) == offsetof(::WayRow, offset));
static_assert(sizeof(MarkBlock) == sizeof(::WayBlock) && offsetof(MarkBlock, reach) == offsetof(::WayBlock, r));
static_assert(sizeof(MarkPathLook) == sizeof(::PathLook) && offsetof(MarkPathLook, all) == offsetof(::PathLook, all));

// Memory that nobody clears: only what is written gets used.
struct Sheet {
    std::unique_ptr<MarkVertex[]> points;
    std::unique_ptr<uint32_t[]> corners;
    size_t most = 0;
    void room(size_t n) {
        if (n <= most) return;
        points = std::make_unique_for_overwrite<MarkVertex[]>(n);
        corners = std::make_unique_for_overwrite<uint32_t[]>(n * 3 / 2);
        most = n;
    }
    fl_arr_MarkPoint at() { return {reinterpret_cast<::MarkPoint*>(points.get()), int64_t(most)}; }
    fl_arr_u32 ends() { return {corners.get(), int64_t(most * 3 / 2)}; }
    MarkMesh got(int64_t told) const { return {{points.get(), size_t(uint32_t(told))}, {corners.get(), size_t(told >> 32)}}; }
};
Sheet& sheet(int n, size_t points) {
    static thread_local Sheet all[3];
    all[n].room(points);
    return all[n];
}

size_t cells(ViewArea a) { return size_t(a.x1 - a.x0) * size_t(a.y1 - a.y0); }
fl_fn_f32_f32__f32 call(const MarkGround& g) { return {g.height, g.of}; }
template <class F> auto with(const MarkFace& f, F&& go) {
    return go(f.orb.cells, f.orb.k, f.orb.radius, items(f.orb.heights), ivec4{f.face, f.first, f.row, 0}, items(f.beside));
}
fl_arr_long numbers(int64_t* told, int n) { return {told, n}; }
template <class T> std::vector<T> copied(const T* p, int64_t n) { return {p, p + n}; }

MarkMesh pathsOn(const OrbGround& orb, const MarkGround& ground, float lift, const MarkPaths& p, const MarkPathLook& look) {
    const ThreadMemory memory;
    size_t most = p.places.size() * 2;
    for (size_t i = 0; i + 1 < p.ends.size(); i += 2) {
        const float3 a = p.ends[i], b = p.ends[i + 1];
        most += size_t(orb.cells > 0 ? 6.3f * std::sqrt(render::dot(a, a)) : 2 * std::sqrt(render::dot(b - a, b - a))) + 4;
    }
    Sheet& s = sheet(0, most * 4 + 8); // 18 corners for four points
    static thread_local std::vector<uint32_t> corners;
    if (corners.size() < most * 18) corners.resize(most * 18);
    const int64_t told = nemi_fdg_marks_paths(orb.cells, orb.k, orb.radius, items(orb.heights), call(ground), lift, items(p.rows), items(p.places), items(p.blocks), items(p.ends),
                                             value(look), s.at(), items(std::span(corners)));
    return {s.got(told).points, std::span<const uint32_t>(corners).first(size_t(told >> 32))};
}
} // namespace

MarkLand marksLand(const MarkMap& m, std::span<const uint8_t> owners, std::span<const uint8_t> rock, std::span<const int16_t> rooms, const MarkLandLook& look,
                   const MarkColours& colours, std::span<const float3> floors, ViewArea area) {
    const SmallMemory memory;
    Sheet &a = sheet(0, cells(area) * 8), &b = sheet(1, cells(area) * 32);
    int64_t told[2] = {};
    nemi_fdg_marks_land(m.w, m.h, call(m.ground), items(owners), items(rock), items(rooms), value(look), items(std::span(colours)), items(floors), value(area), a.at(), a.ends(),
                        b.at(), b.ends(), numbers(told, 2));
    return {a.got(told[0]), b.got(told[1])};
}

MarkLand marksRoundLand(const MarkMap& m, std::span<const MarkShare> owners, const MarkLandLook& look, ViewArea area) {
    const size_t most = std::max<size_t>(1, owners.size()) * cells(area) * 64;
    Sheet &a = sheet(0, most), &b = sheet(1, most);
    int64_t told[2] = {};
    for (const MarkShare& o : owners) {
        const ThreadMemory memory;
        nemi_fdg_marks_round_land(m.w, m.h, call(m.ground), items(o.cells), value(look), value(o.colour), value(area), a.at(), a.ends(), b.at(), b.ends(), numbers(told, 2));
    }
    return {a.got(told[0]), b.got(told[1])};
}

MarkRocks marksRock(const MarkMap& m, std::span<const MarkRockLook> kinds, std::span<const uint8_t> rock, std::span<const uint8_t> walls, const MarkColours& colours,
                    float high, bool fine, ViewArea area) {
    const SmallMemory memory;
    Sheet &a = sheet(0, cells(area) * 36), &b = sheet(1, cells(area) * 112), &c = sheet(2, cells(area) * 36);
    int64_t told[3] = {};
    nemi_fdg_marks_rock(m.w, m.h, call(m.ground), items(kinds), items(rock), items(walls), items(std::span(colours)), high, fine, value(area), a.at(), a.ends(), b.at(), b.ends(),
                        c.at(), c.ends(), numbers(told, 3));
    return {a.got(told[0]), b.got(told[1]), c.got(told[2])};
}

MarkMesh marksWanted(const MarkMap& m, std::span<const uint8_t> rock, std::span<const uint8_t> marks, float3 colour, float high, ViewArea area) {
    const SmallMemory memory;
    Sheet& a = sheet(0, cells(area) * 20);
    return a.got(nemi_fdg_marks_wanted(m.w, m.h, call(m.ground), items(rock), items(marks), value(colour), high, value(area), a.at(), a.ends()));
}

MarkMesh marksProgress(const MarkMap& m, std::span<const int32_t> cells, std::span<const uint8_t> seen, std::span<const uint8_t> now, std::span<const uint8_t> sight,
                       std::span<const Real> left, std::span<const Real> hard, float3 colour, float high) {
    const ThreadMemory memory;
    Sheet& a = sheet(0, cells.size() * 12);
    return a.got(detail::pick<Real>(nemi_fdg_marks_progress, nemi_fdg_marks_progress_float)(m.w, m.h, call(m.ground), items(cells), items(seen), items(now), items(sight),
                                                                                           items(left), items(hard), value(colour), high, a.at(), a.ends()));
}

MarkMesh marksRoads(const MarkMap& m, std::span<const uint8_t> roads, const MarkWayLook& look, ViewArea area) {
    const SmallMemory memory;
    Sheet& a = sheet(0, cells(area) * 68);
    return a.got(nemi_fdg_marks_roads(m.w, m.h, call(m.ground), items(roads), value(look), value(area), false, a.at(), a.ends()));
}

MarkMesh marksConcrete(const MarkMap& m, std::span<const uint8_t> slabs, const MarkWayLook& look, ViewArea area) {
    const SmallMemory memory;
    Sheet& a = sheet(0, cells(area) * 8);
    return a.got(nemi_fdg_marks_roads(m.w, m.h, call(m.ground), items(slabs), value(look), value(area), true, a.at(), a.ends()));
}

MarkStart marksLearn(std::span<const uint8_t> flags, std::span<const uint8_t> rock, std::span<const int8_t> level, const MarkSeen& seen) {
    const SmallMemory memory;
    const int got = nemi_fdg_marks_learn(items(flags), items(rock), items(level), items(seen.rock), items(seen.roads));
    return {(got & 1) != 0, got >> 1};
}

std::vector<int32_t> marksScan(int w, int h, const MarkCells& now, std::span<const uint8_t> sight, const MarkSeen& seen, uint8_t player, bool land, bool slabs,
                               std::span<uint8_t> again) {
    const ThreadMemory memory;
    const fl_arr_int got = nemi_fdg_marks_scan(w, h, items(again), items(now.flags), items(sight), items(now.owners), items(now.rock), items(now.marks), items(now.slabs),
                                               items(now.walls), items(now.rooms), items(seen.owners), items(seen.rock), items(seen.marks), items(seen.roads), items(seen.slabs),
                                               items(seen.walls), items(seen.rooms), player, land, slabs);
    return copied<int32_t>(got.ptr, got.len);
}

std::array<uint8_t, 256> marksOwners(std::span<const uint8_t> owners) {
    const SmallMemory memory;
    std::array<uint8_t, 256> found{};
    nemi_fdg_marks_owners(items(owners), items(std::span(found)));
    return found;
}

void marksChange(int w, int h, std::span<const uint8_t> owners, std::span<const uint8_t> rock, int owner, std::span<float> share, float step, bool first,
                 std::span<uint8_t> again) {
    const SmallMemory memory;
    nemi_fdg_marks_change(w, h, items(again), items(owners), items(rock), owner, items(share), step, first);
}

std::vector<int32_t> marksInView(int w, int h, std::span<const float, 16> camera, float low, float high) {
    const ThreadMemory memory;
    const fl_arr_int got = nemi_fdg_marks_in_view(w, h, items(camera), low, high);
    return copied<int32_t>(got.ptr, got.len);
}

std::vector<uint32_t> marksGrain(int side, bool stones) {
    const ThreadMemory memory;
    std::vector<uint32_t> out(size_t(side) * size_t(side));
    nemi_fdg_marks_grain(side, stones, items(std::span(out)));
    return out;
}

MarkLand marksLand(const MarkFace& face, std::span<const uint8_t> owners, std::span<const uint8_t> rock, const MarkLandLook& look, const MarkColours& colours, ViewArea area) {
    const SmallMemory memory;
    Sheet &a = sheet(0, cells(area) * 4), &b = sheet(1, cells(area) * 16);
    int64_t told[2] = {};
    with(face, [&](auto... on) {
        nemi_fdg_orb_marks_land(on..., items(owners), items(rock), value(look), items(std::span(colours)), value(area), a.at(), a.ends(), b.at(), b.ends(), numbers(told, 2));
    });
    return {a.got(told[0]), b.got(told[1])};
}

MarkRocks marksRock(const MarkFace& face, std::span<const MarkRockLook> kinds, std::span<const uint8_t> rock, float high, bool fine, ViewArea area) {
    const SmallMemory memory;
    Sheet &a = sheet(0, cells(area) * 36), &b = sheet(1, cells(area) * 80), &c = sheet(2, cells(area) * 36);
    int64_t told[3] = {};
    with(face, [&](auto... on) {
        nemi_fdg_orb_marks_rock(on..., items(kinds), items(rock), high, fine, value(area), a.at(), a.ends(), b.at(), b.ends(), c.at(), c.ends(), numbers(told, 3));
    });
    return {a.got(told[0]), b.got(told[1]), c.got(told[2])};
}

MarkMesh marksWanted(const MarkFace& face, std::span<const uint8_t> rock, std::span<const uint8_t> marks, std::span<const uint8_t> done, float3 colour, float high,
                     ViewArea area) {
    const SmallMemory memory;
    Sheet& a = sheet(0, cells(area) * 32);
    return a.got(with(face, [&](auto... on) {
        return nemi_fdg_orb_marks_wanted(on..., items(rock), items(marks), items(done), value(colour), high, value(area), a.at(), a.ends());
    }));
}

MarkMesh marksRoads(const MarkFace& face, std::span<const uint8_t> roads, const MarkWayLook& look, ViewArea area) {
    const SmallMemory memory;
    Sheet& a = sheet(0, cells(area) * 20);
    return a.got(with(face, [&](auto... on) { return nemi_fdg_orb_marks_roads(on..., items(roads), value(look), value(area), a.at(), a.ends()); }));
}

bool marksScan(int row, std::span<const MarkRow> rows, std::span<const int32_t> beside, const MarkCells& now, std::span<const uint8_t> sight, const MarkSeen& seen,
               const MarkDigging& digging, uint8_t player, bool land, bool rocks, std::span<uint8_t> again) {
    const SmallMemory memory;
    return detail::pick<Real>(nemi_fdg_orb_marks_scan, nemi_fdg_orb_marks_scan_float)(
        row, {const_cast<int32_t*>(&rows.data()->first), int64_t(rows.size() * 4)}, items(beside), items(again), items(now.flags), items(sight), items(now.owners),
        items(now.rock), items(now.marks), items(seen.owners), items(seen.rock), items(seen.marks), items(seen.roads), items(digging.done), items(digging.left),
        items(digging.hard), player, land, rocks);
}

MarkMesh marksPaths(const MarkGround& ground, float lift, const MarkPaths& paths, const MarkPathLook& look) { return pathsOn({}, ground, lift, paths, look); }
MarkMesh marksPaths(const OrbGround& orb, float lift, const MarkPaths& paths, const MarkPathLook& look) {
    return pathsOn(orb, {[](void*, float, float) { return 0.0f; }, nullptr}, lift, paths, look);
}

} // namespace nemi::fledge
