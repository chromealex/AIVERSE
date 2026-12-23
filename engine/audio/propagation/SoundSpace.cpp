#include "SoundSpace.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <numbers>
#include <stdexcept>

namespace aiverse::audio {
namespace {
constexpr float kSpeed = 343.f, kOpen = 20000.f;
constexpr SoundSurface kSurfaces[]{
    {"concrete", 46, .03f}, {"stone", 48, .03f}, {"brick", 42, .04f}, {"wood", 24, .12f},  {"glass", 28, .05f}, {"metal", 32, .04f},
    {"drywall", 30, .10f},  {"curtain", 5, .55f}, {"foliage", 3, .35f}, {"earth", 60, .30f}, {"carpet", 20, .45f}, {"water", 40, .02f},
};
float length(SoundPoint a, SoundPoint b) { return std::sqrt((a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]) + (a[2] - b[2]) * (a[2] - b[2])); }

// Visits the cells of a straight line in order, the first one included, until `f` returns false. Returns whether it got to the end.
template <bool kStrict = false, class F> bool walk(const SoundSpace& s, SoundPoint a, SoundPoint b, F f) {
    std::array<int, 3> c = s.cellOf(a);
    const std::array<int, 3> end = s.cellOf(b);
    float next[3], step[3];
    int dir[3], left = 0;
    for (size_t i = 0; i < 3; ++i) {
        const float d = b[i] - a[i];
        dir[i] = d > 0 ? 1 : -1;
        left += std::abs(end[i] - c[i]);
        step[i] = std::abs(d) > 1e-9f ? s.cell() / std::abs(d) : 1e30f;
        const float edge = s.corner()[i] + float(c[i] + (d > 0)) * s.cell();
        next[i] = end[i] == c[i] ? 1e30f : (edge - a[i]) / d;
    }
    for (;;) {
        if (!f(c[0], c[1], c[2])) return false;
        if (left-- <= 0) return true;
        const size_t i = next[0] <= next[1] ? (next[0] <= next[2] ? 0 : 2) : next[1] <= next[2] ? 1 : 2;
        if constexpr (kStrict) {                             // exactly through an edge or a corner: the cells beside it must be free too
            const float tie = next[i] + 1e-5f;
            int beside = 0;
            for (size_t k = 0; k < 3; ++k) beside |= (next[k] <= tie) << k;
            if (beside & (beside - 1)) for (int m = 1; m < 8; ++m) {
                if ((m & beside) != m || m == beside) continue;
                if (!f(c[0] + (m & 1 ? dir[0] : 0), c[1] + (m & 2 ? dir[1] : 0), c[2] + (m & 4 ? dir[2] : 0))) return false;
            }
        }
        c[i] += dir[i];
        next[i] = c[i] == end[i] ? 1e30f : next[i] + step[i];
    }
}
} // namespace

std::span<const SoundSurface> soundSurfaces() { return kSurfaces; }
int findSoundSurface(std::string_view name) {
    for (size_t i = 0; i < std::size(kSurfaces); ++i) if (name == kSurfaces[i].name) return int(i);
    return -1;
}

SoundSpace::SoundSpace(SoundPoint corner, float cell, int nx, int ny, int nz) : corner_(corner), cell_(cell), n_{nx, ny, nz} {
    if (!(cell > .01f) || nx < 1 || ny < 1 || nz < 1 || int64_t(nx) * ny * nz > 4'000'000) throw std::invalid_argument("sound space: 1 to 4 million cells of more than a centimetre");
    cells_.assign(size_t(nx) * size_t(ny) * size_t(nz), 0);
}
std::array<int, 3> SoundSpace::cellOf(SoundPoint p) const {
    std::array<int, 3> c;
    for (size_t i = 0; i < 3; ++i) c[i] = std::clamp(int(std::floor((p[i] - corner_[i]) / cell_)), 0, n_[i] - 1);
    return c;
}
template <class F> void SoundSpace::touched(SoundPoint m, SoundPoint size, float yaw, F f) {
    const float c = std::cos(yaw), s = std::sin(yaw);
    // A wall thinner than a cell gets the thickness of one, so that it closes the room it stands around.
    std::array<float, 3> half;
    for (size_t i = 0; i < 3; ++i) half[i] = std::max(size[i] / 2 + cell_ * .17f, cell_ * .5001f);
    if (yaw != 0) for (size_t i : {size_t(0), size_t(2)}) half[i] = std::max(half[i], cell_ * .5001f * (std::abs(c) + std::abs(s)));
    const std::array<float, 3> reach{std::abs(c) * half[0] + std::abs(s) * half[2], half[1], std::abs(s) * half[0] + std::abs(c) * half[2]};
    std::array<int, 3> lo, hi;
    for (size_t i = 0; i < 3; ++i) {
        lo[i] = std::max(0, int(std::floor((m[i] - reach[i] - corner_[i]) / cell_)));
        hi[i] = std::min(n_[i] - 1, int(std::floor((m[i] + reach[i] - corner_[i]) / cell_)));
    }
    for (int z = lo[2]; z <= hi[2]; ++z) for (int y = lo[1]; y <= hi[1]; ++y) for (int x = lo[0]; x <= hi[0]; ++x) {
        const SoundPoint p = centre(x, y, z);
        const float dx = p[0] - m[0], dz = p[2] - m[2];
        if (std::abs(c * dx - s * dz) < half[0] && std::abs(p[1] - m[1]) < half[1] && std::abs(s * dx + c * dz) < half[2]) f(cells_[index(x, y, z)]);
    }
}
bool SoundSpace::box(SoundPoint m, SoundPoint size, float yaw, std::string_view surface) {
    const int s = findSoundSurface(surface);
    if (s < 0) return false;
    bool changed = false;
    touched(m, size, yaw, [&](uint8_t& c) { changed |= c != s + 1; c = uint8_t(s + 1); });
    version_ += changed;
    return true;
}
void SoundSpace::open(SoundPoint m, SoundPoint size, float yaw) {
    bool changed = false;
    touched(m, size, yaw, [&](uint8_t& c) { changed |= c != 0; c = 0; });
    version_ += changed;
}
void SoundSpace::set(int x, int y, int z, uint8_t surface) {
    if (!inside(x, y, z) || surface > std::size(kSurfaces)) return;
    uint8_t& c = cells_[index(x, y, z)];
    version_ += c != surface;
    c = surface;
}
void SoundSpace::clear() { std::fill(cells_.begin(), cells_.end(), uint8_t(0)); ++version_; }

// ------------------------------------------------------------------ the search
void SoundFieldSolver::begin(const SoundSpace& space, SoundPoint ear, float reach) {
    work_.reset(new SoundField(space));
    work_->ear_ = ear;
    reach_ = reach;
    open_.clear();
    const size_t n = space.cells();
    work_->length_.assign(n, -1);
    work_->bend_.assign(n, -1);
    work_->first_.assign(n, -1);
    closed_.assign(n, 0);
    // the room: rays from the ear in all directions
    const auto start = work_->airNear(ear);
    if (start >= 0) {
        const auto& nn = space.size();
        const int x = int(start % nn[0]), y = int(start / nn[0] % nn[1]), z = int(start / nn[0] / nn[1]);
        const SoundPoint from = space.centre(x, y, z);
        const float far = space.cell() * float(nn[0] + nn[1] + nn[2]);
        constexpr int kRays = 96;
        float taken = 0, path = 0;
        int hits = 0;
        for (int i = 0; i < kRays; ++i) {
            const float h = 1 - (float(i) + .5f) * 2 / kRays, r = std::sqrt(1 - h * h), a = float(i) * 2.399963f;
            SoundPoint to{from[0] + far * r * std::cos(a), from[1] + far * h, from[2] + far * r * std::sin(a)};
            float t = 1;                                    // cut at the border of the space
            for (size_t k = 0; k < 3; ++k) {
                const float d = to[k] - from[k], lo = space.corner()[k] + .001f, hi = lo + space.cell() * float(nn[k]) - .002f;
                if (d > 0) t = std::min(t, (hi - from[k]) / d); else if (d < 0) t = std::min(t, (lo - from[k]) / d);
            }
            for (size_t k = 0; k < 3; ++k) to[k] = from[k] + (to[k] - from[k]) * t;
            uint8_t hit = 0;
            SoundPoint at = to;
            walk(space, from, to, [&](int cx, int cy, int cz) { hit = space.at(cx, cy, cz); if (hit) at = space.centre(cx, cy, cz); return !hit; });
            if (!hit) continue;
            ++hits;
            taken += kSurfaces[hit - 1].absorb;
            path += length(from, at);
        }
        if (hits) {
            const float closed = float(hits) / kRays, mean = path / float(hits) * 1.33f, absorb = std::min(.95f, taken / kRays + (1 - closed));
            work_->room_ = {std::clamp(.0403f * mean / -std::log(1 - absorb), 0.f, 8.f), closed * closed, mean};
        }
        work_->root_ = start;
        work_->length_[size_t(start)] = 0;
        work_->bend_[size_t(start)] = work_->first_[size_t(start)] = int32_t(start);
        open_.push_back({0, int32_t(start)});
    }
}

