// The Fledge code of the small web demos (demos/shared/fledge) as the C++ before it was: every scene at one moment with the number of its
// solids and the sum of all numbers in the list; the mean of the shapes, the paved place and the ground.
#include "demos/shared/fledge/generated/nemi_demos_fdg.h"
#include "tests/TestCheck.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

namespace {
constexpr int kNumbers = 28, kColour = 20;
fl_arr_f32 row(const std::vector<float>& v) { return {const_cast<float*>(v.data()), int64_t(v.size())}; }
fl_arr_int row(const std::vector<int32_t>& v) { return {const_cast<int32_t*>(v.data()), int64_t(v.size())}; }
fl_str text(const char* s) { return {s, int64_t(std::strlen(s))}; }

bool same(const char* name, int64_t count, int64_t wanted, double sum, double total, double near) {
    const bool ok = count == wanted && std::abs(sum - total) < near;
    if (!ok) std::printf("%s: %lld, %.4f instead of %lld, %.4f\n", name, (long long)count, sum, (long long)wanted, total);
    return ok;
}
// Colours are whole numbers up to 0xffffff and get a weight of their own.
bool scene(const char* name, fl_arr_vec4 four, int64_t solids, double total) {
    const float* rows = reinterpret_cast<const float*>(four.ptr);
    const int64_t len = four.len * 4;
    double sum = 0;
    for (int64_t i = 0; i < len; ++i) {
        NEMI_TEST_CHECK(std::isfinite(rows[i]));
        sum += i % kNumbers == kColour ? double(int(rows[i]) % 1009) * 1e-3 : double(rows[i]) * double(1 + i % 7);
    }
    NEMI_TEST_CHECK(len % kNumbers == 0);
    return same(name, len / kNumbers, solids, sum, total, 1e-3 * std::sqrt(double(solids)));
}
template <class Rows> bool list(const char* name, Rows rows, int64_t count, double total) {
    double sum = 0;
    for (int64_t i = 0; i < rows.len; ++i) sum += double(rows.ptr[i]) * double(1 + i % 7) / double(rows.len);
    return same(name, rows.len, count, sum, total, 1e-3);
}
fl_arr_f32 numbers(const fl_arr_vec4& rows) { return {&rows.ptr->x, rows.len * 4}; }
fl_arr_f32 numbers(const vec4& one) { return {const_cast<float*>(&one.x), 4}; }
fl_arr_f32 numbers(const vec3& one) { return {const_cast<float*>(&one.x), 3}; }
fl_arr_f32 numbers(const DemosXrHit& one) { return {const_cast<float*>(&one.x), 3}; }
} // namespace

