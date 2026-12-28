// Boxes and points in space (engine/fledge/SpaceIndex.h) against a look at all of them.
#include "engine/fledge/SpaceIndex.h"
#include <algorithm>
#include <cstdio>
#include <limits>
#include <random>
using namespace nemi::fledge;

static int failures = 0;
static void check(bool ok, const char* what) {
    if (ok) return;
    ++failures;
    std::fprintf(stderr, "FAIL: %s\n", what);
}

static std::mt19937_64 rng(7);
static int64_t pick(int64_t low, int64_t high) { return low + int64_t(rng() % uint64_t(high - low + 1)); }

static bool meet(const int32_t* box, const SpaceBox& b) {
    for (size_t a = 0; a < 3; ++a)
        if (box[a] > b.high[a] || box[4 + a] < b.low[a]) return false;
    return true;
}

static void boxes() {
    for (int count : {0, 1, 9, 700}) {
        std::vector<SpaceBox> all;
        for (int i = 0; i < count; ++i) {
            SpaceBox b{i == 5 ? 4294967295 : i * 3, {}, {}};
            for (size_t a = 0; a < 3; ++a) b.low[a] = pick(-100, 100), b.high[a] = b.low[a] + pick(0, 30);
            all.push_back(b);
        }
        const auto rows = boxTree(all);
        check(rows.size() >= 3 && size_t(rows[2]) == all.size(), "every box is in the tree");
        const size_t nodes = size_t(rows[0]), children = size_t(rows[1]);
        for (int k = 0; k < 50; ++k) {
            SpaceBox ask{0, {}, {}};
            for (size_t a = 0; a < 3; ++a) ask.low[a] = pick(-120, 120), ask.high[a] = ask.low[a] + pick(0, 60);
            std::vector<uint32_t> found, right;
            std::vector<int32_t> open;
            if (nodes) open.push_back(0);
            while (!open.empty()) {
                const int32_t* n = &rows[3 + 12 * size_t(open.back())];
                open.pop_back();
                if (!meet(n, ask)) continue;
                for (int32_t i = n[8]; i < n[8] + n[9]; ++i) {
                    const int32_t* e = &rows[3 + 12 * nodes + children + 12 * size_t(i)];
                    if (meet(e, ask)) found.push_back(uint32_t(e[8]));
                }
                for (int32_t i = n[10]; i < n[10] + n[11]; ++i) open.push_back(rows[3 + 12 * nodes + size_t(i)]);
            }
            for (const auto& b : all) {
                const int32_t box[] = {int32_t(b.low[0]), int32_t(b.low[1]), int32_t(b.low[2]), 0, int32_t(b.high[0]), int32_t(b.high[1]), int32_t(b.high[2])};
                if (meet(box, ask)) right.push_back(uint32_t(b.id));
            }
            std::sort(found.begin(), found.end()), std::sort(right.begin(), right.end());
            check(found == right, "a walk through the tree finds the boxes that meet another");
        }
    }
    const SpaceBox wide{1, {0, 0, 0}, {int64_t(1) << 40, 0, 0}}, turned{1, {1, 0, 0}, {0, 0, 0}}, named{-1, {0, 0, 0}, {0, 0, 0}};
    check(boxTree({&wide, 1}).empty() && boxTree({&turned, 1}).empty() && boxTree({&named, 1}).empty(), "what does not fit gives nothing");
}