bool SoundFieldSolver::advance(int budget) {
    if (!work_) return true;
    SoundField& w = *work_;
    const SoundSpace& s = w.space_;
    const int nx = s.size()[0], ny = s.size()[1];
    const auto split = [&](int32_t c) { return std::array<int, 3>{c % nx, c / nx % ny, c / nx / ny}; };
    const auto middle = [&](int32_t c) { const auto p = split(c); return s.centre(p[0], p[1], p[2]); };
    const auto later = [](const Open& a, const Open& b) { return a.f != b.f ? a.f > b.f : a.cell > b.cell; };
    const auto air = [&](int x, int y, int z) { return s.inside(x, y, z) && !s.at(x, y, z); };
    // A diagonal step needs all cells of its block: sound does not slip through the seam of two walls.
    const auto step = [&](const std::array<int, 3>& c, int dx, int dy, int dz) {
        for (int k = 1; k < 8; ++k) {
            const int x = k & 1 ? dx : 0, y = k & 2 ? dy : 0, z = k & 4 ? dz : 0;
            if ((x || y || z) && !air(c[0] + x, c[1] + y, c[2] + z)) return false;
        }
        return true;
    };
    while (!open_.empty() && budget > 0) {
        std::pop_heap(open_.begin(), open_.end(), later);
        const Open o = open_.back();
        open_.pop_back();
        const auto i = size_t(o.cell);
        if (closed_[i]) continue;
        --budget;
        const auto c = split(o.cell);
        const SoundPoint here = middle(o.cell);
        const int32_t corner = w.bend_[i];
        if (corner != o.cell && !walk<true>(s, middle(corner), here, [&](int x, int y, int z) { return !s.at(x, y, z); })) {
            float best = 1e30f;                             // the corner is not in sight: go through a finished neighbour
            int32_t via = -1;
            for (int dz = -1; dz <= 1; ++dz) for (int dy = -1; dy <= 1; ++dy) for (int dx = -1; dx <= 1; ++dx) {
                if ((!dx && !dy && !dz) || !s.inside(c[0] + dx, c[1] + dy, c[2] + dz)) continue;
                const size_t j = s.index(c[0] + dx, c[1] + dy, c[2] + dz);
                if (!closed_[j] || !step(c, dx, dy, dz)) continue;
                const float l = w.length_[j] + s.cell() * std::sqrt(float(dx * dx + dy * dy + dz * dz));
                if (l < best) { best = l; via = int32_t(j); }
            }
            if (via < 0) continue;
            w.bend_[i] = via;
            w.length_[i] = best;
            if (best > o.f + 1e-4f) { open_.push_back({best, o.cell}); std::push_heap(open_.begin(), open_.end(), later); continue; }
        }
        closed_[i] = 1;
        const int32_t from = w.bend_[i];
        if (from == int32_t(w.root_)) w.first_[i] = int32_t(w.root_);
        else w.first_[i] = w.bend_[size_t(from)] == int32_t(w.root_) ? from : w.first_[size_t(from)];
        const SoundPoint bend = middle(from);
        const float before = w.length_[size_t(from)];
        for (int dz = -1; dz <= 1; ++dz) for (int dy = -1; dy <= 1; ++dy) for (int dx = -1; dx <= 1; ++dx) {
            if (!dx && !dy && !dz) continue;
            const int x = c[0] + dx, y = c[1] + dy, z = c[2] + dz;
            if (!air(x, y, z) || closed_[s.index(x, y, z)] || !step(c, dx, dy, dz)) continue;
            const size_t j = s.index(x, y, z);
            const float l = before + length(bend, s.centre(x, y, z));
            if (l > reach_ || (w.length_[j] >= 0 && w.length_[j] <= l)) continue;
            w.length_[j] = l;
            w.bend_[j] = from;
            open_.push_back({l, int32_t(j)});
            std::push_heap(open_.begin(), open_.end(), later);
        }
    }
    if (!open_.empty()) return false;
    for (size_t i = 0; i < closed_.size(); ++i) if (!closed_[i]) w.length_[i] = -1;
    done_ = std::move(work_);
    work_.reset();
    return true;
}

