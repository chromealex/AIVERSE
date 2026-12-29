// The texts about a match without a screen (MatchReport.h) are the ones that printf made.
#include "engine/fledge/MatchReport.h"
#include "tests/TestCheck.h"
#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <random>

using namespace nemi;
namespace report = fledge::match_report;

namespace {
#ifdef __GNUC__
__attribute__((format(printf, 1, 2)))
#endif
std::string printed(const char* format, ...) {
    char out[2048];
    va_list list;
    va_start(list, format);
    std::vsnprintf(out, sizeof out, format, list);
    va_end(list);
    return out;
}
using Count = long long;
} // namespace

int main() {
    std::mt19937_64 random(5);
    const auto whole = [&](int64_t most) { return int64_t(random() % uint64_t(most)); };
    const auto number = [&](double most) { return double(random() >> 11) / double(1ull << 53) * most; };
    const double edges[] = {0.05, 0.1, 0.15, 0.2, 0.25, 0.3, 0.4, 0.5, 1.01};
    for (int round = 0; round < 2000; ++round) {
        const int64_t q = 1 + whole(3000), found = whole(q + 1), points = whole(100000), mesh = whole(q), fell = whole(q);
        const double all = number(5000), good = number(all), worst = number(90), length = number(1e6), build = number(20000);
        NEMI_TEST_CHECK(report::ways("astar", {q, found, points}, {all, worst, length}) ==
            printed("%-6s %d queries: found=%d avg=%.2f ms max=%.2f ms waypoints=%lld length=%.0f", "astar", int(q), int(found), all / double(q), worst, static_cast<long long>(points), length));
        NEMI_TEST_CHECK(report::solver("navmesh", {q, found, points, mesh, fell}, {build, all, good, worst, length}) ==
            printed("%-8s build %7.1f ms  found=%d avg=%.3f ms (found %.3f, unreachable %.3f) max=%.2f ms waypoints=%lld length=%.0f  (mesh answered %d, fell back %d)",
                "navmesh", build, int(found), all / double(q), good / double(std::max<int64_t>(1, found)), (all - good) / std::max(1., double(q) - double(found)), worst,
                static_cast<long long>(points), length, int(mesh), int(fell)));

        report::Rows rows;
        std::string text = "Per 16x16 tile, paths inside the tile (blocked straight line): rectangles/cell -> avg us grid vs navmesh\n";
        double low = 0;
        for (size_t i = 0; i < 9; ++i) {
            const double ratio = number(1);
            size_t row = 0;
            while (ratio >= edges[row] && row < 8) ++row;
            NEMI_TEST_CHECK(report::row(ratio) == row);
            const int tiles = int(whole(3) * whole(400)), asked = tiles ? int(whole(5000)) : 0;
            const double grid = asked ? number(30) : 0, nav = asked ? number(30) : 0;
            rows.counts[i * 2] = tiles; rows.counts[i * 2 + 1] = asked; rows.ms[i * 2] = grid; rows.ms[i * 2 + 1] = nav;
            if (tiles) text += printed("  ratio %.2f-%.2f: %4d tiles, %5d queries  grid %7.2f us  navmesh %7.2f us  -> %s\n", low, std::min(1.0, edges[i]), tiles, asked,
                asked ? 1000 * grid / asked : 0.0, asked ? 1000 * nav / asked : 0.0, nav < grid ? "navmesh" : "grid");
            low = edges[i];
        }
        NEMI_TEST_CHECK(report::text(rows) == text);

        std::vector<std::string> names;
        std::vector<int64_t> ns;
        std::vector<size_t> order;
        int64_t sum = 0;
        for (size_t i = 0; i < 12; ++i) { names.push_back("system." + std::to_string(i * i * i * 1000)); ns.push_back(whole(900000000) >> (i * 2)); order.push_back(i); sum += ns[i]; }
        const uint32_t ticks = uint32_t(1 + whole(5000));
        std::stable_sort(order.begin(), order.end(), [&](size_t a, size_t b) { return ns[a] > ns[b]; });
        text = printed("Profile (%u ticks, systems %.0f ms, %.3f ms/tick):\n", ticks, double(sum) / 1e6, double(sum) / 1e6 / ticks);
        for (size_t i : order) if (ns[i] * 200 >= sum)
            text += printed("  %-16s %8.0f ms  %6.3f ms/tick  %5.1f%%\n", names[i].c_str(), double(ns[i]) / 1e6, double(ns[i]) / 1e6 / ticks, 100.0 * double(ns[i]) / double(sum));
        NEMI_TEST_CHECK(report::profile(names, ns, ticks) == text);

        const int64_t path = whole(9000000000), peak = whole(90000000), done = whole(2) * whole(5000), bytes = whole(1 << 28);
        const double ms = 1 + number(90000);
        NEMI_TEST_CHECK(report::group("tank", round % 2, {q, 128, 96, ticks, 20, path, peak, found, done, points, bytes}, ms) ==
            printed("Group %d x %s on %dx%d%s: %u ticks %.0f ms = %.0f ticks/s | path total %.0f ms, %.3f ms/tick, worst tick %.1f ms | arrived %d/%d (90%% at %.0f s) | fields peak %lld, %.2f MB",
                int(q), "tank", 128, 96, round % 2 ? " planet" : "", ticks, ms, ticks / (ms / 1000.0), double(path) / 1e6, double(path) / 1e6 / ticks, double(peak) / 1e6, int(found),
                int(q), done ? double(done) / 20 : -1.0, static_cast<long long>(points), double(bytes) / 1048576.0));

        const std::string name(size_t(whole(9)), 'x');
        const int64_t inside = whole(2) * whole(2000), alive = whole(2), gold = whole(1 << 20) - 1000, wood = whole(50);
        text = printed(" | %-5s u=%3d s=%2d", name.c_str(), int(found), int(wood));
        if (inside) text += printed(" g=%3d", int(inside));
        text += printed(" gold=%lld wood=%lld", Count(gold), Count(wood));
        if (!alive) text += " (out)";
        NEMI_TEST_CHECK(report::player(name, std::array<int64_t, 6>{found, wood, inside, alive, gold, wood}, {"gold", "wood"}) == text);
    }
    std::puts("ok");
}
