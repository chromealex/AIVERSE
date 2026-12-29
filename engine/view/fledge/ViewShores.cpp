// Calls of view_shores.fdg and view_shore_mesh.fdg.
#include "ViewShores.h"
#include "engine/fledge/Call.h"

#include <exception>

namespace nemi::fledge {
using namespace detail;
using render::float3;

namespace {
static_assert(sizeof(BankPoint) == sizeof(::ShorePoint) && offsetof(BankPoint, open) == offsetof(::ShorePoint, open));
static_assert(sizeof(BankLook) == sizeof(::ShoreLook) && offsetof(BankLook, thingsFrom) == offsetof(::ShoreLook, things_from) && offsetof(BankLook, kind) == offsetof(::ShoreLook, kind) &&
              offsetof(BankLook, surf) == offsetof(::ShoreLook, surf));
static_assert(sizeof(BankSpan) == sizeof(::ShoreSpan) && sizeof(BankRow) == sizeof(::ShoreBank) && offsetof(BankRow, length) == offsetof(::ShoreBank, long_));
static_assert(sizeof(BankSegment) == sizeof(::ShoreSegment) && offsetof(BankSegment, side) == offsetof(::ShoreSegment, side));
static_assert(sizeof(BankThing) == sizeof(::ShoreThing) && offsetof(BankThing, model) == offsetof(::ShoreThing, model));
static_assert(sizeof(BankPart) == sizeof(::ShorePart) && offsetof(BankPart, high) == offsetof(::ShorePart, high_x));
static_assert(sizeof(render::ModelVertex) == sizeof(::DraftVertex));

// Exceptions of the engine's functions wait here, they may not pass through Fledge.
struct Taker {
    const std::function<float(float, float)>* ground = nullptr;
    const std::function<bool(int, int)>* built = nullptr;
    BankMesh* mesh = nullptr;
    std::exception_ptr failed;

