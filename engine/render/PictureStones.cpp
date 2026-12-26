#include "PictureStones.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <numeric>

namespace aiverse::render {
namespace {

constexpr float kPi = 3.14159265f;
constexpr int kLevels = 4096;           // height steps of the flood
constexpr float kCut = .30f;            // a stone ends at this share of its height over the ground ...
constexpr float kSaddle = .22f;         // ... and two tops are one stone when the dip between them is shallower than this share

struct Spot {
    int parent = 0, top = 0;            // top: pixel index
    float peak = 0, ground = 0;
    double n = 0, x = 0, y = 0, xx = 0, xy = 0, yy = 0;    // moments round the pixel `top`
    double rgb[3]{};
};

float toLinear(uint8_t c) {
    const float s = float(c) / 255.f;
    return s <= .04045f ? s / 12.92f : std::pow((s + .055f) / 1.055f, 2.4f);
}

// Lowest (or highest) value within `r` pixels along a periodic line of n values, `step` apart: van Herk's two sweeps.
template<class Less> void sweep(const float* in, float* out, int n, int step, int r, Less less, std::vector<float>& left, std::vector<float>& right) {
    const int k = 2 * r + 1, m = n + 2 * r;
    left.resize(size_t(m)); right.resize(size_t(m));
    const auto at = [&](int i) { return in[size_t(((i - r) % n + n) % n) * size_t(step)]; };
    for (int i = 0; i < m; ++i) left[size_t(i)] = i % k ? std::min(at(i), left[size_t(i - 1)], less) : at(i);
    for (int i = m - 1; i >= 0; --i) right[size_t(i)] = i + 1 < m && (i + 1) % k ? std::min(at(i), right[size_t(i + 1)], less) : at(i);
    for (int i = 0; i < n; ++i) out[size_t(i) * size_t(step)] = std::min(right[size_t(i)], left[size_t(i + k - 1)], less);
}

// Heights over the ground: the picture without what is too wide for a square of 2r + 1 pixels (white top-hat).
std::vector<float> overGround(int w, int h, const std::vector<float>& high, int r) {
    std::vector<float> a(high.size()), b(high.size()), left, right;
    const auto pass = [&](auto less, const std::vector<float>& from, std::vector<float>& to) {
        std::vector<float> rows(high.size());
        for (int y = 0; y < h; ++y) sweep(&from[size_t(y) * size_t(w)], &rows[size_t(y) * size_t(w)], w, 1, r, less, left, right);
        for (int x = 0; x < w; ++x) sweep(&rows[size_t(x)], &to[size_t(x)], h, w, r, less, left, right);
    };
    pass(std::less<float>{}, high, a);
    pass(std::greater<float>{}, a, b);
    for (size_t i = 0; i < b.size(); ++i) b[i] = high[i] - b[i];
    return b;
}

int wrap(int d, int n) { return d > n / 2 ? d - n : d < -(n / 2) ? d + n : d; }

// A stone has a rim: most of what lies just outside its ellipse is much lower, most of what lies just inside is not.
bool standsOut(const std::vector<float>& high, int w, int h, double cu, double cv, double big, double small, double turn, float peak) {
    constexpr int kAround = 16;
    int below = 0, above = 0;
    const auto at = [&](double t, double f) {
        const double p = std::cos(t) * big * f, q = std::sin(t) * small * f, u = cu + p * std::cos(turn) - q * std::sin(turn), v = cv + p * std::sin(turn) + q * std::cos(turn);
        return high[size_t(((int(std::floor(v * h)) % h) + h) % h) * size_t(w) + size_t(((int(std::floor(u * w)) % w) + w) % w)];
    };
    for (int i = 0; i < kAround; ++i) {
        const double t = 2 * double(kPi) * i / kAround;
        below += at(t, 1.35) < .45f * peak;
        above += at(t, .7) > .45f * peak;
    }
    return below * 10 >= kAround * 6 && above * 10 >= kAround * 8;
}

// Adds the stones whose long axis is over `smallest` and up to `largest`; `high`: heights over the ground for that size.
void findOfSize(int w, int h, const std::vector<float>& high, std::span<const uint8_t> color, const PictureStoneSearch& s,
                float smallest, float largest, std::vector<PictureStone>& out) {
    const size_t count = high.size();
    const auto [lowest, highest] = std::minmax_element(high.begin(), high.end());
    const float from = *lowest, range = *highest - from;
    if (!(range > 0)) return;

    // Pixels from the highest down (counting sort, stable: the same picture gives the same list everywhere).
    std::vector<uint16_t> level(count);
    std::vector<uint32_t> start(size_t(kLevels) + 1), order(count);
    for (size_t i = 0; i < count; ++i) {
        level[i] = uint16_t(kLevels - 1 - std::clamp(int((high[i] - from) / range * float(kLevels - 1)), 0, kLevels - 1));
        ++start[size_t(level[i]) + 1];
    }
    std::partial_sum(start.begin(), start.end(), start.begin());
    for (size_t i = 0; i < count; ++i) order[start[level[i]]++] = uint32_t(i);

    constexpr int kOpen = -2, kGround = -1;
    std::vector<int> owner(count, kOpen);
    std::vector<Spot> spots;
    const auto root = [&](int a) {
        while (spots[size_t(a)].parent != a) a = spots[size_t(a)].parent = spots[size_t(spots[size_t(a)].parent)].parent;
        return a;
    };
    for (const uint32_t p : order) {
        const int x = int(p) % w, y = int(p) / w;
        const float at = high[p];
        int best = kOpen;
        bool lower = false;             // a neighbour was reached before: this is a slope, not a top
        for (int j = -1; j <= 1; ++j)
            for (int i = -1; i <= 1; ++i) {
                if (!i && !j) continue;
                const int o = owner[size_t((y + j + h) % h) * size_t(w) + size_t((x + i + w) % w)];
                if (o == kOpen) continue;
                lower = true;
                if (o == kGround) continue;
                int a = root(o);
                if (at < spots[size_t(a)].peak * kCut) continue;
                if (best < 0) { best = a; continue; }
                if (a == best) continue;
                if (spots[size_t(a)].peak > spots[size_t(best)].peak) std::swap(a, best);
                Spot& B = spots[size_t(best)];
                Spot& A = spots[size_t(a)];
                if (A.peak - at > kSaddle * A.peak) continue;           // two stones that touch
                A.parent = best;
                const double dx = wrap(A.top % w - B.top % w, w), dy = wrap(A.top / w - B.top / w, h);
                B.xx += A.xx + 2 * dx * A.x + dx * dx * A.n;
                B.xy += A.xy + dx * A.y + dy * A.x + dx * dy * A.n;
                B.yy += A.yy + 2 * dy * A.y + dy * dy * A.n;
                B.x += A.x + dx * A.n;
                B.y += A.y + dy * A.n;
                B.n += A.n;
                for (int k = 0; k < 3; ++k) B.rgb[k] += A.rgb[k];
            }
        if (best < 0) {
            if (lower || at <= 0) { owner[p] = kGround; continue; }
            best = int(spots.size());
            Spot fresh;
            fresh.parent = best; fresh.top = int(p); fresh.peak = at;
            spots.push_back(fresh);
        }
        Spot& B = spots[size_t(best)];
        const double dx = wrap(x - B.top % w, w), dy = wrap(y - B.top / w, h);
        B.n += 1; B.x += dx; B.y += dy; B.xx += dx * dx; B.xy += dx * dy; B.yy += dy * dy;
        if (!color.empty()) for (size_t k = 0; k < 3; ++k) B.rgb[k] += toLinear(color[size_t(p) * 4 + k]);
        owner[p] = best;
    }

    const float grow = 1 / std::sqrt(1 - kCut * kCut);      // from the ellipse at the cut to the one at the ground
    for (size_t k = 0; k < spots.size(); ++k) {
        const Spot& B = spots[k];
        if (size_t(B.parent) != k || B.n < 9) continue;
        const double mx = B.x / B.n, my = B.y / B.n, du = 1. / w, dv = 1. / h;
        const double a = (B.xx / B.n - mx * mx) * du * du, b = (B.xy / B.n - mx * my) * du * dv, c = (B.yy / B.n - my * my) * dv * dv;
        const double mid = (a + c) / 2, off = std::sqrt((a - c) * (a - c) / 4 + b * b);
        const double big = 2 * std::sqrt(mid + off), small = 2 * std::sqrt(std::max(mid - off, 1e-12));     // half axes
        const float size = float(2 * big) * grow, tall = B.peak * s.depth;
        if (size <= smallest || size > largest || tall < s.minHigh * float(2 * small) || small < double(s.minWide) * big) continue;
        if (B.n * du * dv < s.minFill * kPi * big * small) continue;
        const double turn = .5 * std::atan2(2 * b, a - c), cu = (B.top % w + .5 + mx) * du, cv = (B.top / w + .5 + my) * dv;
        if (!standsOut(high, w, h, cu, cv, big, small, turn, B.peak)) continue;
        if (std::any_of(out.begin(), out.end(), [&](const PictureStone& other) {
                double x = cu - other.u, y = cv - other.v;
                x -= std::round(x); y -= std::round(y);
                const double p = x * std::cos(other.turn) + y * std::sin(other.turn), q = y * std::cos(other.turn) - x * std::sin(other.turn), r = .5 * other.size;
                return p * p / (r * r) + q * q / (r * r * other.wide * other.wide) < .8;
            })) continue;               // a bump on a stone that is already there
        PictureStone o;
        o.u = std::min(float(cu - std::floor(cu)), .99999994f); o.v = std::min(float(cv - std::floor(cv)), .99999994f);
        o.size = size; o.wide = float(small / big); o.high = std::clamp(tall / size, .02f, .8f * o.wide);     // normal maps are often drawn steeper than the stone is
        o.turn = float(turn);
        if (!color.empty()) o.color = {float(B.rgb[0] / B.n), float(B.rgb[1] / B.n), float(B.rgb[2] / B.n)};
        out.push_back(o);
    }
}

} // namespace

std::vector<PictureStone> findPictureStones(uint32_t width, uint32_t height, std::span<const float> heights,
                                            std::span<const uint8_t> color, const PictureStoneSearch& s) {
    std::vector<PictureStone> out;
    const int w = int(width), h = int(height);
    const size_t count = size_t(width) * size_t(height);
    if (width < 16 || height < 16 || width > 8192 || height > 8192 || heights.size() != count) return out;
    if (!color.empty() && color.size() != count * 4) return out;
    if (!(s.minSize > 0) || !(s.maxSize > s.minSize) || s.maxSize > .5f || !(s.depth > 0)) return out;
    if (!std::all_of(heights.begin(), heights.end(), [](float v) { return std::isfinite(v); })) return out;

    // One light blur: single pixels of noise are no tops.
    std::vector<float> high(count);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            float sum = 0;
            for (int j = -1; j <= 1; ++j)
                for (int i = -1; i <= 1; ++i)
                    sum += heights[size_t((y + j + h) % h) * size_t(w) + size_t((x + i + w) % w)] * float((2 - std::abs(i)) * (2 - std::abs(j)));
            high[size_t(y) * size_t(w) + size_t(x)] = sum / 16;
        }