int main() {
    bool ok = true;
#define LIST(call, count, total) ok &= list(#call, nemi_demos_##call, count, total)
#define SCENE(call, count, total) ok &= scene(#call, nemi_demos_##call, count, total)
    const std::vector<float> plate{0, .1f, 0, 1, 1, 0, 0, 1, 1}, ground{1, 0, -1, 2, 0, 1, -1, 0, 2}, trail{1, 1, 2, 1, 3, 2}, stones{0, .5f, 1, 2, .4f, -1};
    const std::vector<float> people{1, 2, .5f, 3, 0, .8f, -6, 4, 1.5f, 7, 2, 1.15f};
    const std::vector<float> thing{1, 0, 0, 0, 1, 0, 0, 0, 1, .5f, 1, .2f, .3f, .2f, .4f, 2, 3, .5f}, ripple{.5f, 1, .2f, .3f, .8f};
    const std::vector<float> walls{0, 1, .2f, 4, 3, -2, 5, .2f}, doors{1, 1, 1, .4f}, sources{2, 1, 3, .5f, .7f, 4000, 1, 1, 2, -2, 1, 3, .2f, .1f, 0, 1, 1, 2, 4, 1, -3, 0, .01f, 900, 3, 1, 0};
    const std::vector<float> way{0, 1.6f, 0, 1, 1.2f, 1, 2, 1, 3, 1, 1.6f, 2, 4, 1, -3}, bodies{1, 0, 2, .3f, 1, .6f, 0, 0, -1, 0, 1, 2, 0, 1, 1, 0}, shots{0, 1, 0};
    std::vector<int32_t> owners(36), up{1, 1, 0, 1}, vault(200);
    for (size_t i = 0; i < owners.size(); ++i) owners[i] = int(i % 4);
    for (size_t i = 0; i < vault.size(); ++i) vault[i] = i % 7 == 0;
    const std::vector<int32_t> trapped{3, 4}, points{3, 0, 2}, counts{1, 1};
    DemosVault now{};
    now.grille = .4f; now.gate = .6f; now.treasure = .2f; now.key = .3f; now.pull = .5f; now.hero_x = 3; now.hero_z = 4; now.heading = 1;
    now.key_x = 5; now.key_z = 2; now.lever = now.walking = true;
    const DemosListener who{1, 2, .4f, .6f};
    const DemosBurst burst{1, .5f, 2, .3f, 2}, none{0, 0, 0, 9, 1};
    LIST(corners(0, 0, 0, 0, 0), 288, 0.1106);
    LIST(indices(0, 0, 0, 0, 0), 48, 95.0625);
    LIST(corners(1, 0, 0, 0, .1f), 4446, 0.0127);
    LIST(indices(1, 0, 0, 0, .1f), 4032, 1480.7222);
    LIST(corners(2, 1, 2, 3, .1f), 864, 0.1088);
    LIST(indices(2, 1, 2, 3, .1f), 684, 274.6871);
    LIST(slabs(9.5f), 1536, 0.8207);
    LIST(ground(14, .5f, .2f, false), 653049, 2.5928);
    LIST(ground(14, .5f, .2f, true), 653049, 3.5498);
    LIST(ground_indices(), 430920, 145481.3711);
    LIST(tufts(20), 320, 16.4692);
    SCENE(lab_chronos(7.3f, 2, 1, true, 1, -1, false, .4f), 80, 3300.7046);
    SCENE(lab_fold(7.3, true, true, false, true, 5, 2, 1), 62, 1978.2108);
    SCENE(lab_forensics(7.3f, .6f, 2, 1, 2, 2, 1), 114, 4205.1475);
    SCENE(lab_glyph(12, false, true, true, false, 1, 20), 101, 4593.3551);
    SCENE(lab_nexus(7.3f, true, 70, 20, 90, 5, 10), 48, 2089.9090);
    SCENE(lab_oath(7.3f, true, true, false, 10, 12), 81, 3133.6334);
    SCENE(lab_palimpsest(7.3, false, 1.5f), 123, 5321.4606);
    SCENE(lab_parallax(true, .5f, .6f, .7f, 1, 2, 40), 73, 3479.6240);
    SCENE(lab_polaris(7.3, .4f, .6f, true, true, false), 215, 9971.7984);
    SCENE(lab_resonance(7.3, true, false, 5, true, 6, false), 120, 5667.1797);
    SCENE(lab_umbra(7.3f, 1, 4, 2, row(plate), row(ground), 1, .5f, true, false), 43, 2045.0850);
    SCENE(softlock(7.3f, now, row(vault), row(trapped), row(trail)), 86, 2682.0845);
    SCENE(transmute(7.3f, .4f, .6f, .5f, 1.5f, 2, 3), 139, 5900.7982);
    SCENE(melting(7.3f, 0, .5f, 1, .3f, false, .5f), 55, 2570.6399);
    SCENE(melting(7.3f, 1, .5f, 1, .3f, true, 0), 29, 1290.8644);
    SCENE(soft_ground(row(stones), 1, 1, .5f, .4f), 24, 1063.8926);
    SCENE(soft_ground(row(stones), 2, 1, .5f, 0), 16, 708.7482);
    SCENE(town(row(owners), row(up), 77, row(people)), 209, 12279.6044);
    SCENE(workshop(row(thing), row(thing), row(ripple), 1.5f, 1.2f), 13, 413.6740);
    SCENE(rooms(7.3f, 1, row(walls), row(doors), who, row(sources), row(way), row(points)), 106, 5260.6269);
    SCENE(composer(7.3f, .5f, text("mage slow\nwarrior\n"), row(bodies), row(shots), row(counts), text("slow"), burst, none), 54, 1814.4441);
    SCENE(plate_stand(1.5f), 8, 286.3981);
    SCENE(plinths(1.75f, .55f), 6, 194.9700);
    const std::vector<float> hits{.18f, .03f, .77f, .97f}, sheet{0, 0, .1f, .2f, .5f, 0, 0, .1f, 1, 0, 0, 0, 0, 1, 0, -.1f, .5f, 1, .1f, .1f, 1, 1, 0, 0};
    LIST(plate_painting(), 2621440, 576.0781);
    LIST(plate_recipe(18, row(hits), 95, 42), 162, 293.6975);
    LIST(plate_corners(2, row(sheet), 2.5f), 288, 1.2761);
    LIST(plate_triangles(2, 1), 60, 63.4167);
    LIST(plate_lines(2, row(sheet), 2.5f), 288, 2.2064);
    LIST(corners(3, 0, 0, 0, 0), 588, 0.6797);
    LIST(indices(3, 0, 0, 0, 0), 576, 193.8142);
#define FOURS(call, count, total) ok &= list(#call, numbers(nemi_demos_##call), count, total)
    for (int season = 0; season < 4; ++season) for (const char* name : {"oak", "birch", "shrub", "spruce", "pine", "acacia"})
        NEMI_TEST_CHECK(nemi_demos_leaf(text(name), season).x > .05f && nemi_demos_leaf(text(name), season).w == 1);
    FOURS(leaf(text("oak"), 0), 4, 1.6597);
    FOURS(leaf(text("birch"), 2), 4, 1.8333);
    FOURS(season_ground(3), 8, 4.4650);
    FOURS(wood(46), 184, 1.3398);
    FOURS(plot_ground(.3f, true), 8, 3.9915);
    FOURS(plant(.4f, true), 4, 2.4100);
    FOURS(plant(.4f, false), 4, 1.4023);
    FOURS(clump(.8f), 36, 19.8481);
    FOURS(tussock(row(std::vector<int32_t>{0x40ff20, -1, 0x7f0010})), 12, 0.8688);
    FOURS(sign(.8f, 7.3f, true), 3, 1.7116);
    std::vector<int64_t> plants{1, 0, 1, 5, 1, 0, 6, 5, 1, 7, 5, 0, 8, 5, 0}; // the first died, its child has two living children
    const fl_arr_int pair = nemi_demos_compared({plants.data(), int64_t(plants.size())});
    NEMI_TEST_CHECK(pair.len == 2 && pair.ptr[0] == 1 && pair.ptr[1] == 3);
    NEMI_TEST_CHECK(nemi_demos_xr_ray(0, 1.5f, -.5f, 0, .1f, -1.2f).kind == 1 && nemi_demos_xr_ray(1, 1.5f, 1, 1, -.5f, 1).kind == 2 &&
                    nemi_demos_xr_ray(9, 1.5f, 1, 9, -.5f, 1).kind == 0);
    FOURS(xr_ray(1, 1.5f, 1, 1.5f, -.5f, 1.2f), 3, 1.6083);
    FOURS(xr_hands(70, .6f, 1.2f, -.9f, -.6f, 1.2f, -.9f), 20, 0.2590);
    FOURS(xr_hands(115, .6f, 1.2f, -.9f, -.6f, 1.2f, -.9f), 20, 0.5089);
    FOURS(xr_hands(230, .6f, 1.2f, -.9f, -.6f, 1.2f, -.9f), 20, 0.3450);
    LIST(xr_brightness(32, 24), 768, 662.4857);
    LIST(xr_tones(32, 24), 384, 539.4115);
    LIST(xr_distances(32, 24), 768, 0.5980);
    LIST(xr_panel(false), 796, 326.1043);
    LIST(xr_panel(true), 741, 325.9177);
    ok &= same("height", 1, 1, double(nemi_demos_ground_height(14, .5f, 90, -40)), 10.1126, 1e-3);
    NEMI_TEST_CHECK(ok);
    std::printf("ok\n");
}
