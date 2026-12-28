#include "Breaking.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

using CornerRow = ::BreakCorner;
using PieceRow = ::BreakPiece;
static_assert(sizeof(BreakCorner) == sizeof(CornerRow) && sizeof(BreakTriangle) == 4 * sizeof(int32_t));

static fl_arr_BreakCorner corners(const BreakMesh& mesh) {
    return {reinterpret_cast<CornerRow*>(const_cast<BreakCorner*>(mesh.corners.data())), int64_t(mesh.corners.size())};
}

static fl_arr_int triangles(const BreakMesh& mesh) {
    return {reinterpret_cast<int32_t*>(const_cast<BreakTriangle*>(mesh.triangles.data())), int64_t(mesh.triangles.size() * 4)};
}

static BreakPiece piece(const PieceRow& row) {
    BreakPiece out;
    std::memcpy(out.middle, &row.x, sizeof out.middle);
    std::memcpy(out.low, &row.low_x, sizeof out.low);
    std::memcpy(out.high, &row.high_x, sizeof out.high);
    std::memcpy(out.turning, &row.xx, sizeof out.turning);
    out.volume = float(row.volume);
    out.area = float(row.area);
    out.site = row.site;
    out.border = row.border != 0;
    return out;
}

// What one call gives, piece after piece.
struct Pieces {
    std::vector<PieceRow> rows;
    std::vector<BreakTriangle> triangles;
    std::vector<std::pair<int32_t, int32_t>> beside;

    static void add(void* to, PieceRow row) { static_cast<Pieces*>(to)->rows.push_back(row); }
    static void triangle(void* to, int32_t a, int32_t b, int32_t c, int32_t inside) {
        static_cast<Pieces*>(to)->triangles.push_back({{a, b, c}, inside});
    }
    static void pair(void* to, int32_t a, int32_t b) { static_cast<Pieces*>(to)->beside.emplace_back(a, b); }

    std::vector<BreakPiece> take(const fl_arr_BreakCorner& corners) const {
        std::vector<BreakPiece> out;
        out.reserve(rows.size());
        const auto* corner = reinterpret_cast<const BreakCorner*>(corners.ptr);
        const BreakTriangle* triangle = triangles.data();
        for (const PieceRow& row : rows) {
            BreakPiece& next = out.emplace_back(piece(row));
            next.mesh.corners.assign(corner, corner + row.corners);
            next.mesh.triangles.assign(triangle, triangle + row.triangles);
            corner += row.corners;
            triangle += row.triangles;
        }
        for (const auto& [a, b] : beside) {
            out[size_t(a)].beside.push_back(b);
            out[size_t(b)].beside.push_back(a);
        }
        return out;
    }
};

std::vector<BreakPiece> breakMesh(const BreakMesh& mesh, const Blow& blow) {
    static_assert(sizeof(Blow) == sizeof(::Blow));
    const ThreadMemory memory;
    Pieces out;
    return out.take(nemi_fdg_break_mesh(corners(mesh), triangles(mesh), value(blow), {Pieces::add, &out}, {Pieces::triangle, &out}, {Pieces::pair, &out}));
}

std::vector<BreakPiece> cutMesh(const BreakMesh& mesh, const float (&point)[3], const float (&normal)[3], float uv) {
    const ThreadMemory memory;
    Pieces out;
    return out.take(nemi_fdg_cut_mesh(corners(mesh), triangles(mesh), {point[0], point[1], point[2]},
        {normal[0], normal[1], normal[2]}, uv, {Pieces::add, &out}, {Pieces::triangle, &out}, {Pieces::pair, &out}));
}

BreakPiece wholePiece(BreakMesh mesh) {
    const ThreadMemory memory;
    BreakPiece out = piece(nemi_fdg_whole_piece(corners(mesh), triangles(mesh)));
    out.mesh = std::move(mesh);
    return out;
}

} // namespace nemi::fledge