    template <class Work> void safely(const Work& work) {
        if (failed) return;
        try { work(); }
        catch (...) { failed = std::current_exception(); }
    }
    static Taker& of(void* t) { return *static_cast<Taker*>(t); }
    static float height(void* t, float x, float z) {
        float y = 0;
        of(t).safely([&] { y = (*of(t).ground)(x, z); });
        return y;
    }
    static bool isBuilt(void* t, int32_t x, int32_t z) {
        bool yes = false;
        of(t).safely([&] { yes = (*of(t).built)(x, z); });
        return yes;
    }
    static void part(void* t, ::ShorePart p) {
        of(t).safely([&] {
            auto& pieces = of(t).mesh->pieces;
            if (pieces.empty() || pieces.back().parts.front().piece != p.piece) pieces.emplace_back().foam = p.piece < 0;
            pieces.back().parts.push_back(value(p));
        });
    }
    static void corners(void* t, ::ShoreCorners c) {
        of(t).safely([&] {
            auto& to = of(t).mesh->pieces.back().corners;
            to.insert(to.end(), &c.a, &c.a + c.count);
        });
    }
    static void place(void* t, ::ShorePlace p) {
        of(t).safely([&] {
            render::mat4 m;
            const float* from = &p.ax;
            for (int column = 0; column < 4; ++column)
                for (int row = 0; row < 3; ++row) m.at(row, column) = *from++;
            of(t).mesh->models.push_back({p.thing, m});
        });
    }
    static BankPart value(const ::ShorePart& p) {
        return {p.piece, p.material, p.vertices, p.corners, {p.low_x, p.low_y, p.low_z}, {p.high_x, p.high_y, p.high_z}};
    }
};
fl_arr_long numbers(int64_t* told, int n) { return {told, n}; }
} // namespace

std::vector<BankMade> waterBanks(std::span<const float3> points, BankSea sea, const BankMap& map) {
    const ThreadMemory memory;
    int64_t told[4] = {};
    const auto made = nemi_fdg_shore_banks(items(points), ::Sea(sea), map.w, map.h, map.cell, numbers(told, 4));
    std::vector<BankMade> out;
    if (told[0] < 0) return out;
    const auto* p = reinterpret_cast<const BankPoint*>(made.ptr);
    for (int i = 0; i < (sea == BankSea::No ? 2 : 1); ++i) {
        out.push_back({{p, p + told[i * 2]}, bool(told[i * 2 + 1] & 1), bool(told[i * 2 + 1] & 2)});
        p += told[i * 2];
    }
    return out;
}

void waterCellsUnder(std::span<const float3> points, BankSea sea, const BankMap& map, std::span<uint8_t> wet) {
    const ThreadMemory memory;
    nemi_fdg_shore_wet(items(points), ::Sea(sea), map.w, map.h, map.cell, items(wet));
}

void openBanks(std::span<BankPoint> points, std::span<const uint8_t> wet, int w, int h) {
    const SmallMemory memory;
    nemi_fdg_shore_open(items(points), items(wet), w, h);
}

float bankCliff(const BankLook& look, int body, int side, float s, float from, float to, bool fallsFirst, bool fallsLast) {
    const SmallMemory memory;
    return nemi_fdg_shore_cliff(value(look), body, side, s, from, to, fallsFirst, fallsLast);
}
float bankBeach(const BankLook& look, int body, int side, float s) {
    const SmallMemory memory;
    return nemi_fdg_shore_beach(value(look), body, side, s);
}
float bankFootprint(const BankLook& look, float cell) {
    const SmallMemory memory;
    return nemi_fdg_shore_footprint(value(look), cell);
}

void cellsUnderCliff(std::span<const BankPoint> points, const BankLook& look, int body, int side, float from, float to, const BankMap& map, std::span<uint8_t> out) {
    const SmallMemory memory;
    nemi_fdg_shore_cliff_cells(items(points), value(look), body, side, from, to, map.w, map.h, map.cell, items(out));
}

std::vector<BankSpan> autoShores(std::span<const BankPoint> points, const std::function<bool(int, int)>& built, const BankMap& map, const BankAuto& how,
                                 std::span<const BankSpan> drawn) {
    if (points.empty()) return {};
    Taker taker;
    taker.built = &built;
    const ThreadMemory memory;
    const auto made = nemi_fdg_shore_auto(items(points), {Taker::isBuilt, &taker}, map.w, map.h, map.cell, how.river, how.sea, how.first, how.last, how.body, how.side,
                                          ivec4{how.embankment, how.cliff, how.beach, how.natural}, items(drawn));
    if (taker.failed) std::rethrow_exception(taker.failed);
    const auto* p = reinterpret_cast<const BankSpan*>(made.ptr);
    return {p, p + made.len};
}

int shoreMaterial(std::string_view surface) {
    const SmallMemory memory;
    return nemi_fdg_shore_material(given(surface));
}

std::vector<uint8_t> shoreTile(int material, int size) {
    const ThreadMemory memory;
    const auto made = nemi_fdg_shore_tile(material, size);
    return {made.ptr, made.ptr + made.len};
}

BankMesh shoreMesh(const BankShores& s) {
    BankMesh mesh;
    Taker taker;
    taker.ground = s.ground;
    taker.mesh = &mesh;
    std::vector<fl_str> names;
    for (const std::string& shape : s.shapes) names.push_back(given(shape));
    const ThreadMemory memory;
    const auto made = nemi_fdg_shore_mesh(items(std::span(s.points)), items(std::span(s.banks)), items(std::span(s.segments)), items(std::span(s.looks)), items(std::span(s.things)),
                                          items(std::span(names)), {Taker::height, &taker}, s.ground && *s.ground, s.metre, s.water, {Taker::part, &taker}, {Taker::corners, &taker},
                                          {Taker::place, &taker});
    if (taker.failed) std::rethrow_exception(taker.failed);
    const auto* from = reinterpret_cast<const render::ModelVertex*>(made.ptr);
    for (BankPiece& piece : mesh.pieces) {
        size_t n = 0;
        for (const BankPart& p : piece.parts) n += size_t(p.vertices);
        piece.vertices.assign(from, from + n);
        from += n;
    }
    return mesh;
}

} // namespace nemi::fledge
