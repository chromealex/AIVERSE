// The Fledge code of the examples of breaking things (examples/destruction/fledge) as the C++ before it was: parts of two buildings, their
// joints, the car, the gate, what the player shoots at and the picture around them, by their number and a sum over them.
#include "examples/destruction/Rows.h"
#include "tests/TestCheck.h"
#include <cmath>
#include <cstdio>

using nemi::wreck::list, nemi::wreck::lines, nemi::wreck::row;

namespace {
bool all = true;
void check(const char* name, const double* v, size_t n, size_t wanted, double total) {
    double sum = 0;
    for (size_t i = 0; i < n; ++i) sum += v[i] * double(1 + i % 7) / double(n);
    if (n == wanted && std::abs(sum - total) < 1e-6 * std::max(1., std::abs(total))) return;
    std::printf("%s, %zu, %.9g\n", name, n, sum);
    all = false;
}
template <class Rows> void sum(const char* name, const Rows& rows, size_t wanted, double total) {
    const std::vector<double> v(rows.ptr, rows.ptr + rows.len);
    check(name, v.data(), v.size(), wanted, total);
}
void sum(const char* name, const fl_arr_vec4& rows, size_t wanted, double total) {
    sum(name, fl_arr_f32{&rows.ptr->x, rows.len * 4}, wanted, total);
}
} // namespace

int main() {
    const WreckTower t{.width = 18, .depth = 12, .high = 3.1, .wall = .4, .plinth = .45, .x = 0, .z = -6, .ground_top = 4.2, .floors = 8};
    const WreckCar c{.x = 2.6, .z = 5.3, .length = .96, .height = .9, .width = 1.5};
    const std::vector<double> x{-6, -3, 0, 3, 6}, z{-6};
    std::vector<double> posts;
    for (int k = 0; k < 7; ++k)
        for (double at : {-.05, -12.}) posts.insert(posts.end(), {-9.3 + 3 * k, at - .3, -8.7 + 3 * k, at + .3, 1});
    posts.insert(posts.end(), {-3.3, -6.3, -2.7, -5.7, 0});
    const auto shell = list<double>(nemi_wreck_shell(t)), frame = list<double>(nemi_wreck_frame(t, row(posts), row(x), row(z), true));
    NEMI_TEST_CHECK(lines(nemi_wreck_shell_names(t))[30] == "f0r1.front1" && lines(nemi_wreck_shell_names(t)).size() * 11 == shell.size());
    const auto names = lines(nemi_wreck_frame_names(t, row(posts), row(x), row(z), true));
    NEMI_TEST_CHECK(names[1] == "col0.f0" && names.back() == "slab8.5.1" && names.size() * 11 == frame.size());
    const auto touch = list<double>(nemi_wreck_touching(row(frame)));
    const std::vector<double> loads(touch.size() / 3, 700);
#define SUM(call, count, total) sum(#call, nemi_wreck_##call, count, total)
    SUM(floors(t), 42, 19.0333333);
    SUM(shell(t), 5731, 17553.554);
    SUM(frame(t, row(posts), row(x), row(z), true), 6787, 14848.0544);
    SUM(touching(row(shell)), 4416, 751.279937);
    SUM(touching(row(frame)), 4935, 904.070723);
    SUM(strengths(row(frame), row(touch), row(loads), true, {300, 1.3, 2.5}), 1645, 5429.20851);
    SUM(strengths(row(frame), row(touch), row(loads), false, {300, 1.3, 2.5}), 1645, 5330.11793);
    SUM(car_solids(2.6, 5.3), 88, 6030785.28);
    SUM(car_cuts(2.6), 90, 6.72137222);
    SUM(car_parts(2.6, 5.3, .96, .9, 1.5), 90, 163.238111);
    SUM(car_bonds(), 30, 835.666667);
    SUM(aim_wall(t, c), 117, 5.30626492);
    SUM(aim_columns(t, c, row(posts), 4, row(std::vector<int32_t>{2, 3, 9}), true), 33, 3.36918185);
    SUM(yard(), 1536, 10541723.3);
    SUM(blocks(), 42, 11053200.7);
    SUM(gun(.02f), 28, 3782325.38);
    SUM(flash({1, 2, 3}), 192, 12665377.3);
    SUM(shot({1, 2, 3}, {4, 5, -6}, {0, 1.7f, 9}, 1), 224, 12568357.7);
    SUM(gate_blocks(), 24, 15.2416667);
    std::vector<float> corners{0, 0, 0, 1, 0, 0, 0, 1, 0, .34f, .34f, 0};
    nemi_wreck_pull(row(corners), {}, .015, .03, .5);
    check("corners", std::vector<double>(corners.begin(), corners.end()).data(), corners.size(), 12, 0.617360032);
    std::vector<uint8_t> pixels(64 * 48 * 4);
    nemi_wreck_cross({pixels.data(), int64_t(pixels.size())}, 64, 48);
    check("cross", std::vector<double>(pixels.begin(), pixels.end()).data(), pixels.size(), 12288, 5.33203125);
    // The player: 30 ticks of turning towards the first spots, then to the heap.
    auto spots = list<float>(nemi_wreck_aim_wall(t, c));
    WreckPlayer p = nemi_wreck_start(t);
    std::vector<float> wanted{p.yaw, p.pitch};
    for (int i = 0; i < 60; ++i) p = nemi_wreck_turn(p, t, row(spots), i < 30 ? i / 5 : 1000, i < 40 ? -1 : i - 40, row(wanted));
    const double player[]{p.x, p.y, p.z, p.yaw, p.pitch, p.kick};
    check("player", player, 6, 6, 8.77640435);
    NEMI_TEST_CHECK(all);
    std::printf("ok\n");
}
