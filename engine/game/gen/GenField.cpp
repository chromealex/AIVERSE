#include "GenField.h"
#include "engine/game/fledge/MapMake.h"
#include <algorithm>

namespace nemi::gen {

// ---------------------------------------------------------------- symmetry

bool Sym::make(const std::string& name, int players, int w, int h, Sym& s, std::string* err) {
    s = Sym{}; s.w = w; s.h = h; s.n = std::max(1, players);
    std::string k = name.empty() ? "auto" : name;
    if (k == "auto") k = s.n == 1 ? "none" : s.n == 2 ? "point" : s.n == 4 ? (w == h ? "rot4" : "mirror4") : "rotational";
    if (k == "none") { s.kind = None; return true; }
    auto need = [&](int n) {
        if (s.n == n) return true;
        if (err) *err = "generate: symmetry '" + k + "' needs " + std::to_string(n) + " players (got " + std::to_string(s.n) + ")";
        return false;
    };
    if (k == "point") { s.kind = Point; return need(2); }
    if (k == "mirror" || k == "mirror-x") { s.kind = MirrorX; return need(2); }
    if (k == "mirror-y") { s.kind = MirrorY; return need(2); }
    if (k == "mirror4") { s.kind = Mirror4; return need(4); }
    if (k == "rot4") {
        s.kind = Rot4;
        if (w != h) { if (err) *err = "generate: symmetry 'rot4' needs a square map"; return false; }
        return need(4);
    }
    if (k == "rotational") {
        if (s.n < 2 || s.n > 8) { if (err) *err = "generate: rotational symmetry needs 2..8 players"; return false; }
        s.kind = RotN; return true;
    }
    if (err) *err = "generate: unknown symmetry '" + name + "' (auto, none, point, mirror, mirror-y, mirror4, rot4, rotational)";
    return false;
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
