// The Fledge code of the demo anatomy-fps-spas (demos/anatomy-fps-spas/fledge) as the C++ before it was: sizes, places of parts and the mean
// of the pictures and sounds that it makes at its start; how people and machines move and fall, what flies, shots and weapons.
#include "demos/anatomy-fps-spas/fledge/generated/nemi_anatomy_fdg.h"
#include "tests/TestCheck.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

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

// A tube of skin with the bones of a trunk and a leg: cut into zones, shot through, and what lies on the wounds.
void cutsAndWounds() {
    constexpr int kRings = 60, kSides = 24;
    std::vector<AnatomyCorner> corners;
    std::vector<int32_t> indices;
    for (int y = 0; y < kRings; ++y) {
        for (int k = 0; k < kSides; ++k) {
            const float turn = float(k) * 6.2831853f / kSides;
            AnatomyCorner c{};
            c.nx = std::cos(turn), c.nz = std::sin(turn);
            c.x = c.nx * 0.1f, c.y = float(y) * 0.03f, c.z = c.nz * 0.1f;
            c.colour = -1;
            c.joints = y / 12 | (y / 12 + 1) << 8;
            c.weights = 200 | 55 << 8;
            corners.push_back(c);
            if (y + 1 == kRings) continue;
            const int a = y * kSides + k, b = y * kSides + (k + 1) % kSides;
            for (const int i : {a, a + kSides, b, b, a + kSides, b + kSides}) indices.push_back(i);
        }
    }
    const auto whole = [](std::vector<int32_t>& list) { return fl_arr_int{list.data(), int64_t(list.size())}; };
    const auto copy = [](fl_arr_int list) { return std::vector<int32_t>(list.ptr, list.ptr + list.len); };
    std::vector<int32_t> parents{-1, 0, 1, 2, 3, 4}, joints{5, 4, 0, 1, 2, 3}, palette{0, 1, 2, 3, 4, 5};
    std::vector<int32_t> zones = copy(nemi_anatomy_zones(text("Pelvis\nspine_01\nspine_03\nhead\nVividEye_l\nthumb_hand_r"), whole(parents), whole(joints), 1));
    NEMI_TEST_CHECK((zones == std::vector<int32_t>{10, 4, 1, 2, 3, 4}));

    const fl_arr_AnatomyCorner skin{corners.data(), int64_t(corners.size())};
    std::vector<int32_t> parts{0, int32_t(indices.size()), 0, 6};
    std::vector<float> middles(14 * 3 * 4);
    const fl_arr_f32 sums{middles.data(), int64_t(middles.size())};
    std::vector<int32_t> made = copy(nemi_anatomy_cut(skin, whole(indices), whole(parts), whole(palette), whole(zones), sums));
    const int rows = made.back();
    NEMI_TEST_CHECK(made.size() == indices.size() * 2 + size_t(rows) * 4 + 1);
    Sum cut, wounds, light;
    for (const int32_t x : made) cut.add(x);
    cut.add(sums);
    same("cut", cut, 48988099.7201);

    std::vector<uint8_t> can(corners.size(), 1);
    std::vector<int32_t> lists = copy(nemi_anatomy_skin(skin, {can.data(), int64_t(can.size())}, whole(zones)));
    std::vector<AnatomyCorner> now = corners;
    const int64_t numbers = int64_t(now.size()) * 15;
    const fl_arr_f32 as_numbers{reinterpret_cast<float*>(now.data()), numbers};
    const fl_arr_int as_colours{reinterpret_cast<int32_t*>(now.data()), numbers};
    for (int k = 0; k < 24; ++k) {
        const float turn = float(k) * 0.7f, y = 0.1f + float(k) * 0.07f, x = std::cos(turn), z = std::sin(turn);
        const fl_arr_f32 marks = nemi_anatomy_wound(skin, as_numbers, as_colours, whole(lists), k % 16, k % 8, 10 + k * 3, k * 4, k % 3 != 0,
                                                    k % 2 == 0, 1, x * 0.12f, y, z * 0.12f, x, 0, z, -x * 0.12f, y, -z * 0.12f);
        wounds.add(marks);
        wounds.add(nemi_anatomy_on_wound(x, y, z, x, 0.1f, z, 0, 1, 0, 0, 0, 1, 0.03f + float(k) * 0.002f, k % 8));
    }
    for (const AnatomyCorner& c : now) {
        for (const double v : {double(c.x), double(c.y), double(c.z), double(c.colour & 0xff), double(c.colour >> 24)}) wounds.add(v);
    }
    same("wounds", wounds, 1193646.9384);

    std::vector<uint8_t> kinds(corners.size(), 0);
    for (size_t i = 0; i < kinds.size(); ++i) kinds[i] = i % 3 == 0 ? 1 : 2;
    nemi_anatomy_shoes(as_numbers, {kinds.data(), int64_t(kinds.size())});
    for (const AnatomyCorner& c : now) light.add(c.x + c.z);
    for (int when = 0; when < 3; ++when) {
        const AnatomyAir air = nemi_anatomy_air(when);
        for (const float v : {air.to_x, air.sun, air.sky_b, air.fog, air.cover, air.base, air.shine, air.phase, air.glow}) light.add(v);
        light.add(nemi_anatomy_lamps(when, 1, 2, 3, float(when)));
    }
    same("light", light, 19008.8547);

    // things that break, and lines around zones
    Sum broken;
    AnatomyBreakCorner pane[4]{};
    for (int i = 0; i < 4; ++i) pane[i].x = float(i % 2) - 0.5f, pane[i].y = float(i / 2) - 0.5f;
    AnatomyBreakTriangle sides[] = {{0, 1, 2, 0}, {1, 3, 2, 0}};
    int64_t dice[2] = {12345, 6789};
    const fl_arr_long stream{dice, 2};
    for (int k = 0; k < 40; ++k) {
        const float x = float(k % 8) * 0.17f - 0.6f, y = float(k / 8) * 0.24f - 0.5f;
        const AnatomyMeet met = nemi_anatomy_meet({pane, 4}, {sides, 2}, x, y, k % 2 == 0 ? -2.0f : 2.0f, 0, 0, k % 2 == 0 ? 1.0f : -1.0f, 9);
        for (const float v : {met.way, met.nx, met.ny, met.nz}) broken.add(v);
        broken.add(nemi_anatomy_shard(stream, k % 2 == 0, x * 2, y * 2, 0, y, k % 3 != 0, 0.1f, 0, 0, 0, 0, 1, 5));
        broken.add(nemi_anatomy_spin(stream));
    }
    broken.add(nemi_anatomy_ball(1, 2, 3, 0.5f));
    broken.add(nemi_anatomy_rod(1, 2, 3, 2, 2, 3, 0.5f));
    float hung[] = {1, 2, 3, 0.5f, 0, 0, 0, 0.4f, 0.1f, 0, 0.1f, 0.6f};
    broken.add(nemi_anatomy_box({hung, 12}));
    broken.add(nemi_anatomy_square({hung + 3, 9}));
    same("broken", broken, 5411.9680);
    nemi_anatomy_fdg_thread_end();
}