    // Each size against its own ground: a wide swell of the ground must not lift a pebble, nor pass for one.
    for (float largest = s.maxSize; largest > s.minSize; largest *= .5f) {
        const int r = std::max(2, int(std::ceil(.5f * largest * float(std::min(w, h)))));
        findOfSize(w, h, overGround(w, h, high, r), color, s, std::max(largest * .5f, s.minSize), largest, out);
    }
    std::stable_sort(out.begin(), out.end(), [](const auto& a, const auto& b) { return a.size > b.size; });
    return out;
}

Json pictureStonesToJson(const std::vector<PictureStone>& stones) {
    Json root = Json::object(), list = Json::array();
    root.set("version", Json::number(int64_t(1)));
    for (const auto& s : stones) {
        Json row = Json::array();
        for (const float v : {s.u, s.v, s.size, s.wide, s.high, s.turn, s.color.x, s.color.y, s.color.z}) row.push(Json::number(double(v), 5));
        list.push(row);
    }
    root.set("stones", list);
    return root;
}

bool pictureStonesFromJson(const Json& json, std::vector<PictureStone>& out, std::string* error) {
    const auto fail = [&](const char* why) { if (error) *error = why; return false; };
    if (!json.isObject() || json.getInt("version", 0) != 1 || !json["stones"].isArray()) return fail("expected {version: 1, stones: [...]}");
    if (json["stones"].size() > 65536) return fail("more than 65536 stones");
    std::vector<PictureStone> list;
    list.reserve(json["stones"].size());
    for (const auto& row : json["stones"].items()) {
        if (!row.isArray() || row.size() != 9) return fail("a stone is [u, v, size, wide, high, turn, r, g, b]");
        std::array<float, 9> n{};
        for (size_t i = 0; i < n.size(); ++i) {
            const double v = row[i].toDouble(NAN);
            if (!row[i].isNumber() || !std::isfinite(v)) return fail("a stone holds a value that is no number");
            n[i] = float(v);
        }
        if (n[0] < 0 || n[0] > 1 || n[1] < 0 || n[1] > 1 || !(n[2] > 0) || n[2] > .5f || !(n[3] > 0) || n[3] > 1 || !(n[4] > 0) || n[4] > 2)
            return fail("a stone lies outside its limits: u, v 0..1, size 0..0.5, wide 0..1, high 0..2");
        list.push_back({n[0], n[1], n[2], n[3], n[4], n[5], {n[6], n[7], n[8]}});
    }
    out = std::move(list);
    return true;
}

