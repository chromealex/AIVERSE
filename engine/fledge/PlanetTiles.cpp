#include "PlanetTiles.h"
#include "Call.h"
#include "engine/core/Fixed.h"
#include <algorithm>

namespace nemi::fledge {
using namespace detail;

#define CALL(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)

std::vector<int32_t> piecesNear(std::span<const int32_t> around, const PlanetRows& rows, int32_t most, std::span<const int32_t> cells, std::span<const int32_t> rings) {
    const ThreadMemory memory;
    return copiedAs<int32_t>(nemi_fdg_pieces_near(items(around), rows.before, rows.wide, rows.side, most, items(cells), items(rings)));
}
std::vector<int32_t> allPieces(int32_t side, int32_t most) {
    const ThreadMemory memory;
    return copiedAs<int32_t>(nemi_fdg_pieces_whole(side, most));
}
std::vector<int64_t> touchedByCell(std::span<const int16_t> heights, const PlanetRows& rows, int32_t face, int32_t x, int32_t y) {
    const ThreadMemory memory;
    return copiedAs<int64_t>(nemi_fdg_pieces_touched(items(heights), rows.before, rows.wide, rows.side, face, x, y));
}
template <class S> int64_t digSoil(std::span<int16_t> heights, const PlanetRows& rows, S radius, std::span<const int64_t> cells, std::span<const int32_t> corners, int32_t by, int32_t least, int32_t most, int64_t budget) {
    const ThreadMemory memory;
    return CALL(pieces_dig)(items(heights), rows.before, rows.wide, rows.side, value(radius), items(cells), items(corners), by, least, most, budget);
}
template <class S> bool pieceHeights(std::span<const int16_t> heights, int32_t side, const PlanetPiece& p, S radius, std::span<int16_t> out) {
    const ThreadMemory memory;
    return CALL(pieces_heights)(items(heights), side, p.face, p.x, p.y, p.w, p.h, value(radius), items(out));
}
template <class S> PieceMesh pieceMesh(std::span<const int16_t> heights, int32_t side, const PlanetPiece& p, S radius, const PieceDetails* details) {
    const ThreadMemory memory;
    PieceMesh out;
    out.corners.resize(std::min<size_t>(size_t(p.w) * size_t(p.h) * 6 + (details ? details->corners.size() : 0), 3 * 131072));
    if (!details) {
        out.spots = copiedAs<float>(CALL(pieces_plain)(items(heights), side, p.face, p.x, p.y, p.w, p.h, value(radius), items(std::span(out.corners))));
        return out;
    }
    std::array<int32_t, 1> many{};
    out.spots = copiedAs<float>(CALL(pieces_detailed)(items(heights), side, p.face, p.x, p.y, p.w, p.h, value(radius), items(details->firsts), items(details->places), items(details->corners),
                                                      items(std::span(out.corners)), items(std::span(many))));
    out.corners.resize(size_t(many[0]) * 3);
    return out;
}

#define BOTH(S)                                                                                                                                                                      \
    template int64_t digSoil<S>(std::span<int16_t>, const PlanetRows&, S, std::span<const int64_t>, std::span<const int32_t>, int32_t, int32_t, int32_t, int64_t);                    \
    template bool pieceHeights<S>(std::span<const int16_t>, int32_t, const PlanetPiece&, S, std::span<int16_t>);                                                                      \
    template PieceMesh pieceMesh<S>(std::span<const int16_t>, int32_t, const PlanetPiece&, S, const PieceDetails*);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge
