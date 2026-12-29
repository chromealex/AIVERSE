#include "GenField.h"
#include "engine/fledge/Call.h"
#include "engine/game/fledge/MapMake.h"
#include <algorithm>

namespace nemi::gen {

// ---------------------------------------------------------------- symmetry

bool Sym::make(const std::string& name, int players, int w, int h, Sym& s, std::string* err) {
    s = Sym{None, std::max(1, players), w, h};
    const fledge::detail::ThreadMemory memory;
    int32_t kind = 0;
    if (nemi_fdg_map_symmetry(fledge::detail::given(name), players, w, h, &kind)) {
        if (err) *err = nemi_fdg_error();
        return false;
    }
    s.kind = Kind(kind);
    return true;
}

const char* Sym::name() const {
    switch (kind) {
        case Point: return "point"; case MirrorX: return "mirror"; case MirrorY: return "mirror-y";
        case Mirror4: return "mirror4"; case Rot4: return "rot4"; case RotN: return "rotational"; default: return "none";
    }
}

void Sym::image(int k, int64_t x, int64_t y, int64_t& ox, int64_t& oy) const {
    const auto p = fledge::mapImage(*this, k, x, y);
    ox = p.x; oy = p.y;
}

int Sym::fold(int64_t x, int64_t y, int64_t& ox, int64_t& oy) const {
    const int k = fledge::mapPart(*this, x, y);
    const auto p = k ? fledge::mapFold(*this, x, y) : fledge::MapAt{x, y};
    ox = p.x; oy = p.y;
    return k;
}

void Sym::imageCell(int k, int x, int y, int& ox, int& oy) const {
    int64_t px, py;
    image(k, (int64_t(x) << 16) + 32768, (int64_t(y) << 16) + 32768, px, py);
    ox = std::clamp(int(px >> 16), 0, w - 1);
    oy = std::clamp(int(py >> 16), 0, h - 1);
}

int Sym::foldCell(int x, int y, int& ox, int& oy) const {
    int64_t px, py;
    int k = fold((int64_t(x) << 16) + 32768, (int64_t(y) << 16) + 32768, px, py);
    ox = std::clamp(int(px >> 16), 0, w - 1);
    oy = std::clamp(int(py >> 16), 0, h - 1);
    return k;
}

void Sym::foldCorner(int x, int y, int& ox, int& oy) const {
    int64_t px, py;
    fold(int64_t(x) << 16, int64_t(y) << 16, px, py);
    ox = std::clamp(int((px + 32768) >> 16), 0, w);
    oy = std::clamp(int((py + 32768) >> 16), 0, h);
}

} // namespace nemi::gen