void placePictureStones(std::span<const PictureStone> stones, double scale, bool stochastic, uint32_t seed,
                        double x0, double z0, double x1, double z1, std::vector<PlacedPictureStone>& out) {
    if (!(scale > 0) || !(x1 > x0) || !(z1 > z0) || stones.empty()) return;
    const double u0 = x0 / scale, u1 = x1 / scale, v0 = z0 / scale, v1 = z1 / scale;
    const auto keep = [&](double u, double v, float turn, uint32_t index) {
        const double x = u * scale, z = v * scale;
        if (x >= x0 && x < x1 && z >= z0 && z < z1) out.push_back({x, z, turn, index});
    };
    if (!stochastic) {
        for (uint32_t k = 0; k < stones.size(); ++k) {
            const PictureStone& s = stones[k];
            for (double v = std::floor(v0 - s.v) + s.v; v < v1; v += 1)
                for (double u = std::floor(u0 - s.u) + s.u; u < u1; u += 1) keep(u, v, s.turn, k);
        }
        return;
    }
    // Every lattice site shows one shifted and turned copy of the picture over the triangles round it. A site reaches
    // one lattice step, so only the part of the copy within that reach is visited.
    const int64_t sy0 = int64_t(std::floor(2 * v0)) - 1, sy1 = int64_t(std::floor(2 * v1)) + 2;
    for (int64_t sy = sy0; sy <= sy1; ++sy) {
        const int64_t sx0 = int64_t(std::floor(1.75 * u0 - v1)) - 1, sx1 = int64_t(std::floor(1.75 * u1 - v0)) + 2;
        for (int64_t sx = sx0; sx <= sx1; ++sx) {
            const uint32_t h = stochasticTileHash(int32_t(sx), int32_t(sy), seed), turn = h >> 30u;
            const double su = (double(sx) + .5 * double(sy)) / 1.75, sv = .5 * double(sy);
            const double pu = double(h & 32767u) / 32768., pv = double((h >> 15u) & 32767u) / 32768.;
            // What of the ground this site can win: its reach cut by the patch.
            const double lu = std::max(u0 - su, -.6), hu = std::min(u1 - su, .6), lv = std::max(v0 - sv, -.51), hv = std::min(v1 - sv, .51);
            if (lu >= hu || lv >= hv) continue;
            const auto a = stochasticTileTurn(lu, lv, turn), b = stochasticTileTurn(hu, hv, turn);
            const double pu0 = std::min(a[0], b[0]) + pu, pu1 = std::max(a[0], b[0]) + pu, pv0 = std::min(a[1], b[1]) + pv, pv1 = std::max(a[1], b[1]) + pv;
            for (uint32_t k = 0; k < stones.size(); ++k) {
                const PictureStone& s = stones[k];
                for (double v = std::ceil(pv0 - s.v) + s.v; v <= pv1; v += 1)
                    for (double u = std::ceil(pu0 - s.u) + s.u; u <= pu1; u += 1) {
                        const auto d = stochasticTileTurn(u - pu, v - pv, (4u - turn) & 3u);
                        const double gu = su + d[0], gv = sv + d[1];
                        const double gx = 1.75 * gu - gv, gy = 2 * gv, cx = std::floor(gx), cy = std::floor(gy), fx = gx - cx, fy = gy - cy;
                        const bool upper = fx + fy > 1;
                        const std::array<double, 3> w = upper ? std::array<double, 3>{fx + fy - 1, 1 - fx, 1 - fy} : std::array<double, 3>{1 - fx - fy, fx, fy};
                        const int64_t bx = int64_t(cx) + (upper ? 1 : 0), by = int64_t(cy) + (upper ? 1 : 0), step = upper ? -1 : 1;
                        const int most = w[0] >= w[1] && w[0] >= w[2] ? 0 : w[1] >= w[2] ? 1 : 2;
                        if (bx + (most == 1 ? step : 0) != sx || by + (most == 2 ? step : 0) != sy) continue;
                        keep(gu, gv, s.turn - float(turn) * (kPi / 2), k);
                    }
            }
        }
    }
}

} // namespace aiverse::render
