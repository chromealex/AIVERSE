// The Fledge code of the demo anatomy-fps-spas (demos/anatomy-fps-spas/fledge) as the C++ before it was: sizes, places of parts and the mean
// of the pictures and sounds that it makes at its start; how people and machines move and fall, what flies, shots and weapons.
#include "demos/anatomy-fps-spas/fledge/generated/nemi_anatomy_fdg.h"
#include "tests/TestCheck.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>

namespace {
fl_str text(const char* s) {
    return {s, int64_t(std::strlen(s))};
}

struct Digest {
    uint64_t value = 14695981039346656037ull;
    void add(int64_t x) { value = (value ^ uint64_t(x)) * 1099511628211ull; }
};

void things() {
    struct Row {
        const char* name;
        int corners, indices, parts, nodes, looks;
    };
    const Row rows[] = {
        {"shotgun", 1154, 2184, 39, 5, 8},
        {"carbine", 577, 1272, 18, 3, 6},
        {"grenade", 439, 1584, 9, 2, 4},
        {"slicer", 364, 696, 12, 2, 4},
        {"machine", 1392, 3024, 42, 12, 0},
        {"spider", 1200, 2844, 35, 26, 0},
        {"pane_frame", 96, 144, 4, 0, 0},
        {"stump", 419, 2046, 4, 0, 0},
        {"stump_bone", 181, 882, 2, 0, 0},
        {"ribs", 1288, 6258, 13, 0, 0},
        {"piece_0", 445, 2202, 4, 0, 0},
        {"piece_1", 544, 2682, 5, 0, 0},
        {"piece_2", 445, 2202, 4, 0, 0},
        {"machine_stump", 146, 378, 4, 0, 0},
        {"spider_stump", 62, 162, 2, 0, 0},
        {"splat", 4, 6, 1, 0, 0},
        {"dent", 25, 96, 1, 0, 0},
        {"hollow", 136, 672, 1, 0, 0},
        {"ground", 144, 216, 2, 0, 0},
        {"props", 864, 1296, 5, 0, 0},
        {"pane", 24, 36, 1, 0, 0},
        {"wall", 24, 36, 1, 0, 0},
        {"plate", 24, 36, 1, 0, 0},
    };
    Digest digest;
    for (const Row& row : rows) {
        const auto corners = nemi_anatomy_corners(text(row.name), 5);
        const auto indices = nemi_anatomy_indices(text(row.name));
        nemi_anatomy_fdg_keep();
        const auto parts = nemi_anatomy_parts(text(row.name), 5);
        nemi_anatomy_fdg_keep();
        const bool sizes = corners.len == row.corners && indices.len == row.indices && parts.len == row.parts &&
                           nemi_anatomy_nodes(text(row.name)).len == row.nodes && nemi_anatomy_looks(text(row.name)).len == row.looks;
        if (!sizes) {
            std::printf("            {\"%s\", %d, %d, %d, %d, %d},\n", row.name, int(corners.len), int(indices.len), int(parts.len),
                int(nemi_anatomy_nodes(text(row.name)).len), int(nemi_anatomy_looks(text(row.name)).len));
        }
        NEMI_TEST_CHECK(sizes);
        for (int64_t i = 0; i < indices.len; ++i) {
            NEMI_TEST_CHECK(indices.ptr[i] >= 0 && indices.ptr[i] < corners.len);
            digest.add(indices.ptr[i]);
        }
        for (int64_t i = 0; i < parts.len; ++i) digest.add(int64_t(parts.ptr[i].look) * 1000003 + parts.ptr[i].first_corner);
        for (int64_t i = 0; i < corners.len; ++i) {
            const AnatomyCorner& c = corners.ptr[i];
            NEMI_TEST_CHECK(std::abs(std::sqrt(c.nx * c.nx + c.ny * c.ny + c.nz * c.nz) - 1.0f) < 1e-3f);
        }
        nemi_anatomy_fdg_thread_end();
    }
    std::printf("things %016llx\n", (unsigned long long)digest.value);
    NEMI_TEST_CHECK(digest.value == 0x403acd918c47759cull);
}

double meanOf(const char* name, int size, int seed) {
    const auto bytes = nemi_anatomy_picture(text(name), size, seed);
    double sum = 0;
    for (int64_t i = 0; i < bytes.len; ++i) sum += bytes.ptr[i];
    const double out = bytes.len > 0 ? sum / double(bytes.len) : 0;
    nemi_anatomy_fdg_thread_end();
    return out;
}

void picturesAndSounds() {
    const struct {
        const char* name;
        int size, seed;
        double mean;
    } pictures[] = {
        {"flesh", 256, 0, 143.117},
        {"bone", 256, 0, 184.195},
        {"cap_organic", 256, 0, 146.578},
        {"blood_pool", 256, 0, 121.630},
        {"wall_blood_burst", 256, 0, 124.953},
        {"wall_blood_streak", 256, 0, 121.467},
        {"mech_oil", 256, 0, 110.396},
        {"spider_ichor", 256, 0, 138.929},
        {"bullet_hole", 256, 0, 126.832},
        {"exit_wound", 256, 0, 129.567},
        {"concrete", 256, 0, 168.395},
        {"concrete_cap", 256, 0, 174.146},
        {"glass_edge", 256, 0, 189.964},
        {"mech_armor", 256, 0, 166.143},
        {"mech_shear", 256, 0, 168.248},
        {"mech_hole", 256, 0, 146.066},
        {"chitin", 256, 0, 142.315},
        {"ichor_cap", 256, 0, 153.296},
        {"steel", 128, 0, 207.750},
        {"poly", 128, 0, 192.598},
        {"asphalt", 256, 0, 129.345},
        {"grass", 128, 0, 110.310},
        {"crate", 128, 0, 129.405},
        {"bark", 128, 0, 106.573},
        {"container_red", 128, 511, 114.683},
        {"container_blue", 128, 613, 118.139},
        {"leaves", 128, 900, 67.365},
        {"needles", 128, 931, 52.568},
    };
    for (const auto& p : pictures) {
        const double mean = meanOf(p.name, p.size, p.seed);
        if (std::abs(mean - p.mean) > 0.01) std::printf("        {\"%s\", %d, %d, %.3f},\n", p.name, p.size, p.seed, mean);
        NEMI_TEST_CHECK(std::abs(mean - p.mean) <= 0.01);
    }
    const struct {
        const char* name;
        int samples;
        double loud;
    } sounds[] = {
        {"shot_carbine", 14994, 1416.5},
        {"shot_buckshot", 27342, 2449.7},
        {"shot_slug", 24696, 2822.0},
        {"slicer_cut", 15876, 3458.2},
        {"slicer_rotate", 3307, 2204.6},
        {"pump_rack", 12348, 1360.7},
        {"reload_shell", 6174, 1941.8},
        {"mag_reload", 14994, 1250.6},
        {"pin_pull", 7056, 1567.1},
        {"dry_fire", 2646, 1172.4},
        {"flesh_hit", 7938, 2807.1},
        {"armor_hit", 9702, 2640.7},
        {"bone_crack", 8820, 1296.8},
        {"dismember", 15876, 3293.9},
        {"gib_splat", 19404, 3545.5},
        {"limb_thud", 9702, 3757.5},
        {"ricochet", 12348, 2099.2},
        {"glass_shatter", 27342, 1686.6},
        {"concrete_fracture", 24255, 2395.9},
        {"mech_hydraulic_snap", 21168, 2866.9},
        {"chitin_crack", 10584, 1620.1},
        {"blast_boom", 55125, 3828.5},
        {"footstep", 3969, 1838.1},
    };
    for (const auto& s : sounds) {
        const auto pcm = nemi_anatomy_sound(text(s.name));
        double sum = 0;
        for (int64_t i = 0; i < pcm.len; ++i) sum += std::abs(double(pcm.ptr[i]));
        const double loud = pcm.len > 0 ? sum / double(pcm.len) : 0;
        if (pcm.len != s.samples || std::abs(loud - s.loud) > 0.5) std::printf("        {\"%s\", %d, %.1f},\n", s.name, int(pcm.len), loud);
        NEMI_TEST_CHECK(pcm.len == s.samples && std::abs(loud - s.loud) <= 0.5);
        nemi_anatomy_fdg_thread_end();
    }
}

void yard() {
    const auto solids = nemi_anatomy_solids();
    NEMI_TEST_CHECK(solids.len == 26);
    for (int64_t i = 0; i < solids.len; ++i) NEMI_TEST_CHECK(solids.ptr[i].x < solids.ptr[i].to_x && solids.ptr[i].y < solids.ptr[i].to_y);
    NEMI_TEST_CHECK(nemi_anatomy_marks(text("lines")).len == 11 && nemi_anatomy_marks(text("beam")).len == 2);
    NEMI_TEST_CHECK(nemi_anatomy_surfaces().len == 23 * 18);
    nemi_anatomy_fdg_thread_end();
}

// The sum of numbers, each with a weight of its own.
struct Sum {
    double value = 0;
    int count = 0;
    void add(double x) { value += x * (1 + count++ % 7); }
    void add(const fl_arr_f32& row) {
        for (int64_t i = 0; i < row.len; ++i) add(row.ptr[i]);
    }
    void add(const fl_arr_AnatomyMove& moves) {
        for (int64_t i = 0; i < moves.len; ++i) {
            const AnatomyMove& m = moves.ptr[i];
            for (const double x : {double(m.joint), double(m.kind), double(m.x), double(m.y), double(m.z), double(m.angle)}) add(x);
        }
    }
};

void same(const char* what, const Sum& sum, double wanted) {
    if (std::abs(sum.value - wanted) > 0.01) std::printf("    %s: %.4f\n", what, sum.value);
    NEMI_TEST_CHECK(std::abs(sum.value - wanted) <= 0.01);
}

// How they move, what flies and what the weapons do: the same numbers as from the C++ before.
void moves() {
    Sum poses, dolls, walks, loose, shots, hands;
    for (int k = 0; k < 40; ++k) {
        const float a = float(k) * 0.37f;
        const float part = float(k % 10) * 0.1f;
        const float side = k % 2 != 0 ? 1.0f : -1.0f;
        poses.add(nemi_anatomy_standing(part, side, a, 1 - part, k % 3 != 0 ? 0.0f : 0.2f, k % 16, 0.6f, -0.8f, 1));
        poses.add(nemi_anatomy_falling(part, 0.94f, side, -0.8f, a, side, k % 4 == 0, k % 16, 1));
        poses.add(nemi_anatomy_machine(a, part, 1 - part, side, a, k % 3 != 0 ? 0.0f : 0.1f, k % 8, 0.6f, -0.8f, k % 16));
    }
    same("poses", poses, 29714.6840);
    for (const char* who : {"person", "machine", "spider"}) dolls.add(nemi_anatomy_doll(text(who)));
    same("dolls", dolls, 132252.0920);

    const fl_arr_AnatomySolid solids = nemi_anatomy_solids();
    nemi_anatomy_fdg_keep();
    for (int who = 0; who < 3; ++who) {
        for (int what = 0; what < 3; ++what) {
            AnatomyWalk at{-6, 5, 0, 0, 0};
            for (int k = 0; k < 400; ++k) at = nemi_anatomy_walk(solids, who, what, at, {-6, 5}, {9, -9}, 1.3f, 1, 0.02f);
            for (const float x : {at.x, at.z, at.yaw, at.phase}) walks.add(x);
        }
    }
    for (int k = 0; k < 200; ++k) {
        const float turn = float(k) * 0.4f;
        const AnatomyEnd end = nemi_anatomy_ray(solids, 0, 1.6f, 0, std::cos(turn) * 0.98f, -0.2f + float(k % 5) * 0.08f, std::sin(turn) * 0.98f, 36);
        for (const double x : {double(end.way), double(end.x), double(end.y), double(end.z), double(end.solid)}) walks.add(x);
    }
    same("walks", walks, 15159.0986);

    int64_t dice[2] = {12345, 6789};
    const fl_arr_long stream{dice, 2};
    loose.add(nemi_anatomy_sparks(stream, 1, 2, 3, 0, 1, 0, 20));
    loose.add(nemi_anatomy_drops(stream, 1, 2, 3, 0, 1, 0, 20));
    loose.add(nemi_anatomy_pool(stream, 0.4f));
    for (int kind = 0; kind < 4; ++kind) loose.add(nemi_anatomy_thrown(stream, kind, 1, 2, 3));
    loose.add(nemi_anatomy_lumps(stream, 1, 2, 3, 0, 1, 0, 9));
    loose.add(nemi_anatomy_splinter(stream));
    loose.add(nemi_anatomy_kick(stream, 1, 0, 0, 3));
    float ball[7] = {0, 1.5f, 0, 5, 3, -4, 1.4f};
    float piece[13] = {0, 1.5f, 0, 6, 3, -4, 0, 0, 0, 3, 2, 1, 0.1f};
    for (int k = 0; k < 80; ++k) {
        loose.add(nemi_anatomy_grenade(solids, {ball, 7}, 0.02f));
        loose.add(nemi_anatomy_piece(solids, {piece, 13}, 0.02f).events);
    }
    loose.add(fl_arr_f32{ball, 7});
    loose.add(fl_arr_f32{piece, 13});
    same("loose", loose, 3450.0438);

    int32_t hits[] = {1, 0, 300, 11, 800, 400, 2, 0, 200, 11, 800, 300, 1, 0, 500, 11, 700, 900, 1, 2, 50, 44, 1500, 0, 1, 0, 90, 11, 800, 10, 1, 0, 90, 11, 800, 10};
    for (int how = 0; how < 3; ++how) {
        const fl_arr_int kept = nemi_anatomy_joined({hits, 36}, how, 1000000);
        for (int64_t i = 0; i < kept.len; ++i) shots.add(kept.ptr[i]);
        for (int weapon = 0; weapon < 3; ++weapon) {
            const AnatomyShot shot = nemi_anatomy_shot(weapon, how);
            shots.add(nemi_anatomy_pellets(stream, 0, 0, -1, 1, 0, 0, 0, 1, 0, shot.pellets, shot.spread));
            for (const double x : {double(shot.pellets), double(shot.power), double(shot.calibre), double(shot.push), double(shot.spread)}) shots.add(x);
            shots.add(nemi_anatomy_push(weapon, how));
        }
    }
    same("shots", shots, 127620.8989);
    const fl_str told = nemi_anatomy_told(text("SPAS Slug"), text("Head"), text("Bone"), true, 2, 1, 0, 1);
    NEMI_TEST_CHECK(std::string(told.ptr, size_t(told.len)) == "SPAS Slug | [Head] | wounds=2 | Bone [ARMOR BROKEN] | frac=1 | gib=1");

    AnatomyGun gun = nemi_anatomy_gun();
    for (int k = 0; k < 2000; ++k) {
        const int weapon = k / 400;
        if (k % 400 == 0) gun = nemi_anatomy_gun_take(gun, weapon);
        gun = nemi_anatomy_gun_aim(gun, k % 60 > 30);
        if (nemi_anatomy_gun_can_shoot(gun, weapon, false)) {
            gun = nemi_anatomy_gun_shoot(gun, weapon, false);
        } else if (nemi_anatomy_gun_left(gun, weapon) == 0 && nemi_anatomy_gun_can_load(gun)) {
            gun = nemi_anatomy_gun_load(gun);
        }
        if (k % 50 == 0) gun = nemi_anatomy_gun_turn_on(nemi_anatomy_gun_turn(gun, 20));
        gun = nemi_anatomy_gun_go(gun, 0.02f, float(k % 4) * 0.25f);
        const AnatomyHold h = nemi_anatomy_gun_hold(gun);
        for (const float x : {h.x, h.y, h.z, h.pitch, h.yaw, h.pump, h.drop, h.pull, h.light, float(gun.events), gun.roll * 0.01f}) hands.add(x);
    }
    same("hands", hands, 5169.9078);
    nemi_anatomy_fdg_thread_end();
}
} // namespace

int main() {
    yard();
    moves();
    things();
    picturesAndSounds();
    std::printf("ok\n");
    return 0;
}
