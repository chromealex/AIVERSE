// The card of commands and the styles over the picture of a game (ClientMarks.h) are the ones that C++ made.
#include "engine/fledge/ClientMarks.h"
#include "tests/TestCheck.h"
#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <random>
#include <set>

using namespace nemi;
namespace card = fledge::card;
namespace marks = fledge::marks;

namespace {
std::mt19937 dice(11);
int whole(int most) { return int(dice() % unsigned(most)); }
float number(float from, float to) { return from + (to - from) * float(dice() >> 8) / float(1 << 24); }

#ifdef __GNUC__
__attribute__((format(printf, 1, 2)))
#endif
std::string printed(const char* format, ...) {
    char out[512];
    va_list list;
    va_start(list, format);
    std::vsnprintf(out, sizeof out, format, list);
    va_end(list);
    return out;
}
// The same to the letter, but a turn may be 0.01 off: atan2 of 32 bits is rounded otherwise by each C library.
bool alike(const std::string& a, const std::string& b) {
    const std::string turn = "rotate(";
    const auto at = a.find(turn);
    if (at == std::string::npos || b.compare(0, at, a, 0, at) != 0 || b.find(turn) != at) return a == b;
    const double from = std::stod(a.substr(at + turn.size())), to = std::stod(b.substr(at + turn.size()));
    return a.substr(a.find("deg", at)) == b.substr(b.find("deg", at)) && std::abs(from - to) < .0101;
}
std::string up(const std::string& path) {
    const auto slash = path.rfind('/');
    return slash == std::string::npos ? std::string{} : path.substr(0, slash);
}

void pages() {
    const std::string names[] = {"", "build", "build/walls", "build/walls/stone", "army", "army/air", "magic/fire/big", "z"};
    std::vector<std::string> used;
    for (int i = whole(6); i >= 0; --i) used.push_back(names[whole(8)]);
    const std::string wanted = whole(4) ? names[whole(8)] : "none";
    std::set<std::string> all;
    for (std::string path : used) while (!path.empty() && all.insert(path).second) path = up(path);
    std::vector<std::string> want{all.count(wanted) ? wanted : ""};
    for (const auto& path : all) if (up(path) == want[0]) want.push_back(path);
    NEMI_TEST_CHECK(card::pages(used, wanted) == want);
    for (const auto& path : all) NEMI_TEST_CHECK(card::back(path) == up(path) && card::name(path) == path.substr(up(path).empty() ? 0 : up(path).size() + 1));
}

void cells() {
    std::vector<std::array<int, 2>> at;
    for (int i = whole(20); i > 0; --i) at.push_back({whole(9) - 2, whole(5) - 1});
    int columns = 1 + whole(8);
    const auto made = card::cells(columns, at);
    for (const auto& a : at) columns = std::max(columns, a[0] + 1);
    std::set<int> taken;
    for (auto& a : at) if (a[0] < 0 || a[1] < 0 || !taken.insert(a[1] * columns + a[0]).second) a = {-1, -1};
    int next = 0, rows = 0;
    for (auto& a : at) {
        if (a[0] < 0) {
            while (!taken.insert(next).second) ++next;
            a = {next % columns, next / columns};
        }
        rows = std::max(rows, a[1] + 1);
    }
    NEMI_TEST_CHECK(made.columns == columns && made.rows == rows && made.at == at);
    for (const auto& a : at) NEMI_TEST_CHECK(card::cellStyle(a[0], a[1], columns) == printed("left: %.4f%%; top: %ddp; width: %.4f%%;", 100. * a[0] / columns, a[1] * 52, 100. / columns));
    NEMI_TEST_CHECK(card::cardStyle(rows) == printed("height: %ddp;", rows * 52));
}

void styles() {
    const float k = whole(2) ? 1.f : number(.75f, 3), wide = number(300, 2600), high = number(200, 1500);
    const float x = number(0, wide), y = number(0, high), x1 = number(0, wide), y1 = number(0, high);
    const marks::Colour c{number(0, 1), number(0, 1), number(0, 1)};
    const char* four = "left: %.1fpx; top: %.1fpx; width: %.1fpx; height: %.1fpx;";
    const float dx = (x1 - x) * k, dy = (y1 - y) * k;
    NEMI_TEST_CHECK(marks::frame(x, y, x1, y1, k) == (std::hypot(x1 - x, y1 - y) > 6 ? printed("left: %.0fpx; top: %.0fpx; width: %.0fpx; height: %.0fpx;",
        std::min(x, x1) * k, std::min(y, y1) * k, std::abs(x1 - x) * k, std::abs(y1 - y) * k) : ""));
    NEMI_TEST_CHECK(marks::counter(x, y, k) == printed("left: %.1fpx; top: %.1fpx; width: %.1fpx;", (x - 32) * k, (y - 14) * k, 64 * k));
    NEMI_TEST_CHECK(marks::button(x, y, x1, y1, k) == printed(four, x * k, y * k, x1 * k, y1 * k));
    const auto flag = marks::flag(x, y, k, c);
    NEMI_TEST_CHECK(flag.size() == 2 && flag[0] == printed(four, (x - 1) * k, (y - 26) * k, 2 * k, 26 * k) + " background-color: #f5f5eb; border: 1px #142332;");
    NEMI_TEST_CHECK(flag[1] == printed(four, (x + 1) * k, (y - 25) * k, 19 * k, 13 * k) +
        printed(" background-color: rgb(%d,%d,%d); border: 1px white; border-radius: 2px;", int(c[0] * 255), int(c[1] * 255), int(c[2] * 255)));
    for (const bool goes : {false, true})
        NEMI_TEST_CHECK(marks::ring(x, y, k, goes) == printed(four, (x - 7) * k, (y - 7) * k, 14 * k, 14 * k) +
            printed(" margin-top: 0px; border: 2px %s; border-radius: %.1fpx; background-color: %s;", goes ? "#64ebffff" : "#fff5aaff", 9 * k, goes ? "#46dcff40" : "#ffe67840"));
    NEMI_TEST_CHECK(alike(marks::line(x, y, x1, y1, k), printed("left: %.1fpx; top: %.1fpx; width: %.1fpx; transform: rotate(%.2fdeg);", x * k, y * k, std::hypot(dx, dy),
        std::atan2(dy, dx) * 57.29578f)));

    std::vector<marks::Stroke> rows;
    for (int i = whole(4); i >= 0; --i) rows.push_back({number(0, wide), number(0, high), number(0, wide), number(0, high), number(1, 9), number(0, 1), number(0, 1), float(whole(2))});
    std::vector<std::string> want;
    for (const bool shadow : {true, false}) for (const auto& r : rows) {
        if ((r[7] != 0) != shadow) continue;
        const float ax = (r[2] - r[0]) * k, ay = (r[3] - r[1]) * k, w = r[4] * k, light = .35f + .65f * r[5], tint = 1 - light;
        want.push_back(printed("left: %.1fpx; top: %.1fpx; width: %.1fpx; height: %.1fpx; margin-top: %.1fpx; border-radius: %.1fpx; background-color: rgb(%d,%d,%d); opacity: %.3f; "
            "transform: rotate(%.2fdeg);", r[0] * k, r[1] * k, std::max(.5f, std::hypot(ax, ay)), w, -w * .5f, shadow ? 0 : w * .5f, shadow ? 18 : int((light + tint * c[0]) * 255),
            shadow ? 31 : int((light + tint * c[1]) * 255), shadow ? 46 : int((light + tint * c[2]) * 255), r[6], std::atan2(ay, ax) * 57.29578f));
    }
    const auto made = marks::strokes(rows, k, c);
    NEMI_TEST_CHECK(made.size() == want.size());
    for (size_t i = 0; i < made.size() && i < want.size(); ++i) NEMI_TEST_CHECK(alike(made[i], want[i]));

    const bool valid = whole(2), good = whole(2);
    NEMI_TEST_CHECK(marks::sent(x, y, wide, high, k, valid, good) == printed("left: %.0fpx; top: %.0fpx; color: %s;", std::clamp(x + 22, 8.f, std::max(8.f, wide - 204)) * k,
        std::clamp(y - 102, 8.f, std::max(8.f, high - 94)) * k, !valid ? "#ff9a90" : good ? "#83e5ee" : "#ffd58a"));
    const bool left = x > wide * .5f, above = y > high * .5f;
    const float room = std::min(320.f, wide * .4f) * k, below = number(0, high * k);
    float off = ((above ? high - y : y) + 8) * k;
    if (!above && below < high * k * .5f) off = std::max(off, below);
    NEMI_TEST_CHECK(marks::hint(x, y, wide, high, k, below, false) == printed("%s: %.0fpx; %s: %.0fpx; width: %.0fpx;", left ? "right" : "left", ((left ? wide - x : x) + 12) * k,
        above ? "bottom" : "top", off, room));
    NEMI_TEST_CHECK(marks::hint(x, y, wide, high, k, below, true) == printed("left: %.0fpx; bottom: 55dp; width: %.0fpx; text-align: center;", (wide * k - room) * .5f, room));
}
} // namespace

int main() {
    for (int i = 0; i < 5000; ++i) {
        pages();
        cells();
        styles();
    }
    std::puts("ok");
}
