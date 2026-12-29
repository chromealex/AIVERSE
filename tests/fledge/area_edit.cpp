// Areas that Studio drags: the results behind the digest were compared with the C++ they were moved from.
#include "by_order.h"
#include "apps/editor/fledge/AreaEdit.h"
#include "tests/TestCheck.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <random>
#include <string>

int main() {
    using namespace nemi;
    std::mt19937 random(7);
    const auto any = [&](int n) { return int(random() % unsigned(n)); };
    uint64_t digest = 0xcbf29ce484222325ull;
    const auto add = [&](double v) {
        uint64_t bits = 0;
        if (std::isnan(v)) v = -1e300;
        if (v == 0) v = 0;
        std::memcpy(&bits, &v, sizeof bits);
        digest = (digest ^ bits) * 0x100000001b3ull;
    };
    const auto area = [&] { return fledge::AreaSpan{any(9) ? any(20000) - 10000 : any(200000000) - 100000000, 50 + any(any(9) ? 3000 : 60000)}; };
    int refused = 0, snapped = 0;
    for (int i = 0; i < 20000; ++i) {
        const auto a = area();
        const auto d = fledge::draggedArea(a, any(3) - 1, a.center + any(20000) - 10000, any(2) != 0);
        add(double(d.center)), add(double(d.half)), add(fledge::areaIsInside(d.center, d.half));
        const fledge::AreaScale x{any(9000), 1 + any(any(9) ? 9 : 1000000), any(9) ? 1 + any(9) : 1}, z{any(9000), any(any(9) ? 9 : 1100000), 1 + any(9)};
        const auto one = fledge::scaledArea(a, x, any(2) != 0);
        add(double(one.center)), add(double(one.half));
        std::vector<int64_t> rows;
        std::vector<double> near;
        std::vector<std::string> names;
        for (int k = 1 + any(4); k > 0; --k) {
            const auto s = area(), t = area();
            rows.insert(rows.end(), {s.center, s.half, t.center, t.half});
            near.insert(near.end(), {double(any(200) * 50), double(any(60) * 50), double(any(200) * 50), double(any(60) * 50)});
            names.push_back("e" + std::to_string(any(5)));
        }
        add(double(fledge::middleOf(rows)));
        const auto group = fledge::scaledAreas(rows, x, z, any(2) != 0);
        refused += group.empty();
        for (const int64_t v : group) add(double(v));
        const std::vector<std::string_view> called(names.begin(), names.end());
        const auto s = fledge::snappedEdge(any(200) * 50, 50 + any(3000), any(40) * 50, near, called, any(200) * 50, any(400));
        snapped += s.row >= 0;
        for (const double v : {double(s.row), s.edge, s.start, s.end}) add(v);
        const auto at = [&] { return float(any(8000)) * 0.125f - 500; };
        add(double(fledge::pulledHandle(any(14), 0.25f + float(any(9)), any(99) ? at() : NAN, at(), at(), at())));
        std::vector<float> points;
        for (int k = any(12) * 2; k > 0; --k) points.push_back(float(any(40)));
        for (const int p : fledge::nearPoints(points, any(40), any(40), any(30))) add(p);
    }
    std::printf("dragged areas: %d groups refused, %d edges snapped, %016llx\n", refused, snapped, static_cast<unsigned long long>(digest));
    std::fflush(stdout);
    NEMI_TEST_CHECK(fledge::draggedArea({100, 200}, 1, 501, false).center == 200);
    NEMI_TEST_CHECK(digest == BY_ORDER(0x4d414ad87da42f83ull, 0xb5e220e238a455a3ull));
    return 0;
}