// What a hit does, the rules of the yard and what stands on the screen
void hits() {
    const auto told = [](fl_str s) { return std::string(s.ptr, size_t(s.len)); };
    Sum sum;
    int64_t dice[2] = {4321, 8765};
    const fl_arr_long stream{dice, 2};
    const fl_arr_AnatomySolid all = nemi_anatomy_solids();
    std::vector<AnatomySolid> solids(all.ptr, all.ptr + all.len);
    for (int k = 0; k < 60; ++k) {
        const float a = float(k) * 0.37f, x = std::cos(a), z = std::sin(a);
        const AnatomyHurt hurt = nemi_anatomy_after(k % 3, k * 25 - 100, float(k % 9) * 6.0f - 24.0f, x, 0.2f, z, k * 70);
        for (const float v : {hurt.x, hurt.y, hurt.z, hurt.limp, hurt.force, hurt.lift, hurt.side}) sum.add(v);
        sum.add(nemi_anatomy_off(k % 3, x * 0.2f * float(k), 0.5f, z, x, 0, z));
        const AnatomyMess mess = nemi_anatomy_mess(k % 2 == 0, float(k) / 60.0f);
        for (const float v : {float(mess.drops), float(mess.lumps), float(mess.skins), mess.pool}) sum.add(v);
        const AnatomyLegs legs = nemi_anatomy_legs(3 + k % 12, k % 4, k % 5);
        sum.add(legs.hold * 10 + legs.swing);
        sum.add(nemi_anatomy_blast(x, 0.1f, z, 0.5f + float(k) * 0.05f, 9));
        sum.add(nemi_anatomy_scrap(stream));
        sum.add(nemi_anatomy_stains(stream, {solids.data(), int64_t(solids.size())}, x * 5, 1.2f, z * 5, x, -0.6f, z, k % 4));
        sum.add(nemi_anatomy_laid(x, 1, z, x, 0, z, 0.008f, 0.075f, 0.055f));
        sum.add(nemi_anatomy_slice(1, 0, 0, 0, 1, 0, a));
        sum.add(nemi_anatomy_falls(k % 3, x, z));
        for (const AnatomyKnock n = nemi_anatomy_knock(k % 4, float(k) * 0.2f); const float v : {n.loud, n.high}) sum.add(v);
        float flies[] = {x, 1, z, x * 4, z * 3, 0.5f, 0.02f, 0, 0, 0, x * 0.1f, 0, 0.03f, 0};
        sum.add(nemi_anatomy_flying({flies, 14}, 7, 6, 0.72f));
    }
    float others[] = {0, 0, 0, 2.1f};
    for (int slot = 0; slot < 9; ++slot) {
        const AnatomySpot spot = nemi_anatomy_spot(slot, {others, 4});
        sum.add(spot.x * 3 + spot.z);
    }
    same("hits", sum, 52060.7256);

    std::vector<int32_t> parents{-1, 0, 1, 2, 0};
    const fl_arr_int nodes = nemi_anatomy_nodes_zones(text("body.chest\nfinger\nbody.hand.L\nthumb\nbody.thigh.R"), {parents.data(), 5},
                                                      text("lowerarm_l\nspine_03\nthigh_r"));
    NEMI_TEST_CHECK((std::vector<int32_t>(nodes.ptr, nodes.ptr + nodes.len) == std::vector<int32_t>{1, 1, 0, 0, 2}));
    NEMI_TEST_CHECK(told(nemi_anatomy_state(0, 0)) == "ALIVE" && told(nemi_anatomy_state(1, 32)) == "WRECKED" && told(nemi_anatomy_state(2, 4)) == "SUPPORT LOST");
    NEMI_TEST_CHECK(told(nemi_anatomy_zones_said(text("head"), text("head\nhand_l"))) == "head, hand_l");
    AnatomyBar bar{};
    bar.weapon = 1, bar.ammo = 6, bar.room = 8, bar.targets = 2, bar.wounds = 3;
    NEMI_TEST_CHECK(told(nemi_anatomy_bar(bar, text("SPAS Slug: head"))) ==
                    "aNemi Schism | Realistic Tactical (TLOU2/RE2)\nbWeapon: [2] SPAS-12 Buckshot | Physics: Hybrid: IK -> Box3D Ragdoll\n"
                    "_Mag: 6/8  | Targets: 2 | Pieces: 0\n+d| Wounds: 3\neSPAS Slug: head\n"
                    "f1-5 Armory | LMB Fire/Cut | RMB ADS/Snap | Q/E/Wheel Angle | F8 Target | F9 Showcase | Esc Menu");
    std::vector<int32_t> how{0, 90, 3, 0};
    NEMI_TEST_CHECK(told(nemi_anatomy_zone_lines(text("head\nhand_l"), {how.data(), 4})) == "ghead          : OK        (90)\nihand_l        : SEVERED   (0)");
    NEMI_TEST_CHECK(told(nemi_anatomy_cut_told(22.5f)) == "CUT 22 deg" && nemi_anatomy_aim(4, true, 640, 360, 22.5f).len == 5);
    NEMI_TEST_CHECK(told(nemi_anatomy_strip(1)) == "n[1] 5.56 Carbine\nm>[2] SPAS Buckshot<\nn[3] SPAS Slug\nn[4] M67 Grenade\nn[5] Schism Slicer");
    nemi_anatomy_fdg_thread_end();
}
} // namespace

int main() {
    yard();
    moves();
    cutsAndWounds();
    hits();
    things();
    picturesAndSounds();
    std::printf("ok\n");
    return 0;
}