// ------------------------------------------------------------------ what a source sounds like
int64_t SoundField::airNear(SoundPoint p) const {
    const auto c = space_.cellOf(p);
    if (!space_.at(c[0], c[1], c[2])) return int64_t(space_.index(c[0], c[1], c[2]));
    float best = 1e30f;                                      // on a wall or half in the floor
    int64_t found = -1;
    for (int dz = -1; dz <= 1; ++dz) for (int dy = -1; dy <= 1; ++dy) for (int dx = -1; dx <= 1; ++dx) {
        const int x = c[0] + dx, y = c[1] + dy, z = c[2] + dz;
        if (!space_.inside(x, y, z) || space_.at(x, y, z)) continue;
        const float d = length(p, space_.centre(x, y, z));
        if (d < best) { best = d; found = int64_t(space_.index(x, y, z)); }
    }
    return found;
}
float SoundField::through(SoundPoint a, SoundPoint b) const {
    float loss = 0;
    uint8_t before = 0;
    walk(space_, a, b, [&](int x, int y, int z) {
        const uint8_t s = space_.at(x, y, z);
        if (s) loss += kSurfaces[s - 1].loss * (s == before ? .15f : 1.f);     // one wall counts once, thickness adds a little
        before = s;
        return loss < 90;
    });
    return loss;
}
SoundPath SoundField::path(SoundPoint source, SoundPoint ear) const {
    SoundPath out;
    const float straight = length(source, ear);
    out.from = source;
    out.distance = straight;
    if (root_ < 0 || straight < 1e-3f) return out;
    SoundPoint inside = source;                              // outside of the space: to its border, then the rest in the open
    const auto& n = space_.size();
    for (size_t i = 0; i < 3; ++i) inside[i] = std::clamp(source[i], space_.corner()[i] + .001f, space_.corner()[i] + space_.cell() * float(n[i]) - .001f);
    const int64_t cell = airNear(inside);
    const auto at = [&](int64_t c) { return space_.centre(int(c % n[0]), int(c / n[0] % n[1]), int(c / n[0] / n[1])); };
    float around = -1;
    SoundPoint aim = source;
    if (cell >= 0 && length_[size_t(cell)] >= 0) {
        const int32_t last = bend_[size_t(cell)], first = first_[size_t(cell)];
        if (last == root_) return out;                       // in sight
        aim = at(first == int32_t(root_) ? last : first);
        around = length(source, at(last)) + length_[size_t(last)] - length(at(root_), aim) + length(aim, ear);
        around = std::max(around, straight);
    }
    const auto lin = [](float db) { return std::pow(10.f, -db / 20); };
    float a = 0, cutA = kOpen;
    if (around >= 0) {
        const float detour = around - straight, k = 40 * detour / kSpeed;      // 20 N = k f
        a = lin(std::min(40.f, 10 * std::log10(1 + 250 * k)));
        cutA = std::min(kOpen, 1000 + 3 / std::max(k, 1e-6f));
    }
    const float loss = through(inside, ear), t = loss >= 90 ? 0 : lin(loss), cutT = loss > 0 ? std::clamp(6000 / (1 + loss * .3f), 350.f, kOpen) : kOpen;
    const float pa = a / std::max(1.f, around), pt = t / std::max(1.f, straight), sum = pa * pa + pt * pt;
    if (sum <= 1e-14f) { out.gain = 0; out.cutoff = 300; out.hidden = 1; return out; }
    const float w = pa * pa / sum;                           // share of what comes around
    SoundPoint d{};
    for (size_t i = 0; i < 3; ++i) d[i] = (around >= 0 ? w * (aim[i] - ear[i]) / std::max(1e-3f, length(aim, ear)) : 0) + (1 - w) * (source[i] - ear[i]) / straight;
    const float l = std::max(1e-4f, std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]));
    out.distance = around >= 0 ? w * around + (1 - w) * straight : straight;
    for (size_t i = 0; i < 3; ++i) out.from[i] = ear[i] + d[i] / l * out.distance;
    out.gain = std::min(1.f, w * a + (1 - w) * t);
    out.cutoff = std::exp(w * std::log(cutA) + (1 - w) * std::log(cutT));
    out.hidden = 1 - out.gain;
    return out;
}
std::vector<SoundPoint> SoundField::way(SoundPoint source) const {
    std::vector<SoundPoint> points;
    const int64_t cell = root_ < 0 ? -1 : airNear(source);
    if (cell < 0 || length_[size_t(cell)] < 0) return points;
    const auto& n = space_.size();
    points.push_back(source);
    for (int32_t c = bend_[size_t(cell)]; c != root_; c = bend_[size_t(c)]) points.push_back(space_.centre(c % n[0], c / n[0] % n[1], c / n[0] / n[1]));
    points.push_back(ear_);
    std::reverse(points.begin(), points.end());
    return points;
}

} // namespace aiverse::audio