static void points() {
    std::vector<SpacePoint> all, asked;
    for (int i = 0; i < 500; ++i) all.push_back({double(pick(-20, 20)), double(pick(-20, 20)), double(pick(-20, 20))});
    for (int i = 0; i < 40; ++i) asked.push_back({double(pick(-30, 30)), double(pick(-30, 30)), double(pick(-30, 30)) + 0.5});
    const auto near = nearPoints(all, asked, 9);
    check(near.size() == asked.size() * 9, "nine for each question");
    for (size_t q = 0; q < asked.size() && near.size() == asked.size() * 9; ++q) {
        std::vector<std::pair<double, int32_t>> right;
        for (size_t i = 0; i < all.size(); ++i) {
            double square = 0;
            for (size_t a = 0; a < 3; ++a) square += (all[i][a] - asked[q][a]) * (all[i][a] - asked[q][a]);
            right.push_back({square, int32_t(i)});
        }
        std::sort(right.begin(), right.end());
        for (size_t i = 0; i < 9; ++i)
            check(near[q * 9 + i].id == right[i].second && near[q * 9 + i].square == right[i].first, "the nearest by distance, then id");
    }
    const auto few = nearPoints(std::span(all).first(2), std::span(asked).first(1), 4);
    check(few.size() == 4 && few[1].id >= 0 && few[2].id == -1 && few[3].id == -1, "there are only two");
    const auto tree = pointTree(all);
    check(!tree.empty() && tree.size() == 1 + 10 * size_t(tree[0]) + all.size(), "nodes, then the order");
    all[3][1] = std::numeric_limits<double>::quiet_NaN();
    check(pointTree(all).empty() && nearPoints(all, asked, 1).empty(), "a point that is not finite");
}

// The time by the numbers, for the small ones of this test.
static bool touch(const SpaceBox& a, const std::array<int64_t, 3>& by, const SpaceBox& b, double& time) {
    double from = 0, to = 1;
    for (size_t i = 0; i < 3; ++i) {
        if (!by[i]) {
            if (a.low[i] > b.high[i] || a.high[i] < b.low[i]) return false;
            continue;
        }
        const double x = double(b.low[i] - a.high[i]) / double(by[i]), y = double(b.high[i] - a.low[i]) / double(by[i]);
        from = std::max(from, std::min(x, y)), to = std::min(to, std::max(x, y));
    }
    time = from;
    return from <= to;
}

static double number(const BoxContact::Time& t) { return (t.negative ? -1 : 1) * double(t.above) / double(t.below); }

static void contacts() {
    size_t seen = 0;
    for (int64_t scale : {int64_t(1), int64_t(1) << 48}) {
        std::vector<MovingBox> moving;
        std::vector<SpaceBox> still;
        for (int i = 0; i < 200; ++i) {
            MovingBox m{{i, {}, {}}, {}};
            for (size_t a = 0; a < 3; ++a) m.box.low[a] = pick(-500, 500) * scale, m.box.high[a] = m.box.low[a] + pick(0, 60) * scale, m.by[a] = i % 9 ? pick(-400, 400) * scale : 0;
            moving.push_back(m);
            SpaceBox s{1000 + i, {}, {}};
            for (size_t a = 0; a < 3; ++a) s.low[a] = pick(-500, 500) * scale, s.high[a] = s.low[a] + pick(0, 90) * scale;
            still.push_back(s);
        }
        const auto found = boxContacts(moving, still);
        check(bool(found), "the scene is valid");
        if (!found) continue;
        size_t right = 0;
        double time = 0;
        const auto has = [&](int64_t a, int64_t b, bool fixed) {
            ++right;
            for (const auto& c : *found)
                if (c.a == a && c.b == b && c.still == fixed) return check(number(c.time) == time, "the time of a contact");
            check(false, "a contact is there");
        };
        for (size_t i = 0; i < moving.size(); ++i) {
            for (size_t j = i + 1; j < moving.size(); ++j) {
                std::array<int64_t, 3> by;
                for (size_t a = 0; a < 3; ++a) by[a] = moving[i].by[a] - moving[j].by[a];
                if (touch(moving[i].box, by, moving[j].box, time)) has(int64_t(i), int64_t(j), false);
            }
            for (const auto& s : still)
                if (touch(moving[i].box, moving[i].by, s, time)) has(int64_t(i), s.id, true);
        }
        check(right == found->size(), "no other contacts");
        for (size_t i = 1; i < found->size(); ++i) check(number((*found)[i - 1].time) <= number((*found)[i].time), "sorted by time");
        seen += right;
        moving.push_back(moving[0]);
        check(!boxContacts(moving, still), "an id comes twice");
        moving.pop_back(), moving[1].by[2] = int64_t(1) << 61;
        check(!boxContacts(moving, still), "a way is too long");
    }
    check(seen > 40, "there are contacts");
    std::printf("%zu contacts\n", seen);
}

int main() {
    boxes();
    points();
    contacts();
    return failures ? 1 : 0;
}
