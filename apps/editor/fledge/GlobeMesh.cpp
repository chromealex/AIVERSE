#include "GlobeMesh.h"
#include "Call.h"
#include "engine/render/MeshBuilder.h"
#include <algorithm>

namespace nemi::fledge {
using namespace detail;

namespace {
template <class T> auto list(const std::vector<T>& from) { return items(std::span(from)); }
}

float globeHeight(const GlobeHeights& g, int face, float a, float b) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_globe_height(g.cells, g.scale, items(g.heights), g.unit, face, a, b);
}

std::optional<GlobeMade> addGlobe(render::MeshBuilder& to, const GlobeHeights& g, const GlobeLook& look) {
    const size_t squares = size_t(look.side) * size_t(look.side) * 6;
    GlobeMade out{0, std::vector<uint8_t>(squares)};
    const auto room = to.grow(squares * 4, squares * 6);
    const EditorMemory memory;
    out.extent = nemi_editor_fdg_globe_authored(g.cells, g.scale, items(g.heights), g.unit, look.side, look.radius, items(look.ways), items(look.colours),
                                                look.bent, items(std::span(out.turned)), items(room.vertices), items(room.indices));
    if (out.extent > 0) return out;
    return {};
}

bool addLiveGlobe(render::MeshBuilder& to, const LiveGlobe& g) {
    const int n = g.side - 1;
    size_t squares = g.only < 0 ? size_t(n) * size_t(n) * 6 : size_t(n) * size_t(n);
    for (size_t i = 0; i < g.patches.size(); i += 3) {
        if (g.only >= 0 && g.patches[i] != g.only) continue;
        squares += size_t(std::min(g.step, g.cells - g.patches[i + 1] * g.step)) * size_t(std::min(g.step, g.cells - g.patches[i + 2] * g.step)) - 1;
    }
    const auto room = to.grow(squares * 4, squares * 6);
    const EditorMemory memory;
    return nemi_editor_fdg_globe_live(g.cells, g.step, g.side, g.radius, list(g.heights), list(g.ways), list(g.patches), list(g.fine), list(g.fineWays),
                                      items(g.cellLetters), g.only, items(room.vertices), items(room.indices));
}

} // namespace nemi::fledge
